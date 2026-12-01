// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file contain data source of fw load.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_FW_DATA_H25_H
#define HILINK_FW_DATA_H25_H

#include "osal.h"

#define FW_LEN (16 * 1024) /* FW LEN : 64K */
#define FW_REG_LEN 4
#define FW_REG_BIT_OFFSET 8
#define FW_REG_OFFSET 32

extern u32 g_hilink25_calib_adapt_fw_addr[];
extern const u32 g_hilink25_calib_adapt_fw_len;

#endif
