// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx module extern api interface Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_MODULE_API_H
#define DFX_MODULE_API_H

#define DEV_DFX_CORE_NAME "dfx_core"

typedef enum {
    LASTWORD_MODULE_SYS,
    LASTWORD_MODULE_USB,
    LASTWORD_MODULE_PWM,
    LASTWORD_MODULE_MSG,
} lastword_module_idx_e;

typedef enum {
    DFX_DUMP_IDX_SATA,
    DFX_DUMP_IDX_HOST_GMAC,
    DFX_DUMP_IDX_DISP_SUB,
    DFX_DUMP_IDX_AXI,
    DFX_DUMP_IDX_SCENE_MGMT,
    DFX_DUMP_IDX_A5X_SUBSYS,
    DFX_DUMP_IDX_HIUSBC,
    DFX_DUMP_IDX_PCIE,
    DFX_DUMP_IDX_MCTP0,
    DFX_DUMP_IDX_MCTP1,
    DFX_DUMP_IDX_IPMB,
    DFX_DUMP_IDX_DBOOT,
    DFX_DUMP_IDX_DDR,
    DFX_DUMP_IDX_DISP,
    DFX_DUMP_IDX_HP_GMAC,
    DFX_DUMP_IDX_UART_SOL,
    DFX_DUMP_IDX_UCMI0,
    DFX_DUMP_IDX_UCMI1,
    DFX_DUMP_IDX_ENV,
} dfx_dump_idx_e;

typedef struct {
    u32 command;
    long (*routine)(u32, unsigned long);
} dfx_user_func_s;

s32 dfx_core_register_user_func(dfx_user_func_s *func, u32 func_num);
void dfx_dump_unregister(u32 idx);
s32 dfx_dump_register(const char *module_name, u32 idx, void (*module_dump)(void *), void *arg);
s32 dfx_lastword_register(const char *module_name, u32 idx, void (*module_lastword)(void *), void *arg);
void dfx_lastword_unregister(u32 idx);

#endif
