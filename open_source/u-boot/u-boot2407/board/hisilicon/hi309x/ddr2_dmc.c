// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC RASC module API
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
#include "ddr2_exmbist.h"
#include "ddr_addr_matrix.h"
#include "ddr/dmc_treg_c_union_define.h"
#include "ddr/dmc_treg_reg_offset.h"

#include "ddr2.h"
#include "ddr2_dmc.h"


void ddrc_fsp_op_cfg(void)
{
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CFG_FSP_OP_REG);
}

static void ddrc_dmc_sref_init(void)
{
    ddrc_cfg_sref_u cfg_sref = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_SREF_REG)};
    cfg_sref.bits.aref_force_srx = 0x0;
    cfg_sref.bits.sref_switch_mode = 0x1;
    cfg_sref.bits.sref_ch_sync = 0x0;
    cfg_sref.bits.aref_flush_en = 0x1;
    cfg_sref.bits.asref_aref_level = 0x0;
    cfg_sref.bits.sref_aref_level = 0x0;
    cfg_sref.bits.allow_csysreq = 0x1;
    cfg_sref.bits.sref_fix_r0 = 0x1;
    cfg_sref.bits.nop_togg_en = bdinfo_get_ddr_type() == DDR5 ? 0x1 : 0x0;
    cfg_sref.bits.csysack_lat = 0x5;
    cfg_sref.bits.sref_flush_en = 0x1;
    writel(cfg_sref.val, DDRC_DMC_REG_ADDR + DDRC_CFG_SREF_REG);
    ddrc_cfg_asref_u cfg_asref = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_ASREF_REG)};
    cfg_asref.bits.asref_prd = 0x28;
    cfg_asref.bits.asref_prd_mode = 0x0;
    writel(cfg_asref.val, DDRC_DMC_REG_ADDR + DDRC_CFG_ASREF_REG);
}

static void ddrc_dmc_aref_init(void)
{
    ddrc_cfg_aref0_u cfg_aref0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_AREF0_REG)};
    cfg_aref0.bits.aref_alarm_num = bdinfo_get_ddr_type() == DDR5 ? 0x9 : 0x11; /* DDR5 FGR */
    cfg_aref0.bits.syn_pstpnd_level = 0x0;
    cfg_aref0.bits.aref_comp_num = 0x1;
    cfg_aref0.bits.aref_comp = 0x1;
    cfg_aref0.bits.aref_rate = bdinfo_get_ddr_type() == DDR5 ? 0x4 : 0x3;
    writel(cfg_aref0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_AREF0_REG);
    ddrc_cfg_slp_u cfg_slp = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_SLP_REG)};
    cfg_slp.bits.syn_aref_req_exd = 0x4;
    writel(cfg_slp.val, DDRC_DMC_REG_ADDR + DDRC_CFG_SLP_REG);
    ddrc_cfg_ddrmode0_u ddrc_cfg_ddrmode0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG)};
    ddrc_cfg_ddrmode0.bits.aref_rate_mode = bdinfo_get_ddr_type() == DDR5 ? 0x1 : 0x0;
    writel(ddrc_cfg_ddrmode0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG);
    cfg_aref0.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_AREF0_REG);
    cfg_aref0.bits.pstpnd_level = 0x6;
    writel(cfg_aref0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_AREF0_REG);
}

static void ddrc_dmc_func_init(void)
{
    writel(0x0,  DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC1_REG);
    ddrc_cfg_workmode_func0_u cfg_workmode_func0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC0_REG)};
    cfg_workmode_func0.bits.aref_en = bdinfo_get_ddr_rank() == DDR_2RANK ? 0x3 : 0x1;
    cfg_workmode_func0.bits.zqc_en = 0x0;
    cfg_workmode_func0.bits.rh_en = 0x0;
    cfg_workmode_func0.bits.srpd_bhs_en = 0x0;
    cfg_workmode_func0.bits.pd_bhs_en = 0x0;
    writel(cfg_workmode_func0.val,     DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC0_REG);
    ddrc_cfg_workmode_func1_u cfg_workmode_func1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC1_REG)};
    cfg_workmode_func1.bits.osc_i_en = 0x0;
    cfg_workmode_func1.bits.osc_o_en = 0x0;
    cfg_workmode_func1.bits.dummy_rd_en = 0x0;
    cfg_workmode_func1.bits.tmon_en = 0x0;
    writel(cfg_workmode_func1.val,     DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC1_REG);
    ddrc_cfg_workmode_func2_u cfg_workmode_func2 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG)};
    cfg_workmode_func2.bits.auto_ecs_mode = 0x0;
    cfg_workmode_func2.bits.asref_en = 0x0;
    cfg_workmode_func2.bits.zq_master = 0x0;
    cfg_workmode_func2.bits.fast_pdx_en = 0x0;
    cfg_workmode_func2.bits.fast_pd_en = 0x0;
    cfg_workmode_func2.bits.pdx_opt_en = 0x0;
    cfg_workmode_func2.bits.lp_en = 0x0;
    cfg_workmode_func2.bits.slp_en = 0x0;
    cfg_workmode_func2.bits.dst_ref_en = 0x0;
    cfg_workmode_func2.bits.fg_ref_en = 0x0;
    writel(cfg_workmode_func2.val,     DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG);
    ddrc_cfg_workmode_func3_u cfg_workmode_func3 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC3_REG)};
    cfg_workmode_func3.bits.pdx_clkoff_opt = 0x0;
    cfg_workmode_func3.bits.pd_en = 0x0;
    cfg_workmode_func3.bits.pd_exit_opt = 0x0;
    cfg_workmode_func3.bits.syn_aref_en = 0x0;
    cfg_workmode_func3.bits.pd_adpt_en = 0x0;
    writel(cfg_workmode_func3.val,     DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC3_REG);
}

static void ddrc_trfc_cfg(ddr_freq_e freq)
{
    u32 g_tbl_trfc_ab[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END] = {
        [DDR4] = {160, 260, 350, 550, INVALID_DATA, INVALID_DATA},
        [DDR5] = {INVALID_DATA, INVALID_DATA, 130, 160, 220, 220}
    };

    u32 g_tbl_trfc_pb[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END] = {
        [DDR4] = {0},
        [DDR5] = {INVALID_DATA, INVALID_DATA, 115, 130, 190, 190}
    };

    u32 g_tbl_freq[DDR_FREQ_END] = {
        4000, 3600, 3200, 2933, 2666,
        2400, 2133, 1866, 1600
    };

    ddrc_cfg_timing4_u timing4 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_TIMING4_REG)};
    u32 ddr_type = bdinfo_get_ddr_type();
    u32 single_dram_volume = bdinfo_get_single_dram_size();
    timing4.bits.trfc_ab = g_tbl_trfc_ab[ddr_type][single_dram_volume] * g_tbl_freq[freq] / 2000; /* 2000:mhz to nck */
    timing4.bits.trfc_pb = g_tbl_trfc_pb[ddr_type][single_dram_volume] * g_tbl_freq[freq] / 2000; /* 2000:mhz to nck */
    writel(timing4.val, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CFG_TIMING4_REG));
}

static void ddrc_tim_wck_cfg(void)
{
    u32 i;
    /* tim osc */
    for (i = 0; i < DMC_TIMING_OSC_REG_NUM; i++) {
        writel(0x0, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CFG_TIM_OSC0_REG + i * REG_OFFSET));
    }

    for (i = 0; i < DMC_OSC_REG_NUM; i++) {
        writel(0x0, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CFG_OSC0_REG + i * REG_OFFSET));
    }

    /* tim bak */
    for (i = 0; i < DMC_TIMING_BAK_REG_NUM; i++) {
        if (i == BAK8) {
            u32 bak8_timing = bdinfo_get_ddr_type() == DDR5 ? 0x130f0910 : 0x100a020b;
            writel(bak8_timing, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CFG_TIM_BAK0_REG + i * REG_OFFSET));
        } else {
            writel(0x0, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CFG_TIM_BAK0_REG + i * REG_OFFSET));
        }
    }
    ddrc_fsp_op_cfg();
    /* wck bak */
    for (i = 0; i < DMC_TIMING_WCK_BAK_REG_NUM; i++) {
        writel(0x0, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CFG_WCK_BAK0_REG + i * REG_OFFSET));
    }
}

static void ddrc_dmc_timing_init(ddr_freq_e freq)
{
    u32 i;
    u32 timing_param_ddr4[DDR_FREQ_END][DMC_TIMING_REG_NUM] = {
        [DDR_FREQ_3200_MBPS] = DDR4_3200_PARAMS,
        [DDR_FREQ_2666_MBPS] = DDR4_2666_PARAMS,
        [DDR_FREQ_2400_MBPS] = DDR4_2400_PARAMS,
        [DDR_FREQ_2133_MBPS] = DDR4_2133_PARAMS,
        [DDR_FREQ_1600_MBPS] = DDR4_1600_PARAMS,
    };

    u32 timing_param_ddr5[DDR_FREQ_END][DMC_TIMING_REG_NUM] = {
        [DDR_FREQ_3600_MBPS] = DDR5_3600_PARAMS,
        [DDR_FREQ_3200_MBPS] = {0x00808034, bdinfo_get_dram_width() == DDR_X16 ? 0x02801c1c : 0x02001c1c,
                                0x00700e02, 0x00000c30, 0x3b068000, 0x00003008, 0x00343434, 0x00000014,
                                0x08000a00, 0x10002000, 0x001a3030, 0x001c0c0c, 0x20002000, 0x1200060a,
                                0x040d0618, 0x10404400, 0x001a0300, 0x001f0c0c, 0x000003ff, 0x00171708,
                                0x00320000, 0x00000000, 0x0020228f, 0x0a060808, 0x0c0c0c0c, 0x220405c3
                                },
    };

    ddrc_cfg_remap_mode_u cfg_remap_mode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_REMAP_MODE_REG)};
    cfg_remap_mode.bits.timing_sel = 0x1;
    writel(cfg_remap_mode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_REMAP_MODE_REG);
    for (i = 0; i < DMC_TIMING_REG_NUM; i++) {
        u32 timing = bdinfo_get_ddr_type() == DDR4 ? timing_param_ddr4[freq][i] : timing_param_ddr5[freq][i];
        writel(timing, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CFG_TIMING0_REG + i * REG_OFFSET));
    }
    ddrc_trfc_cfg(freq);
    ddrc_tim_wck_cfg();
    /* ddr5 protocol */
    writel(0x1ffe, DDRC_DMC_REG_ADDR + DDRC_CFG_DDR5_TMP_REG);
}

void ddrc_pd_switch(bool en)
{
    ddrc_cfg_workmode_func3_u cfg_workmode_func3 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC3_REG)};
    /* set all rank[15:8] to enter(set_bit)/exit(clr_bit) powerdown mode */
    cfg_workmode_func3.bits.pd_en = en ? 0xff : 0x0;
    writel(cfg_workmode_func3.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC3_REG);
}

static void ddrc_dmc_mode_cfg_init(void)
{
    /* 步骤1 */
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_workmode.bits.rdata_intlv_mode = 0x0;
    ddrc_cfg_workmode.bits.addr_mode = 0x1;
    ddrc_cfg_workmode.bits.ap_wcmd_disable = bdinfo_get_ddr_type() == DDR5 ? 0x1 : 0x0;
    ddrc_cfg_workmode.bits.soft_idcmp_en = 0x1;
    ddrc_cfg_workmode.bits.save_pre_en = 0x1;
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
    /* 步骤2 */
    ddrc_cfg_workmode1_u ddrc_cfg_workmode1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG)};
    ddrc_cfg_workmode1.bits.ddrx_3ds_en = 0x0;
    ddrc_cfg_workmode1.bits.byte_en = 0x3;
    ddrc_cfg_workmode1.bits.allow_cmdin = 0x1;
    writel(ddrc_cfg_workmode1.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG);
    /* 步骤3 */
    ddrc_cfg_ddrmode0_u ddrc_cfg_ddrmode0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG)};
    ddrc_cfg_ddrmode0.bits.ddr4_tdm = 0x0;
    ddrc_cfg_ddrmode0.bits.wmsk_mode = bdinfo_get_ddr_type() == DDR5 ? 0x3 : 0x0;
    ddrc_cfg_ddrmode0.bits.ddr5_2n_mode = bdinfo_get_ddr_type() == DDR5 ? 0x1 : 0x0;
    ddrc_cfg_ddrmode0.bits.rank_mirr = 0x0;
    ddrc_cfg_ddrmode0.bits.mem_width = 0x1;
    ddrc_cfg_ddrmode0.bits.dram_type = bdinfo_get_ddr_type() == DDR5 ? 0x5 : 0x4;
    ddrc_cfg_ddrmode0.bits.cmd_row_order = bdinfo_get_ddr_ecc() ? 0x1 : 0x0;
    ddrc_cfg_ddrmode0.bits.wdata_intv_en = 0x0;
    writel(ddrc_cfg_ddrmode0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG);
    /* 步骤4 */
    ddrc_cfg_workmode_p_u cfg_workmode_p = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_P_REG)};
    cfg_workmode_p.bits.lc_gate_cnt = 0x0;
    cfg_workmode_p.bits.lc_gate_cnt_en = 0x0;
    cfg_workmode_p.bits.wdata_phy_gate_en = 0x0;
    cfg_workmode_p.bits.ac_phy_gate_en = 0x0;
    cfg_workmode_p.bits.dfi_gate_en = 0x0;
    cfg_workmode_p.bits.soft_ram_ds = 0x0;
    cfg_workmode_p.bits.soft_ram_sd = 0x0;
    cfg_workmode_p.bits.ram_pd_en = 0x0;
    writel(cfg_workmode_p.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_P_REG);
    /* 步骤5 */
    ddrc_cfg_ddrvmode_u ddrc_cfg_ddrvmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DDRVMODE_REG)};
    ddrc_cfg_ddrvmode.bits.bg_mode = 0x1;
    ddrc_cfg_ddrvmode.bits.clk_ratio = 0x1;
    ddrc_cfg_ddrvmode.bits.brstlen = bdinfo_get_ddr_type() == DDR5 ? 0x2 : 0x1;
    ddrc_cfg_ddrvmode.bits.rd_otf_en = 0x0;
    ddrc_cfg_ddrvmode.bits.wr_otf_en = 0x0;
    writel(ddrc_cfg_ddrvmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRVMODE_REG);
}

void ddrc_sref_switch(bool en)
{
    ddrc_cfg_workmode_func2_u cfg_workmode_func2 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG)};
    /* set all rank[23:16] to enter(set_bit)/exit(clr_bit) self-refresh mode */
    cfg_workmode_func2.bits.asref_en = en ? 0xFF : 0x0;
    writel(cfg_workmode_func2.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG);
}

void ddrc_dmc_rst(void)
{
    ddrc_ctrl_ddrrst_u ddrrst = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CTRL_DDRRST_REG)};
    ddrrst.bits.ddr_rst_n = 0x1;
    writel(ddrrst.val, DDRC_DMC_REG_ADDR + DDRC_CTRL_DDRRST_REG);
}

s32 ddrc_pd_exit(void)
{
    u32 rank_number = bdinfo_get_ddr_rank() == DDR_1RANK ? 0x1 : 0x2;
    s32 tmout = 1000000; /* 1s */
    /* 步骤1 */
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC3_REG);

    /* 步骤2 */
    while (--tmout > 0) {
        ddrc_curr_func0_u func0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CURR_FUNC0_REG)};
        if (GET_BITS(func0.val, 0x12, rank_number) == 0) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "ddrc pd exit success\r\n");
            break;
        }
        udelay(1);
    }

    if (tmout <= 0) {
        return -EINVAL;
    }

    /* 步骤3 */
    ddrc_ctrl_sref_u sref = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CTRL_SREF_REG)};
    sref.bits.sref_done = 0x1;
    sref.bits.sref_req = 0x0;
    writel(sref.val, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CTRL_SREF_REG));

    return 0;
}

s32 ddrc_sref_exit(void)
{
    /* 1000000: 1s */
    s32 tmout = 1000000;
    u32 rank_number = bdinfo_get_ddr_rank() == DDR_1RANK ? 0x1 : 0x2;
    ddrc_cfg_sref_u cfg_sref = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_SREF_REG)};
    cfg_sref.bits.sref_fix_r0 = 0x1;
    cfg_sref.bits.nop_togg_en = bdinfo_get_ddr_type() == DDR5 ? 0x1 : 0x0;
    writel(cfg_sref.val, DDRC_DMC_REG_ADDR + DDRC_CFG_SREF_REG);

    ddrc_ctrl_sref_u sref = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CTRL_SREF_REG)};
    sref.bits.soft_srx_req = 0x1;
    writel(sref.val, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CTRL_SREF_REG));
    ddrc_cfg_workmode_func3_u cfg_workmode_func3 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC3_REG)};
    cfg_workmode_func3.bits.pd_en = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xfc : 0xfe;
    writel(cfg_workmode_func3.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC3_REG);
    while (--tmout > 0) {
        sref.val = readl(DDRC_DMC_REG_ADDR + DDRC_CTRL_SREF_REG);
        if (sref.bits.soft_srx_req == 0) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "ddrc sref check soft_srx_req success\r\n");
            break;
        }
        udelay(1);
    }

    if (tmout <= 0) {
        return -EINVAL;
    }
    /* 1000000 1s */
    tmout = 1000000;
    sref.val = readl(DDRC_DMC_REG_ADDR + DDRC_CTRL_SREF_REG);
    sref.bits.sref_done = 0x1;
    sref.bits.sref_req = 0x0;
    writel(sref.val, (uintptr_t)(DDRC_DMC_REG_ADDR + DDRC_CTRL_SREF_REG));
    while (--tmout > 0) {
        ddrc_curr_func1_u func1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CURR_FUNC1_REG)};
        if (GET_BITS(func1.val, 0x18, rank_number) == 0) {
            uart_early_puts(CONFIG_SYS_UART_NUM, "ddrc sref check in_asref success\r\n");
            break;
        }
        udelay(1);
    }

    if (tmout <= 0) {
        return -EINVAL;
    }

    return 0;
}

static void calc_dfi_timing(ddr_freq_e freq, dfi_timing_s *dfi)
{
    dfi->ac_pipe_num = 0;
    dfi->tim_rodt = bdinfo_get_ddr_type() == DDR5 ? 0x0 : 0x2;
    dfi->tim_rdcs = bdinfo_get_ddr_type() == DDR5 ? 0x0 : 0x2;
    dfi->tim_wdcs = bdinfo_get_ddr_type() == DDR5 ? 0x0 : 0x4;

    dfi->tim_wden = GET_BITS(readl(DDRPHY_REG_ADDR + 0x14a4), 0x8, 0x6);
    if (bdinfo_get_ddr_type() == DDR5) {
        dfi->tim_wden += 0x3; /* add this only in ddr5 2n mode */
    }
    dfi->tim_wdda = dfi->tim_wden - 0xc + GET_BITS(readl(DDRPHY_REG_ADDR + DPCP_TIMER0_REG), 0x10, 0x6);
    dfi->tim_rden = GET_BITS(readl(DDRPHY_REG_ADDR + DPCP_TIMER1_REG), 0x0, 0x6) - 0x2;
    if (bdinfo_get_ddr_type() == DDR5) {
        dfi->tim_rden += 0x3; /* add this only in ddr5 2n mode */
    }
}

static void ddrc_dfi_timing_cfg_proc(ddr_freq_e freq)
{
    dfi_timing_s dfi = {0};
    ddrc_cfg_phy_dly_u phy_dly = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PHY_DLY_REG)};
    ddrc_cfg_dfi_lat5_u dfi_lat5 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DFI_LAT5_REG)};
    ddrc_cfg_dfi_lat6_u dfi_lat6 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DFI_LAT6_REG)};
    calc_dfi_timing(freq, &dfi);
    phy_dly.bits.ac_pipe_num = dfi.ac_pipe_num;
    writel(phy_dly.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PHY_DLY_REG);
    phy_dly.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PHY_DLY_REG);
    phy_dly.bits.ddr5_bl32_rden_ext = 0x1;
    phy_dly.bits.cmd_wait_wdata_lat = 0x3;
    dfi_lat5.bits.phyif_tim_rodt = dfi.tim_rodt;
    dfi_lat5.bits.phyif_tim_wden = dfi.tim_wden;
    dfi_lat6.bits.phyif_tim_wdcs = dfi.tim_wdcs;
    dfi_lat6.bits.phyif_tim_wdda = dfi.tim_wdda;
    dfi_lat6.bits.phyif_tim_rden = dfi.tim_rden;
    dfi_lat6.bits.phyif_tim_rdcs = dfi.tim_rdcs;
    writel(phy_dly.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PHY_DLY_REG);
    writel(dfi_lat5.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DFI_LAT5_REG);
    writel(dfi_lat6.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DFI_LAT6_REG);
}

static void ddrc_dfi_cfg(ddr_freq_e freq)
{
    ddrc_dfi_timing_cfg_proc(freq);
    ddrc_cfg_dfi_clkgt_u cfg_dfi_clkgt = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DFI_CLKGT_REG)};
    cfg_dfi_clkgt.bits.rdly_clkgt = 0xff;
    cfg_dfi_clkgt.bits.wdly_clkgt = 0x7f;
    cfg_dfi_clkgt.bits.wendly_clkgt = 0x7f;
    writel(cfg_dfi_clkgt.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DFI_CLKGT_REG);
}

static void ddrc_dmc_pd_init(void)
{
    ddrc_cfg_pd_u cfg_pd = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PD_REG)};
    cfg_pd.bits.pd_odt_ddr5 = bdinfo_get_ddr_type() == DDR5 ? 0xff : 0x0;
    cfg_pd.bits.t_clk_cke = 0x0;
    cfg_pd.bits.pd_prd = 0x100;
    cfg_pd.bits.pd_cc = 0x0;
    writel(cfg_pd.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PD_REG);
    ddrc_cfg_workmode_func2_u cfg_workmode_func2 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG)};
    cfg_workmode_func2.bits.fast_pdx_en = 0x0;
    cfg_workmode_func2.bits.pdx_opt_en = 0x0;
    cfg_workmode_func2.bits.fast_pd_en = 0x1;
    writel(cfg_workmode_func2.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG);
}

static void ddrc_dmc_rank_disable(void)
{
    ddrc_cfg_workmode_func2_u cfg_workmode_func2 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG)};
    cfg_workmode_func2.bits.rank_disable = bdinfo_get_ddr_rank() == DDR_2RANK ? 0xfc : 0xfe;
    writel(cfg_workmode_func2.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_FUNC2_REG);
    ddrc_cfg_dimm_u cfg_dimm = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DIMM_REG)};
    cfg_dimm.bits.cke_share_map = 0x0;
    writel(cfg_dimm.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DIMM_REG);
}

static void ddrc_perf_group(void)
{
    /* Group功能 */
    writel(0x40, DDRC_DMC_REG_ADDR + DDRC_CFG_DMCLVL_REG);
    ddrc_cfg_group0_u cfg_group0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP0_REG)};
    ddrc_cfg_group1_u cfg_group1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP1_REG)};
    ddrc_cfg_group2_u cfg_group2 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP2_REG)};
    ddrc_cfg_group3_u cfg_group3 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP3_REG)};
    ddrc_cfg_hardware_rhit_u rhit = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_HARDWARE_RHIT_REG)};
    cfg_group0.bits.serial_rlevell = 0x10;
    cfg_group0.bits.grp_break_rhit = 0x1;
    cfg_group0.bits.grp_rw_en = 0x1;
    cfg_group0.bits.rlevel_r2w = 0x8;
    cfg_group0.bits.alevel_w2r = 0x5;
    cfg_group1.bits.serial_rlevelh = 0x40;
    cfg_group1.bits.switch_level = 0x0;
    cfg_group1.bits.exgrp_level = 0x2;
    cfg_group1.bits.engrp_level = 0x4;
    cfg_group2.bits.cmd_wlevelh = 0x20;
    cfg_group2.bits.cmd_wlevell = 0x10;
    cfg_group2.bits.serial_wlevelh = 0x20;
    cfg_group2.bits.serial_wlevell = 0x4;
    cfg_group3.bits.cmd_rlevelh = 0x9;
    cfg_group3.bits.cmd_rlevell = 0x4;
    cfg_group3.bits.rcmd_rank_switch = 0x1c;
    cfg_group3.bits.rcmd_rank_switch_en = 0x0;
    rhit.bits.rhit_act_cmd_num = 0x0;
    rhit.bits.rhit_rw_cmd_num = 0x0;
    rhit.bits.hardware_rhit_en = 0x0;
    writel(cfg_group0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP0_REG);
    writel(cfg_group1.val, DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP1_REG);
    writel(cfg_group2.val, DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP2_REG);
    writel(cfg_group3.val, DDRC_DMC_REG_ADDR + DDRC_CFG_GROUP3_REG);
    writel(rhit.val, DDRC_DMC_REG_ADDR + DDRC_CFG_HARDWARE_RHIT_REG);
}

static void ddrc_perf_adapt_page(void)
{
    /* adapt page */
    ddrc_cfg_page0_u ddrc_cfg_page0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE0_REG)};
    ddrc_cfg_page0.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE0_REG);
    ddrc_cfg_page0.bits.page_win_mode = 0x0;
    ddrc_cfg_page0.bits.page_win_size = 0x3;
    ddrc_cfg_page0.bits.page_opc_th = 0x2;
    ddrc_cfg_page0.bits.page_ppc_th = 0x1;
    writel(ddrc_cfg_page0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE0_REG);
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_workmode.bits.apre_en = 0x0;
    ddrc_cfg_workmode.bits.page_adpt_en = 0x1;
    ddrc_cfg_workmode.bits.page_timeout_en = 0x1;
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
    ddrc_cfg_page1_u ddrc_cfg_page1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE1_REG)};
    ddrc_cfg_page1.bits.openpage_time = 0x7;
    writel(ddrc_cfg_page1.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE1_REG);
}

static void ddrc_perf_page_comm_init(void)
{
    /* 公共配置 步骤1 */
    ddrc_cfg_page0_u ddrc_cfg_page0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE0_REG)};
    ddrc_cfg_page0.bits.tbl_pd_act_en = 0x1;
    ddrc_cfg_page0.bits.tbl_pd_pre_en = 0x1;
    ddrc_cfg_page0.bits.tbl_recyc = 0x1;
    writel(ddrc_cfg_page0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PAGE0_REG);
    /* 步骤2 */
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_workmode.bits.enhan_ap_en = 0x1;
    ddrc_cfg_workmode.bits.grp_ap_en = bdinfo_get_dram_width() == DDR_X16 ? 0x1 : 0x0;
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
}

static void ddrc_perf_qos_tmout_comm_init(void)
{
    ddrc_cfg_timeout0_u ddrc_cfg_tmout = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_TIMEOUT0_REG)};
    ddrc_cfg_qos_u cfg_qos = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_QOS_REG)};
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_tmout.bits.green_path_dis = bdinfo_get_ddr_ecc() ? 0x1 : 0x0;
    ddrc_cfg_tmout.bits.tout_level = 0x3f;
    ddrc_cfg_tmout.bits.tout_level_en = 0x0;
    ddrc_cfg_tmout.bits.tout_less_pri = 0x0;
    ddrc_cfg_tmout.bits.tout_dis = 0x0;
    cfg_qos.bits.cmd_rt_type = 0x0;
    cfg_qos.bits.cmd_rt_en = 0x0;
    cfg_qos.bits.adpt_zoom = 0xf;
    ddrc_cfg_workmode.bits.priadpt_en = 0x1;
    writel(cfg_qos.val, DDRC_DMC_REG_ADDR + DDRC_CFG_QOS_REG);
    writel(ddrc_cfg_tmout.val, DDRC_DMC_REG_ADDR + DDRC_CFG_TIMEOUT0_REG);
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
}

static void ddrc_perf_dmc_qos_mid_mpam_cfg(void)
{
    ddrc_to_adpt_mux_u adpt_mux = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_TO_ADPT_MUX_REG)};
    adpt_mux.bits.timeout_dir_sel = 0x1;
    adpt_mux.bits.adpt_dir_sel = 0x1;
    adpt_mux.bits.qos_mpam_mux = 0x1;
    writel(adpt_mux.val, DDRC_DMC_REG_ADDR + DDRC_TO_ADPT_MUX_REG);
    ddrc_cfg_pri_u cfg_pri = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG)};
    cfg_pri.bits.type_sel = 0x0;
    writel(cfg_pri.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG);
    for (u32 i = 0; i < 0x10; i++) {
        ddrc_cfg_to_adpt_u cfg_to_adpt = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_TO_ADPT_REG)};
        cfg_pri.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG);
        cfg_pri.bits.pri_sel = i;
        cfg_to_adpt.bits.timeout_pri = 0x4;
        cfg_to_adpt.bits.adpt_pri = 0x1;
        writel(cfg_pri.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG);
        writel(cfg_to_adpt.val, DDRC_DMC_REG_ADDR + DDRC_CFG_TO_ADPT_REG);
    }
    cfg_pri.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG);
    cfg_pri.bits.type_sel = 0x1;
    writel(cfg_pri.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG);
    for (u32 i = 0; i < 0x10; i++) {
        ddrc_cfg_to_adpt_u cfg_to_adpt = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_TO_ADPT_REG)};
        cfg_pri.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG);
        cfg_pri.bits.pri_sel = i;
        cfg_to_adpt.bits.timeout_pri = 0x28;
        cfg_to_adpt.bits.adpt_pri = 0x8;
        writel(cfg_pri.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PRI_REG);
        writel(cfg_to_adpt.val, DDRC_DMC_REG_ADDR + DDRC_CFG_TO_ADPT_REG);
    }
}

static void ddrc_perf_qos_tmout(void)
{
    ddrc_perf_qos_tmout_comm_init();
    ddrc_perf_dmc_qos_mid_mpam_cfg();
}

static void ddrc_perf_active_bypass(void)
{
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_workmode.bits.byp_act_en = 0x1;
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
}

static void ddrc_perf_pre_active(void)
{
    ddrc_cfg_topmode_u cfg_topmode = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG)};
    cfg_topmode.bits.preact_en = 0x1;
    cfg_topmode.bits.rcmd_pact_en = 0x1;
    writel(cfg_topmode.val, DDRC_TOP_REG_ADDR + DDRC_CFG_TOPMODE_REG);
    ddrc_cfg_workmode1_u ddrc_cfg_workmode1 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG)};
    ddrc_cfg_workmode1.bits.tact_en = 0x1;
    ddrc_cfg_workmode1.bits.tact_opcode = 0x6;
    ddrc_cfg_workmode1.bits.tact_level = 0x0;
    ddrc_cfg_workmode1.bits.bypass_act_opt = 0x0;
    writel(ddrc_cfg_workmode1.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE1_REG);
}

static void ddrc_perf_interleave(void)
{
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_workmode.bits.wr_intlv_en = 0x1;
    ddrc_cfg_workmode.bits.rd_intlv_en = 0x1;
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
}

static void ddrc_perf_push(void)
{
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_workmode.bits.mid_push_en = 0x0;
    ddrc_cfg_workmode.bits.addr_push_en = 0x0;
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
}

static void ddrc_perf_init(void)
{
    uart_early_puts(CONFIG_SYS_UART_NUM, "DMC PERF CFG START\r\n");
    ddrc_perf_page_comm_init();
    ddrc_perf_adapt_page();
    ddrc_perf_group();
    ddrc_perf_qos_tmout();
    ddrc_perf_active_bypass();
    ddrc_perf_pre_active();
    ddrc_perf_interleave();
    ddrc_perf_push();
    uart_early_puts(CONFIG_SYS_UART_NUM, "DMC PERF CFG END\r\n");
}

static void ddrc_dmc_dimm_cfg_init(void)
{
    ddrc_cfg_dimm_u cfg_dimm = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DIMM_REG)};
    cfg_dimm.bits.rcd_sdr_mode = 0x0;
    writel(cfg_dimm.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DIMM_REG);
}

static void ddrc_cfg_cs_init(ddr_freq_e freq)
{
    u32 alt_cs_msk_time[] = {
        [DDR_FREQ_3200_MBPS] = 192,
        [DDR_FREQ_2933_MBPS] = 176,
        [DDR_FREQ_2666_MBPS] = 160,
        [DDR_FREQ_2400_MBPS] = 144,
        [DDR_FREQ_2133_MBPS] = 128,
        [DDR_FREQ_1866_MBPS] = 112,
        [DDR_FREQ_1600_MBPS] = 96,
    };
    writel(bdinfo_get_ddr_type() == DDR5 ? 0 : alt_cs_msk_time[freq], DDRC_DMC_REG_ADDR + DDRC_CFG_CS_REG);
}

static void ddrc_phy_update_init(void)
{
    ddrc_cfg_phyupd_u phyupd = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PHYUPD_REG)};
    phyupd.bits.phyup_insref = 0x0;
    phyupd.bits.phy_upden = 0x0;
    phyupd.bits.phyupd_n_pre = 0x1;
    phyupd.bits.phyupd_n_pre_type = 0x1;
    phyupd.bits.phyupd_do_sfc = 0x0;
    writel(phyupd.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PHYUPD_REG);
    ddrc_cfg_aref0_u cfg_aref0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_AREF0_REG)};
    cfg_aref0.bits.phyupd_level = 0x0;
    writel(cfg_aref0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_AREF0_REG);
}

static void ddrc_rank_volume_cfg_init(void)
{
    ddrc_cfg_rnkvol_u rnkvol = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_RNKVOL_0_REG)};
    u32 mem_bank[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x1, 0x2},
                  [DDR_8GBIT]  = {0x1, 0x2},
                  [DDR_4GBIT]  = {0x1, 0x2}},
        [DDR5] = {[DDR_16GBIT] = {0x3, 0x2},
                  [DDR_8GBIT]  = {0x2, 0x1}},
    };

    u32 mem_row[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x6, 0x6},
                  [DDR_8GBIT]  = {0x5, 0x5},
                  [DDR_4GBIT]  = {0x4, 0x4}},
        [DDR5] = {[DDR_16GBIT] = {0x5, 0x5},
                  [DDR_8GBIT]  = {0x5, 0x5}},
    };

    u32 mem_bg[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x1, 0x2},
                  [DDR_8GBIT]  = {0x1, 0x2},
                  [DDR_4GBIT]  = {0x1, 0x2}},
        [DDR5] = {[DDR_16GBIT] = {0x2, 0x3},
                  [DDR_8GBIT]  = {0x2, 0x3},
                 },
    };
    rnkvol.bits.rank = bdinfo_get_ddr_rank();
    rnkvol.bits.lg_rank = 0x0;
    rnkvol.bits.mem_bankgroup = mem_bg[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    rnkvol.bits.mem_bank = mem_bank[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    rnkvol.bits.mem_row = mem_row[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    rnkvol.bits.mem_col = 0x2;
    writel(rnkvol.val, DDRC_DMC_REG_ADDR + DDRC_CFG_RNKVOL_0_REG);
}

static void ddrc_pbr_init(void)
{
    /* 步骤1 */
    ddrc_cfg_pbr_u pbr = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_PBR_REG)};
    pbr.bits.sbr_max_rank_num = bdinfo_get_ddr_rank();
    pbr.bits.sbr_bank_num = bdinfo_get_single_dram_size() == DDR_8GBIT ? 0x1 : 0x3;
    pbr.bits.sbr_faw_constr = 0x1;
    pbr.bits.sbr_req_mode = 0x1;
    pbr.bits.sbr_sbpre_en = 0x1;
    pbr.bits.sbr_frcst_num = 0x14;
    pbr.bits.sbr_weight_mode = 0x2;
    pbr.bits.sbr_idle_en = 0x1;
    pbr.bits.sbr_gap_cnt = 0x61;
    pbr.bits.sbr_rw_hold_gap = 0x5;
    writel(pbr.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PBR_REG);
    /* 步骤2 */
    ddrc_cfg_workmode_u ddrc_cfg_workmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG)};
    ddrc_cfg_workmode.bits.pbr_en = 0x1;
    writel(ddrc_cfg_workmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WORKMODE_REG);
}

void ddrc_dmc_init(ddr_freq_e freq)
{
    /* 步骤1 */
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CFG_TMON_RINT_MUX_REG);
    /* 步骤2 cfg cs */
    ddrc_cfg_cs_init(freq);
    /* 步骤4 sref功能 */
    ddrc_dmc_sref_init();
    /* 步骤5 powerdown */
    ddrc_dmc_pd_init();
    /* 步骤6 aref */
    ddrc_dmc_aref_init();
    /* 步骤7 pbr */
    if (bdinfo_get_ddr_type() == DDR5) {
        ddrc_pbr_init();
    }
    /* 步骤12 phy update */
    ddrc_phy_update_init();
    /* 步骤15 MODE初始化 */
    ddrc_dmc_mode_cfg_init();
    /* 步骤16 rank volume cfg */
    ddrc_rank_volume_cfg_init();
    /* 步骤17 DIMM 器件 connect with dimm workmode cfg */
    ddrc_dmc_dimm_cfg_init();
    /* 步骤18 DDRC_CFG_OFREQ = 0 */
    ddrc_cfg_ofreq_u cfg_ofreq = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_OFREQ_REG)};
    cfg_ofreq.bits.ofreq_tick_on = 0x0;
    writel(cfg_ofreq.val, DDRC_DMC_REG_ADDR + DDRC_CFG_OFREQ_REG);
    /* 步骤19 不使能GBUF 配置为0x40 */
    writel(0x40, DDRC_DMC_REG_ADDR + DDRC_CFG_DMCLVL_REG);
    /* 步骤20 perf */
    ddrc_perf_init();
    /* 步骤21 cmd 2T */
    ddrc_cfg_cmd2t_u ddrc_cfg_cmd2t = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_CMD2T_REG)};
    ddrc_cfg_cmd2t.bits.cmd_2t_en = bdinfo_get_ddr_type() == DDR5 ? 0x0 : 0x1;
    ddrc_cfg_cmd2t.bits.cs_2t_pos = bdinfo_get_ddr_type() == DDR5 ? 0x0 : 0x1;
    writel(ddrc_cfg_cmd2t.val, DDRC_DMC_REG_ADDR + DDRC_CFG_CMD2T_REG);
    /* 步骤22 phy dly */
    ddrc_dfi_cfg(freq);
    ddrc_cfg_odt_en_u cfg_odt_en = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_ODT_EN_0_REG)};
    cfg_odt_en.bits.rodt = 0x0;
    cfg_odt_en.bits.wodt = 0x0;
    writel(cfg_odt_en.val, DDRC_DMC_REG_ADDR + DDRC_CFG_ODT_EN_0_REG);
    /* 步骤24 不使能CRC twodt_ext = 2 trodt_ext = 2 */
    ddrc_cfg_odt_u cfg_odt = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_ODT_REG)};
    cfg_odt.bits.trodt_ext = 0x2;
    cfg_odt.bits.twodt_ext = 0x2;
    writel(cfg_odt.val, DDRC_DMC_REG_ADDR + DDRC_CFG_ODT_REG);
    /* 步骤25 DDRC_CFG_ODT.func_odt_en=0x0 */
    cfg_odt.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_ODT_REG);
    cfg_odt.bits.func_odt_en = 0x0;
    writel(cfg_odt.val, DDRC_DMC_REG_ADDR + DDRC_CFG_ODT_REG);
    /* 步骤26 配置WAIT TIM */
    ddrc_cfg_wait_tim_u cfg_wait_tim = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_WAIT_TIM_REG)};
    cfg_wait_tim.bits.wait_en   = 0x1;
    cfg_wait_tim.bits.wait_time = 0x7f;
    writel(cfg_wait_tim.val, DDRC_DMC_REG_ADDR + DDRC_CFG_WAIT_TIM_REG);
    /* 步骤 27	配置DDRC_CFG_CLKON=0xffff_ffff */
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_CFG_CLKON_REG);
    /* 步骤28 lpgate count */
    /* 步骤29: 不开启scramble seed_type必须配置为1 */
    /* 步骤31 cfg crc bypass */
    /* 步骤35 cfg dq map */
    /* 步骤36 ecc disable poison */
    ddrc_cfg_ecc_u cfg_ecc = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_ECC_REG)};
    cfg_ecc.bits.ecc_dev_en = 0x0;
    cfg_ecc.bits.poison_en = 0x0;
    writel(cfg_ecc.val, DDRC_DMC_REG_ADDR + DDRC_CFG_ECC_REG);
    /* 步骤37 timing配置 */
    ddrc_dmc_timing_init(freq);
    /* 步骤38 Rank disable */
    ddrc_dmc_rank_disable();
    /* ddr fsp cfg */
    ddrc_fsp_op_cfg();
    ddrc_dmc_func_init();
}

s32 ddrc_err_inj(u32 is_multi, u32 rank, u32 bank, u32 row, u32 col)
{
    u64 sa = pa_2_sa(rank, bank, row, col);
    /* R52 is 32-bit processor, only 0~2G can inject error */
    if (sa >= HI1712_DDR_FIRST_ADDR) {
        return -EINVAL;
    }
    ddrc_cfg_errinjmode_u errinj_mode = {.val = 0};

    errinj_mode.bits.errinj_cnt = 0x0;
    errinj_mode.bits.errinj_en = 0x1;

    writel(errinj_mode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_ERRINJMODE_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CFG_ERRINJ_ADDR_L_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CFG_ERRINJ_ADDR_H_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CFG_ERRINJ_ADDRMSK_L_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CFG_ERRINJ_ADDRMSK_H_REG);
    writel(is_multi ? 0x3 : 0x1, DDRC_DMC_REG_ADDR + DDRC_CFG_ERRINJ_DMSK_0_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_CTRL_ERRINJ_REG);
    writel(0x1, DDRC_DMC_REG_ADDR + DDRC_CTRL_ERRINJ_REG);
    writel(0x55aa55aa, (uintptr_t)(HI1712_DDR_FIRST_ADDR + sa));
    readl((uintptr_t)(HI1712_DDR_FIRST_ADDR + sa));
    return (HI1712_DDR_FIRST_ADDR + sa);
}

void ddrc_ca_inj(u32 cmd, u32 pos, u32 num)
{
    ddrc_cfg_par_errinj_u err_inj = {.val = 0x0};
    err_inj.bits.par_inject_num = num;
    err_inj.bits.par_inject_cmd = cmd;
    err_inj.bits.par_inject_pos = pos;
    err_inj.bits.par_err_inj = 0x0;
    writel(err_inj.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PAR_ERRINJ_REG);
    err_inj.bits.par_err_inj = 0x1;
    writel(err_inj.val, DDRC_DMC_REG_ADDR + DDRC_CFG_PAR_ERRINJ_REG);
}

void ddrc_dram_type_init(void)
{
    ddrc_cfg_ddrmode0_u ddrmode0 = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG)};
    ddrmode0.bits.dram_type = bdinfo_get_ddr_type() == DDR5 ? 0x5 : 0x4;
    ddrmode0.bits.mem_width = 0x1;
    writel(ddrmode0.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRMODE0_REG);
    ddrc_cfg_ddrvmode_u ddrvmode = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_CFG_DDRVMODE_REG)};
    ddrvmode.bits.clk_ratio = 0x1;
    writel(ddrvmode.val, DDRC_DMC_REG_ADDR + DDRC_CFG_DDRVMODE_REG);
    ddrc_fsp_op_cfg();
}