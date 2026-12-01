// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file defines the HiLink universal processing functions in ubmc mode.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_CMD_COMMON_H
#define HILINK_CMD_COMMON_H


#include "hilink_cmd_type.h"

typedef enum {
    NEED_CHIP_ID = 0x1,
    NEED_MACRO_ID = 0x2,
    NEED_LANE_ID = 0x4,
    NEED_SUB_CMD = 0x8,
    NEED_VAL = 0x10,
    NEED_ADDR = 0x20,
    NEED_RSVD = 0x40
} hilink_check_param_e;

u32 hilink_input_para_check(const hilink_cmd_in_s *data_in, hilink_out_s *data_out, unsigned int param_mask);
#endif