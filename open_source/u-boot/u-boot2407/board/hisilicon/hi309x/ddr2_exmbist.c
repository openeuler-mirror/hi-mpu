// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC EXMBIST module API
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <common.h>
#include <dm.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <exports.h>
#include <asm/sections.h>
#include "bd_info.h"
#include "ddr/dmc_reg_ope1_c_union_define.h"
#include "ddr/dmc_reg_ope1_reg_offset.h"
#include "ddr/dmc_reg_ope0_c_union_define.h"
#include "ddr/dmc_reg_ope0_reg_offset.h"
#include "ddr/dmc_treg_c_union_define.h"
#include "ddr/dmc_treg_reg_offset.h"
#include "ddr/rasc_reg_c_union_define.h"
#include "ddr/rasc_reg_reg_offset.h"
#include "ddr2.h"
#include "ddr2_exmbist_algo.h"
#include "uart_printf.h"
#include "ddr2_exmbist.h"

u32 g_ddr_exmbist_result_data = 0;
u32 g_ddr_exmbist_bitmap_data = 0;

void dram2_exmbist_exec_cmd(u32 cmd_set, u32 *din, u32 din_len)
{
    /* cmd main field cfg */
    writel(cmd_set, DDRC_TOP_REG_ADDR + DDRC_CFG_EXMBIST_CMD_REG);
    for (u32 i = 0; i < din_len; i++) {
        /* cmd extern param */
        writel(din[i], DDRC_TOP_REG_ADDR + DDRC_CFG_EXMBIST_DAT_REG);
    }
}

static void dram2_exmbist_pre(exmbist_param_s *param)
{
    ddrc_cfg_workmode_u cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    param->cfg_workmode = cfg_workmode.val;
    cfg_workmode.bits.soft_idcmp_en = 0x1;
    cfg_workmode.bits.wr_intlv_en = 0x1;
    cfg_workmode.bits.grp_ap_en = 0x0;
    cfg_workmode.bits.enhan_ap_en = 0x0;
    cfg_workmode.bits.rd_intlv_en = 0x1;
    cfg_workmode.bits.apre_en = 0x0;
    writel(cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
    rasc_ctrl_mode_u rasc_ctrl_mode = {.val = readl(DDRC_RASC_REG_ADDR + RASC_CTRL_MODE_REG)};
    param->rasc_ctrl_mode = rasc_ctrl_mode.val;
    rasc_ctrl_mode.bits.ras_en = 0x0;
    rasc_ctrl_mode.bits.ecc10_en = 0x0;
    rasc_ctrl_mode.bits.rasc_wdata_ecc_frm = 0x0;
    rasc_ctrl_mode.bits.iecc_mode = 0x0;
    writel(rasc_ctrl_mode.val, DDRC_RASC_REG_ADDR + RASC_CTRL_MODE_REG);
    ddrc_cfg_ddrvmode_u cfg_ddrvmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DDRVMODE_REG)};
    param->cfg_ddrvmode = cfg_ddrvmode.val;
    cfg_ddrvmode.bits.wr_dbi_en = 0x0;
    cfg_ddrvmode.bits.rd_dbi_en = 0x0;
    writel(cfg_ddrvmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRVMODE_REG);
    ddrc_cfg_topmode_u cfg_topmode = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG)};
    param->cfg_topmode = cfg_topmode.val;
    cfg_topmode.bits.pop_en = 0x0;
    cfg_topmode.bits.seer_en = 0x0;
    cfg_topmode.bits.rdata_ch_intlv_mode = 0x0;
    if (bdinfo_get_ddr_type() == DDR5) {
        cfg_topmode.bits.cmd_sp_en = 0x0;
    }
    writel(cfg_topmode.val, DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG);
    ddrc_cfg_scramb_u cfg_scramb = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_SCRAMB_REG)};
    param->cfg_scramb = cfg_scramb.val;
    cfg_scramb.bits.scramb_en = 0x0;
    writel(cfg_scramb.val, DDRC_DMC_REG_ADDR + DDRC_CFG_SCRAMB_REG);
    writel(0x1E, DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE1_REG);
    ddrc_tbl_dis_u tbl_dis = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_TBL_DIS_REG)};
    param->tbl_dis = tbl_dis.val;
    tbl_dis.bits.tbl_disable = 0x0;
    writel(tbl_dis.val, DDRC_DMC_REG_ADDR + DDRC_TBL_DIS_REG);
}

static void dram2_exmbist_post(exmbist_param_s *param)
{
    dram2_exmbist_exec_cmd(MBT_CMD_FULL_RST, NULL, 0);
    ddrc_ctrl_mtest_u ctrl_mtest = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG)};
    if (ctrl_mtest.bits.exmbist_online_en) {
        ctrl_mtest.bits.mbist_mode = 0x0;
    }
    ctrl_mtest.bits.mbist_clk_on = 0x0;
    ctrl_mtest.bits.mtest_start = 0x0;
    ctrl_mtest.bits.mbist_mode = 0x0;
    ctrl_mtest.bits.exmbist_rdvalid_cross_chk = 0x1;
    ctrl_mtest.bits.col_shift = 0x0;
    writel(ctrl_mtest.val, DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG);
    writel(param->cfg_workmode, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
    writel(param->rasc_ctrl_mode, DDRC_RASC_REG_ADDR + RASC_CTRL_MODE_REG);
    writel(param->cfg_ddrvmode, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRVMODE_REG);
    writel(param->cfg_topmode, DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG);
    writel(param->cfg_scramb, DDRC_DMC_REG_ADDR + DDRC_CFG_SCRAMB_REG);
    writel(param->tbl_dis, DDRC_DMC_REG_ADDR + DDRC_TBL_DIS_REG);
}

static void dram2_exmbist_cfg(exmbist_param_s *param)
{
    u32 intl_val = (param->is_interleave) | (param->intlv_bits << 8) | (param->intlv_mode << 16);
    u32 set_base_addr_step_val = (param->base_addr_step_en) | (param->base_addr_step_type << 1) |
        (param->base_addr_step << 8);
    u32 pattern[PATTERN_LEN] = {
        0x1, 0x200, 0x30000, 0x4000000, 0x0,
        0x5, 0x600, 0x70000, 0x8000000, 0x0,
        0x9, 0xa00, 0xb0000, 0xc000000, 0x0,
        0xd, 0xe00, 0xf0000, 0xf000000, 0x0,
    };

    u32 wdata_msk[WDATA_MSK_LEN] = {0x21084210, 0x08421084, 0x00008421};
    u32 rdata_msk[PATTERN_LEN] = {
        0x0000FFFF, 0x00FFFF00, 0xFFFF0000, 0xFF000000, 0x000000FF,
        0x0000FFFF, 0x00FFFF00, 0xFFFF0000, 0xFF000000, 0x000000FF,
        0x0000FFFF, 0x00FFFF00, 0xFFFF0000, 0xFF000000, 0x000000FF,
        0x0000FFFF, 0x00FFFF00, 0xFFFF0000, 0xFF000000, 0x000000FF,
    };

    u32 addr_range[ADDR_LEN] = {param->addr_start, param->addr_end};
    u32 data_msk = 0x5;

    /* used for IECC */
    if (param->is_memclr_ecc) {
        u32 tmp_pattern[] = {0x0300, 0x00030000, 0x03000000, 0x00000000, 0x00000003};
        u32 tmp_pattern_len = ARRAY_SIZE(tmp_pattern);
        for (u32 i = 0; i < PATTERN_LEN; i++) {
            pattern[i] = tmp_pattern[i % tmp_pattern_len];
        }
    }

    /* used for memory clear */
    if (param->is_memclr) {
        for (u32 i = 0; i < PATTERN_LEN; i++) {
            (void)memset(pattern, 0, sizeof(pattern));
        }
    }

    /* set interleave */
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_SET_ITL, intl_val), NULL, 0);
    /* row col bank cfg */
    dram2_exmbist_exec_cmd(mbt_cmd_set_row_col_bank(param->row_bits, param->col_bits, param->bank_bits), NULL, 0);
    /* addr cfg */
    dram2_exmbist_exec_cmd(MBT_CMD_SET_ADDR_RANGE, addr_range, ADDR_LEN);
    /* base pattern cfg */
    dram2_exmbist_exec_cmd(MBT_CMD_SET_BASE_PAT, pattern, PATTERN_LEN);
    /* write data pattern mask disable */
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_WDATA_MASK, data_msk), NULL, 0);
    /* write data pattern mask */
    dram2_exmbist_exec_cmd(MBT_CMD_WDATA_MASK_DATA, wdata_msk, WDATA_MSK_LEN);
    /* read data pattern mask */
    dram2_exmbist_exec_cmd(MBT_CMD_SET_COMP_MSK, rdata_msk, PATTERN_LEN);
    /* bank row column direction (0x7:increasing direction  0x0:descending direction)  */
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_LOAD_CNT, 0x7), NULL, 0);
    // /* step mode */
    dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_BASE_ADDR_STEP, set_base_addr_step_val), NULL, 0);
}

static void dram2_exmbist_setup(exmbist_param_s *param)
{
    /* cfg exmbist clock mode */
    ddrc_cfg_exmbist_clk_mode_u cfg_mbt_clk_mode = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_EXMBIST_CLK_MODE_REG)};
    cfg_mbt_clk_mode.bits.two_clk_mode = 0x1;
    writel(cfg_mbt_clk_mode.val, DDRC_TOP_REG_ADDR + DDRC_CFG_EXMBIST_CLK_MODE_REG);
    /* intr clear */
    ddrc_exmbist_rint_u mbt_rint = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_EXMBIST_RINT_REG)};
    mbt_rint.bits.exmbist_ueo_rint = 0x1;
    mbt_rint.bits.exmbist_ueu_rint = 0x1;
    writel(mbt_rint.val, DDRC_TOP_REG_ADDR + DDRC_EXMBIST_RINT_REG);
    ddrc_cfg_mbist_u ddrc_cfg_mbist = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_MBIST_REG)};
    ddrc_cfg_mbist.bits.mbist_rank = param->rank;
    ddrc_cfg_mbist.bits.mbist_lr = 0;
    writel(ddrc_cfg_mbist.val, DDRC_TOP_REG_ADDR + DDRC_CFG_MBIST_REG);
    /* mbist control cfg */
    ddrc_ctrl_mtest_u ddrc_ctrl_mtest = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG)};
    /* disable the back pressure of rdata_ready signal on exmbist */
    ddrc_ctrl_mtest.bits.exmbist_rdvalid_cross_chk = 0x0;
    ddrc_ctrl_mtest.bits.exmbist_ch_sync = 0x0;
    ddrc_ctrl_mtest.bits.exmbist_online_en = 0x0;
    /*
        col_shift :
        0x0: width of DMC / width of DDR = 4,  E.g. DDR4(256/64)
        0x1: width of DMC / width of DDR = 8,  E.g. DDR4/5(256/32)
        0x2: width of DMC / width of DDR = 16, E.g. DDR4(256/16)
    */
    ddrc_ctrl_mtest.bits.col_shift = 0x1;
    ddrc_ctrl_mtest.bits.broadcast_mode = 0x0;
    ddrc_ctrl_mtest.bits.dual_ch = 0x0;
    ddrc_ctrl_mtest.bits.mbist_mode = 0x1;
    ddrc_ctrl_mtest.bits.mbist_clk_on = 0x1;
    ddrc_ctrl_mtest.bits.mtest_start = 0x1;
    writel(ddrc_ctrl_mtest.val, DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG);
}

static void dram2_print_bist_error(u32 stg)
{
    u32 i;
    u32 err_info;
    u32 timeout = 100;
    char buf[128] = {0};
    UART_PRINTF(buf, sizeof(buf), "[DDR]bist failed stg%d\r\n", stg);
    do {
        if (timeout-- <= 0) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR]mbist check diag_fifo_last timeout\r\n");
            return;
        }
        dram2_exmbist_exec_cmd(MBT_CMD_GET_DIAG_ADDR, NULL, 0);
        err_info = readl(DDRC_TOP_REG_ADDR + DDRC_HIS_EXMBIST_DOUT_REG);
        UART_PRINTF(buf, sizeof(buf), "[DDR]diag addr(0x%x)\r\n", err_info);
        uart_early_puts(CONFIG_SYS_UART_NUM, "index \tactual_value \texp_value\r\n");

        for (i = 0; i < PATTERN_LEN; i++) {
            UART_PRINTF(buf, sizeof(buf), "%d ", i);
            dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_GET_DIAG_ACTUAL, i), NULL, 0);
            err_info = readl(DDRC_TOP_REG_ADDR + DDRC_HIS_EXMBIST_DOUT_REG);
            UART_PRINTF(buf, sizeof(buf), "\t0x%08x\r\n", err_info);
            dram2_exmbist_exec_cmd(CMD_SET_FORMAT1(MBT_CMD_GET_DIAG_EXP, i), NULL, 0);
            err_info = readl(DDRC_TOP_REG_ADDR + DDRC_HIS_EXMBIST_DOUT_REG);
            UART_PRINTF(buf, sizeof(buf), "\t0x%08x\r\n", err_info);
        }
        dram2_exmbist_exec_cmd(MBT_CMD_GET_FAIL_CNT, NULL, 0);
        err_info = readl(DDRC_TOP_REG_ADDR + DDRC_HIS_EXMBIST_DOUT_REG);
        UART_PRINTF(buf, sizeof(buf), "[DDR]error cnt(0x%08x)\r\n", err_info);
        dram2_exmbist_exec_cmd(MBT_CMD_DIAG_FIFO_ADVANCE, NULL, 0);
        udelay(1);
    } while (!GET_BIT(readl(DDRC_TOP_REG_ADDR + DDRC_HIS_EXMBIST_STATUS_REG), DIAG_FIFO_LAST));
}

s32 dram2_exmbist_check_result(int stg)
{
    u32 tmout = 10000000;
    char buf[128] = {0};
    int ret;

    while (--tmout > 0) {
        ddrc_his_exmbist_status_u exmbist_sts = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_HIS_EXMBIST_STATUS_REG)};
        if (exmbist_sts.bits.bist_done == 0x1) {
            break;
        }

        if (tmout == 0) {
            return -EINVAL;
        }

        udelay(1);
    }
    ddrc_his_exmbist_status_u exmbist_sts = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_HIS_EXMBIST_STATUS_REG)};
    if (!exmbist_sts.bits.bist_pass) {
        dram2_print_bist_error(stg);
        return -1;
    }

    if (exmbist_sts.bits.watchdog_error) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR]exmbist watchdog error!!!\r\n");
        return -1;
    }
    UART_PRINTF(buf, sizeof(buf), "[DDR]exmbist stage %d pass!!!\r\n", stg);

    return 0;
}

s32 exmbist_mbt_algo_top_12(u32 id)
{
    u32 ret;
    switch (id) {
        case EXMBIST_ALGO_RW:
            ret = dram2_mbt_algo_rw();
            break;
        case EXMBIST_ALGO_3STEP:
            ret = dram2_mbt_algo_3step();
            break;
        case EXMBIST_ALGO_PRBS:
            ret = dram2_mbt_algo_prbs();
            break;
        case EXMBIST_ALGO_SELF_CHK:
            ret = dram2_mbt_self_chk();
            break;
        case EXMBIST_ALGO_MARCH_IC:
            ret = dram2_mbt_algo_march_c();
            break;
        case EXMBIST_ALGO_MEMCLR:
            ret = dram2_mbist_memclr();
            break;
        case EXMBIST_ALGO_MSCAN:
            ret = dram2_mbt_algo_mscan();
            break;
        case EXMBIST_ALGO_ADDR_PRBS:
            ret = dram2_mbt_algo_addr_prbs();
            break;
        case EXMBIST_ALGO_DATA_PRBS:
            ret = dram2_mbt_algo_data_prbs();
            break;
        case EXMBIST_ALGO_RD:
            ret = dram2_mbt_algo_data_prbs();
            break;
        case EXMBIST_ALGO_MARCH_C:
            ret = dram2_mbt_algo_march_c();
            break;
        case EXMBIST_ALGO_MARCH_G:
            ret = dram2_mbt_algo_march_g();
            break;
        default:
            break;
    }
    return ret;
}

s32 exmbist_mbt_algo_others(u32 id)
{
    u32 ret;
    switch (id) {
        case EXMBIST_ALGO_BUTTERFLY:
            ret = dram2_mbt_algo_butterfly();
            break;
        case EXMBIST_ALGO_SURROUND:
            ret = dram2_mbt_algo_surround();
            break;
        case EXMBIST_ALGO_MARCH_RAW:
            ret = dram2_mbt_algo_march_raw();
            break;
        case EXMBIST_ALGO_MARCH_SL:
            ret = dram2_mbt_algo_march_sl();
            break;
        case EXMBIST_ALGO_MARCH_SS:
            ret = dram2_mbt_algo_march_ss();
            break;
        case EXMBIST_ALGO_MARCH_LA:
            ret = dram2_mbt_algo_march_la();
            break;
        case EXMBIST_ALGO_MARCH_U:
            ret = dram2_mbt_algo_march_u();
            break;
        case EXMBIST_ALGO_MARCH_LR:
            ret = dram2_mbt_algo_march_lr();
            break;
        case EXMBIST_ALGO_MARCH_SR:
            ret = dram2_mbt_algo_march_sr();
            break;
        case EXMBIST_ALGO_CHECKBOARD:
            ret = dram2_mbt_algo_checkboard();
            break;
        default:
            break;
    }
    return ret;
}

typedef s32 (*p_mbt_proc)(void);

s32 dram2_exmbist(exmbist_param_s *param)
{
	char buf[128] = {0};
    if (param->algo_id >= EXMBIST_ALGO_END) {
        return -1;
    }

    s32 ret = 0;
    dram2_exmbist_pre(param);
    dram2_exmbist_setup(param);
    dram2_exmbist_cfg(param);
    UART_PRINTF(buf, sizeof(buf), "Runnin param->algo_id = %d\r\n", param->algo_id);
    if (param->algo_id < EXMBIST_ALGO_BUTTERFLY) {
        ret = exmbist_mbt_algo_top_12(param->algo_id);
    } else if (param->algo_id < EXMBIST_ALGO_END) {
        ret = exmbist_mbt_algo_others(param->algo_id);
    }
    dram2_exmbist_post(param);
    return ret;
}

u32 get_mbt_max_addr(u32 bank, u32 row, u32 col, u32 itl_en)
{
    u32 col_shift = 0x1;
    u32 max_bank = BIT_(bank) - 0x1;
    u32 max_col = BIT_(col + 0x3 + col_shift) - 0x1; /* calc using true col bit */
    u32 max_row = BIT_(row) - 0x1;
    if (bdinfo_get_ddr_ecc()) {
        max_col = ((max_col >> 0x4) * 0xf - 0x1) >> (0x3 + col_shift);
    }

    if (itl_en) {
        max_bank = 0;
    }

    return ((max_row) << (bank + col)) | ((max_col) << (bank)) | (max_bank);
}

void ddrc2_exmbist_on(void)
{
    ddrc_ctrl_mtest_u ctrl_mtest = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG)};
    ctrl_mtest.bits.mbist_clk_on = 0x0;
    ctrl_mtest.bits.exmbist_online_en = 0x0;
    ctrl_mtest.bits.mbist_mode = 0x1;
    writel(ctrl_mtest.val, DDRC_TOP_REG_ADDR + DDRC_CTRL_MTEST_REG);
    writel(0x3, DDRC_TOP_REG_ADDR + DDRC_EXMBIST_RINT_REG);
}

u32 get_ddr_max_bank_bit(void)
{
    u32 tbl_bank_bit[DDR_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {0x3, 0x4},
        [DDR5] = {0x4, 0x5},
    };

    return tbl_bank_bit[bdinfo_get_ddr_type()][bdinfo_get_dram_width()];
}

u32 ddrc_data_field_clear(u32 rank)
{
    u32 ret = 0;

    exmbist_param_s param = {
        .bank_bits      = 0x5, /* cfg_bank_bits */
        .row_bits       = bdinfo_get_ddr_row_bit(), /* cfg_row_bits */
        .col_bits       = 0x6, /* cfg_col_bits */
        .addr_start     = 0x0,
        .intlv_mode     = get_ddr_max_bank_bit(),
        .intlv_bits     = get_ddr_max_bank_bit(),
        .is_interleave  = 0x1,
        .base_addr_step_en = 0x1,
        .base_addr_step = 0x1,
        .base_addr_step_type = 0x1,
        .is_memclr      = 0x1,
        .is_memclr_ecc  = 0x0,
        .rank = rank
    };

    param.addr_end = get_mbt_max_addr(param.bank_bits, param.row_bits, param.col_bits, param.is_interleave);
    param.algo_id = EXMBIST_ALGO_MARCH_IC;
    if (!dram2_exmbist(&param)) {
        ret |= BIT_(EXMBIST_ALGO_MARCH_IC);
    }

    g_ddr_exmbist_bitmap_data |= BIT_(EXMBIST_ALGO_MARCH_IC);
    writel(ret ? 0x1 : 0x0, DDR_RSV_MEM_BIST_RESULT);
    return ret;
}
