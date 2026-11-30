// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * cpld linux kernel interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/types.h>
#include <linux/spinlock_types.h>
#include "sysctrl_csr_addr_define.h"
#include "jlc_csr_addr_define.h"
#include "jlc_c_union_define.h"
#include "bdinfo.h"
#include "board_info.h"
#include "sysctrl.h"
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "comm_knl_api.h"
#include "jlc.h"

#define JLC_MAX_CNT          2
#define JLC_TCK_DEFAULT_RATE 0x31 /* 50分频 ASIC主频100MHz */
#define WAIT_MAX_CNT         0x10000
#define JLC_EXIT                   0x1
#define JLC_INIT                   0x0
#define INIT_RAM_MASK  0x3u
#define RAM_INIT_REG_NUM_PER_JLC 2

static jlc_mgr_s g_jlc_mgr[JLC_MAX_CNT] = {
    {.tck_rate = JLC_TCK_DEFAULT_RATE, .base_addr = NULL},
    {.tck_rate = JLC_TCK_DEFAULT_RATE, .base_addr = NULL}};
static spinlock_t g_clock_gate_lock;
static bool g_init_flag = false;

static s32 jlc_basic_check(u32 bus_id)
{
    if (!g_init_flag) {
        LOG(LOG_ERROR, "jlc has not been initiated!");
        return -ENODEV;
    }
    if (bus_id >= JLC_MAX_CNT) {
        LOG(LOG_ERROR, "bus %u is out of range!", bus_id);
        return -EFAULT;
    }
    return 0;
}
/* JLC接口函数 */
void jlc_std_set_tms(u8 value, u32 bus_id)
{
    u_jlc_stat jlc_stat;
    u32 wait_cnt = 0;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return;
    }

    spin_lock(&g_jlc_mgr[bus_id].lock);
    do {
        jlc_stat.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_STAT_OFFSET_ADDR);
        wait_cnt++;
        udelay(1);
    } while ((!jlc_stat.bits.tms2_empty) && (wait_cnt < WAIT_MAX_CNT));

    writel(value, g_jlc_mgr[bus_id].base_addr + JLC_CSR_TMS2_DATA_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return;
}
EXPORT_SYMBOL(jlc_std_set_tms);

void jlc_std_set_tdi(u8 value, u32 bus_id)
{
    u_jlc_stat jlc_stat;
    u32 wait_cnt = 0;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    do {
        jlc_stat.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_STAT_OFFSET_ADDR);
        wait_cnt++;
        udelay(1);
    } while ((!jlc_stat.bits.tdi2_empty) && (wait_cnt < WAIT_MAX_CNT));

    writel(value, g_jlc_mgr[bus_id].base_addr + JLC_CSR_TDI2_DATA_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return;
}
EXPORT_SYMBOL(jlc_std_set_tdi);

s32 jlc_std_get_tdo(u32 bus_id, u32 *tdo_val)
{
    u_jlc_stat jlc_stat;
    u32 wait_cnt = 0;
    s32 ret;

    if (!tdo_val) {
        LOG(LOG_ERROR, "tdo_val is null");
        return -EINVAL;
    }
    ret = jlc_basic_check(bus_id);
    if (ret) {
        return ret;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    do {
        jlc_stat.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_STAT_OFFSET_ADDR);
        wait_cnt++;
        udelay(1);
    } while (((!jlc_stat.bits.tdo2_valid) || (!jlc_stat.bits.tms2_finish)) && (wait_cnt < WAIT_MAX_CNT));

    *tdo_val = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_TDO2_DATA_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return 0;
}
EXPORT_SYMBOL(jlc_std_get_tdo);

s32 jlc_std_exit(u32 bus_id)
{
    return 0;
}
EXPORT_SYMBOL(jlc_std_exit);

static u32 jlc_get_mode(void)
{
    u32 mode = 0;

    sysctrl_reg_read(SYSCTRL_CSR_JTAG0_MODE_SEL_OFFSET_ADDR, &mode);
    return (mode & BIT(1));
}

s32 jlc_std_init_mode1_manual(u32 bus_id)
{
    u_jlc_tdi2_size jlc_tdi2_size;
    u_jlc_tck_rate jlc_tck_rate;
    u_jlc_enable jlc_enable;
    u_jlc_ch_en jlc_ch_en;
    u_jlc_cr jlc_cr;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return ret;
    }

    /* slave 模式不能升级 */
    if (bus_id == 0 && jlc_get_mode()) {
        LOG(LOG_WARN, "slave mode is not allowed to upgrade!");
        return -ENOTSUPP;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    /* 禁接口使能 */
    jlc_enable.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    jlc_enable.bits.enable = 0x0;
    writel(jlc_enable.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);

    /* mode1, tms手动 */
    jlc_cr.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_CR_OFFSET_ADDR);
    jlc_cr.bits.mode = 0x1;   /* 模式1 */
    jlc_cr.bits.buf_en = 0x0; /* 不使能缓存buf */
    jlc_cr.bits.width = 0x0;  /* tdi和tms都为32bit */
    jlc_cr.bits.tms_auto = 0x0;
    jlc_cr.bits.dw_auto = 0x0;
    writel(jlc_cr.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_CR_OFFSET_ADDR);

    /* 分频系数 */
    jlc_tck_rate.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_TCK_RATE_OFFSET_ADDR);
    jlc_tck_rate.bits.tck_rate = g_jlc_mgr[bus_id].tck_rate;
    writel(jlc_tck_rate.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_TCK_RATE_OFFSET_ADDR);

    /* 设置延迟采样1个TCK 配置值为pclk个数即分频因子 */
    writel(g_jlc_mgr[bus_id].tck_rate, g_jlc_mgr[bus_id].base_addr + JLC_CSR_SAM_DLY_OFFSET_ADDR);
    writel(1, g_jlc_mgr[bus_id].base_addr + JLC_CSR_DLY_EN_OFFSET_ADDR);

    /* 通道使能 */
    jlc_ch_en.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_CH_EN_OFFSET_ADDR);
    jlc_ch_en.bits.ch_en = 0x1;
    writel(jlc_ch_en.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_CH_EN_OFFSET_ADDR);

    /* 接口使能 */
    jlc_enable.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    jlc_enable.bits.enable = 0x1;
    writel(jlc_enable.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);

    /* 配置TDI2 SIZE为1 */
    jlc_tdi2_size.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_TDI2_SIZE_OFFSET_ADDR);
    jlc_tdi2_size.bits.tdi2_size = 0x1;
    writel(jlc_tdi2_size.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_TDI2_SIZE_OFFSET_ADDR);

    /* 配置TMS2 SIZE为1 */
    writel(0x1, g_jlc_mgr[bus_id].base_addr + JLC_CSR_TMS2_SIZE_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return 0;
}
EXPORT_SYMBOL(jlc_std_init_mode1_manual);

void jlc_clear_tdo_before_send(u32 bus_id)
{
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_TDO2_DATA_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return;
}
EXPORT_SYMBOL(jlc_clear_tdo_before_send);

void jlc_wait_send_finish(u32 bus_id)
{
    u_jlc_stat jlc_stat;
    u32 wait_cnt = 0;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    do {
        jlc_stat.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_STAT_OFFSET_ADDR);
        wait_cnt++;
        udelay(1);
    } while ((wait_cnt < WAIT_MAX_CNT) && ((!jlc_stat.bits.tdo2_valid) || (!jlc_stat.bits.tms2_finish)
             || (!jlc_stat.bits.tdi2_empty)));
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return;
}
EXPORT_SYMBOL(jlc_wait_send_finish);

s32 jlc_set_mode(const jlc_mode_info_s jlc_mode)
{
    if (!g_init_flag) {
        LOG(LOG_ERROR, "jlc has not been initiated!");
        return -ENODEV;
    }
    /* only jlc0 support slave mode */
    if ((jlc_mode.channel_id >= JLC_MAX_CNT) || (jlc_mode.mode > 1)) {
        LOG(LOG_ERROR, "mode para err id 0x%x, mode 0x%x!", jlc_mode.channel_id, jlc_mode.mode);
        return -EINVAL;
    } else if (jlc_mode.mode == 1 && jlc_mode.channel_id == 1) {
        LOG(LOG_ERROR, "mode para err: only jlc0 support slave mode!");
        return -EINVAL;
    }

    if (jlc_mode.channel_id == 1) {
        return 0;
    }

    sysctrl_reg_read_write(SYSCTRL_CSR_JTAG0_MODE_SEL_OFFSET_ADDR, 0x1, jlc_mode.mode);

    return 0;
}
EXPORT_SYMBOL(jlc_set_mode);

/*****************************************************************************
 函 数 名  : jlc_ram_init
 功能描述  : 初始化后, 模式0和1才能正常工作
*****************************************************************************/
static s32 jlc_ram_init(u32 bus)
{
    /* 2bitmask0x3根据总线偏移4计算 */
    u32 sta_mask = (INIT_RAM_MASK << (bus * RAM_INIT_REG_NUM_PER_JLC + RAM_INIT_REG_NUM_PER_JLC * JLC_MAX_CNT));
    /* 2bitmask0x3根据总线偏移计算 */
    u32 init_mask = (INIT_RAM_MASK << (bus * RAM_INIT_REG_NUM_PER_JLC));
    u32 ram_ini_sta = 0;

    u32 times_i = 0;

    lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_JLC_RAM_INI_OFFSET_ADDR, init_mask, 1);

    do {
        lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_JLC_RAM_INI_OFFSET_ADDR, &ram_ini_sta);
        /* us级别等待避免死循环 */
        if (++times_i > WAIT_MAX_CNT) {
            LOG(LOG_ERROR, "jlc 0x%x ram init timeout!", bus);
            return -ETIME;
        }
        udelay(1);
    } while ((ram_ini_sta & sta_mask) != sta_mask);

    return 0;
}

static void jlc_cpld_release(void)
{
    u32 i;

    for (i = 0; i < JLC_MAX_CNT; i++) {
        if (g_jlc_mgr[i].base_addr != NULL) {
            iounmap(g_jlc_mgr[i].base_addr);
            g_jlc_mgr[i].base_addr = NULL;
        }
    }

    return;
}

static s32 jlc_cpld_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;
    u32 i;
    spin_lock_init(&g_clock_gate_lock);
    /* 开时钟门控 */
    ret = jlc_set_clockgate_mode(JLC_CLOCK_EN);
    if (ret) {
        LOG(LOG_ERROR, "jlc set clock gate mode failed, ret(%d)!", ret);
        return ret;
    }

    for (i = 0; i < JLC_MAX_CNT; i++) {
        ret = jlc_ram_init(i);
        if (ret) {
            LOG(LOG_ERROR, "init jlc ram fail, ret(%d)!", ret);
            ret = -EFAULT;
            goto err_exit;
        }
        g_jlc_mgr[i].base_addr = of_iomap(node, i);
        if (!g_jlc_mgr[i].base_addr) {
            LOG(LOG_ERROR, "jlc[0x%x]_map_addr iomap error!", i);
            ret = -EFAULT;
            goto err_exit;
        }
        spin_lock_init(&g_jlc_mgr[i].lock);
    }
    g_init_flag = true;
    return 0;

err_exit:
    jlc_cpld_release();

    return ret;
}

s32 jlc_set_reset_mode(u32 reset_mode)
{
    u32 reset_mask = BIT(11) | BIT(10); /* 10, 11 : reset valid bit */

    if (!g_init_flag) {
        LOG(LOG_ERROR, "jlc has not been initiated!");
        return -ENODEV;
    }
    if (reset_mode > 1) {
        LOG(LOG_ERROR, "jlc set reset_mode %u err!", reset_mode);
        return -EINVAL;
    }

    if (reset_mode == 0) { // 0 : reset  1 : reset deassertion
        lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_SRST_REQ1_OFFSET_ADDR, reset_mask, 1);
    } else {
        lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_RESET_DREQ1_OFFSET_ADDR, reset_mask, 1);
    }
    udelay(2); /* 2us */

    return 0;
}
EXPORT_SYMBOL(jlc_set_reset_mode);

s32 jlc_set_clockgate_mode(u32 clock_en)
{
    u32 clock_mask = BIT(0) | BIT(1);
    u32 clksta_ctrl = 0;
    /* 本函数不能也不用检查g_init_flag，否则会导致probe函数失败 */
    if (clock_en > 1) {
        LOG(LOG_ERROR, "jlc set clock_mode %u err!", clock_en);
        return -EINVAL;
    }
    spin_lock(&g_clock_gate_lock);
    if (clock_en == JLC_CLOCK_DIS_EN) {
        lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_CLKDIS_CTRL0_OFFSET_ADDR, clock_mask, 1);
    } else if (clock_en == JLC_CLOCK_EN) {
        lp_subsys_reg_set_bits(LP_SUBSYS_CSR_LPSC_CLKEN_CTRL0_OFFSET_ADDR, clock_mask, 1);
    }

    udelay(20); /* 20us for asic */
    lp_subsys_reg_read(LP_SUBSYS_CSR_LPSC_CLKSTA_CTRL0_OFFSET_ADDR, &clksta_ctrl);
    if (clock_en == JLC_CLOCK_EN && ((clksta_ctrl & clock_mask) == clock_mask)) {
        spin_unlock(&g_clock_gate_lock);
        return 0;
    }

    if (clock_en == JLC_CLOCK_DIS_EN && ((clksta_ctrl & clock_mask) == 0)) {
        spin_unlock(&g_clock_gate_lock);
        return 0;
    }
    spin_unlock(&g_clock_gate_lock);
    LOG(LOG_ERROR, "set jlc clock_gate %u err!", clock_en);
    return -EFAULT;
}
EXPORT_SYMBOL(jlc_set_clockgate_mode);

s32 jlc_set_tck_freq(u32 tck_freq_div, u32 bus_id)
{
    u_jlc_tck_rate jlc_tck_rate;
    u32 other_index = 0;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return ret;
    }

    if (tck_freq_div < 0x4 || tck_freq_div > 0x7F) { /* min_div 0x4 max tck_clk 25MHz */
        LOG(LOG_ERROR, "jlc set tck_freq %u err!", tck_freq_div);
        return -EINVAL;
    }
    other_index = (bus_id == 0 ? 1 : 0);
    spin_lock(&g_jlc_mgr[other_index].lock);
    g_jlc_mgr[other_index].tck_rate = tck_freq_div;
    spin_unlock(&g_jlc_mgr[other_index].lock);
    spin_lock(&g_jlc_mgr[bus_id].lock);
    g_jlc_mgr[bus_id].tck_rate = tck_freq_div;
    writel(0, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    jlc_tck_rate.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_TCK_RATE_OFFSET_ADDR);
    jlc_tck_rate.bits.tck_rate = tck_freq_div;
    writel(jlc_tck_rate.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_TCK_RATE_OFFSET_ADDR);
    writel(1, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return 0;
}
EXPORT_SYMBOL(jlc_set_tck_freq);

s32 jlc_set_tdo_dly(u32 tdo_delay, u32 bus_id)
{
    u_jlc_dly_en jlc_dly_enable;
    u_jlc_sam_dly jlc_tdo_dly;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return ret;
    }

    if (tdo_delay > 0xFF) { /* max div : 0xFF */
        LOG(LOG_ERROR, "jlc set tdo_delay %u err!", tdo_delay);
        return -EINVAL;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    writel(0x0, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);

    jlc_tdo_dly.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_SAM_DLY_OFFSET_ADDR);
    jlc_tdo_dly.bits.jlc_sam_dly = tdo_delay;
    writel(jlc_tdo_dly.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_SAM_DLY_OFFSET_ADDR);

    jlc_dly_enable.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_DLY_EN_OFFSET_ADDR);
    jlc_dly_enable.bits.jlc_dly_en = 1;
    writel(jlc_dly_enable.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_DLY_EN_OFFSET_ADDR);

    writel(0x1, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return 0;
}
EXPORT_SYMBOL(jlc_set_tdo_dly);

s32 jlc_set_use_mode(u32 use_mode, u32 bus_id)
{
    u_jlc_enable jlc_enable;
    u_jlc_cr jlc_cr;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return ret;
    }

    if (use_mode > 1) {
        LOG(LOG_ERROR, "jlc set use_mode %u err!", use_mode);
        return -EINVAL;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    /* 禁接口使能 */
    jlc_enable.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    jlc_enable.bits.enable = 0x0;
    writel(jlc_enable.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);

    jlc_cr.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_CR_OFFSET_ADDR);
    jlc_cr.bits.mode = use_mode;
    writel(jlc_cr.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_CR_OFFSET_ADDR);

    /* 接口使能 */
    jlc_enable.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    jlc_enable.bits.enable = 0x1;
    writel(jlc_enable.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return 0;
}
EXPORT_SYMBOL(jlc_set_use_mode);

s32 jlc_set_tms_auto(jlc_tms_auto_info_s tms_auto_info, u32 bus_id)
{
    u_jlc_enable jlc_enable;
    u_jlc_cr jlc_cr;
    s32 ret;

    ret = jlc_basic_check(bus_id);
    if (ret) {
        return ret;
    }

    if ((tms_auto_info.send_mode > 1) || (tms_auto_info.tms_auto > 1)) {
        LOG(LOG_ERROR, "jlc set send_mode %u tms_auto %u err!", tms_auto_info.send_mode,
            tms_auto_info.tms_auto);
        return -EFAULT;
    }
    spin_lock(&g_jlc_mgr[bus_id].lock);
    jlc_enable.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    jlc_enable.bits.enable = 0x0;
    writel(jlc_enable.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);

    jlc_cr.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_CR_OFFSET_ADDR);
    jlc_cr.bits.mode = tms_auto_info.send_mode;
    jlc_cr.bits.tms_auto = tms_auto_info.tms_auto;
    writel(jlc_cr.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_CR_OFFSET_ADDR);

    /* 接口使能 */
    jlc_enable.u32 = readl(g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    jlc_enable.bits.enable = 0x1;
    writel(jlc_enable.u32, g_jlc_mgr[bus_id].base_addr + JLC_CSR_ENABLE_OFFSET_ADDR);
    spin_unlock(&g_jlc_mgr[bus_id].lock);
    return 0;
}
EXPORT_SYMBOL(jlc_set_tms_auto);

static s32 jlc_cpld_remove(struct platform_device *pdev)
{
    jlc_cpld_release();
    return 0;
}

static const struct of_device_id g_jlc_cpld_match[] = {
    { .compatible = "hisilicon, hisi-jlc" }, {}
};

static struct platform_driver g_jlc_cpld_driver = {
    .driver = {
        .name = "hisi-jlc-cpld",
        .of_match_table = g_jlc_cpld_match,
    },

    .probe = jlc_cpld_probe,
    .remove = jlc_cpld_remove,
};
module_platform_driver(g_jlc_cpld_driver);

MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("HiSilicon Tech. Co., Ltd.");
MODULE_DESCRIPTION("jlc for cpld driver");
