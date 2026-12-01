// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer core interface Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef BT_CORE_H
#define BT_CORE_H
typedef enum {
    BT_LPC = 0,
    BT_ESPI,
    BT_PCIE,
    BT_LOCALBUS,
    BT_UCMI,
    BT_TYPE_MAX
} bt_type_e;

#define BT_MAX_GROUP 0x2

#endif