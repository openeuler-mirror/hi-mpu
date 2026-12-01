// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * disp dfx record.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "dfx_module_api.h"
#include "../../../include/usr_api/scene_mgmt_ubmc_usr_api.h"
#include "dfx_dump_disp.h"

static dfx_disp_base_info_s g_disp_base[MAX_DISP_IDX_NUM] = {
    {DISP_SUB_BASE_ADDR, 0}, {DISP_EDP_BASE_ADDR, 0}, {DISP_DP_BASE_ADDR, 0}};

static const disp_module_reg_info_s g_disp_sub_table[] = {
    {"DISP_SRST_ST", 0x8},
    {"DISP_VDAC_CTRL0", 0x38},
    {"DISP_VDAC_CTRL1", 0x3c},
    {"DISP_VDAC_CTRL2", 0x40},
    {"DISP_GPU_DIRECTION", 0x1318},
};

static const disp_module_reg_info_s g_disp_edp_table[] = {
    {"DISP_DP_HPD_STA", 0x98},
    {"DISP_DP_DFX_STA_0", 0x800},
};

static const disp_module_reg_info_s g_disp_dp_table[] = {
    {"DISP_DP_LANE_STA", 0x10},
};

static void disp_reg_dump(const disp_module_reg_info_s *module_offset_arr, u32 module_offset, u32 len, u32 index)
{
    void __iomem *base_addr;
    u32 i, reg_val;

    for (i = 0; i < len; i++) {
        base_addr = g_disp_base[index].virt_base + module_offset_arr[i].offset + module_offset;
        reg_val = readl(base_addr);
        KBOX_MSG(KBOX_DUMP, "%-16s: off(0x%04x) val = 0x%08x\n",
                 module_offset_arr[i].name, module_offset_arr[i].offset, reg_val);
    }
}

void disp_register_dump(void *arg)
{
    if (!scene_mgmt_get_host0_reset_done() && !scene_mgmt_get_host1_reset_done()) {
        return;
    }

    disp_reg_dump(g_disp_sub_table, 0, ARRAY_SIZE(g_disp_sub_table), DISP_SUB_IDX);

    if (!scene_mgmt_get_host0_reset_done()) {
        return;
    }

    disp_reg_dump(g_disp_edp_table, 0, ARRAY_SIZE(g_disp_edp_table), DISP_EDP_IDX);
    disp_reg_dump(g_disp_dp_table, 0, ARRAY_SIZE(g_disp_dp_table), DISP_DP_IDX);
    (void)arg; /* for code check */
}

static void dfx_disp_unmap(void)
{
    u32 reg_id = 0;

    for (reg_id = 0; reg_id < MAX_DISP_IDX_NUM; reg_id++) {
        if (g_disp_base[reg_id].virt_base) {
            iounmap(g_disp_base[reg_id].virt_base);
            g_disp_base[reg_id].virt_base = NULL;
        }
    }
}

s32 dfx_disp_dump_init(void)
{
    u32 reg_id = 0;
    s32 ret = 0;

    for (reg_id = 0; reg_id < MAX_DISP_IDX_NUM; reg_id++) {
        g_disp_base[reg_id].virt_base = ioremap(g_disp_base[reg_id].phy_base, DISP_REG_SIZE);
        if (!g_disp_base[reg_id].virt_base) {
            LOG(LOG_ERROR, "ioremap disp %u addr failed!", reg_id);
            dfx_disp_unmap();
            return -ENOMEM;
        }
    }

    ret = dfx_dump_register("disp", DFX_DUMP_IDX_DISP, disp_register_dump, NULL);
    if (ret) {
        dfx_disp_unmap();
        LOG(LOG_ERROR, "dfx dump register disp failed!");
    }

    return ret;
}

void dfx_disp_dump_exit(void)
{
    dfx_dump_unregister(DFX_DUMP_IDX_DISP);
    dfx_disp_unmap();
}