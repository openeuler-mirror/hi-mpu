// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx dump interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_DUMP_ADAPTER_H
#define DFX_DUMP_ADAPTER_H

#define MAX_DUMP_MODULE 128
s32 dfx_dump_init(void);
void dfx_dump_exit(void);

typedef struct {
    struct semaphore dump_sem;
    u32 init_flag;
} dump_mgn_s;

#endif
