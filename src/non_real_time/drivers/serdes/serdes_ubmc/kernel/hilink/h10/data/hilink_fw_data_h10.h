// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file contain data source of fw load.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_FW_DATA_H10_H
#define HILINK_FW_DATA_H10_H

#include "osal.h"

#define H10_FW_LEN (4 * 1024) /* FW LEN : 16K */
#define H10_FW_REG_LEN 4
#define H10_FW_REG_BIT_OFFSET 8
#define H10_FW_REG_OFFSET 32

extern const u32 g_hilink10_calib_adapt_fw_addr[];
extern const u32 g_hilink10_calib_adapt_fw_len;

#endif
