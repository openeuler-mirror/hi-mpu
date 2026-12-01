// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_debug.h -- Debugfs Header File for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __HIUSBC_DEBUGFS_H
#define __HIUSBC_DEBUGFS_H

#include "hiusbc_core.h"

void hiusbc_debugfs_init(struct hiusbc *hiusbc);
void hiusbc_debugfs_exit(struct hiusbc *hiusbc);
#endif /* __HIUSBC_DEBUGFS_H */
