// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * secfwlog scan
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef SECFWLOG_SCAN_H
#define SECFWLOG_SCAN_H

#include "ddr_memmap.h"

#define HASH_CODE       5000
#define LOG_BLOCK_NUM   5

#define DDR_L0_LOG_SIZE (DDR_SECFW_L0_LOG_SIZE)  /* 5KB, save current flag and l0fw boot log copied from sram */
#define DDR_L1_LOG_SIZE (DDR_SECFW_L1_LOG_SIZE)  /* 10KB, save l1fw boot log */
#define DDR_LOOP_SIZE   (DDR_SECFW_L1_LOG_LOOP_SIZE) /* 234KB, save l1fw service log */
#define DDR_FATAL_SIZE  (DDR_SECFW_L1_LOG_FATAL_SIZE)  /* 4KB, save fatal log */

#define BSBC_INDEX        0
#define FATAL_INDEX       1
#define L0_BOOT_INDEX     2
#define L1_BOOT_INDEX     3
#define L1_SERVICE_INDEX  4

#define PER_LOG_MAX_LENGTH 200
#define TIME_MAX_LENGTH    32

#define FIND_MSG       0
#define FIND_MSG_ERR   1
#define MSG_FORMAT_ERR 2
#define STRING_SYMBOL  3
#define STRCAT_ERR     4

#define MAX_INTEGER_UL (1e18)
#define MAX_INTEGER (1e9)

#define HISS_LOG_GATE 3 /* log level greater than this will be ignore */

#define S_TRANS_TO_TICKS 100000000

#define PARAM_0 0
#define PARAM_1 1
#define PARAM_2 2
#define PARAM_3 3
#define PARAM_4 4

#define SDK_LOG_VER_LEN  16

#define LOG_PREFIX "\n [%u] [%s] [%c] "        /* [num] [date] */
#define UN_USED_STR "Invalid_String"
#define SET_TIME_ERROR_PREFIX "Set time %llu error"

#define TIME_YEAR_OFFSET           1900
#define TIME_MON_OFFSET            1

typedef struct {
    u32 now_min_idx;
    u32 now_max_idx;
    u64 now_min_time;
    u64 now_max_time;
    u64 last_max_time;
} log_status_s;

s32 scan_log_info(void *dev);

#endif