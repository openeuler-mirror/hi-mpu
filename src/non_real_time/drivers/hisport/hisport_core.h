// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HISPORT_CORE_H
#define HISPORT_CORE_H

#include "hisport_usr_api.h"

#define HISPORT0_NAME "hisport0"
#define HISPORT1_NAME "hisport1"
#define HISPORT_MAX_NUM          (2)

typedef enum {
    HIS_IDLE = 0,
    HIS_DETACHED,
    HIS_ATTACHED,
    HIS_STARTED,
    HIS_CANCELLED,
    HIS_STATUS_MAX,
} his_dev_status_e;

#define SAMPLE_FRAME_LEN 0x4
#define HISPORT_TS1_TS4 0x520

typedef struct {
    void __iomem *base;
    struct device *dev;
    cdev_st hisport_cdev;
    u32 id;
    u32 mode;
    u32 speed;
    struct dentry *root;
    void *stream;
    void *sample;
    void *intr;
    void *connect;
} hisport_dev_s;

typedef s32 (*hisport_ioctl_func)(void*, unsigned long);

typedef struct {
    u32 cmd;
    hisport_ioctl_func func;
} hisport_multifunc_s;

#endif