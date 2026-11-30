// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __HISPORT_DEBUGFS_H__
#define __HISPORT_DEBUGFS_H__

#define HIS_GET_VALUE(base, offset, mask, shift) \
    ((readl((base) + (offset)) & (mask)) >> (shift))

#define HISPORT_DFX_DUMP_R           0444
#define HISPORT_DFX_DUMP_NAME       "dfx_dump"

void hisport_debugfs_init(void *dev);
void hisport_debugfs_exit(void *dev);

#endif // __HISPORT_DEBUGFS_H__