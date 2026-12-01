// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is the definition of error code. All hilink files uniformly.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_ERROR_CODE_H
#define HILINK_ERROR_CODE_H

#define SERDES_OK                                   0
#define SERDES_ERROR                                1
#define SERDES_TIMEOUT                              5
#define SERDES_NULL                                 14

/* Error codes used by internal functions */
typedef enum {
    HILINK_ERR_CODE_01 = 0x00000001,
    HILINK_ERR_CODE_02,
    HILINK_ERR_CODE_03,
    HILINK_ERR_CODE_04,
    HILINK_ERR_CODE_05,
    HILINK_ERR_CODE_06,
    HILINK_ERR_CODE_07,
    HILINK_ERR_CODE_08,
    HILINK_ERR_CODE_09,
    HILINK_ERR_CODE_10,
    HILINK_ERR_CODE_11,
    HILINK_ERR_CODE_12,
    HILINK_ERR_CODE_13,
    HILINK_ERR_CODE_14,
    HILINK_ERR_CODE_15
} hilink_code_err_num_e;


#endif
