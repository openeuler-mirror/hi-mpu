// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx core Driver interface Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_CORE_H
#define DFX_CORE_H

#include "dfx_module_api.h"

#define DFX_CORE_MAX_FUNC 128

typedef struct {
    u32 total;
    dfx_user_func_s user_func[DFX_CORE_MAX_FUNC];
} dfx_func_table_s;

typedef struct {
    cdev_st dfx_cdev;
    dfx_func_table_s func_table;
    struct semaphore dfx_access_sem;
} dfx_core_mgn_s;

typedef struct {
    struct platform_device *pdev;
    u32 gmac_ecc_irq_num;
} dfx_core_priv_s;

#endif
