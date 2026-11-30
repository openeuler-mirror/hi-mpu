// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Hi309x uboot platform specific APIs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#include <common.h>
#include <dm.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <hi309x_common.h>
#include "bd_info.h"
#include "env.h"
#include "pll_api.h"

/* pll init */
static void cpll_v1_init(void)
{
    /*
     * Default 0, 800Mhz for core_clk, just used for debug
     * Should be removed after AT
     */
    int cpll_fbdiv_id = 1;
    unsigned int cpll_fbdiv_tbl[] = {
        0x40, /* A55 core 800Mhz -> 25Mhz * 64 / 2 */
        0x50, /* A55 core 1Ghz -> 25Mhz * 80 / 2 */
        0x20, /* A55 core 400Mhz -> 25Mhz * 32 / 2 */
        0x10, /* A55 core 200Mhz */
    };
    unsigned int pll_clk_bypass;
    unsigned int cpll_ctrl;
    unsigned int pll_lock_st;
    unsigned int pll_lock_timeout = PLL_LOCK_TIMEOUT_US;

    /*
     * Bypass enable: SYSCTL_CLK_BYPASS_CTRL_REG
     * Set bit4(cpll_out_bypass) and bit0(core_clk_bypass)
     */
    pll_clk_bypass = readl(SYSCTL_CLK_BYPASS_CTRL_BASE);
    pll_clk_bypass |= CPLL_CLK_BYPASS_MASK;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);

    /* Power down cpll: set bit 23 of cpll_ctrl_reg_1 */
    cpll_ctrl = readl(SYSCTL_CPLL_CTRL1_BASE);
    cpll_ctrl |= CPLL_PD_MASK;
    /* FBDIV set to proper value bit[11:0] */
    cpll_ctrl &= ~CPLL_FBDIV_MASK;
    cpll_ctrl |= cpll_fbdiv_tbl[cpll_fbdiv_id];
    writel(cpll_ctrl, SYSCTL_CPLL_CTRL1_BASE);

    early_udelay(5); /* delay 5 us */
    /* Power up */
    cpll_ctrl &= ~CPLL_PD_MASK;
    writel(cpll_ctrl, SYSCTL_CPLL_CTRL1_BASE);
    early_udelay(100); /* delay 100 us */

    /* Loop while PLL_LOCK_STATUS is 0 */
    do {
        pll_lock_st = readl(SYSCTL_PLL_LOCK_STATUS_BASE);
        if (pll_lock_st & CPLL_LOCK_MASK) {
            /* Pll locked */
            break;
        }

        pll_lock_timeout--;
    } while (pll_lock_timeout);

    if (pll_lock_timeout == 0) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "CPLL lock timeout!\r\n");
        sys_init_flag_set(CPLL_LOCK_TIMEOUT, CPLL_LOCK_TIMEOUT);
    }

    /* Switch to PLL output */
    pll_clk_bypass &= ~CPLL_CLK_OUT_BYPASS;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);
    pll_clk_bypass &= ~CPLL_CORE_CLK_BYPASS;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);
}

static void ppll0_v1_init(void)
{
    int ppll0_fbdiv_id = 0;
    unsigned int ppll0_fbdiv_tbl[] = {
        0x50, /* lp_clk 400Mhz -> 25Mhz * 80 / 5 = 400Mhz */
        0x28, /* lp_clk 200Mhz -> 25Mhz * 40 / 5 = 200Mhz */
    };
    unsigned int pll_clk_bypass;
    unsigned int ppll0_ctrl;
    unsigned int pll_lock_st;
    unsigned int pll_lock_timeout = PLL_LOCK_TIMEOUT_US;

    if (get_boot_core() == BOOT_CORE_SECURE_M3) {
        /*
         * Secure M3 has already initialized PPLL0
         * It must not be initailized twice
         */
        return;
    }

    /*
     * Bypass enable: SYSCTL_CLK_BYPASS_CTRL_REG
     * Set bit5(ppll0_out_bypass) and bit1(bus_clk_bypass)
     */
    pll_clk_bypass = readl(SYSCTL_CLK_BYPASS_CTRL_BASE);
    pll_clk_bypass |= PPLL0_CLK_BYPASS_MASK;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);

    /* Power down ppll0: set bit 23 of ppll0_ctrl_reg_1 */
    ppll0_ctrl = readl(SYSCTL_PPLL0_CTRL1_BASE);
    ppll0_ctrl |= PPLL0_PD_MASK;
    /* FBDIV set to proper value bit[11:0] */
    ppll0_ctrl &= ~PPLL0_FBDIV_MASK;
    ppll0_ctrl |= ppll0_fbdiv_tbl[ppll0_fbdiv_id];
    writel(ppll0_ctrl, SYSCTL_PPLL0_CTRL1_BASE);

    early_udelay(5); /* delay 5 us */
    /* Power up */
    ppll0_ctrl &= ~PPLL0_PD_MASK;
    writel(ppll0_ctrl, SYSCTL_PPLL0_CTRL1_BASE);
    early_udelay(100); /* delay 100 us */

    /* Loop while PLL_LOCK_STATUS is 0 */
    do {
        pll_lock_st = readl(SYSCTL_PLL_LOCK_STATUS_BASE);
        if (pll_lock_st & PPLL0_LOCK_MASK) {
            /* Pll locked */
            break;
        }

        pll_lock_timeout--;
    } while (pll_lock_timeout);

    if (pll_lock_timeout == 0) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "PPLL0 lock timeout!\r\n");
        sys_init_flag_set(PPLL0_LOCK_TIMEOUT, PPLL0_LOCK_TIMEOUT);
    }

    /* Switch to PLL output */
    pll_clk_bypass &= ~PPLL0_CLK_OUT_BYPASS;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);
    pll_clk_bypass &= ~PPLL0_BUS_CLK_BYPASS;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);
}

static void ppll1_v1_init(void)
{
    /* PPLL1 fbdiv table: 600Mhz, 300Mhz */
    int ppll1_freq_id = 1;
    unsigned int ppll1_ctrl0_tbl[] = {
        0xBEB851F, /* 533Mhz */
        0x9000000, /* 600Mhz */
        0xC000000, /* 400Mhz */
        0xBF5C28F, /* 466Mhz */
    };
    unsigned int ppll1_ctrl1_tbl[] = {
        0x107F,   /* 533Mhz */
        0x401030, /* 600Mhz */
        0x401080, /* 400Mhz */
        0x106F,   /* 466Mhz */
    };
    unsigned int pll_clk_bypass;
    unsigned int ppll1_ctrl;
    unsigned int pll_lock_st;
    unsigned int pll_lock_timeout = PLL_LOCK_TIMEOUT_US;

    /*
     * Bypass enable: SYSCTL_CLK_BYPASS_CTRL_REG
     * Set bit2(ddrc_clk_bypass) and bit6(ppll1_out_bypass)
     */
    pll_clk_bypass = readl(SYSCTL_CLK_BYPASS_CTRL_BASE);
    pll_clk_bypass |= PPLL1_CLK_BYPASS_MASK;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);

    /* Power down ppll1: set bit 23 of ppll1_ctrl_reg_1 */
    ppll1_ctrl = ppll1_ctrl1_tbl[ppll1_freq_id];
    ppll1_ctrl |= PPLL1_PD_MASK;
    writel(ppll1_ctrl, SYSCTL_PPLL1_CTRL1_BASE);
    /* Setup ppll1_ctrl_reg0 */
    writel(ppll1_ctrl0_tbl[ppll1_freq_id], SYSCTL_PPLL1_CTRL0_BASE);

    early_udelay(5); /* delay 5 us */
    /* Power up */
    ppll1_ctrl &= ~PPLL1_PD_MASK;
    writel(ppll1_ctrl, SYSCTL_PPLL1_CTRL1_BASE);
    early_udelay(100); /* delay 100 us */

    /* Loop while PLL_LOCK_STATUS is 0 */
    do {
        pll_lock_st = readl(SYSCTL_PLL_LOCK_STATUS_BASE);
        if (pll_lock_st & PPLL1_LOCK_MASK) {
            /* Pll locked */
            break;
        }

        pll_lock_timeout--;
    } while (pll_lock_timeout);

    if (pll_lock_timeout == 0) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "PPLL1 lock timeout!\r\n");
        sys_init_flag_set(PPLL1_LOCK_TIMEOUT, PPLL1_LOCK_TIMEOUT);
    }

    /* Switch to PLL output */
    pll_clk_bypass &= ~PPLL1_CLK_OUT_BYPASS;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);
    pll_clk_bypass &= ~PPLL1_DDRC_CLK_BYPASS;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);
}

static void ppll2_v1_init(void)
{
    unsigned int pll_clk_bypass;
    unsigned int value;

    /* set gpu_bypass_en */
    value = readl(SYSCTL_REG_BASE + 0x200);
    value |= (0x1 << 2); /* reg bit2 set 1 ，set gpu_bypass_en up */
    writel(value, SYSCTL_REG_BASE + 0x200);

    /* Only set GPU clk bypass to 0 */
    pll_clk_bypass = readl(SYSCTL_CLK_BYPASS_CTRL_BASE);
    pll_clk_bypass &= ~PPLL2_GPU_CLK_BYPASS;
    writel(pll_clk_bypass, SYSCTL_CLK_BYPASS_CTRL_BASE);
}

/* Initialize CPLL(for A55 Cluster) and PPLL1(for ddrc_clk) */
void sys_pll_v1_init(void)
{
    if (sys_init_flag_check(PLL_INIT_DONE)) {
        /* Already initialized, skip pll configuration */
        return;
    }

    uart_early_puts(CONFIG_SYS_UART_NUM, "unPPLL init!\n");
    cpll_v1_init();
    ppll0_v1_init();
    ppll1_v1_init();
    ppll2_v1_init();
    sys_init_flag_set(PLL_INIT_MASK, PLL_INIT_DONE);
}