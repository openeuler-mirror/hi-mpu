// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is the common external head of log functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef HILINK_LOG_H
#define HILINK_LOG_H

#include "osal.h"
#include "hilink_error_code.h"
#include "hilink_ubmc_api.h"

typedef enum {
    LOG_TYPE_DATA = 0,
    LOG_TYPE_STRING = 1,
    LOG_TYPE_END
} log_type_e;

/* Append data to the output buffer, and specify the output type as binary data.
   This interface cannot be mixed with log_append_str_to_out. */
unsigned int log_append_data_to_out(hilink_out_s *buf, unsigned int ret_val, void *data, unsigned int data_len);

/* Append data to the output buffer, and specify the output type as string.
   This interface cannot be mixed with log_append_data_to_out. */
unsigned int log_append_str_to_out(hilink_out_s *buf, unsigned int ret_val, const char *format, ...);


/* OTHER LOG PRINT DEFINE */

/* debug print control */
#define HILINK_PRINT_LEVEL_ALL             (0)
#define HILINK_PRINT_LEVEL_DEBUG           (1)
#define HILINK_PRINT_LEVEL_INFO            (2)
#define HILINK_PRINT_LEVEL_ERROR           (3)
#define HILINK_PRINT_LEVEL_NONE            (4)

#ifndef HILINK_PRINT_LEVEL
    #define HILINK_PRINT_LEVEL HILINK_PRINT_LEVEL_NONE
#endif

#if HILINK_PRINT_LEVEL > HILINK_PRINT_LEVEL_DEBUG
    #define HILINK_DEBUG(fmt, args...)
#else
    #define HILINK_DEBUG(fmt, args...)    osal_printf(fmt, ## args)
#endif

#if HILINK_PRINT_LEVEL > HILINK_PRINT_LEVEL_INFO
    #define HILINK_INFO(fmt, args...)
#else
    #define HILINK_INFO(fmt, args...)    osal_printf(fmt, ## args)
#endif

#if HILINK_PRINT_LEVEL > HILINK_PRINT_LEVEL_ERROR
    #define HILINK_ERROR(fmt, args...)
#else
    #define HILINK_ERROR(fmt, args...)    osal_printf(fmt, ## args)
#endif

#define HILINK_CHECK_PARA(condition, err_code)    do { \
    if (condition) { \
        HILINK_ERROR("Serdes para err %s %d: %s\r\n", (const char*)__FUNCTION__, __LINE__, #condition); \
        return (u32)(err_code); \
    } \
} while (0)

#define HILINK_RETURN_FAIL_RET(ret_code, err_code)   return (((ret_code) << 4) + (u32)(err_code))

#define HILINK_CHECK_ADD_BOUNDARY(a, b, c, err_code)       do { \
    if ((c) < (a) || (c) < (b)) { \
        HILINK_ERROR("Serdes para err %s %d: %s\r\n", (const char*)__FUNCTION__, __LINE__, (c) < (a) || (c) < (b)); \
        return (u32)(err_code); \
    } \
} while (0)

#ifdef HILINK_FUNC_DEBUG_EN
#define HILINK_PROCESS_DEBUG HILINK_DEBUG
#else
#define HILINK_PROCESS_DEBUG(fmt, args...)
#endif

#define HILINK_CHK_RET(op, err_code) do {  \
    u32 return_val;  \
    if ((return_val = (u32)(op)) > SERDES_OK) { \
        HILINK_PROCESS_DEBUG("Serdes chk err %s %d: %s ret 0x%x\r\n", \
            (const char*)__FUNCTION__, __LINE__, #op, return_val); \
        HILINK_RETURN_FAIL_RET((return_val), (err_code)); \
    } \
} while (0)

#define HILINK_FAIL_RET(err_code) do { \
    HILINK_ERROR("Serdes fail err %s %d\r\n", (const char*)__FUNCTION__, __LINE__); \
    return (u32)(err_code); \
} while (0)

#define HILINK_CHECK_PARAM_OVERFLOW(a, b, err_code)       do { \
    if ((a) > (b)) { \
        HILINK_ERROR("Serdes para err %s %d: %s\r\n", (const char*)__FUNCTION__, __LINE__, (a) > (b)); \
        return (u32)(err_code); \
    } \
} while (0)

#define OUT_STR_LENGTH 10240
#endif