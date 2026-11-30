// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __HARD_LOCK_MEMMAP_H__
#define __HARD_LOCK_MEMMAP_H__

typedef enum {
    HARD_LOCK_ID_0 = 0,
    HARD_LOCK_ID_1,
    HARD_LOCK_ID_2, /* emmc ctrl */
    HARD_LOCK_ID_3, /* dmac */
    HARD_LOCK_ID_4, /* sfc0 */
    HARD_LOCK_ID_5, /* sfc1 */
    HARD_LOCK_ID_6, /* sys_rst */
    HARD_LOCK_ID_7, /* unsec sram */
    HARD_LOCK_ID_8,
    HARD_LOCK_ID_9,
    HARD_LOCK_ID_10,
    HARD_LOCK_ID_11,
    HARD_LOCK_ID_12,
    HARD_LOCK_ID_13,
    HARD_LOCK_ID_14,
    HARD_LOCK_ID_15,
    HARD_LOCK_ID_MAX
} hard_lock_id_e;

#endif // __HARD_LOCK_MEMMAP_H__