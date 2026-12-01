// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx lastword interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_LASTWORD_ADAPTER_H
#define DFX_LASTWORD_ADAPTER_H

#define MAX_LASTWORD_MODULE 128
#define FIQ_NUM_LEN 3

/* 32 for converting int id in dts to physical int id */
#define INTERRUPT_NUM_OFF 32

typedef struct {
    u32 fiq_id;
    u32 fiq_registered;
    u32 gpio_id;
    u32 gpio_registered;
    spinlock_t dying_lock;
    u32 init_flag;
} lastword_int_mgn_s;

s32 dfx_lastword_init(void);
void dfx_lastword_exit(void);

#endif
