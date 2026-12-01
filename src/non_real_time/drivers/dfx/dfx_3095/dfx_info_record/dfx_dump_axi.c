// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * axi dfx dump interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "hp_sub_csr_addr_define.h"
#include "hp_sub_c_union_define.h"
#include "hp_subsys.h"
#include "dfx_module_api.h"
#include "disp_subsys.h"
#include "dfx_dump_axi.h"

static void hp_subsys_axi_dump(void)
{
    u_hp_as1x2_ctrl as1x2 = {};
    u_hp_as3x1_ctrl as3x1 = {};

    hp_subsys_reg_read(HP_SUB_CSR_HP_AS1X2_DLOCK_OFFSET_ADDR, &as1x2.val);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a1x2_dbg_ar_err : %u", as1x2.bits.a1x2_dbg_ar_err);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a1x2_dbg_aw_err : %u", as1x2.bits.a1x2_dbg_aw_err);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a1x2_dlock_mst  : %u", as1x2.bits.a1x2_dlock_mst);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a1x2_dlock_slv  : %u", as1x2.bits.a1x2_dlock_slv);

    hp_subsys_reg_read(HP_SUB_CSR_HP_AS3X1_DLOCK_OFFSET_ADDR, &as3x1.val);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a3x1_dbg_ar_err : %u", as3x1.bits.a3x1_dbg_ar_err);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a3x1_dbg_aw_err : %u", as3x1.bits.a3x1_dbg_aw_err);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a3x1_dlock_mst  : %u", as3x1.bits.a3x1_dlock_mst);
    KBOX_LOG(KBOX_DUMP, "hp_subsys a3x1_dlock_slv  : %u", as3x1.bits.a3x1_dlock_slv);
}

static void disp_reg_double(u32 reg_addr, const char *log_prefix, u32 mask1, u32 mask2)
{
    u32 val;
    disp_subsys_reg_read(reg_addr, &val);
    KBOX_LOG(KBOX_DUMP, "%s: 0x%08x 0x%08x", log_prefix, val & mask1, val & mask2);
}
 
static void disp_subsys_axi_dump(void)
{
    u32 val = 0;
    u8 i;
 
    // 单值寄存器处理
    disp_subsys_reg_read(DISP_HIAXI_DP_PCIE_2X2_CTRL_ADDR, &val);
    KBOX_LOG(KBOX_DUMP, "disp dp_pcie_2x2 : 0x%x", val);
 
    // 通用双值寄存器处理
    disp_reg_double(HIAXI_DP_PCIE_2X2_DBG_ADDR, "disp dp_pcie_2x2",
                    DP_PCIE_2X2_DBG_AR_ERR_M, DP_PCIE_2X2_DBG_AW_ERR_M);
    disp_reg_double(HIAXI_DP_CFG_1X2_CTRL_ADDR, "disp dp_cfg_1x2",
                    DP_CFG_1X2_DLOCK_MST_M, DP_CFG_1X2_DLOCK_SLV_M);
    disp_reg_double(HIAXI_DP_CFG_1X2_DBG_ADDR, "disp dp_cfg_1x2",
                    DP_CFG_1X2_DBG_AR_ERR_M, DP_CFG_1X2_DBG_AW_ERR_M);
    disp_reg_double(HIAXI_DP_GPU_3X1_CTRL_ADDR, "disp dp_gpu_3x1",
                    DP_GPU_3X1_DLOCK_MST_M, DP_GPU_3X1_DLOCK_SLV_M);
    disp_reg_double(HIAXI_DP_GPU_3X1_DBG_ADDR, "disp dp_gpu_3x1",
                    DP_GPU_3X1_DBG_AR_ERR_M, DP_GPU_3X1_DBG_AW_ERR_M);
    disp_reg_double(HIAXI_DP_DDR_3X1_CTRL_ADDR, "disp dp_ddr_3x1",
                    DP_DDR_3X1_DLOCK_MST_M, DP_DDR_3X1_DLOCK_SLV_M);
    disp_reg_double(HIAXI_DP_DDR_3X1_DBG_ADDR, "disp dp_ddr_3x1",
                    DP_DDR_3X1_DBG_AR_ERR_M, DP_DDR_3X1_DBG_AW_ERR_M);
    disp_reg_double(HIAXI_DP_PCIE1_1X2_CTRL_ADDR, "disp dp_pcie1_1x2",
                    DP_PCIE1_1X2_DLOCK_MST_M, DP_PCIE1_1X2_DLOCK_SLV_M);
    disp_reg_double(HIAXI_DP_PCIE1_1X2_DBG_ADDR, "disp dp_pcie1_1x2",
                    DP_PCIE1_1X2_DBG_AR_ERR_M, DP_PCIE1_1X2_DBG_AW_ERR_M);
    disp_reg_double(HIAXI_DP_GPU1_3X1_CTRL_ADDR, "disp dp_gpu1_3x1",
                    DP_GPU1_3X1_DLOCK_MST_M, DP_GPU1_3X1_DLOCK_SLV_M);
    disp_reg_double(HIAXI_DP_GPU1_3X1_DBG_ADDR, "disp dp_gpu1_3x1",
                    DP_GPU1_3X1_DBG_AR_ERR_M, DP_GPU1_3X1_DBG_AW_ERR_M);
    disp_reg_double(MATRIX_RESP_ERR_ADDR, "disp matrix_resp_err",
                    DBG_BRESP_ERR_M, DBG_RRESP_ERR_M);
 
    // GPU中断寄存器处理（保持原循环结构）
    for (i = 0; i <= 1; i++) {
        disp_subsys_reg_read(GPU_AXI_INT_ADDR + i * 0x4, &val);
        KBOX_LOG(KBOX_DUMP, "disp gpu%hhu_axi_int p0: 0x%08x 0x%08x",
                 i, val & GPU_P0_R_ERR_B, val & GPU_P0_W_ERR_B);
        KBOX_LOG(KBOX_DUMP, "disp gpu%hhu_axi_int p1: 0x%08x 0x%08x",
                 i, val & GPU_P1_R_ERR_B, val & GPU_P1_W_ERR_B);
        KBOX_LOG(KBOX_DUMP, "disp gpu%hhu_axi_int p2: 0x%08x 0x%08x",
                 i, val & GPU_P2_R_ERR_B, val & GPU_P2_W_ERR_B);
    }
}

static void axi_register_dump(void *arg)
{
    hp_subsys_axi_dump();
    disp_subsys_axi_dump();
    (void)arg; /* for code check */
}

s32 dfx_dump_axi_init(void)
{
    s32 ret;

    ret = dfx_dump_register("axi", DFX_DUMP_IDX_AXI, axi_register_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "dfx dump register failed");
    }

    return ret;
}

void dfx_dump_axi_exit(void)
{
    dfx_dump_unregister(DFX_DUMP_IDX_AXI);
}
