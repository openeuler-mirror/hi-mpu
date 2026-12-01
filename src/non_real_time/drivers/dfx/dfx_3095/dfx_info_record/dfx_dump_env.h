// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * env dfx record header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
 
#ifndef DFX_DUMP_ENV_H
#define DFX_DUMP_ENV_H

typedef struct {
    uint32_t value;
    const char *name;
} EnvDfxInfo;

s32 dfx_dump_env_init(void);
void dfx_dump_env_exit(void);

#endif