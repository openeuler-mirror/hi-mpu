// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * secfwlog core Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef SECFWLOG_CORE_H
#define SECFWLOG_CORE_H

#include <linux/eventfd.h>
#include "ddr_memmap.h"
#include "secfwlog_usr_api.h"

#define LOG_CONTENT_SIZE            1024 /* size of a log content */
#define SINGLE_REGION_LOG_SIZE   (0x00100000) /* 1MB */
#define LOG_INDEX_OFFSET         (DDR_A55_CONN_PARAM_SIZE)
#define LOG_INDEX_SIZE           (DDR_LOG_INDEX_SIZE) /* 383KB */
#define LOG_ACTIVE_OFFSET        (LOG_INDEX_OFFSET + LOG_INDEX_SIZE)
#define LOG_ACTIVE_SIZE          (DDR_SECFW_LOG_PART_SIZE)
#define LOG_GOLD_OFFSET          (LOG_ACTIVE_OFFSET + LOG_ACTIVE_SIZE)
#define LOG_GOLD_SIZE            (DDR_SECFW_LOG_PART_SIZE)

#define LOG_SIZE            (DDR_SECFW_LOG_PART_SIZE) /* 254KB */
#define LOG_SINGLE_MAX_SIZE 200        /* max size not over 200 */

#define LOG_ITEM (LOG_SIZE / sizeof(log_item_s))
#define REGION_INVALID    0x55aa55aa

#define SECFW_LOG_VER_LEN    4
#define BSBC_DFX_ID_CNT   9

#define LAST_LOG_FILE    0
#define CURRENT_LOG_FILE 1

#define FILE_ID_MAX       384
#define CODE_LINE_MAX     5000
#define INDEX_MAX         (FILE_ID_MAX * CODE_LINE_MAX)
#define INDEX_TABLE_SIZE  (INDEX_MAX * 4) /* 384 * 5000 * 4 byte */
#define SECFW_LOG_WRITE_DONE 1
typedef struct {
    /* DW0~DW1 */
    u64 time_record; /* 时间计数 */

    /* DW2 */
    u32 log_level : 3; /* 日志存储的级别 */
    u32 log_write_flag : 1;   /* 日志的内存写完成标志，防止时间窗口导致参数打印有误 */
    u32 rsvd : 1;   /* 保留1bit */

    u32 log_index : 24; /* 每条日志下标 */
    u32 user_val_num : 3;    /* 内存对齐预留 */

    /* DW3 */
    u16 file_id;       /* 存放文件ID */
    u16 code_line_num; /* 打印代码所在行 */

    /* Dw4~DW7 */
    u32 user_val[4]; /* 根据每种类型的日志条目确定 */
} log_item_s;

typedef struct {
    u32 region_valid;
    u8 l0fw_ver[SECFW_LOG_VER_LEN];
    u8 l1fw_ver[SECFW_LOG_VER_LEN];
    u64 secfw_time;
    u64 bmc_time;
    u32 bsbc_module_dfx[BSBC_DFX_ID_CNT];
} log_param_s;

typedef struct {
    u32 valid : 1;
    u32 offset : 23;
    u32 size : 8;
} index_info_s;

typedef struct {
    cdev_st secfwlog_cdev;
    void __iomem *base;
    char __iomem *index;
    u32 index_length;
    log_item_s __iomem *log_item_base[LOG_FILE_NUM];
    log_item_s __iomem *log_item[LOG_FILE_NUM];
    log_param_s __iomem *log_param[LOG_FILE_NUM];
    char* log[LOG_FILE_NUM];
    u32 offset[LOG_FILE_NUM];
    index_info_s *index_table;
    struct semaphore sem_state;
    struct semaphore alarm_lock;
    struct eventfd_ctx *e_ctx;
    u16 rsvd;
} secfwlog_dev_s;

#endif