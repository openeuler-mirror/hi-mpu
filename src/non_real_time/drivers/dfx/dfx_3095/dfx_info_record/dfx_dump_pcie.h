// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pcie dfx lastword interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_DUMP_PCIE_H
#define DFX_DUMP_PCIE_H

#define PCIE0_BASE_ADDR     0x1E100000U
#define PCIE1_BASE_ADDR     0x1E200000U
#define PCIE_REG_SIZE       0x100000
#define PCIE_LANE_OFFSET    0x80
#define HOST_SRST_ST1       0x14
#define SHIFT_WIDTH_15      15
#define MAX_PCIE_NUM        2


#define PCIE_AP_IOB_TX_REG_BASE              0x0
#define PCIE_AP_IOB_RX_REG_BASE              0x4000
#define PCIE_AP_GLOBAL_REG_BASE              0x8000
#define PCIE_TL_REG_BASE                     0x20000
#define PCIE_TL_CORE_REG_BASE                0x30000
#define PCIE_PCS_BASE                        0x5A000
#define PCIE_PCS_LANE0_REG_BASE              0x5B000
#define PCIE_PCS_LANE1_REG_BASE              0x5B080
#define PCIE_DL_REG_BASE                     0x60000
#define PCIE_MAC_REG_BASE                    0x70000

typedef struct {
    const char *name;
    u32 offset;
} pcie_module_reg_info_s;

typedef struct {
    u32 phy_base;
    void __iomem *virt_base;
} dfx_pcie_base_info_s;

s32 dfx_pcie_dump_init(void);
void dfx_pcie_dump_exit(void);
void pcie_register_dump(void *arg);

#endif
