// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * axi dfx dump interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef DFX_DUMP_AXI_H
#define DFX_DUMP_AXI_H

/* disp subsys */
#define DISP_HIAXI_DP_PCIE_2X2_CTRL_ADDR    0x1004

#define HIAXI_DP_PCIE_2X2_DBG_ADDR          0x1008
#define DP_PCIE_2X2_DBG_AR_ERR_M            GEN_MASK(7, 4)
#define DP_PCIE_2X2_DBG_AW_ERR_M            GEN_MASK(3, 0)

#define HIAXI_DP_CFG_1X2_CTRL_ADDR          0x1010
#define DP_CFG_1X2_DLOCK_MST_M              GEN_MASK(10, 9)
#define DP_CFG_1X2_DLOCK_SLV_M              GEN_MASK(8, 5)

#define HIAXI_DP_CFG_1X2_DBG_ADDR           0x1014
#define DP_CFG_1X2_DBG_AR_ERR_M             GEN_MASK(7, 4)
#define DP_CFG_1X2_DBG_AW_ERR_M             GEN_MASK(3, 0)

#define HIAXI_DP_GPU_3X1_CTRL_ADDR          0x101c
#define DP_GPU_3X1_DLOCK_MST_M              GEN_MASK(11, 6)
#define DP_GPU_3X1_DLOCK_SLV_M              GEN_MASK(5, 4)

#define HIAXI_DP_GPU_3X1_DBG_ADDR           0x1020
#define DP_GPU_3X1_DBG_AR_ERR_M             GEN_MASK(7, 4)
#define DP_GPU_3X1_DBG_AW_ERR_M             GEN_MASK(3, 0)

#define HIAXI_DP_DDR_3X1_CTRL_ADDR          0x1028
#define DP_DDR_3X1_DLOCK_MST_M              GEN_MASK(11, 6)
#define DP_DDR_3X1_DLOCK_SLV_M              GEN_MASK(5, 4)

#define HIAXI_DP_DDR_3X1_DBG_ADDR           0x102c
#define DP_DDR_3X1_DBG_AR_ERR_M             GEN_MASK(7, 4)
#define DP_DDR_3X1_DBG_AW_ERR_M             GEN_MASK(3, 0)

#define HIAXI_DP_PCIE1_1X2_CTRL_ADDR        0x1048
#define DP_PCIE1_1X2_DLOCK_MST_M            GEN_MASK(10, 9)
#define DP_PCIE1_1X2_DLOCK_SLV_M            GEN_MASK(8, 5)

#define HIAXI_DP_PCIE1_1X2_DBG_ADDR         0x104c
#define DP_PCIE1_1X2_DBG_AR_ERR_M           GEN_MASK(7, 4)
#define DP_PCIE1_1X2_DBG_AW_ERR_M           GEN_MASK(3, 0)

#define HIAXI_DP_GPU1_3X1_CTRL_ADDR         0x1054
#define DP_GPU1_3X1_DLOCK_MST_M             GEN_MASK(11, 6)
#define DP_GPU1_3X1_DLOCK_SLV_M             GEN_MASK(5, 4)

#define HIAXI_DP_GPU1_3X1_DBG_ADDR          0x1058
#define DP_GPU1_3X1_DBG_AR_ERR_M            GEN_MASK(7, 4)
#define DP_GPU1_3X1_DBG_AW_ERR_M            GEN_MASK(3, 0)

#define MATRIX_RESP_ERR_ADDR                0x2000
#define DBG_BRESP_ERR_M                     GEN_MASK(3, 2)
#define DBG_RRESP_ERR_M                     GEN_MASK(1, 0)

#define GPU_AXI_INT_ADDR                    0x17c
#define GPU_P2_R_ERR_B                      BIT(5)
#define GPU_P2_W_ERR_B                      BIT(4)
#define GPU_P1_R_ERR_B                      BIT(3)
#define GPU_P1_W_ERR_B                      BIT(2)
#define GPU_P0_R_ERR_B                      BIT(1)
#define GPU_P0_W_ERR_B                      BIT(0)

s32 dfx_dump_axi_init(void);
void dfx_dump_axi_exit(void);

#endif
