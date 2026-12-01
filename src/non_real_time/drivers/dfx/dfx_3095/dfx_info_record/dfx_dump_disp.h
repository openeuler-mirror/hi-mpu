// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * disp dfx record header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
 
#ifndef DFX_DUMP_DISP_H
#define DFX_DUMP_DISP_H

typedef enum {
    DISP_SUB_IDX,
    DISP_EDP_IDX,
    DISP_DP_IDX,
    MAX_DISP_IDX_NUM,
} disp_idx_e;

#define DISP_SUB_BASE_ADDR  0x22030000U
#define DISP_EDP_BASE_ADDR  0x241E0000U
#define DISP_DP_BASE_ADDR   0x241F0000U

#define DISP_REG_SIZE       0x100000

typedef struct {
    const char *name;
    u32 offset;
} disp_module_reg_info_s;

typedef struct {
    u32 phy_base;
    void __iomem *virt_base;
} dfx_disp_base_info_s;

s32 dfx_disp_dump_init(void);
void dfx_disp_dump_exit(void);
void disp_register_dump(void *arg);

#endif