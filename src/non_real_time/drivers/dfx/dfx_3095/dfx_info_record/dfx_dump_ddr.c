// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pcie dfx lastword code.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "dfx_module_api.h"
#include "dfx_dump_ddr.h"

static dfx_ddr_base_info_s g_ddr_base[MAX_DDR_REG_NUM] = {{DDR_PHY_BASE_ADDR, 0}, {DDR_DDRC_BASE_ADDR, 0}};

static ddr_module_reg_info_s g_ddr_phy_top_table[] = {
    {"AD_PLL_LOCK", 0x204},
};

static ddr_module_reg_info_s g_ddr_iecc_table[] = {
    {"IECC_INTSTS", 0x0008},
    {"IECC_RINT", 0x0010},
    {"IECC_DFX_ST4", 0x002c},
    {"IECC_DFX_ST5", 0x0030},
    {"IECC_DFX_ST6", 0x0034},
    {"IECC_DFX_ST7", 0x0038},
    {"IECC_DFX_ST8", 0x003c},
    {"IECC_DFX_ST9", 0x0040},
    {"IECC_DFX_ST10", 0x0044},
    {"IECC_DFX_ST11", 0x0048},
    {"IECC_DFX_HA_ERR_CNT0", 0x0180},
    {"IECC_DFX_PTR_ERR_CNT1", 0x0184},
};

static void ddr_reg_dump(ddr_module_reg_info_s *module_offset_arr, u32 module_offset, u32 len, u32 index)
{
    void __iomem *base_addr;
    u32 i, reg_val;

    for (i = 0; i < len; i++) {
        base_addr = g_ddr_base[index].virt_base + module_offset_arr[i].offset + module_offset;
        reg_val = readl(base_addr);
        KBOX_MSG(KBOX_DUMP, "%-25s: offset(0x%04x) reg_val = 0x%08x\n",
                 module_offset_arr[i].name, module_offset_arr[i].offset, reg_val);
    }
}

void ddr_register_dump(void *arg)
{
    ddr_reg_dump(g_ddr_phy_top_table, DDRPHY_TOP_REG_BASE, ARRAY_SIZE(g_ddr_phy_top_table), DDR_PHY_REG);
    ddr_reg_dump(g_ddr_iecc_table, DDR_IECC_REG_BASE, ARRAY_SIZE(g_ddr_iecc_table), DDR_DDRC_REG);
    (void)arg; /* for code check */
}

static void dfx_ddr_unmap(void)
{
    u32 reg_id = 0;

    for (reg_id = 0; reg_id < MAX_DDR_REG_NUM; reg_id++) {
        if (g_ddr_base[reg_id].virt_base) {
            iounmap(g_ddr_base[reg_id].virt_base);
            g_ddr_base[reg_id].virt_base = NULL;
        }
    }
}

s32 dfx_ddr_dump_init(void)
{
    u32 reg_id = 0;
    s32 ret = 0;

    for (reg_id = 0; reg_id < MAX_DDR_REG_NUM; reg_id++) {
        g_ddr_base[reg_id].virt_base = ioremap(g_ddr_base[reg_id].phy_base, DDR_REG_SIZE);
        if (!g_ddr_base[reg_id].virt_base) {
            LOG(LOG_ERROR, "ioremap ddr%u addr failed!", reg_id);
            dfx_ddr_unmap();
            return -ENOMEM;
        }
    }

    ret = dfx_dump_register("ddr", DFX_DUMP_IDX_DDR, ddr_register_dump, NULL);
    if (ret) {
        dfx_ddr_unmap();
        LOG(LOG_ERROR, "dfx dump register ddr failed!");
    }

    return ret;
}

void dfx_ddr_dump_exit(void)
{
    dfx_dump_unregister(DFX_DUMP_IDX_DDR);
    dfx_ddr_unmap();
}