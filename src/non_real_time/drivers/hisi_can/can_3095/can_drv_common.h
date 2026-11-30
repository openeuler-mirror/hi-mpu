// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef CAN_DRV_COMMON_H
#define CAN_DRV_COMMON_H

#include <linux/types.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/can/dev.h>

#define SET_INIT_TIMEOUT_US      500
#define WAIT_FOR_TX_HANDLE_US    (50 * 1000)
#define WAIT_CSA_TIMEOUT_MS      50

#define BIT_OF_BYTE              8

#define MTTCAN_NAME_LEN        50
#define MTTCAN_KEY_LEN         50

#ifndef IFNAMSIZ
#define IFNAMSIZ        16
#endif

#define MAX_TDCR_TDCO         127
#define MIN_TDCO_DBITRATE     2500000
#define CAN_CLOCK_FREQ_DGREE  1000
#define MAX_BITRATE           1000000
#define MAX_DATA_BITRATE      5000000

#endif /* _CAN_DRV_COMMON__ */
