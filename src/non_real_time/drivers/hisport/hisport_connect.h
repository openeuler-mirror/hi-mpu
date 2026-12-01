// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HISPORT_CONN_H
#define HISPORT_CONN_H

typedef struct {
    struct mutex status_lock;
    u32 status;
} hisport_conn_s;

typedef struct {
    hisport_en_mode_u en_mode;
    u32 nego_max_speed;
} hisport_init_s;

typedef enum {
    NEGO_25K = 0,
    NEGO_25M,
    NEGO_50M,
    NEGO_100M,
    NEGO_MAX,
} nego_speed_e;
#define HISPORT_SOFT_RST_TIMEOUT_US 1000

s32 hisport_conn_init(void *dev);
s32 hisport_hw_init(void *dev, unsigned long arg);
bool hisport_hw_connected(void *dev);

#endif