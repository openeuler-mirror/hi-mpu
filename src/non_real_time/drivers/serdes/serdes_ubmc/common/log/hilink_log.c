// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is implementation of log functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "hilink_log.h"
#include <linux/stdarg.h>

static unsigned int log_append_ret_val(hilink_out_s *buf, unsigned int ret_val, log_type_e data_type)
{
    if (buf != NULL) {
        buf->type = (unsigned int)data_type; /* 0: Out buffer is specified as binary datas */
        buf->ret_val |= ret_val;
        return SERDES_OK;
    }
    return HILINK_ERR_CODE_01;
}

/* Append data to the output buffer, and specify the output type as string.
   This interface cannot be mixed with log_append_data_to_out. */
unsigned int log_append_str_to_out(hilink_out_s *buf, unsigned int ret_val, const char *format, ...)
{
    signed int temp_offset = 0;
    unsigned int temp_length = 0;
    va_list arglist = {0};

    if (format == NULL) {
        return log_append_ret_val(buf, ret_val, LOG_TYPE_STRING);
    }
    va_start(arglist, format);
    if (buf == NULL) {
        (void)osal_vprintf(format, arglist);
        va_end(arglist);
        return SERDES_OK;
    }
    buf->type = LOG_TYPE_STRING; /* 1: Out buffer is specified as a string */
    buf->ret_val |= ret_val;
    HILINK_CHECK_PARAM_OVERFLOW(buf->result_offset, OUT_STR_LENGTH, HILINK_ERR_CODE_01);
    HILINK_CHECK_PARAM_OVERFLOW(buf->str_len, OUT_STR_LENGTH, HILINK_ERR_CODE_02);
    if (buf->str_len <= buf->result_offset + 1) {
        osal_printf("log_append_string_to_out error: buffer is too small\n");
        va_end(arglist);
        return HILINK_ERR_CODE_03;
    }
    temp_offset = vsprintf_s(buf->out_str + buf->result_offset, buf->str_len - buf->result_offset, format, arglist);
    va_end(arglist);
    if (temp_offset < 0) {
        return HILINK_ERR_CODE_04;
    }
    temp_length = buf->result_offset + (unsigned int)temp_offset;
    HILINK_CHECK_ADD_BOUNDARY(buf->result_offset, (unsigned int)temp_offset, temp_length, HILINK_ERR_CODE_05);
    buf->result_offset = temp_length;

    return SERDES_OK;
}

static void log_print_data_u8(void *data, unsigned int data_len)
{
    unsigned int i;
    unsigned char *p = (unsigned char *)data;

    for (i = 0; i < data_len; i++) {
        if ((i & 0x3) == 0) {
            osal_printf("\n");
        }
        osal_printf("%x ", p[i]);
    }
}

/* Append data to the output buffer, and specify the output type as binary data.
   This interface cannot be mixed with log_append_str_to_out. */
unsigned int log_append_data_to_out(hilink_out_s *buf, unsigned int ret_val, void *data, unsigned int data_len)
{
    char *pdata = NULL;
    unsigned int temp_length = 0;
    if (data == NULL || data_len == 0) {
        return log_append_ret_val(buf, ret_val, LOG_TYPE_DATA);
    }
    if (buf == NULL) {
        log_print_data_u8(data, data_len);
        return SERDES_OK;
    }
    buf->type = LOG_TYPE_DATA; /* 0: Out buffer is specified as binary datas */
    buf->ret_val |= ret_val;
    HILINK_CHECK_PARAM_OVERFLOW(buf->result_offset, OUT_STR_LENGTH, HILINK_ERR_CODE_01);
    HILINK_CHECK_PARAM_OVERFLOW(buf->str_len, OUT_STR_LENGTH, HILINK_ERR_CODE_02);
    pdata = (char*)(buf->out_str + buf->result_offset);
    temp_length = buf->result_offset + data_len;
    HILINK_CHECK_ADD_BOUNDARY(buf->result_offset, data_len, temp_length, HILINK_ERR_CODE_03);
    if (buf->str_len <= temp_length) {
        osal_printf("log_append_data_to_out error: buffer is too small\n");
        return HILINK_ERR_CODE_04;
    }

    HILINK_CHK_RET(memcpy_s(pdata, buf->str_len - buf->result_offset, data, data_len), HILINK_ERR_CODE_05);
    buf->result_offset += data_len;
    return SERDES_OK;
}
