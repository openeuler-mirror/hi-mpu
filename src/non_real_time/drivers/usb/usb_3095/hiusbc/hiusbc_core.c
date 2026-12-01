// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_core.c -- Driver for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/delay.h>
#include <linux/ioport.h>
#include <linux/module.h>
#include <linux/pm_runtime.h>
#include <linux/pinctrl/consumer.h>
#include <linux/property.h>
#include <linux/string.h>
#include <linux/of.h>
#include "hiusbc_debug.h"
#include "hiusbc_drd.h"
#include "hiusbc_debugfs.h"
#include "hiusbc_gadget.h"
#include "hiusbc_host.h"
#include "comm_knl_api.h"
#include "usb_common.h"
#include "hiusbc_core.h"

u32 hiusbc_readl(void __iomem *base, u32 offset)
{
    return readl(base + offset - HIUSBC_DEVICE_MODE_REG_BASE);
}

void hiusbc_writel(u32 value, void __iomem *base, u32 offset)
{
    writel(value, base + offset - HIUSBC_DEVICE_MODE_REG_BASE);
}

static void hiusbc_set_vbus_quirk(struct hiusbc *hiusbc)
{
    u32 reg;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "hiusbc->set_vbus_quirk %u\n", hiusbc->set_vbus_quirk);

    if (hiusbc->set_vbus_quirk) {
        reg = hiusbc_readl(hiusbc->com_regs, MPI_APP_COM_REG_U2_VBUS_SEL_OFFSET);
        reg |= hiusbc_u2_vbus_sel(HIUSBC_U2_VBUS_FORCE);
        hiusbc_writel(reg, hiusbc->com_regs, MPI_APP_COM_REG_U2_VBUS_SEL_OFFSET);

        reg = hiusbc_readl(hiusbc->com_regs, MPI_APP_COM_REG_U2_VBUS_FCE_EN_OFFSET);
        reg |= MPI_APP_COM_REG_U2_VBUS_FCE_EN_MASK;
        hiusbc_writel(reg, hiusbc->com_regs, MPI_APP_COM_REG_U2_VBUS_FCE_EN_OFFSET);
    }
}

static int hiusbc_init_phy(struct hiusbc *hiusbc)
{
    u32 reg;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "Force phy don't go to low power\n");

    /* Adapting to NAPA Vbus detect flow. */
    /* Force phy don't go to low power. */
    /* 0x838 = 0 */
    hiusbc_writel(0, hiusbc->u2_piu_regs, MPI_U2_PM_UIU_REG_CSR_HST_U2_U3_PHY_LP_EN_OFFSET);
    /* 0x860 = 0 */
    hiusbc_writel(0, hiusbc->u2_piu_regs, MPI_U2_PM_UIU_REG_CSR_HST_POWERED_OFF_PHY_LP_EN_OFFSET);
    /* 0xa04 = 0 */
    hiusbc_writel(0, hiusbc->u2_piu_regs, MPI_U2_PM_UIU_REG_CSR_DEV_LP_CFG_OFFSET);

    /* let phy goto suspend when disconnected. */
    reg = hiusbc_readl(hiusbc->u2_piu_regs, MPI_U2_PM_UIU_REG_CSR_DEV_L3_LP_CFG_OFFSET);
    reg |= MPI_U2_PM_UIU_REG_CSR_DEV_L3OFF_LP_EN_MASK;
    hiusbc_writel(reg, hiusbc->u2_piu_regs, MPI_U2_PM_UIU_REG_CSR_DEV_L3_LP_CFG_OFFSET);
    /* Adapting to NAPA Vbus detect flow. */

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return 0;
}

static void hiusbc_init_clk(struct hiusbc *hiusbc)
{
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    if (hiusbc->clk_delta_pn != 0) {
        hiusbc_writel(hiusbc->clk_delta_pn, hiusbc->com_regs, MPI_APP_COM_REG_DELTA_CFG_PN_OFFSET);
        hiusbc_dbg(HIUSBC_DEBUG_SYS, "set hiusbc clk_delta_pn %u\n", hiusbc->clk_delta_pn);
    }

    if (hiusbc->clk_delta_cn != 0) {
        hiusbc_writel(hiusbc->clk_delta_cn, hiusbc->com_regs, MPI_APP_COM_REG_DELTA_CFG_CN_OFFSET);
        hiusbc_dbg(HIUSBC_DEBUG_SYS, "set hiusbc clk_delta_cn %u\n", hiusbc->clk_delta_cn);
    }

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");
}

int hiusbc_get_irq(struct hiusbc *hiusbc)
{
    struct platform_device *hiusbc_pdev = to_platform_device(hiusbc->dev);
    int irq;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");
    irq = platform_get_irq(hiusbc_pdev, 0);
    if (irq > 0) {
        goto out;
    }

    if (irq != -EPROBE_DEFER) {
        hiusbc_dbg(HIUSBC_DEBUG_SYS, "missing irq\n");
    }

    if (!irq) {
        irq = -EINVAL;
    }

out:
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "- irq = %d\n", irq);
    return irq;
}

int hiusbc_reset_controller(struct hiusbc *hiusbc)
{
    u32 reg;
    u32 drd_mode_backup;
    u32 timeout = 1000;
    int ret = 0;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    /* we need to switch to device mode before dev_rst. */
    drd_mode_backup = hiusbc_readl(hiusbc->com_regs, MPI_APP_COM_REG_DRD_MODE_OFFSET);
    if (hiusbc_get_drd_mode(drd_mode_backup) == HIUSBC_DRD_MODE_HOST) {
        hiusbc_writel(hiusbc_drd_mode(HIUSBC_DRD_MODE_DEVICE), hiusbc->com_regs,
                      MPI_APP_COM_REG_DRD_MODE_OFFSET);
    }

    udelay(100); /* 100: 100us */
    reg = hiusbc_readl(hiusbc->dev_regs, MPI_APP_DEVICE_REG_DEV_RST_OFFSET);
    reg |= MPI_APP_DEVICE_REG_DEV_RST_MASK;
    hiusbc_writel(reg, hiusbc->dev_regs, MPI_APP_DEVICE_REG_DEV_RST_OFFSET);
    udelay(200); /* 200: 200us */

    do {
        reg = hiusbc_readl(hiusbc->dev_regs, MPI_APP_DEVICE_REG_DEV_RST_OFFSET);
        reg &= MPI_APP_DEVICE_REG_DEV_RST_MASK;
        if (!reg) {
            break;
        }
        udelay(1);
    } while (--timeout);

    if (reg && !timeout) {
        hiusbc_dbg(HIUSBC_DEBUG_ERR, "phy done status 0x%x\n",
                   hiusbc_readl(hiusbc->com_regs, MPI_APP_COM_REG_PHY_DONE_STATUS_OFFSET));
        dev_err(hiusbc->dev, "Timeout to reset controller!\n");
        ret = -ETIMEDOUT;
    }

    if (hiusbc_get_drd_mode(drd_mode_backup) == HIUSBC_DRD_MODE_HOST) {
        hiusbc_writel(drd_mode_backup, hiusbc->com_regs, MPI_APP_COM_REG_DRD_MODE_OFFSET);
    }

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return ret;
}

void hiusbc_set_speed(struct hiusbc *hiusbc,
    enum usb_device_speed speed)
{
    bool u3_en = true;
    bool hs_en = true;
    bool ssp_en = false;
    u32 reg;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+ speed = %d\n", speed);

    switch (speed) {
        case USB_SPEED_LOW:
        case USB_SPEED_FULL:
            /* fall-through */
            hs_en = false;
            fallthrough;
        case USB_SPEED_HIGH:
            u3_en = false;
            break;

        case USB_SPEED_SUPER:
        case USB_SPEED_SUPER_PLUS:
            /* fall-through */
            break;

        default:
            dev_err(hiusbc->dev, "set speed failed due to invalid speed = %u.\n",
                    speed);
            return;
    }

    reg = hiusbc_readl(hiusbc->com_regs, MPI_APP_COM_REG_U3_CONTINUE_MODE_OFFSET);
    if (u3_en) {
        reg |= MPI_APP_COM_REG_USBC_U3_EN_MASK;
    } else {
        reg &= ~MPI_APP_COM_REG_USBC_U3_EN_MASK;
    }
    hiusbc_writel(reg, hiusbc->com_regs, MPI_APP_COM_REG_U3_CONTINUE_MODE_OFFSET);

    reg = hiusbc_readl(hiusbc->u2_piu_regs,
                       MPI_U2_PM_UIU_REG_CSR_DEV_PRTRST_HS_HANDSHAKE_EN_OFFSET);
    if (hs_en) {
        reg |= MPI_U2_PM_UIU_REG_CSR_DEV_PRTRST_HS_HANDSHAKE_EN_MASK;
    } else {
        reg &= ~MPI_U2_PM_UIU_REG_CSR_DEV_PRTRST_HS_HANDSHAKE_EN_MASK;
    }
    hiusbc_writel(reg, hiusbc->u2_piu_regs,
                  MPI_U2_PM_UIU_REG_CSR_DEV_PRTRST_HS_HANDSHAKE_EN_OFFSET);

    if (hiusbc->max_speed >= USB_SPEED_SUPER) {
        reg = hiusbc_readl(hiusbc->u3_link_regs, MPI_U3_LINK_REG_CSR_TARGET_SPEED_OFFSET);
        reg &= ~MPI_U3_LINK_REG_CSR_TARGET_SPEED_MASK;
        if (ssp_en) {
            reg |= (1 << MPI_U3_LINK_REG_CSR_TARGET_SPEED_SHIFT);
        }
        hiusbc_writel(reg, hiusbc->u3_link_regs, MPI_U3_LINK_REG_CSR_TARGET_SPEED_OFFSET);
    }

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");
}

static int hiusbc_init_dr_mode(struct hiusbc *hiusbc)
{
    int ret = 0;

    hiusbc->current_dr_mode = HIUSBC_DR_MODE_UNKNOWN;

    switch (hiusbc->support_dr_mode) {
        case HIUSBC_DR_MODE_HOST:
        case HIUSBC_DR_MODE_DEVICE:
            ret = hiusbc_set_mode(hiusbc, hiusbc->support_dr_mode);
            break;

        case HIUSBC_DR_MODE_BOTH:
            ret = hiusbc_drd_init(hiusbc);
            break;

        default:
            ret = -EINVAL;
            break;
    }
    return ret;
}

static void hiusbc_exit_current_mode(struct hiusbc *hiusbc)
{
    unsigned long flags;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");
    switch (hiusbc->current_dr_mode) {
        case HIUSBC_DR_MODE_DEVICE:
            hiusbc_gadget_exit(hiusbc);
            break;
        case HIUSBC_DR_MODE_HOST:
            hiusbc_host_exit(hiusbc);
            break;
        default:
            break;
    }

    spin_lock_irqsave(&hiusbc->lock, flags);
    hiusbc->current_dr_mode = HIUSBC_DR_MODE_UNKNOWN;
    spin_unlock_irqrestore(&hiusbc->lock, flags);
}

static int hiusbc_enter_device_mode(struct hiusbc *hiusbc)
{
    int ret;
    u32 reg;

    ret = hiusbc_run_stop(hiusbc, false);
    if (ret) {
        dev_err(hiusbc->dev, "failed to stop controller!\n");
        return ret;
    }

    /* switch clk */
    reg = hiusbc_readl(hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);
    reg |= (1 << USBC_HUB_REG_RST_SOFT_TRPU_DEV_N_SHIFT);
    hiusbc_writel(reg, hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);

    ret = hiusbc_reset_controller(hiusbc);
    if (ret) {
        dev_err(hiusbc->dev, "failed to reset controller!\n");
        return ret;
    }

    hiusbc_writel(hiusbc_drd_mode(HIUSBC_DRD_MODE_DEVICE), hiusbc->com_regs,
                  MPI_APP_COM_REG_DRD_MODE_OFFSET);

    reg = hiusbc_readl(hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);
    reg &= ~USBC_HUB_REG_RST_SOFT_TRPU_HOST_N_MASK;
    hiusbc_writel(reg, hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);

    ret = hiusbc_gadget_init(hiusbc);
    if (ret) {
        dev_err(hiusbc->dev, "failed to init device mode!\n");
    }

    return ret;
}

static int hiusbc_enter_host_mode(struct hiusbc *hiusbc)
{
    int ret;
    u32 reg;

    ret = hiusbc_run_stop(hiusbc, false);
    if (ret < 0) {
        dev_err(hiusbc->dev, "failed to stop controller!\n");
        return ret;
    }

    /* switch clk */
    reg = hiusbc_readl(hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);
    reg |= (1 << USBC_HUB_REG_RST_SOFT_TRPU_HOST_N_SHIFT);
    hiusbc_writel(reg, hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);

    /* config trpu block mode */
    reg = hiusbc_readl(hiusbc->host_regs, MPI_APP_HOST_REG_TRPU_HOST_CTRL_MODE_OFFSET);
    reg &= ~MPI_APP_HOST_REG_TRPU_HOST_BLOCK_MODE_MASK;
    hiusbc_writel(reg, hiusbc->host_regs, MPI_APP_HOST_REG_TRPU_HOST_CTRL_MODE_OFFSET);

    /* config doorbell interval */
    hiusbc_writel(0x5, hiusbc->host_regs, MPI_APP_HOST_REG_TRPU_HOST_DB_ITVL_OFFSET);

    /* config host perf mode */
    hiusbc_writel(0x6, hiusbc->host_regs, MPI_APP_HOST_REG_TRPU_HOST_SEP_MBS_OFFSET);

    hiusbc_writel(0x53d, hiusbc->host_regs, MPI_APP_HOST_REG_FS_MS_PBYTE_NUM_OFFSET);

    ret = hiusbc_reset_controller(hiusbc);
    if (ret) {
        dev_err(hiusbc->dev, "failed to reset controller!\n");
        return ret;
    }

    hiusbc_writel(hiusbc_drd_mode(HIUSBC_DRD_MODE_HOST), hiusbc->com_regs,
                  MPI_APP_COM_REG_DRD_MODE_OFFSET);

    reg = hiusbc_readl(hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);
    reg &= ~USBC_HUB_REG_RST_SOFT_TRPU_DEV_N_MASK;
    hiusbc_writel(reg, hiusbc->hub_regs, USBC_HUB_REG_USBC_SOFT_RST_OFFSET);

    ret = hiusbc_host_init(hiusbc);
    if (ret) {
        dev_err(hiusbc->dev, "failed to init host mode!\n");
    }

    return ret;
}

static int hiusbc_enter_desired_mode(struct hiusbc *hiusbc)
{
    unsigned long flags;
    int ret;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    hiusbc_init_phy(hiusbc);
    hiusbc_init_clk(hiusbc);
    hiusbc_set_vbus_quirk(hiusbc);

    switch (hiusbc->desired_dr_mode) {
        case HIUSBC_DR_MODE_DEVICE:
            ret = hiusbc_enter_device_mode(hiusbc);
            break;
        case HIUSBC_DR_MODE_HOST:
            ret = hiusbc_enter_host_mode(hiusbc);
            break;
        default:
            ret = -EINVAL;
            dev_err(hiusbc->dev, "desired dr mode (%u) is unsupported.\n",
                    hiusbc->desired_dr_mode);
            break;
    }

    spin_lock_irqsave(&hiusbc->lock, flags);
    if (!ret) {
        hiusbc->current_dr_mode = hiusbc->desired_dr_mode;
    } else {
        hiusbc->current_dr_mode = HIUSBC_DR_MODE_UNKNOWN;
        dev_err(hiusbc->dev, "Set current_dr_mode to _UNKNOWN!\n");
    }
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    return ret;
}

static void hiusbc_exit_dr_mode(struct hiusbc *hiusbc)
{
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    switch (hiusbc->support_dr_mode) {
        case HIUSBC_DR_MODE_HOST:
        case HIUSBC_DR_MODE_DEVICE:
            mutex_lock(&hiusbc->mutex);
            hiusbc_exit_current_mode(hiusbc);
            mutex_unlock(&hiusbc->mutex);
            break;
        case HIUSBC_DR_MODE_BOTH:
            hiusbc_drd_exit(hiusbc);
            mutex_lock(&hiusbc->mutex);
            hiusbc_exit_current_mode(hiusbc);
            mutex_unlock(&hiusbc->mutex);
            break;
        default:
            break;
    }
}

int  hiusbc_set_mode(struct hiusbc *hiusbc,
    enum hiusbc_dr_mode desired_mode)
{
    enum hiusbc_dr_mode current_mode = hiusbc->current_dr_mode;
    unsigned long flags;
    int ret;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "current_mode = %d, desired_mode = %d\n",
        current_mode, desired_mode);

    if (desired_mode == current_mode ||
        desired_mode == HIUSBC_DR_MODE_BOTH)
        return 0 ;

    mutex_lock(&hiusbc->mutex);
    spin_lock_irqsave(&hiusbc->lock, flags);
    if (desired_mode == HIUSBC_DR_MODE_HOST && hiusbc->gadget_driver) {
        spin_unlock_irqrestore(&hiusbc->lock, flags);
        dev_err(hiusbc->dev,
                "DRD controller is being used by virtual device, please remove it first.!\n");
        ret = -EINVAL;
        goto out;
    }
    hiusbc->desired_dr_mode = desired_mode;
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    hiusbc_exit_current_mode(hiusbc);

    ret = usb_set_drd_mode(hiusbc->dev->parent,
        hiusbc->desired_dr_mode == HIUSBC_DR_MODE_HOST ? USB_MODE_HOST : USB_MODE_DEVICE);
    if (ret) {
        goto out;
    }

    ret = hiusbc_enter_desired_mode(hiusbc);
    if (ret) {
        dev_err(hiusbc->dev, "enter %u mode failed, ret = %d.\n",
                desired_mode, ret);
        goto out;
    }

out:
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");
    mutex_unlock(&hiusbc->mutex);
    return ret;
}

static int hiusbc_get_dr_mode(struct device *dev)
{
    int ret;
    static const char * const strings[] = {
        [HIUSBC_DR_MODE_UNKNOWN] = "unkown",
        [HIUSBC_DR_MODE_HOST]    = "host",
        [HIUSBC_DR_MODE_DEVICE]  = "peripheral",
        [HIUSBC_DR_MODE_BOTH]    = "otg",
    };
    const char *mode_string = NULL;

    ret = device_property_read_string(dev, "dr_mode", &mode_string);
    if (ret < 0 || !mode_string) {
        hiusbc_dbg(HIUSBC_DEBUG_ERR, "failed to device_property_read_string\n");
        return HIUSBC_DR_MODE_UNKNOWN;
    }

    ret = match_string(strings, ARRAY_SIZE(strings), mode_string);
    if (ret < 0) {
        hiusbc_dbg(HIUSBC_DEBUG_ERR, "failed to match_string\n");
        return HIUSBC_DR_MODE_UNKNOWN;
    }

    return ret;
}

static unsigned int hiusbc_get_max_speed(struct hiusbc *hiusbc)
{
    if (hiusbc->support_dr_mode == HIUSBC_DR_MODE_DEVICE) {
        return USB_SPEED_HIGH;
    }

    return USB_SPEED_SUPER;
}

static void hiusbc_get_properties(struct hiusbc *hiusbc)
{
    int ret;
    struct device *dev = hiusbc->dev;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    hiusbc->support_dr_mode = hiusbc_get_dr_mode(dev);
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "dr_mode = %d\n", hiusbc->support_dr_mode);
    if (hiusbc->support_dr_mode == HIUSBC_DR_MODE_UNKNOWN) {
        hiusbc->support_dr_mode = HIUSBC_DR_MODE_BOTH;
    }

    if (device_property_read_bool(dev, "linux,sysdev_is_parent")) {
        hiusbc->sysdev = dev->parent;
    } else {
        hiusbc->sysdev = dev;
    }

    if (device_property_read_bool(dev, "set_vbus_quirk")) {
        hiusbc->set_vbus_quirk = 1;
    } else {
        hiusbc->set_vbus_quirk = 0;
    }

    ret = device_property_read_u32(hiusbc->dev, "clk_delta_pn", &hiusbc->clk_delta_pn);
    if (ret != 0) {
        hiusbc_dbg(HIUSBC_DEBUG_SYS, "clk_delta_pn use default\n");
        hiusbc->clk_delta_pn = 0;
    }

    ret = device_property_read_u32(hiusbc->dev, "clk_delta_cn", &hiusbc->clk_delta_cn);
    if (ret != 0) {
        hiusbc_dbg(HIUSBC_DEBUG_SYS, "clk_delta_cn use default\n");
        hiusbc->clk_delta_cn = 0;
    }

    hiusbc->max_speed = usb_get_maximum_speed(dev);
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "max_speed = %d obtained from DTS\n", hiusbc->max_speed);
    if (hiusbc->max_speed == USB_SPEED_UNKNOWN) {
        hiusbc->max_speed = hiusbc_get_max_speed(hiusbc);
    }

    hiusbc->hird_suspend = 12; /* 12: value of hird_suspend */

    hiusbc->usb2_dev_lpm_capable = 0;
    hiusbc->usb3_dev_lpm_capable = 0;
    hiusbc->usb3_dev_lpm_u1_accept = 1;
    hiusbc->usb3_dev_lpm_u2_accept = 1;
    hiusbc->usb3_dev_lpm_u1_initiate = 1;
    hiusbc->usb3_dev_lpm_u2_initiate = 1;
    hiusbc->usb3_dev_lpm_ux_exit = 0;
    hiusbc->dis_gadget_u2_lpm_bulk_always_idle = 0;

    hiusbc->usb3_host_lpm_capable = 0;
    hiusbc->usb2_host_lpm_capable = 0;
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "hiusbc->usb3_host_lpm_capable = %u\n",
               hiusbc->usb3_host_lpm_capable);

    hiusbc->sg_supported = 0;
    hiusbc->imodi = 0x3;
}

static int hiusbc_init_regs(struct hiusbc *hiusbc, struct resource *res)
{
    void __iomem *regs = NULL;
    int ret = 0;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    res->start += HIUSBC_DEVICE_MODE_REG_BASE;

    regs = ioremap(res->start, resource_size(res));
    if (!regs) {
        pr_err("hiusbc ioremap fail.\n");
        ret = -ENOMEM;
        goto exit;
    }

    hiusbc->regs = regs;
    hiusbc->regs_size = resource_size(res);

    hiusbc->host_regs = regs + MPI_APP_HOST_REG_BASE_ADDR;
    hiusbc->dev_regs = regs + MPI_APP_DEVICE_REG_BASE_ADDR;
    hiusbc->com_regs = regs + MPI_APP_COM_REG_BASE_ADDR;
    hiusbc->hub_regs = regs + USBC_HUB_REG_BASE_ADDR;

    hiusbc->lmi_regs = regs + MPI_MAU_LMI_REG_BASE_ADDR;

    hiusbc->u2_pl_regs = regs + MPI_U2_PL_REG_BASE_ADDR;
    hiusbc->u2_piu_regs = regs + MPI_U2_PM_UIU_REG_BASE_ADDR;
    hiusbc->u3_pl_regs = regs + MPI_U3PL_REG_BASE_ADDR;
    hiusbc->u3_link_regs = regs + MPI_U3_LINK_REG_BASE_ADDR;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return ret;

exit:
    res->start -= HIUSBC_DEVICE_MODE_REG_BASE;
    return ret;
}

static void hiusbc_clear_regs(struct hiusbc *hiusbc, struct resource *res)
{
    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    if (!hiusbc || !hiusbc->regs) {
        return;
    }

    res->start -= HIUSBC_DEVICE_MODE_REG_BASE;
    iounmap(hiusbc->regs);
    hiusbc->regs = NULL;
    hiusbc->regs_size   = 0;

    hiusbc->host_regs = NULL;
    hiusbc->dev_regs = NULL;
    hiusbc->com_regs = NULL;
    hiusbc->hub_regs = NULL;
    hiusbc->lmi_regs = NULL;
    hiusbc->u2_pl_regs = NULL;
    hiusbc->u2_piu_regs = NULL;
    hiusbc->u3_pl_regs = NULL;
    hiusbc->u3_link_regs = NULL;
}

static int hiusbc_pm_runtime_forbid(struct device *dev)
{
    int ret;

    pm_runtime_set_active(dev);
    pm_runtime_use_autosuspend(dev);
    pm_runtime_set_autosuspend_delay(dev, HIUSBC_AUTOSUSPEND_DELAY);
    pm_runtime_enable(dev);
    ret = pm_runtime_get_sync(dev);
    if (ret < 0) {
        return ret;
    }

    pm_runtime_forbid(dev);
    return 0;
}

static int hiusbc_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    struct resource *res = NULL;
    struct hiusbc *hiusbc = NULL;
    int ret;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    hiusbc = devm_kzalloc(dev, sizeof(*hiusbc), GFP_KERNEL);
    if (!hiusbc) {
        ret = -ENOMEM;
        goto exit;
    }

    hiusbc->dev = dev;
    dev_set_drvdata(dev, hiusbc);

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        dev_err(dev, "Can't get memory resource of hiusbc.\n");
        ret = -ENODEV;
        goto exit;
    }

    ret = hiusbc_init_regs(hiusbc, res);
    if (ret) {
        dev_err(dev, "Failed to initial registers of hiusbc.\n");
        goto exit;
    }

    hiusbc_get_properties(hiusbc);

    spin_lock_init(&hiusbc->lock);
    mutex_init(&hiusbc->mutex);

    if (hiusbc_pm_runtime_forbid(dev) < 0) {
        goto pm_err;
    }

    ret = hiusbc_init_dr_mode(hiusbc);
    if (ret) {
        dev_err(dev, "Failed to initial dr mode of hiusbc.\n");
        goto dr_mode_err;
    }

    hiusbc_debugfs_init(hiusbc);

    pm_runtime_put(dev);

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");
    return 0;

dr_mode_err:
    pm_runtime_allow(dev);

pm_err:
    pm_runtime_put_sync(dev);
    pm_runtime_disable(dev);
    hiusbc_clear_regs(hiusbc, res);

exit:
    hiusbc_dbg(HIUSBC_DEBUG_ERR, "-: ret = %d\n", ret);
    return ret;
}

static int hiusbc_remove(struct platform_device *pdev)
{
    struct hiusbc *hiusbc = platform_get_drvdata(pdev);
    struct resource *res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    struct device *dev = &pdev->dev;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    pm_runtime_get_sync(dev);

    hiusbc_debugfs_exit(hiusbc);

    hiusbc_exit_dr_mode(hiusbc);

    pm_runtime_allow(dev);

    pm_runtime_put_sync(dev);
    pm_runtime_disable(dev);
    hiusbc_clear_regs(hiusbc, res);

    return 0;
}

static int hiusbc_common_suspend(struct hiusbc *hiusbc)
{
    unsigned long flags;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    spin_lock_irqsave(&hiusbc->lock, flags);
    if (hiusbc->current_dr_mode == HIUSBC_DR_MODE_DEVICE) {
        if (!hiusbc->gadget_driver) {
            goto exit;
        }

        hiusbc_run_stop(hiusbc, false);
        hiusbc_gadget_disconnect(hiusbc);
        hiusbc_stop(hiusbc);
    }

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

exit:
    spin_unlock_irqrestore(&hiusbc->lock, flags);

    return 0;
}

static int hiusbc_common_resume(struct hiusbc *hiusbc)
{
    unsigned long flags;
    int ret = 0;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    spin_lock_irqsave(&hiusbc->lock, flags);

    if (hiusbc->current_dr_mode == HIUSBC_DR_MODE_DEVICE) {
        if (!hiusbc->gadget_driver) {
            goto exit;
        }

        ret = hiusbc_init_phy(hiusbc);
        if (ret) {
            dev_err(hiusbc->dev, "failed to init phy during %s.\n", __func__);
            goto exit;
        }

        ret = hiusbc_run_stop(hiusbc, true);
        if (ret) {
            hiusbc_run_stop(hiusbc, false);
            goto exit;
        }
    }

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

exit:
    spin_unlock_irqrestore(&hiusbc->lock, flags);
    return ret;
}

static int hiusbc_runtime_suspend(struct device *dev)
{
    struct hiusbc *hiusbc = dev_get_drvdata(dev);
    int ret;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    if (hiusbc->current_dr_mode == HIUSBC_DR_MODE_DEVICE &&
        hiusbc->connected) {
        return -EBUSY;
    }

    ret = hiusbc_common_suspend(hiusbc);
    if (ret) {
        return ret;
    }

    device_init_wakeup(dev, true);

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return ret;
}

static int hiusbc_runtime_resume(struct device *dev)
{
    struct hiusbc *hiusbc = dev_get_drvdata(dev);
    int ret;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    device_init_wakeup(dev, false);

    ret = hiusbc_common_resume(hiusbc);
    if (ret) {
        return ret;
    }

    pm_runtime_mark_last_busy(dev);
    pm_runtime_put(dev);

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return ret;
}

static int hiusbc_runtime_idle(struct device *dev)
{
    struct hiusbc *hiusbc = dev_get_drvdata(dev);

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    if (hiusbc->current_dr_mode == HIUSBC_DR_MODE_DEVICE && hiusbc->connected) {
        return -EBUSY;
    }

    pm_runtime_mark_last_busy(dev);
    pm_runtime_autosuspend(dev);

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return 0;
}

static int hiusbc_suspend(struct device *dev)
{
    struct hiusbc *hiusbc = dev_get_drvdata(dev);
    int ret;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    ret = hiusbc_common_suspend(hiusbc);
    if (ret) {
        return ret;
    }

    ret = pinctrl_pm_select_sleep_state(dev);
    if (ret) {
        dev_warn(dev, "pinctrl state chg sleep failed: %d\n", ret);
    }

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return ret;
}

static int hiusbc_resume(struct device *dev)
{
    struct hiusbc *hiusbc = dev_get_drvdata(dev);
    int ret;

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "+\n");

    ret = pinctrl_pm_select_default_state(dev);
    if (ret) {
        dev_warn(dev, "pinctrl state chg default failed: %d\n", ret);
    }

    ret = hiusbc_common_resume(hiusbc);
    if (ret) {
        return ret;
    }

    pm_runtime_disable(dev);
    pm_runtime_set_active(dev);
    pm_runtime_enable(dev);

    hiusbc_dbg(HIUSBC_DEBUG_SYS, "-\n");

    return 0;
}

static const struct dev_pm_ops hiusbc_dev_pm_ops = {
    SET_SYSTEM_SLEEP_PM_OPS(hiusbc_suspend, hiusbc_resume)
    SET_RUNTIME_PM_OPS(hiusbc_runtime_suspend, hiusbc_runtime_resume, hiusbc_runtime_idle)
};

static const struct of_device_id of_hiusbc_match[] = {
    { .compatible = "hisilicon,hiusbc" },
    { .compatible = "hisi,hiusbc" },
    {},
};

static struct platform_driver hiusbc_driver = {
    .probe      = hiusbc_probe,
    .remove     = hiusbc_remove,
    .driver     = {
        .name   = "hiusbc",
        .pm = &hiusbc_dev_pm_ops,
        .of_match_table = of_hiusbc_match,
    },
};

module_platform_driver(hiusbc_driver);

MODULE_ALIAS("platform:hiusbc");
MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Driver for the Hisilicon USB Controller");
