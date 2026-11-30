// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pcie dfx lastword interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
 
#ifndef DFX_DUMP_DDR_H
#define DFX_DUMP_DDR_H

typedef enum {
    DDR_PHY_REG,
    DDR_DDRC_REG,
    MAX_DDR_REG_NUM,
} ddr_freq_e;

#define DDR_PHY_BASE_ADDR    0x18B00000U
#define DDR_DDRC_BASE_ADDR   0x18C00000U
#define DDR_REG_SIZE         0x100000

#define DDRPHY_TOP_REG_BASE     0x0
#define DDR_IECC_REG_BASE       0x36800

typedef struct {
    const char *name;
    u32 offset;
} ddr_module_reg_info_s;

typedef struct {
    u32 phy_base;
    void __iomem *virt_base;
} dfx_ddr_base_info_s;

s32 dfx_ddr_dump_init(void);
void dfx_ddr_dump_exit(void);
void ddr_register_dump(void *arg);

#endif