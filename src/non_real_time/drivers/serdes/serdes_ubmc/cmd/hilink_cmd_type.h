// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is header file of cmd type.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_CMD_TYPE_H
#define HILINK_CMD_TYPE_H

#include "hilink_ubmc_api.h"
#include "msg_scm3_user_api.h"

#define EXTRA_OUT_BUF_SIZE   12
#define OUT_BUF_HEAD_SIZE    12
#define CMD_ARRAY_BUF_SIZE   64
#define OUT_BUF_SIZE         256
#define BRIEF_OUT_BUF_SIZE   128
#define DUMP_BUF_SIZE        (OUT_BUF_SIZE)

#define MAX_LANE_NUM_IN_MACRO  4

typedef enum {
    HILINK_RW_TYPE_READ     = 0,
    HILINK_RW_TYPE_WRITE    = 1,
    HILINK_RW_TYPE_END
} hilink_rw_type_e;

typedef struct {
    unsigned int chip_id      : 16;
    unsigned int macro_id     : 16;
    unsigned int start_sds_id : 16;
    unsigned int sds_num      : 16;
} hilink_cmd_general_s;

typedef struct {
    char *fw_data;
    unsigned int fw_len;
} hilink_fw_load_s;

typedef struct {
    hilink_cmd_general_s cmd_para;

    unsigned int cmd_type : 8;
    unsigned int sub_cmd  : 8;
    unsigned int rw       : 1;         /* 0: read, 1: write */
    unsigned int rsvd     : 15;

    unsigned int val;
    union {
        char field[CMD_ARRAY_BUF_SIZE];
        unsigned int addr;
        void *ex_param; /* Extended parameters */
    };
    hilink_fw_load_s fw_load;
} __attribute__((packed)) hilink_cmd_in_s;

typedef struct {
    msg_user_head_s sec_cmd_head;
    hilink_cmd_in_s hilink_cmd;
} __attribute__((packed)) hilink_sec_cmd_in_s;

typedef unsigned int (*hilink_cmd_fun)(const hilink_cmd_in_s *data_in, hilink_out_s *pst_data);

typedef struct {
    unsigned int opcode;
    hilink_cmd_fun cmd_fun;
} hilink_cmd_s;

#endif
