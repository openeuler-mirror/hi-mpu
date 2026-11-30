// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver APIs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#include <common.h>
#include <asm/armv8/mmu.h>
#include <asm/io.h>
#include <exports.h>
#include <asm/sections.h>
#include "ddr/dmc_reg_ope0_c_union_define.h"
#include "ddr/dmc_reg_ope1_c_union_define.h"
#include "ddr/dmc_reg_ope2_c_union_define.h"
#include "ddr/dmc_treg_c_union_define.h"
#include "ddr/iecc_reg_c_union_define.h"
#include "ddr/rasc_reg_c_union_define.h"
#include "ddr/iecc_reg_reg_offset.h"
#include "ddr/dmc_reg_ope2_reg_offset.h"
#include "ddr/dmc_reg_ope1_reg_offset.h"
#include "ddr/dmc_reg_ope0_reg_offset.h"
#include "ddr/rasc_reg_reg_offset.h"
#include "ddr/dmc_treg_reg_offset.h"
#include "bd_info.h"
#include "ddr2_phy.h"
#include "bd_info.h"
#include "ddr2_top.h"
#include "ddr2_exmbist.h"
#include "ddr2_iecc.h"
#include "ddr2_rasc.h"
#include "ddr2_dmc.h"
#include "uart_printf.h"
#include "ddr2.h"

/* default cfg */
ddr_usr_cfg_s g_ddr_usr_cfg = {
    .ca_mode = 0x1, /* 2N mode as */
    .training_bitmap = INVALID_DATA,
    .dmc_takeover = 0x0,
    .ddr_freq = INVALID_DATA
};

ddr_usr_cfg_s* get_usr_cfg(void)
{
    return &g_ddr_usr_cfg;
}

u32 get_max_rank(void)
{
    return bdinfo_get_ddr_rank() == DDR_2RANK ? 0x2 : 0x1;
}

u32 bdinfo_get_single_dram_size(void)
{
    u32 tbl_dram_size[DDR_TYPE_END][DDR_WIDTH_TYPE_END][DDR_RANK_TYPE_END][DDR_VOLUMN_TYPE_END] = {
        [DDR4] = {[DDR_X8] = {[DDR_1RANK] = {DDR_16GBIT, INVALID_DATA, DDR_4GBIT, DDR_8GBIT},
                              [DDR_2RANK] = {DDR_8GBIT, DDR_16GBIT, DDR_2GBIT, DDR_4GBIT}},
                  [DDR_X16] = {[DDR_1RANK] = {INVALID_DATA, INVALID_DATA, DDR_8GBIT, DDR_16GBIT},
                               [DDR_2RANK] = {DDR_16GBIT, INVALID_DATA, DDR_4GBIT, DDR_8GBIT}}},
        [DDR5] = {[DDR_X8] = {[DDR_1RANK] = {DDR_16GBIT, DDR_32GBIT, DDR_4GBIT, DDR_8GBIT},
                              [DDR_2RANK] = {DDR_8GBIT, DDR_16GBIT, DDR_2GBIT, DDR_4GBIT}},
                  [DDR_X16] = {[DDR_1RANK] = {DDR_32GBIT, DDR_64GBIT, DDR_8GBIT, DDR_16GBIT},
                               [DDR_2RANK] = {DDR_32GBIT, DDR_64GBIT, DDR_8GBIT, DDR_16GBIT}}}
    };
    u32 ddr_type = bdinfo_get_ddr_type();
    u32 ddr_width = bdinfo_get_dram_width();
    u32 rank_num = bdinfo_get_ddr_rank();
    u32 ddr_size = bdinfo_get_ddr_size_index();
    if (tbl_dram_size[ddr_type][ddr_width][rank_num][ddr_size] == INVALID_DATA) {
        return 0;
    }

    return tbl_dram_size[ddr_type][ddr_width][rank_num][ddr_size];
}

u32 bdinfo_get_ddr_row_bit(void)
{
    u32 tbl_row_bit[DDR_TYPE_END][DDR_WIDTH_TYPE_END][DDR_RANK_TYPE_END][DDR_VOLUMN_TYPE_END] = {
        [DDR4] = {
            [DDR_X8] = {[DDR_1RANK] = {0x11, INVALID_DATA, 0xf, 0x10},
                        [DDR_2RANK] = {0x10, 0x11, 0xe, 0xf}},
            [DDR_X16] = {[DDR_1RANK] = {INVALID_DATA, INVALID_DATA, 0x10, 0x11},
                         [DDR_2RANK] = {0x11, INVALID_DATA, 0xf, 0x10}}
        },

        [DDR5] = {
            [DDR_X8] = {[DDR_1RANK] = {0x10, 0x11, INVALID_DATA, 0x10},
                        [DDR_2RANK] = {0x10, 0x10, INVALID_DATA, INVALID_DATA}},
            [DDR_X16] = {[DDR_1RANK] = {0x11, 0x12, 0x10, 0x10}}
        },
    };
    u32 ddr_type = bdinfo_get_ddr_type();
    u32 ddr_width = bdinfo_get_dram_width();
    u32 rank_num = bdinfo_get_ddr_rank();
    u32 ddr_size = bdinfo_get_ddr_size_index();
    if (tbl_row_bit[ddr_type][ddr_width][rank_num][ddr_size] == INVALID_DATA) {
        return 0x10;
    }

    return tbl_row_bit[ddr_type][ddr_width][rank_num][ddr_size];
}

static void qic_unsafe_reg_init(void)
{
    u32 i;
    /* secure bypass */
    writel(0x1, DDR_QIC_TBD_ADDR);
    for (i = 0; i < DDRC_PORT_NUM; i++) {
        writel(0x1, (uintptr_t)(TBD_SEC_CTRL + PORT_OFFSET(i)));
    }
}

bool is_valid_ddr_freq(u32 freq)
{
    ddr_freq_e start;
    ddr_freq_e end;
    if (freq > DDR_FREQ_END) {
        return false;
    }

    if (bdinfo_get_ddr_type() == DDR4) {
        start = DDR_FREQ_3200_MBPS;
        end = DDR_FREQ_2133_MBPS;
    } else {
        start = DDR_FREQ_3600_MBPS;
        end = DDR_FREQ_3200_MBPS;
    }

    for (ddr_freq_e target = start; target <= end; target++) {
        if (freq == target) {
            return true;
        }
    }

    return false;
}

static void get_ddr_info(ddr_param_s *param)
{
	char buf[128] = {0};
    u32 ddr_volume[] = {0x4, 0x8, 0x1, 0x2};
    u32 ddr_rank_type[] = {0x1, 0x2};
    u32 ddr_rank_freq[] = {DDR_FREQ_2400_MBPS, DDR_FREQ_3200_MBPS, DDR_FREQ_2666_MBPS, DDR_FREQ_3200_MBPS};
    u32 ddr_width_type[] = {0x10, 0x8};
    u32 ddr_type[] = {0x4, 0x5};
    param->ddr_type = bdinfo_get_ddr_type();
    param->ddr_freq =  bdinfo_get_ddr_type() == DDR4 ? ddr_rank_freq[bdinfo_get_ddr_rate()] : DDR_FREQ_3600_MBPS;
    param->ddr_width_type = bdinfo_get_dram_width();
    param->ddr_volumn_type = bdinfo_get_ddr_size_index();
    param->ddr_rank_type = bdinfo_get_ddr_rank();
    param->dmc_takeover = 0x0;

    UART_PRINTF(buf, sizeof(buf), "[DDR]dram info %uGB%s%s%s\r\n",
        ddr_volume[param->ddr_volumn_type], ddr_rank_type[param->ddr_rank_type],
        ddr_width_type[param->ddr_width_type],
        ddr_type[param->ddr_type]);
    UART_PRINTF(buf, sizeof(buf), "[DDR]dram freq %u\r\n", get_ddr_data_freq(param->ddr_freq));
}

static void ddrc_init_done(void)
{
    char buf[128] = {0};
    /* 配置RST RINT check RST INTSTS */
    ddrc_rst_rint_u rst_rint = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_RST_RINT_REG)};
    rst_rint.bits.rst_rint = 0x1;
    writel(rst_rint.val, DDRC_DMC_REG_ADDR + DDRC_RST_RINT_REG);
    ddrc_rst_intsts_u rst_intsts = {.val = readl(DDRC_DMC_REG_ADDR + DDRC_RST_INTSTS_REG)};
    if (rst_intsts.bits.rst_intsts == 0x1) {
        UART_PRINTF(buf, sizeof(buf), "[DDR]rst_intsts ERROR!! regval: 0x%x\r\n", rst_intsts.val);
    } else {
        UART_PRINTF(buf, sizeof(buf), "[DDR]rst_intsts SUCCESS!! regval:0x%x\r\n", rst_intsts.val);
    }
    /* cfg ini inf = 1 表示初始化已经完成 */
    writel(0x1, DDRC_TOP_REG_ADDR + DDRC_CFG_INI_INF_REG);
    ddrc_cfg_ini_inf_u cfg_ini_inf = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_INI_INF_REG)};
    ddrc_dmc_w1_pulse_u ddrc_dmc_w1_pulse = {.val =  readl(DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG)};
    ddrc_dmc_w1_pulse.bits.ini_acc_clr = 0x1;
    writel(ddrc_dmc_w1_pulse.val, DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG);
    ddrc_dmc_mtx_wptr_clr();
}

static void ddrc_dmc_intr_init(void)
{
    /* 步骤1 */
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_CFG_CLKON_REG);
    /* 步骤2 */
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_CFG_RAM_CLR_REG);
    /* 步骤3 */
    rasc_cfg_mode_u rasc_cfg_mode = {.val = readl(DDRC_RASC_REG_ADDR + RASC_CFG_MODE_REG)};
    rasc_cfg_mode.bits.ras_clkon = 0x1;
    writel(rasc_cfg_mode.val, DDRC_RASC_REG_ADDR + RASC_CFG_MODE_REG);
    ddrc_cfg_treg_clk_on_u treg_clk_on = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_CFG_TREG_CLK_ON_REG)};
    treg_clk_on.bits.treg_clk_on = 0x1;
    writel(treg_clk_on.val, DDRC_TOP_REG_ADDR + DDRC_CFG_TREG_CLK_ON_REG);
    /* 步骤4 */
    writel(0xffffffff, DDRC_TOP_REG_ADDR + DDRC_RMW_BUF_ERR_CLR_REG);
    ddrc_rmw_buf_ctrl_u rmw_buf_ctrl = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_RMW_BUF_CTRL_REG)};
    rmw_buf_ctrl.bits.rmw_wsram_ce_err_thres = 0x64;
    writel(rmw_buf_ctrl.val, DDRC_TOP_REG_ADDR + DDRC_RMW_BUF_CTRL_REG);
    /* 步骤5 */
    writel(0xffffffff, DDRC_TOP_REG_ADDR + DDRC_OLMBIST_RINT_REG);
    writel(0x0, DDRC_TOP_REG_ADDR + DDRC_OLMBIST_INTMSK_REG);
    ddrc2_exmbist_on();
    /* 步骤6 */
    writel(0xffffffff, DDRC_RASC_REG_ADDR + RASC_RINT_REG);
    writel(0x0, DDRC_RASC_REG_ADDR + RASC_CFG_CLR_REG);
    writel(0x1, DDRC_RASC_REG_ADDR + RASC_CFG_CLR_REG);
    /* 步骤8 */
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_CFG_SRAM_CE_ERR_CLR_REG);
    writel(0x64, DDRC_DMC_REG_ADDR + DDRC_CFG_SRAM_CE_ERR_THRES_REG);
    writel(0xcffff, DDRC_DMC_REG_ADDR + DDRC_HIS_DFX_INF_CLR_REG);
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_CFG_LECC_DFX_CLR_REG);
    /* 步骤9 */
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_RINT0_REG);
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_RINT1_REG);
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_RINT2_REG);
    writel(0xffffffff, DDRC_DMC_REG_ADDR + DDRC_RINT3_REG);
    /* 步骤10 */
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_INTMSK0_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_INTMSK1_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_INTMSK2_REG);
    writel(0x0, DDRC_DMC_REG_ADDR + DDRC_INTMSK3_REG);
    writel(0xffffffff, DDRC_RASC_REG_ADDR + RASC_CFG_CLR_REG);
    writel(0xffffffff, DDRC_RASC_REG_ADDR + RASC_HIS_W1_PULSE_REG);
    writel(0x0, DDRC_RASC_REG_ADDR + RASC_INTMSK_REG);
    writel(0xffffff, DDRC_IECC_REG_ADDR + IECC_SRAM_CE_CNT_CLR_REG);
    writel(0xffffffff, DDRC_IECC_REG_ADDR + IECC_RINT_REG);
    writel(0x0, DDRC_IECC_REG_ADDR + IECC_INTMSK_REG);
    ddrc_dmc_w1_pulse_u dmc_w1_pulse = {.val = readl(DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG)};
    dmc_w1_pulse.bits.emphol_clr = 0x1;
    writel(dmc_w1_pulse.val, DDRC_TOP_REG_ADDR + DDRC_DMC_W1_PULSE_REG);
}

#define QIC_PRERESPONSE_REG                 (0xc5c10)
static void qic_preresponse_disable(void)
{
    /* 解决ddr5环境上，u盘概率识别不到问题 */
    writel(0x1, DDRC_SUBSYS_REG_ADDR + QIC_PRERESPONSE_REG);
}

void dram2_init(void)
{
    u32 exmbist_result = INVAL_DATA;
    /* 已完成初始化直接返回，未完成初始化，需要复位DDRC */
#ifdef CONFIG_HI309x_SECURE_BOOT
    return;
#else
    if (sys_init_flag_check(DDR_INIT_DONE)) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "DDR has been init, don't need to init again!\r\n");
        return;
    }
    sys_init_flag_set(DDR_INIT_MASK, DDR_INIT_DOING);
    ddr_param_s ddr_param = {0};
    get_ddr_info(&ddr_param);

    qic_unsafe_reg_init();
    ddrc_dmc_rst();
    ddrc_dram_type_init();
    if (ddrc_sref_exit()) {
        return;
    }

    if (ddrc_pd_exit()) {
        return;
    }

    if (ddrphy_init(&ddr_param)) {
        uart_early_puts(CONFIG_SYS_UART_NUM, "[DDR]ddrphy init fail\r\n");
        return;
    }

    ddrc_excep_dfx_init();
    ddrc_dmc_intr_init();
    /* TOP init */
    ddrc_top_init();
    ddrc_rmw_init();
    ddrc_iecc_init();
    ddrc_rasc_init();
    ddrc_dmc_init(ddr_param.ddr_freq);
    ddrc_init_done();
#ifndef CONFIG_HI3095_FASTBOOT
    if (get_usr_cfg()->dmc_takeover == 0) {
        for (u32 rank = 0; rank <= bdinfo_get_ddr_rank(); rank++) {
            ddrc_data_field_clear(rank);
        }
    }
#endif
    ddrc_sref_switch(ENABLE);
    qic_preresponse_disable();
    sys_init_flag_set(DDR_INIT_MASK, DDR_INIT_DONE);
#endif
}
