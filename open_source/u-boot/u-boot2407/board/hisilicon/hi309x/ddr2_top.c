// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC TOP module API
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <common.h>
#include <dm.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <exports.h>
#include <asm/sections.h>
#include "ddr_addr_matrix.h"
#include "bd_info.h"
#include "ddr/dmc_reg_ope0_c_union_define.h"
#include "ddr/dmc_reg_ope0_reg_offset.h"
#include "uart_printf.h"
#include "ddr2_top.h"

static void ddrc_top_rankvol_cfg(void)
{
    char buf[128] = {};
    ddrc_top_cfg_rnkvol_u cfg_rnkvol = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_RNKVOL_REG)};
    /*
        DDR4 X8         : 16 bank   4BG
        DDR4 X16        : 8 bank    2BG
        DDR5 X8(8Gb)    : 16 bank   8BG
        DDR5 X16(8Gb)   : 8 bank    4BG
        DDR5 X8(others) : 32 bank   8BG
        DDR5 X16(others): 16 bank   4BG
    */
    /* 0:1bg 1:2bg 2:4bg 3:8bg */
    u32 bg[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x1, 0x2},
                  [DDR_8GBIT] =  {0x1, 0x2},
                  [DDR_4GBIT] =  {0x1, 0x2}},
        [DDR5] = {[DDR_16GBIT] = {0x2, 0x3},
                  [DDR_32GBIT] = {0x2, 0x3},
                 },
    };
     /* 0:8bank 1:16bank 2:32bank */
    u32 ba[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x0, 0x1},
                  [DDR_8GBIT] =  {0x0, 0x1},
                  [DDR_4GBIT] =  {0x0, 0x1}},
        [DDR5] = {[DDR_16GBIT] = {0x1, 0x2},
                  [DDR_32GBIT] = {0x1, 0x2},
                 },
    };

    cfg_rnkvol.bits.t_mem_bankgroup = bg[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    cfg_rnkvol.bits.mem_banknum = ba[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    UART_PRINTF(buf, sizeof(buf), "[DDR]rankvol cfg val 0x%x\r\n", cfg_rnkvol.val);

    writel(cfg_rnkvol.val, DDRC_TOP_REG_ADDR + DDRC_CFG_RNKVOL_REG);
}

static void ddrc_top_resp_func(void)
{
    ddrc_cfg_topmode_u  cfg_topmode = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG)};
    cfg_topmode.bits.resp_en = 0x1;
    cfg_topmode.bits.rd_resp_type = 0x0;
    cfg_topmode.bits.wr_resp_type = 0x0;
    cfg_topmode.bits.seer_en = 0x0;
    cfg_topmode.bits.pop_en = 0x0;
    writel(cfg_topmode.val, DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG);
    ddrc_cfg_workmode1_u cfg_workmode1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG)};
    cfg_workmode1.bits.resp_type = 0x4;
    writel(cfg_workmode1.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG);
}

static void ddrc_top_clk_gating(void)
{
    ddrc_cfg_mbist_u cfg_mbt =  {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_MBIST_REG)};
    cfg_mbt.bits.ch0_dmc_clk_on = 0x1;
    writel(cfg_mbt.val, DDRC_TOP_REG_ADDR + DDRC_CFG_MBIST_REG);
    ddrc_cfg_treg_clk_on_u treg_clk_on = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_TREG_CLK_ON_REG)};
    treg_clk_on.bits.treg_clk_on = 0x1;
    treg_clk_on.bits.int_clkon_cha = 0x1;
    treg_clk_on.bits.int_clkon_chb = 0x1;
    treg_clk_on.bits.cresp_clk_on = 0x1;
    writel(treg_clk_on.val, DDRC_TOP_REG_ADDR + DDRC_CFG_TREG_CLK_ON_REG);
    ddrc_dmc_bw_cfg_u bw_cfg = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_DMC_BW_CFG_REG)};
    bw_cfg.bits.dmc_bw_clk_on = 0x1;
    writel(bw_cfg.val, DDRC_TOP_REG_ADDR + DDRC_DMC_BW_CFG_REG);
}

static void ddrc_cfg_dmc_vol(void)
{
    ddrc_cfg_topmode_u cfg_topmode = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG)};
    cfg_topmode.bits.clk_ratio = 0x1; /* 1:2 */
    cfg_topmode.bits.tdm_dual_ch = 0x0;
    cfg_topmode.bits.mem_width = 0x1;
    cfg_topmode.bits.ecc_bypass_err_rsp_en = 0x0;
    cfg_topmode.bits.sin_ch = 0x1;
    cfg_topmode.bits.bk_en = 0x0;
    cfg_topmode.bits.use4rnk_8rnk = 0x0;
    cfg_topmode.bits.cmd_sp_en = bdinfo_get_ddr_type() == DDR5 ? 0x1 : 0x0;
    /* DDR5:       0x1               128 bit      0            16 bit */
    /* (2<<(cmd_sp_col_step+1)) ==（dmc_width*(cmd_sp_len+1)/mem_width) */
    cfg_topmode.bits.cmd_sp_col_step = bdinfo_get_ddr_type() == DDR5 ? 0x2 : 0x1;
    cfg_topmode.bits.cmd_sp_len = 0x1;
    cfg_topmode.bits.wmsk_inv = 0x1;
    cfg_topmode.bits.qos_inv = 0x1;
    writel(cfg_topmode.val, DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG);
    ddrc_top_rankvol_cfg();
    ddrc_top_resp_func();
    /* ddr_total_vol       4G   8G   1G   2G */
    u32 ddr_total_vol[] = {0x4, 0x8, 0x1, 0x2};
    writel(ddr_total_vol[bdinfo_get_ddr_size_index()], DDRC_TOP_REG_ADDR + DDRC_CFG_MDDRC_VOL_REG);
}

static void dmc_addr_matrix_init(void)
{
    u64 addr_matrix[ADDR_MATRIX_LEN] = {0};
    get_addr_matrix(addr_matrix, ADDR_MATRIX_LEN);
    u32 *ptr = (u32 *)addr_matrix;
    /* 0x2: double size */
    for (u8 i = 0; i < ADDR_MATRIX_LEN * 0x2; i++) {
        writel(ptr[i], DDRC_TOP_REG_ADDR + DDRC_CFG_MATRIX_BIT_REG);
    }
}

void ddrc_top_init(void)
{
    ddrc_top_clk_gating();
    ddrc_cfg_dmc_vol();
    dmc_addr_matrix_init();
    ddrc_ctrl_mtest_u ctrl_mtest = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG)};
    ctrl_mtest.bits.mbist_mode = 0x0;
    writel(ctrl_mtest.val, DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG);
    ddrc_cfg_topmode_u cfg_topmode = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG)};
    cfg_topmode.bits.preact_en = 0x0;
    cfg_topmode.bits.rcmd_pact_en = 0x0;
    writel(cfg_topmode.val, DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG);
    ddrc_cfg_workmode1_u ddrc_cfg_workmode1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG)};
    ddrc_cfg_workmode1.bits.tact_en = 0x0;
    writel(ddrc_cfg_workmode1.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG);
}

void ddrc_dmc_mtx_wptr_clr(void)
{
    /* matrix wptr reset w1 pulse */
    ddrc_dmc_w1_pulse_u dmc_w1_pulse = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG)};
    dmc_w1_pulse.bits.first_addr_clr = 0x1;
    writel(dmc_w1_pulse.val, DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG);
}

void ddrc_excep_dfx_init(void)
{
    ddrc_dmc_w1_pulse_u ddrc_dmc_w1_pulse = {.val =  readl(DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG)};
    ddrc_dmc_w1_pulse.bits.ini_acc_clr = 0x1;
    writel(ddrc_dmc_w1_pulse.val, DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG);
}

void ddrc_rmw_init(void)
{
    ddrc_rmw_buf_ctrl_u rmw_buf_ctrl = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_RMW_BUF_CTRL_REG)};
    rmw_buf_ctrl.bits.rmw_iecc_mode = bdinfo_get_ddr_ecc() ? 0x1 : 0x0;
    rmw_buf_ctrl.bits.reg2rmw_bypass_en = bdinfo_get_ddr_ecc() ? 0x0 : 0x1;
    rmw_buf_ctrl.bits.rmw_ecc7_en = 0x0;
    rmw_buf_ctrl.bits.rmw_ecc8_en = 0x0;
    rmw_buf_ctrl.bits.rmw_len_msk = bdinfo_get_ddr_ecc() ? 0x8 : 0x0;
    writel(rmw_buf_ctrl.val, DDRC_TOP_REG_ADDR + DDRC_RMW_BUF_CTRL_REG);
}