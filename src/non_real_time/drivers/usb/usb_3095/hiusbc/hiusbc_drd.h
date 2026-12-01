// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_drd.h -- Driver for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __HIUSBC_DRD_H
#define __HIUSBC_DRD_H

#include "hiusbc_core.h"

struct hiusbc_drd_cls_data {
    struct class *cls;
    dev_t drd_major;
    atomic_t ref;
    struct mutex lock;
};

extern struct hiusbc_drd_cls_data g_drd_cls;

struct hiusbc_drd_ops {
    int  (*init)(struct hiusbc *);
    void (*exit)(struct hiusbc *);
};

int hiusbc_drd_init(struct hiusbc *hiusbc);
void hiusbc_drd_exit(struct hiusbc *hiusbc);

#endif /* __HIUSBC_DRD_H */
