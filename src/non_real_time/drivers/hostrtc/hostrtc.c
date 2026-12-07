// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon HOSTRTC driver
 *
 * 64bit free running counter driven by an external clock. The counter is
 * only reset by a chip domain reset, so it survives host/pcie/bmc domain
 * resets and a soft reboot. See guide/07_reset.md:86,114.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026. All rights reserved.
 */

#include <linux/io.h>
#include <linux/delay.h>
#include <linux/math64.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/rtc.h>
#include <linux/version.h>
#include <linux/slab.h>

#include "hostrtc.h"
#include "sysctrl.h"
#include "io_cfg_api.h"

#define HOSTRTC_DRV_NAME    "hostrtc"

/* BOOT_DEFINE_REG (sysctrl +0x0C) bit7: 0 = single host, 1 = dual host */
#define HOSTRTC_BOOT_DEFINE_OFF 0x0C
#define HOSTRTC_HOST_MODE_DUAL  BIT(7)

/*
 * Optional external clock: mux SD_DAT0/SD_DAT1 (balls AF13/AE13) to
 * hostrtc_clk_0/1. SD and JTAG1 (J36 A1/A7) become unavailable.
 */
static bool use_ext_clk;
/* Override DTS clock-frequency; 0 keeps the DTS value. */
static uint clk_hz;
module_param(clk_hz, uint, 0444);
MODULE_PARM_DESC(clk_hz, "override clock-frequency (0 = use DTS; 8000/2000000/10000000)");
module_param(use_ext_clk, bool, 0644);
MODULE_PARM_DESC(use_ext_clk, "mux SD_DAT0/1 to hostrtc_clk_0/1 (disables SD and JTAG1)");

/*
 * On single-host boards hostrtc1 is gated (writes ignored, reads zero).
 * Do not register a fake rtc2; identify the instance by port-no, or by
 * the legacy aliases rtc1 -> hostrtc0 and rtc2 -> hostrtc1.
 */
static s32 hostrtc_instance_present(struct device *dev)
{
    u32 boot = 0;
    u32 inst;
    s32 id;
    bool need_dual_check = false;

    /*
     * Instance ID: new DT uses port-no; old DT falls back to aliases.
     * Only hostrtc1 needs the dual-host check.
     */
    if (device_property_read_u32(dev, "port-no", &inst) == 0) {
        need_dual_check = (inst == 1);
    } else {
        id = of_alias_get_id(dev->of_node, "rtc");
        need_dual_check = (id == 2);
    }

    if (!need_dual_check)
        return 0;

    if (sysctrl_reg_read(HOSTRTC_BOOT_DEFINE_OFF, &boot)) {
        dev_warn(dev, "read BOOT_DEFINE_REG failed, assume dual-host\n");
        return 0;
    }

    if (!(boot & HOSTRTC_HOST_MODE_DUAL)) {
        dev_info(dev, "hostrtc1 absent in single-host mode (BOOT_DEFINE_REG=0x%x)\n", boot);
        return -ENODEV;
    }

    return 0;
}

static bool hostrtc_freq_supported(u32 freq)
{
    switch (freq) {
    case HOSTRTC_FREQ_8K:
    case HOSTRTC_FREQ_2M:
    case HOSTRTC_FREQ_10M:
        return true;
    default:
        return false;
    }
}

/* Read LTIME0 first: the hardware latches LTIME1 on that access. */
static u64 hostrtc_read_ticks(struct hostrtc_info_s *info)
{
    unsigned long flags;
    u32 low;
    u32 high;
    u32 st;
    int retry;

    for (retry = 0; retry < 2; retry++) {
        spin_lock_irqsave(&info->lock, flags);
        low = readl(info->virt_base + HOSTRTC_LTIME0);
        high = readl(info->virt_base + HOSTRTC_LTIME1);
        st = readl(info->virt_base + HOSTRTC_STATUS);
        spin_unlock_irqrestore(&info->lock, flags);

        /* Read-pair flags clear after a complete 64-bit read. */
        if ((st & (HOSTRTC_ST_RD_L | HOSTRTC_ST_RD_H)) == 0)
            return ((u64)high << 32) | low;
    }

    dev_warn_ratelimited(info->dev, "64bit read pairing not complete, status=0x%x\n", st);
    return ((u64)high << 32) | low;
}

/* Write LTIME0 then LTIME1: the value takes effect after both writes. */

static int hostrtc_write_ticks(struct hostrtc_info_s *info, u64 ticks)
{
    unsigned long flags;
    u32 st;

    spin_lock_irqsave(&info->lock, flags);
    writel(lower_32_bits(ticks), info->virt_base + HOSTRTC_LTIME0);
    writel(upper_32_bits(ticks), info->virt_base + HOSTRTC_LTIME1);
    st = readl(info->virt_base + HOSTRTC_STATUS);
    spin_unlock_irqrestore(&info->lock, flags);

    /* Write-pair flags clear after both writes; non-zero means failure. */
    if (st & (HOSTRTC_ST_WR_L | HOSTRTC_ST_WR_H)) {
        dev_err(info->dev, "64bit write pairing failed, status=0x%x\n", st);
        return -EIO;
    }
    return 0;
}

/* Standard rtc_class_ops.read_time. */
static int hostrtc_read_time(struct device *dev, struct rtc_time *tm)
{
    struct hostrtc_info_s *info = dev_get_drvdata(dev);
    u64 ticks = hostrtc_read_ticks(info);
    u64 again = hostrtc_read_ticks(info);

    /* Use the smaller value if two reads differ; the counter is monotonic. */
    if (again < ticks)
        ticks = again;

    if (ticks == 0) {
        dev_warn_ratelimited(dev, "counter is zero, time not initialized\n");
        return -EINVAL;
    }

    rtc_time64_to_tm(div_u64(ticks, info->freq), tm);

    return rtc_valid_tm(tm);
}

/* Standard rtc_class_ops.set_time. */
static int hostrtc_set_time(struct device *dev, struct rtc_time *tm)
{
    struct hostrtc_info_s *info = dev_get_drvdata(dev);
    time64_t secs = rtc_tm_to_time64(tm);
    u64 want;
    u64 back;
    u64 diff;

    if (secs < 0 || (u64)secs > RTC_CAL_MAX_SEC)
        return -EINVAL;

    want = (u64)secs * info->freq;
    if (hostrtc_write_ticks(info, want) != 0)
        return -EIO;

    /* Verify after write; allow one second of counter progression. */
    back = hostrtc_read_ticks(info);
    diff = (back > want) ? (back - want) : (want - back);
    if (diff > info->freq) {
        dev_err(dev, "set_time verify failed: wrote=%llu back=%llu\n", want, back);
        return -EIO;
    }

    return 0;
}

static const struct rtc_class_ops hostrtc_ops = {
    .read_time = hostrtc_read_time,
    .set_time  = hostrtc_set_time,
};

static int hostrtc_of_probe(struct platform_device *pdev)
{
    struct hostrtc_info_s *info;
    struct rtc_device *rtc;
    u64 ticks;
    u32 freq;
    int ret;

    ret = hostrtc_instance_present(&pdev->dev);
    if (ret)
        return ret;

    ret = device_property_read_u32(&pdev->dev, "clock-frequency", &freq);
    if (ret && clk_hz == 0) {
        dev_err(&pdev->dev, "missing clock-frequency property\n");
        return ret;
    }
    if (clk_hz != 0) {
        freq = clk_hz;
        dev_info(&pdev->dev, "clock-frequency overridden to %u Hz by module param\n", freq);
    }

    /*
     * Accept only 8 kHz / 2 MHz / 10 MHz. Unsupported frequencies fail
     * probe instead of registering a device that reports wrong time.
     */
    if (!hostrtc_freq_supported(freq)) {
        dev_err(&pdev->dev, "unsupported clock-frequency %u (only 8000/2000000/10000000)\n", freq);
        return -EINVAL;
    }

    if (use_ext_clk) {
        ret = iocfg_handle_by_module_id(IO_MULTI_CFG_HOSTRTC);
        if (ret)
            dev_warn(&pdev->dev, "mux hostrtc external clock failed: %d\n", ret);
        else
            dev_info(&pdev->dev, "SD_DAT0/1 muxed to hostrtc_clk_0/1 (SD/JTAG1 disabled)\n");
    }

    info = devm_kzalloc(&pdev->dev, sizeof(*info), GFP_KERNEL);
    if (!info)
        return -ENOMEM;

    info->virt_base = devm_platform_ioremap_resource(pdev, 0);
    if (IS_ERR(info->virt_base))
        return PTR_ERR(info->virt_base);

    info->dev = &pdev->dev;
    info->freq = freq;
    spin_lock_init(&info->lock);
    platform_set_drvdata(pdev, info);

    rtc = devm_rtc_allocate_device(&pdev->dev);
    if (IS_ERR(rtc))
        return PTR_ERR(rtc);

    rtc->ops = &hostrtc_ops;
    /* Calendar range 1970-01-01 .. 9999-12-31 23:59:59 (SRS). */
    rtc->range_min = 0;
    rtc->range_max = RTC_CAL_MAX_SEC;
    if (div_u64(U64_MAX, freq) < rtc->range_max)
        rtc->range_max = div_u64(U64_MAX, freq);
    info->rtc = rtc;

    ticks = hostrtc_read_ticks(info);
    if (ticks == 0) {
        dev_warn(&pdev->dev, "counter is 0, external clock may be absent\n");
    } else {
        u64 again;

        mdelay(5);
        again = hostrtc_read_ticks(info);
        if (again == ticks)
            dev_warn(&pdev->dev, "counter not advancing, external clock may be lost\n");
    }

    dev_info(&pdev->dev, "registered, clock %u Hz, counter %llu\n", freq, ticks);

    /*
     * 5.10 uses rtc_register_device(); 6.x uses
     * devm_rtc_register_device(). Select by kernel version.
     */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 0, 0)
    return devm_rtc_register_device(rtc);
#else
    return rtc_register_device(rtc);
#endif
}

static int hostrtc_of_remove(struct platform_device *pdev)
{
    dev_info(&pdev->dev, "removed\n");
    return 0;
}

static const struct of_device_id hostrtc_of_match[] = {
    { .compatible = "hisilicon,hisi-hostrtc" },
    { }
};
MODULE_DEVICE_TABLE(of, hostrtc_of_match);

static struct platform_driver hostrtc_driver = {
    .probe  = hostrtc_of_probe,
    .remove = hostrtc_of_remove,
    .driver = {
        .name = HOSTRTC_DRV_NAME,
        .of_match_table = hostrtc_of_match,
    },
};
module_platform_driver(hostrtc_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hisilicon HOSTRTC driver");
