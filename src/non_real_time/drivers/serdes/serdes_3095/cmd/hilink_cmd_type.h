// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is header file of cmd type.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_CMD_TYPE_H
#define HILINK_CMD_TYPE_H

#include "serdes_usr_api.h"
#include "hilink_api.h"

#define EXTRA_OUT_BUF_SIZE   12
#define OUT_BUF_HEAD_SIZE    12
#define OUT_BUF_SIZE         256
#define BRIEF_OUT_BUF_SIZE   128
#define DUMP_BUF_SIZE        (OUT_BUF_SIZE)

#define MAX_LANE_NUM_IN_MACRO  4

typedef enum {
    HILINK_RW_TYPE_READ     = 0,
    HILINK_RW_TYPE_WRITE    = 1,
    HILINK_RW_TYPE_END
} hilink_rw_type_e;

typedef unsigned int (*hilink_cmd_fun)(const hilink_cmd_in_s *data_in, hilink_out_s *pst_data);

typedef struct {
    unsigned int opcode;
    hilink_cmd_fun cmd_fun;
} hilink_cmd_s;

#endif
