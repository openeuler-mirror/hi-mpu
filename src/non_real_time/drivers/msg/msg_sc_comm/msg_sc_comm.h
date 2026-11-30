// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: msg secure r52 coreMessage driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _MSG_SC_COMM_H_
#define _MSG_SC_COMM_H_

/* IO ctrl error type */
typedef enum {
    MSG_SUCCESS = 0,
    MSG_TX_LEN_OVERFLOW_ERROR,                   /* no more than 4KB */
    MSG_TX_LEN_UNDERFLOW_ERROR,                  /* no less than 6B */
    MSG_RX_MSG_OVERFLOW_ERROR,                   /* MSG len exceed RX len */
    MSG_RX_LEN_UNDERFLOW_ERROR,                  /* no less than 8B */
    MSG_TX_TIME_OUT_ERROR = 5,                   /* TX time out for queue full */
    MSG_RX_TIME_OUT_ERROR,                       /* RX time out for waiting long time */
    MSG_TX_BUFFER_NULL_ERROR,
    MSG_RX_BUFFER_NULL_ERROR,
    MSG_GET_DATA_BUFFER_ERROR,                   /* get data buffer for core communication error */
    MSG_CP_FROM_USER_CMD_ERROR = 10,
    MSG_CP_FROM_USER_DATA_ERROR,
    MSG_CP_TO_USER_CMD_ERROR,
    MSG_CP_TO_USER_DATA_ERROR,
    MSG_IO_CMD_NOT_SUPPORT,
    MSG_COMM_INTERNAL_ERROR,
}sec_msg_error_code_e;

extern s32 msg_sec_module_cmd_handle(unsigned long buf);
extern s32 msg_sec_module_sar_cmd_handle(unsigned long buf);

#endif /* _MSG_SC_COMM_H_ */