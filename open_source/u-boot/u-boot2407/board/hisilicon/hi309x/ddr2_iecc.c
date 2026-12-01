// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC IECC module API
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <common.h>
#include <dm.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <exports.h>
#include <asm/sections.h>
#include "ddr2.h"
#include "bd_info.h"
#include "ddr/dmc_reg_ope0_c_union_define.h"
#include "ddr/dmc_reg_ope0_reg_offset.h"
#include "ddr/dmc_treg_c_union_define.h"
#include "ddr/rasc_reg_c_union_define.h"
#include "ddr/rasc_reg_reg_offset.h"
#include "ddr/dmc_treg_reg_offset.h"
#include "ddr2_iecc.h"

static void configure_iecc_basic_mode(void)
{
    /* step 1~2 */
    iecc_cfg_mode_u iecc_cfg_mode = {.val = readl(DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG)};
    iecc_cfg_mode.bits.iecc_bypass_en = !bdinfo_get_ddr_ecc();
    writel(iecc_cfg_mode.val, DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG);
    
    if (!bdinfo_get_ddr_ecc()) {
        return;
    }
    
    uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR]IECC is enable\r\n");
    iecc_cfg_mode.val = readl(DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG);
    iecc_cfg_mode.bits.icfg_pclkon = 0x1;
    iecc_cfg_mode.bits.icfg_iecc_clkon = 0x1;
    iecc_cfg_mode.bits.iecc_buf_init = 0x1;
    writel(iecc_cfg_mode.val, DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG);
}

static void configure_address_expansion(void)
{
    /* step 3 */
    iecc_cfg_addr_exp0_u iecc_cfg_addr_exp0 = {.val = readl(DDRC_IECC_REG_ADDR + IECC_CFG_ADDR_EXP0_REG)};
    iecc_cfg_addr_exp0.bits.pdu_bl_map = 0x1;
    writel(iecc_cfg_addr_exp0.val, DDRC_IECC_REG_ADDR + IECC_CFG_ADDR_EXP0_REG);

    /* step 5 */
    iecc_cfg_addr_exp_u iecc_cfg_addr_exp = {.val = readl(DDRC_TOP_REG_ADDR + IECC_CFG_ADDR_EXP_REG)};
    iecc_cfg_addr_exp.bits.mem_col = 0x2;
    iecc_cfg_addr_exp.bits.dram_type = 0x1;
    iecc_cfg_addr_exp.bits.addr_exp_en = 0x1;
    writel(iecc_cfg_addr_exp.val, DDRC_TOP_REG_ADDR + IECC_CFG_ADDR_EXP_REG);
}

static void configure_iecc_priority(void)
{
    /* step 6~7 */
    iecc_cfg_mode_u iecc_cfg_mode = {.val = readl(DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG)};
    iecc_cfg_mode.bits.iecc_mid = 0xffff;
    iecc_cfg_mode.bits.iecc_pri = 0x3;
    iecc_cfg_mode.bits.poison_en = 0x0;
    writel(iecc_cfg_mode.val, DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG);
}

static void configure_ddrc_work_mode(void)
{
    /* step 8 */
    ddrc_cfg_ddrmode0_u ddrc_cfg_ddrmode0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG)};
    ddrc_cfg_ddrmode0.bits.cmd_row_order = 0x1;
    ddrc_cfg_ddrmode0.bits.dmie_en = 0x0;
    writel(ddrc_cfg_ddrmode0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG);
    
    ddrc_cfg_workmode1_u cfg_workmode1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG)};
    cfg_workmode1.bits.resp_type = 0x4;
    writel(cfg_workmode1.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG);
}

static void configure_rasc_and_rmw(void)
{
    /* step 10 */
    rasc_ctrl_mode_u rasc_ctrl_mode = {.val = readl(DDRC_RASC_REG_ADDR + RASC_CTRL_MODE_REG)};
    rasc_ctrl_mode.bits.iecc_mode = 0x1;
    writel(rasc_ctrl_mode.val, DDRC_RASC_REG_ADDR + RASC_CTRL_MODE_REG);

    /* step 11 */
    ddrc_rmw_buf_ctrl_u ddrc_rmw_buf_ctrl = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_RMW_BUF_CTRL_REG)};
    ddrc_rmw_buf_ctrl.bits.rmw_iecc_mode = 0x1;
    writel(ddrc_rmw_buf_ctrl.val, DDRC_TOP_REG_ADDR + DDRC_RMW_BUF_CTRL_REG);
}

static void configure_address_space(void)
{
    /* step 12 */
    iecc_cfg_addr_exp_u iecc_cfg_addr_exp = {.val = readl(DDRC_TOP_REG_ADDR + IECC_CFG_ADDR_EXP_REG)};
    iecc_cfg_addr_exp.bits.iecc_space_inner_div = 0x0;
    writel(iecc_cfg_addr_exp.val, DDRC_TOP_REG_ADDR + IECC_CFG_ADDR_EXP_REG);
    
    iecc_space_start_boundary_u start_bdry = {.val = readl(DDRC_TOP_REG_ADDR + IECC_SPACE_START_BOUNDARY_REG)};
    start_bdry.bits.iecc_reg_strt_row = 0x0;
    start_bdry.bits.iecc_reg_strt_rnk = 0x0;
    writel(start_bdry.val, DDRC_TOP_REG_ADDR + IECC_SPACE_START_BOUNDARY_REG);
    
    iecc_space_end_boundary_u end_bdry = {.val = readl(DDRC_TOP_REG_ADDR + IECC_SPACE_END_BOUNDARY_REG)};
    end_bdry.bits.iecc_reg_end_row = BIT_(bdinfo_get_ddr_row_bit()) - 1;
    end_bdry.bits.iecc_reg_end_rnk = 0x1; /* max 2 rank */
    writel(end_bdry.val, DDRC_TOP_REG_ADDR + IECC_SPACE_END_BOUNDARY_REG);
    
    iecc_cfg_addr_exp0_u iecc_cfg_addr_exp0 = {.val = readl(DDRC_IECC_REG_ADDR + IECC_CFG_ADDR_EXP0_REG)};
    iecc_cfg_addr_exp0.bits.iecc_row_bdry = BIT_(bdinfo_get_ddr_row_bit()) - 0x1;
    writel(iecc_cfg_addr_exp0.val, DDRC_IECC_REG_ADDR + IECC_CFG_ADDR_EXP0_REG);
}

static void wait_for_buf_init_completion(void)
{
    /* step 13 */
    u32 count = 0;
    iecc_cfg_mode_u iecc_cfg_mode;
    
    do {
        iecc_cfg_mode.val = readl(DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG);
        udelay(1);
        if (count++ > 0x10000) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "DDR wait iecc_buf_init_done timeout!!\r\n");
            break;
        }
    } while (!iecc_cfg_mode.bits.iecc_buf_init_done);
}

static void disable_iecc_clocks(void)
{
    /* step 14 */
    iecc_cfg_mode_u iecc_cfg_mode = {.val = readl(DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG)};
    iecc_cfg_mode.bits.icfg_pclkon = 0x0;
    iecc_cfg_mode.bits.icfg_iecc_clkon = 0x0;
    writel(iecc_cfg_mode.val, DDRC_IECC_REG_ADDR + IECC_CFG_MODE_REG);
}

void ddrc_iecc_init(void)
{
    configure_iecc_basic_mode();
    
    if (!bdinfo_get_ddr_ecc()) {
        return;
    }
    
    configure_address_expansion();
    configure_iecc_priority();
    configure_ddrc_work_mode();
    configure_rasc_and_rmw();
    configure_address_space();
    wait_for_buf_init_completion();
    disable_iecc_clocks();
}
