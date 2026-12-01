// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpll config func
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>

#include "comm_knl_api.h"
#include "usr_data.h"
#include "log_api.h"
#include "sysctrl.h"
#include "sys_info_usr_api.h"
#include "sysinfo_cpll.h"

static struct semaphore g_cpll_config_sem;

void cpll_config_res_init(void)
{
    init_mutex(&g_cpll_config_sem);
}

static s32 cpll_frequecy_query(u32 *freq)
{
    cpll_ctl_reg0_u ctrl0 = { 0 };
    cpll_ctl_reg1_u ctrl1 = { 0 };
    u32 numerator, denominator;

    sysctrl_reg_read(SYSCTL_CPLL_CTRL0_OFFSET, &ctrl0.reg32);
    if (ctrl0.bits.frac != 0) {
        LOG(LOG_ERROR, "only support integer freq handle");
        return -EINVAL;
    }

    sysctrl_reg_read(SYSCTL_CPLL_CTRL1_OFFSET, &ctrl1.reg32);
    denominator = ctrl1.bits.refdiv * (1 + ctrl1.bits.postdiv1) * (1 + ctrl1.bits.postdiv2);
    if (denominator == 0) {
        LOG(LOG_ERROR, "cal param failed, denominator can not be zero");
        return -EFAULT;
    }

    /* freq = (FREF*(FBDIV+FRAC/2^24) / (REFDIV*(1+POSTDIV1)*(1+POSTDIV2)) */
    numerator = ctrl1.bits.fbdiv * REF_CLOCK; /* in integer mode, frac is limited to 0 */

    *freq = (numerator / denominator);

    return 0;
}

static s32 cpll_freq_check(u32 freq, u32 old_freq)
{
    cpll_ctl_reg1_u ctrl1 = { 0 };
    cpll_ctl_reg0_u ctrl0 = { 0 };
    u32 high_freq_sel = 0;
    u32 diff, max_freq;

    if (usr_data_read(CPLL_HIGH_FREQ_SEL, &high_freq_sel) || high_freq_sel >= SYS_CPLL_HIGH_FREQ_SEL_MAX) {
        LOG(LOG_ERROR, "failed to read env param high freq selet(0x%x), use default val as threshold", high_freq_sel);
        max_freq = MAX_CPLL_DEFAULT_FREQ;
    } else {
        max_freq = (high_freq_sel == SYS_CPLL_HIGH_FREQ_SEL_OFF) ? MAX_CPLL_DEFAULT_FREQ : MAX_CPLL_HIGH_FREQ;
    }

    if (freq > max_freq || freq < MIN_CPLL_CONFIG_FREQ) {
        LOG(LOG_ERROR, "cpll frequency out of range, freq=%u, max_freq=%u", freq, max_freq);
        return -EINVAL;
    }

    /* 此处冗余检查原有频率值, 避免发生不可预期的错误
     * 考虑高频配置开关的场景, 原有值检查的上限为1.6G
     */
    if (old_freq > MAX_CPLL_HIGH_FREQ || old_freq < MIN_CPLL_CONFIG_FREQ) {
        LOG(LOG_ERROR, "cpll old frequency out of range, freq=%u", old_freq);
        return -EINVAL;
    }

    /* 此处冗余检查原有的POSTDIV1和POSTDIV2配置值, 确保已有配置值符合预期(1.2G-1.5G场景下配置值固定) */
    sysctrl_reg_read(SYSCTL_CPLL_CTRL0_OFFSET, &ctrl0.reg32);
    sysctrl_reg_read(SYSCTL_CPLL_CTRL1_OFFSET, &ctrl1.reg32);
    if (ctrl0.bits.frac != 0 || ctrl1.bits.postdiv1 != CPLL_DEFAULT_FBDIV1 ||
        ctrl1.bits.postdiv2 != CPLL_DEFAULT_FBDIV2) {
        LOG(LOG_ERROR, "cpll frac or postdiv1/2 config error, frac=%u, postdiv1=%u, postdiv2=%u",
            ctrl0.bits.frac, ctrl1.bits.postdiv1, ctrl1.bits.postdiv2);
        return -EINVAL;
    }

    diff = (freq >= old_freq) ? (freq - old_freq) : (old_freq - freq);
    if ((diff % CPLL_CONFIG_FREQ_STEP) != 0) {
        LOG(LOG_ERROR, "cpll frequency step check error, config:%u old:%u", freq, old_freq);
        return -EINVAL;
    }

    return 0;
}

static void sync_cpll_div(void)
{
    cpll_ctl_reg0_u ctrl0 = { 0 };

    sysctrl_reg_read(SYSCTL_CPLL_CTRL0_OFFSET, &ctrl0.reg32);
    ctrl0.bits.config_24 = 0;
    sysctrl_reg_write(SYSCTL_CPLL_CTRL0_OFFSET, ctrl0.reg32);
    ctrl0.bits.config_24 = 1;
    sysctrl_reg_write(SYSCTL_CPLL_CTRL0_OFFSET, ctrl0.reg32);
}

static void cpll_config_freq_process(u32 freq, u32 old_freq)
{
    cpll_ctl_reg1_u ctrl1 = { 0 };
    u32 diff;

    sysctrl_reg_read(SYSCTL_CPLL_CTRL1_OFFSET, &ctrl1.reg32);

    if (freq >= old_freq) {
        diff = freq - old_freq;
        while (diff != 0) {
            ctrl1.bits.fbdiv += 1;
            sysctrl_reg_write(SYSCTL_CPLL_CTRL1_OFFSET, ctrl1.reg32);
            sync_cpll_div();
            diff = diff - CPLL_CONFIG_FREQ_STEP;
            /* 10 double to ensure margin */
            udelay(10);
        }
    } else {
        diff = old_freq - freq;
        while (diff != 0) {
            ctrl1.bits.fbdiv -= 1;
            sysctrl_reg_write(SYSCTL_CPLL_CTRL1_OFFSET, ctrl1.reg32);
            sync_cpll_div();
            diff = diff - CPLL_CONFIG_FREQ_STEP;
            /* 10 double to ensure margin */
            udelay(10);
        }
    }
}

static s32 cpll_frequency_config(u32 freq)
{
    u32 old_freq;

    if (cpll_frequecy_query(&old_freq)) {
        LOG(LOG_ERROR, "query cpll frequency failed");
        return -EFAULT;
    }

    if (cpll_freq_check(freq, old_freq)) {
        LOG(LOG_ERROR, "cpll frequency check error");
        return -EINVAL;
    }

    cpll_config_freq_process(freq, old_freq);

    return 0;
}

s32 sysinfo_cpll_frequency_handle(u32 cmd, unsigned long arg)
{
    u32 freq = 0;
    s32 ret = 0;

    down(&g_cpll_config_sem);
    if (cmd == SYS_INFO_CPLL_FREQ_QUERY) {
        ret = cpll_frequecy_query(&freq);
        if (!ret) {
            if (copy_to_user((void __user*)(uintptr_t)arg, &freq, sizeof(u32))) {
                LOG(LOG_ERROR, "cpll frequecy query copy to user failed.");
                ret = -EAGAIN;
            }
        }
    } else if (cmd == SYS_INFO_CPLL_FREQ_CONFIG) {
        if (copy_from_user(&freq, (void __user*)(uintptr_t)arg, sizeof(u32))) {
            LOG(LOG_ERROR, "cpll frequecy config copy from user failed.");
            ret = -EAGAIN;
            goto exit;
        }
        ret = cpll_frequency_config(freq);
    } else {
        LOG(LOG_ERROR, "invalid cpll freq handle cmd");
        ret = -EINVAL;
    }

exit:
    up(&g_cpll_config_sem);
    return ret;
}
