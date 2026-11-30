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
#include "ddr2_rasc.h"

void ddrc_rasc_cfg_clr(void)
{
    writel(0x0, DDRC_RASC_REG_ADDR + RASC_CFG_CLR_REG);
    writel(0x1, DDRC_RASC_REG_ADDR + RASC_CFG_CLR_REG);
}

static void rasc_ctrl_mode_config(void)
{
    rasc_ctrl_mode_u rasc_ctrl_mode = {.val = readl(DDRC_RASC_REG_ADDR + RASC_CTRL_MODE_REG)};
    rasc_ctrl_mode.bits.mirr_err_rpt = 0x0;
    rasc_ctrl_mode.bits.reord_byp = 0x0;
    rasc_ctrl_mode.bits.virtual_lockstep_en = 0x0;
    rasc_ctrl_mode.bits.ecc10_en = 0x0; /* ecc_msk */
    rasc_ctrl_mode.bits.ecc_corr_en = 0x1;
    rasc_ctrl_mode.bits.ras_en = 0x0;
    rasc_ctrl_mode.bits.ecc10_en = 0x0;
    rasc_ctrl_mode.bits.ecc7_en = 0x0;
    rasc_ctrl_mode.bits.ecc8_en = 0x0;
    rasc_ctrl_mode.bits.rs_en = 0x0;
    rasc_ctrl_mode.bits.rs16_en = 0x0;
    rasc_ctrl_mode.bits.data32_ecc4_en = 0x0;
    rasc_ctrl_mode.bits.poison_en = 0x0;
    rasc_ctrl_mode.bits.rasc_wdata_ecc_frm = 0x0; /* ci_en */
    rasc_ctrl_mode.bits.meta_data_num = 0x0;
    writel(rasc_ctrl_mode.val, DDRC_RASC_REG_ADDR + RASC_CTRL_MODE_REG);
}

void ddrc_rasc_init(void)
{
    rasc_ctrl_mode_config();
    rasc_cfg_mode_u rasc_cfg_mode = {.val = readl(DDRC_RASC_REG_ADDR + RASC_CFG_MODE_REG)};
    rasc_cfg_mode.bits.mem_width = 0x1;
    rasc_cfg_mode.bits.dram_type = bdinfo_get_ddr_type() == DDR5 ? 0x5 : 0x4;
    rasc_cfg_mode.bits.dev_3ds = 0x0;
    writel(rasc_cfg_mode.val, DDRC_RASC_REG_ADDR + RASC_CFG_MODE_REG);
    rasc_cfg_rankmap_u rasc_cfg_rankmap = {.val = readl(DDRC_RASC_REG_ADDR + RASC_CFG_RANKMAP_0_REG)};
    u32 mem_bank[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x1, 0x2},
                  [DDR_8GBIT]  = {0x1, 0x2}},
        [DDR5] = {[DDR_16GBIT] = {0x3, 0x2},
                  [DDR_8GBIT]  = {0x2, 0x1}},
    };

    u32 mem_row[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x6, 0x6},
                  [DDR_8GBIT]  = {0x5, 0x5}},
        [DDR5] = {[DDR_16GBIT] = {0x5, 0x5},
                  [DDR_8GBIT]  = {0x5, 0x5}},
    };

    u32 mem_bg[DDR_TYPE_END][DDR_SINGLE_DRAM_TYPE_END][DDR_WIDTH_TYPE_END] = {
        [DDR4] = {[DDR_16GBIT] = {0x1, 0x2},
                  [DDR_8GBIT]  = {0x1, 0x2}},
        [DDR5] = {[DDR_16GBIT] = {0x2, 0x3},
                  [DDR_8GBIT]  = {0x2, 0x3},
                 },
    };
    rasc_cfg_rankmap.bits.mem_rank = bdinfo_get_ddr_rank();
    rasc_cfg_rankmap.bits.mem_logic_rank = 0x0;
    rasc_cfg_rankmap.bits.mem_bank =
        mem_bank[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    rasc_cfg_rankmap.bits.mem_row =
        mem_row[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    rasc_cfg_rankmap.bits.mem_col = 0x2;
    rasc_cfg_rankmap.bits.mem_bg =
        mem_bg[bdinfo_get_ddr_type()][bdinfo_get_single_dram_size()][bdinfo_get_dram_width()];
    rasc_cfg_rankmap.bits.mem_24g = 0x0;
    writel(rasc_cfg_rankmap.val, DDRC_RASC_REG_ADDR + RASC_CFG_RANKMAP_0_REG);
    rasc_cfg_mode.val = readl(DDRC_RASC_REG_ADDR + RASC_CFG_MODE_REG);
    rasc_cfg_mode.bits.ras_clkon = 0x1;
    writel(rasc_cfg_mode.val, DDRC_RASC_REG_ADDR + RASC_CFG_MODE_REG);
}