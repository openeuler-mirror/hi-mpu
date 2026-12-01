// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <common.h>
#include <dm.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <hi309x_common.h>
#include "bd_info.h"
#include "pll_api.h"
#include "pll_v2.h"

/* early_udelay在cpll初始化之前是不准的,其按照1G频率参考作为循环,实际使用的是refclock(100M),此处不做修改,增大阈量 */
static bool check_pll_lock_status(u8 pll_lock_bit)
{
    u8 i;

    for (i = 0; i < PLL_LOCK_CHECK_CNT; i++) {
        if (!(readl(SYSCTL_PLL_LOCK_STATUS_BASE) & pll_lock_bit)) {
            return false;
        }
        early_udelay(2); /* delay 2us, double to ensure margin */
    }

    return true;
}

static s32 wait_pll_lock(u8 pll_lock_bit)
{
    u32 i;

    for (i = 0; i < PLL_LOCK_CHECK_TMOUT_CNT; i++) {
        if (check_pll_lock_status(pll_lock_bit)) {
            return 0;
        }
    }

    return -ETIMEDOUT;
}

static void pll_power_handle(u32 pll_addr, u32 handle)
{
    pll_ctl1_reg_u ctrl;

    ctrl.reg32 = readl((uintptr_t)pll_addr);

    if (handle == PLL_POWER_ON) {
        /* BIT23 */
        ctrl.bits.pd = 0;
    } else {
        /* BIT18|19|20|23|24 */
        ctrl.bits.pd = 1;
        ctrl.bits.bypass = 1;
        ctrl.bits.foutpostdivpd = 1;
        ctrl.bits.fout2xpd = 1;
        ctrl.bits.fout4phasepd = 1;
    }

    writel(ctrl.reg32, (uintptr_t)pll_addr);

    return;
}

static void pll_bypass_handle(u32 handle, u32 static_msk, u32 dynamic_msk)
{
    u32 by_pass;

    by_pass = readl(SYSCTL_CLK_BYPASS_CTRL_BASE);
    if (handle == PLL_BYPASS_ENABLE) {
        by_pass |= dynamic_msk;
        by_pass &= ~static_msk;
        writel(by_pass, SYSCTL_CLK_BYPASS_CTRL_BASE);
    } else {
        by_pass &= ~static_msk;
        writel(by_pass, SYSCTL_CLK_BYPASS_CTRL_BASE);
        by_pass &= ~dynamic_msk;
        writel(by_pass, SYSCTL_CLK_BYPASS_CTRL_BASE);
    }

    return;
}

static void pll_enable_clk(u32 pll_addr)
{
    pll_ctl1_reg_u ctrl;

    ctrl.reg32 = readl((uintptr_t)pll_addr);

    ctrl.bits.foutpostdivpd = 0;
    ctrl.bits.fout2xpd = 0;
    ctrl.bits.fout4phasepd = 0;
    ctrl.bits.bypass = 0;

    writel(ctrl.reg32, (uintptr_t)pll_addr);
}

void pll_frequency_config(pll_freq_param_s *param, u32 pll_addr_1, u32 pll_addr_0)
{
    pll_ctl0_reg_u ctl0 = { 0 };
    pll_ctl1_reg_u ctl1 = { 0 };

    ctl0.reg32 = readl((uintptr_t)pll_addr_0);
    ctl0.bits.frac = param->frac;
    writel(ctl0.reg32, (uintptr_t)pll_addr_0);

    ctl1.reg32 = readl((uintptr_t)pll_addr_1);
    ctl1.bits.refdiv = param->refdiv;
    ctl1.bits.postdiv1 = param->postdiv1;
    ctl1.bits.postdiv2 = param->postdiv2;
    ctl1.bits.mode = param->pll_mode;
    ctl1.bits.fbdiv = param->fbdiv;
    writel(ctl1.reg32, (uintptr_t)pll_addr_1);
}

static void get_cpll_freq_param(u32 index, pll_freq_param_s *param)
{
    u32 i;
    pll_freq_param_s g_cpll_freq[] = {
        {CPLL_1191_936_M,  0x1, 0x1, 0x0, 0x0, 0x17, 0xd6b65a},
        {CPLL_1196_6976_M, 0x1, 0x1, 0x0, 0x0, 0x17, 0xef177a},
        {CPLL_1200_M,      0x1, 0x1, 0x0, 0x0, 0x18, 0x0},
        {CPLL_1490_2272_M, 0x1, 0x1, 0x0, 0x0, 0x1d, 0xcdf698},
        {CPLL_1499_136_M,  0x1, 0x1, 0x0, 0x0, 0x1d, 0xfb9389},
        {CPLL_1500_M,      0x1, 0x1, 0x0, 0x0, 0x1e, 0x0},
        {CPLL_1600_M,      0x1, 0x0, 0x0, 0x0, 0x10, 0x0},
    };

    for (i = 0; i < ARRAY_SIZE(g_cpll_freq); i++) {
        if (g_cpll_freq[i].freq_index == index) {
            memcpy(param, &g_cpll_freq[i], sizeof(pll_freq_param_s));
            return;
        }
    }
}

static void pll_div_sync_reconfig(u32 addr)
{
    pll_ctl0_reg_u ctrl0 = { 0 };

    ctrl0.reg32 = readl((uintptr_t)addr);
    ctrl0.bits.config_24 = 0;
    writel(ctrl0.reg32, (uintptr_t)addr);
    ctrl0.bits.config_24 = 1;
    writel(ctrl0.reg32, (uintptr_t)addr);

    ctrl0.reg32 = readl((uintptr_t)addr);
    ctrl0.bits.config_25 = 1;
    writel(ctrl0.reg32, (uintptr_t)addr);
}

static void cpll_v2_init(u32 freq_idx)
{
    u32 retry_cnt = PLL_INIT_RETRY_CNT;
    pll_freq_param_s param = { 0 };

    if (freq_idx >= CPLL_MAX) {
        sys_init_flag_set(CPLL_LOCK_TIMEOUT, CPLL_LOCK_TIMEOUT);
    }

    pll_bypass_handle(PLL_BYPASS_ENABLE, CPLL_STATIC_BYPASS, CPLL_DYNAMIC_BYPASS);

    do {
        if (retry_cnt == 0) {
            sys_init_flag_set(CPLL_LOCK_TIMEOUT, CPLL_LOCK_TIMEOUT);
            return;
        }
        pll_power_handle(SYSCTL_CPLL_CTRL1_BASE, PLL_POWER_DOWN);
        get_cpll_freq_param(freq_idx, &param);
        pll_frequency_config(&param, SYSCTL_CPLL_CTRL1_BASE, SYSCTL_CPLL_CTRL0_BASE);
        pll_div_sync_reconfig(SYSCTL_CPLL_CTRL0_BASE);
        /* just use 1us */
        early_udelay(1);
        pll_power_handle(SYSCTL_CPLL_CTRL1_BASE, PLL_POWER_ON);
        /* delay 40us, double to ensure margin */
        early_udelay(40);
        retry_cnt--;
    } while (wait_pll_lock(CPLL_LOCK_MASK) != 0);

    pll_enable_clk(SYSCTL_CPLL_CTRL1_BASE);
    /* delay 2us, double to ensure margin */
    early_udelay(2);
    pll_bypass_handle(PLL_BYPASS_DISABLE, CPLL_STATIC_BYPASS, CPLL_DYNAMIC_BYPASS);
}

static void ppll0_v2_init(u32 freq_idx)
{
    u32 retry_cnt = PLL_INIT_RETRY_CNT;
    pll_freq_param_s g_pll0_freq[] = {
        {PLL0_2000_M, 0x1, 0x0, 0x0, 0x1, 0x14, 0x0},
    };

    pll_bypass_handle(PLL_BYPASS_ENABLE, PLL0_STATIC_BYPASS, PLL0_DYNAMIC_BYPASS);

    do {
        if (retry_cnt == 0) {
            sys_init_flag_set(PPLL0_LOCK_TIMEOUT, PPLL0_LOCK_TIMEOUT);
            return;
        }
        pll_power_handle(SYSCTL_PPLL0_CTRL1_BASE, PLL_POWER_DOWN);
        pll_frequency_config(&g_pll0_freq[freq_idx], SYSCTL_PPLL0_CTRL1_BASE, SYSCTL_PPLL0_CTRL0_BASE);
        /* just use 1us */
        early_udelay(1);
        pll_power_handle(SYSCTL_PPLL0_CTRL1_BASE, PLL_POWER_ON);
        /* delay 40us, double to ensure margin */
        early_udelay(40);
        retry_cnt--;
    } while (wait_pll_lock(PPLL0_LOCK_MASK) != 0);

    pll_enable_clk(SYSCTL_PPLL0_CTRL1_BASE);
    /* delay 2us, double to ensure margin */
    early_udelay(2);
    pll_bypass_handle(PLL_BYPASS_DISABLE, PLL0_STATIC_BYPASS, PLL0_DYNAMIC_BYPASS);
}

static void ppll1_v2_init(u32 freq_idx)
{
    u32 retry_cnt = PLL_INIT_RETRY_CNT;
    pll_freq_param_s g_pll1_freq[] = {
        {PLL1_2400_M, 0x1, 0x0, 0x0, 0x1, 0x18, 0x0},
    };

    pll_bypass_handle(PLL_BYPASS_ENABLE, PLL1_STATIC_BYPASS, PLL1_DYNAMIC_BYPASS);

    do {
        if (retry_cnt == 0) {
            sys_init_flag_set(PPLL1_LOCK_TIMEOUT, PPLL1_LOCK_TIMEOUT);
            return;
        }
        pll_power_handle(SYSCTL_PPLL1_CTRL1_BASE, PLL_POWER_DOWN);
        pll_frequency_config(&g_pll1_freq[freq_idx], SYSCTL_PPLL1_CTRL1_BASE, SYSCTL_PPLL1_CTRL0_BASE);
        /* just use 1us */
        early_udelay(1);
        pll_power_handle(SYSCTL_PPLL1_CTRL1_BASE, PLL_POWER_ON);
        /* delay 40us, double to ensure margin */
        early_udelay(40);
        retry_cnt--;
    } while (wait_pll_lock(PPLL1_LOCK_MASK) != 0);

    pll_enable_clk(SYSCTL_PPLL1_CTRL1_BASE);
    /* delay 2us, double to ensure margin */
    early_udelay(2);
    pll_bypass_handle(PLL_BYPASS_DISABLE, PLL1_STATIC_BYPASS, PLL1_DYNAMIC_BYPASS);
}

void ppll2_config_bypass(void)
{
    u32 value;

    /* set gpu_bypass_en */
    value = readl(SYSCTRL_MISC_CTRL_REG);
    value |= MISC_GPU_BYPASS_EN; /* Bit 2 is GPU BYPASS_EN */
    writel(value, SYSCTRL_MISC_CTRL_REG);

    /* disable pll2 static bypass and disable pll2 dynamic bypass */
    pll_bypass_handle(PLL_BYPASS_DISABLE, PLL2_STATIC_BYPASS, PLL2_DYNAMIC_BYPASS);
}

void ppll2_v2_init(ppll2_scene_e scene)
{
    pll2_ctl_remap_table_vld_u vld_val = { 0 };
    sys_clk_dis_u dis_val = { 0 };
    sys_clk_en_u en_val = { 0 };
    u32 dvi_clk_sel;

    if (scene == PPLL2_HOST_DISPLAY_SCENE) {
        ppll2_config_bypass();
    } else if (scene == PPLL2_LOCAL_DISPLAY_SCENE) {
        /* step1 disable table vld */
        vld_val.reg32 = readl(SYSCTL_PLL2_REMAP_TABLE_VLD);
        vld_val.bits.ctrl_table_vld = 0;
        writel(vld_val.reg32, SYSCTL_PLL2_REMAP_TABLE_VLD);
        /* step2-4 config bypass */
        ppll2_config_bypass();
        /* step5 disable ppll2 clk */
        dis_val.reg32 = readl(SYSCTL_CLK_DISABLE);
        dis_val.bits.ppll2_clk_dis = 1;
        writel(dis_val.reg32, SYSCTL_CLK_DISABLE);
        /* step6 config display subsys sc_dvi_clk_sel */
        dvi_clk_sel = readl(SC_DVI_CLK_SEL);
        dvi_clk_sel |= DVI_CLK_SEL;
        writel(dvi_clk_sel, SC_DVI_CLK_SEL);
        /* step7 enable ppll2 clk */
        en_val.reg32 = readl(SYSCTL_CLK_ENABLE);
        en_val.bits.ppll2_clk_en = 1;
        writel(en_val.reg32, SYSCTL_CLK_ENABLE);
    }
}

void sys_pll_v2_init(void)
{
    if (sys_init_flag_check(PLL_INIT_DONE)) {
        /* 时序收敛原因, A55采用低频启动, 在A55复位(芯片)或者HISS上电启动(软件)时会自动bypass, 需要软件关闭bypass */
        pll_bypass_handle(PLL_BYPASS_DISABLE, CPLL_STATIC_BYPASS, CPLL_DYNAMIC_BYPASS);
        return;
    }

    if (bdinfo_get_scene_type() == IC_SCENE) {
        cpll_v2_init(CPLL_1499_136_M);
        ppll2_v2_init(PPLL2_LOCAL_DISPLAY_SCENE);
    } else {
        cpll_v2_init(CPLL_1500_M);
        ppll2_v2_init(PPLL2_HOST_DISPLAY_SCENE);
    }
    ppll0_v2_init(PLL0_2000_M);
    ppll1_v2_init(PLL1_2400_M);
    sys_init_flag_set(PLL_INIT_MASK, PLL_INIT_DONE);

    return;
}