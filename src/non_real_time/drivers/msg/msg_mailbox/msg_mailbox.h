// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: msg secure r52 files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _MSG_MAILBOX_H_
#define _MSG_MAILBOX_H_

#include "msg_scm3_user_api.h"
#include "msg_scmi.h"

/* IO ctrl error type */
typedef enum {
    MSG_MAILBOX_SUCCESS = 0,
    MSG_MAILBOX_TX_LEN_OVERFLOW_ERROR,                   /* no more than 4KB */
    MSG_MAILBOX_TX_LEN_UNDERFLOW_ERROR,                  /* no less than 6B */
    MSG_MAILBOX_RX_MSG_OVERFLOW_ERROR,                   /* MSG len exceed RX len */
    MSG_MAILBOX_RX_LEN_UNDERFLOW_ERROR,                  /* no less than 8B */
    MSG_MAILBOX_TX_TIME_OUT_ERROR = 5,                   /* TX time out for queue full */
    MSG_MAILBOX_RX_TIME_OUT_ERROR,                       /* RX time out for waiting long time */
    MSG_MAILBOX_TX_BUFFER_NULL_ERROR,
    MSG_MAILBOX_RX_BUFFER_NULL_ERROR,
    MSG_MAILBOX_GET_DATA_BUFFER_ERROR,                   /* get data buffer for core communication error */
    MSG_MAILBOX_CP_FROM_USER_CMD_ERROR = 10,
    MSG_MAILBOX_CP_FROM_USER_DATA_ERROR,
    MSG_MAILBOX_CP_TO_USER_CMD_ERROR,
    MSG_MAILBOX_CP_TO_USER_DATA_ERROR,
    MSG_MAILBOX_IO_CMD_NOT_SUPPORT,
    MSG_MAILBOX_COMM_INTERNAL_ERROR = 15,
    MSG_MAILBOX_DIGEST_CHECK_ERROR,
    MSG_MAILBOX_SN_CHECK_ERROR,
    MSG_MAILBOX_SAR_SLICE_SEND_REQ_FILL_ERROR,
    MSG_MAILBOX_SAR_SLICE_SEND_ERROR,
    MSG_MAILBOX_SAR_SLICE_SEND_RSP_CHECK_ERROR,
    MSG_MAILBOX_SAR_SLICE_RECV_ERROR,
    MSG_MAILBOX_SAR_SLICE_RECV_RSP_CHECK_ERROR,
    MSG_MAILBOX_SAR_SLICE_RECV_RSP_FILL_ERROR,
} sec_mailbox_error_code_e;

typedef void (*p_coremsg_handle)(void *msg_buf);

#define MSG_MAILBOX_TX_MIN_SIZE        6
#define MSG_MAILBOX_RX_MIN_SIZE        8

#define HISS_TO_A55 0x2
#define A55_TO_HISS 0x1

typedef struct {
    void __iomem *scmi_base;
    cdev_st *msg_dev; /* 设备结构体指针 */
    const s8 *msg_dev_name; /* 设备名称 */
    u32 msg_mailbox_intercore_virq;
    struct completion msg_completion;
    u32 rcv_len;
    u32 notify_val;
    u64 msg_sn;
    struct mutex lock;
} scmi_mailbox_msg_device_info_s;

typedef struct {
    struct workqueue_struct *msg_wq;      /* 接收消息的工作队列 */
    struct delayed_work msg_delayed_work; /* 延迟任务 */
} msg_work_queue_s;

typedef struct {
    u8 buf[SCMI_MAX_DATA_LEN];
    u32 buf_len;
} msg_payload_s;

s32 mailbox_wait_for_interaction_status(void);
void mailbox_init_multi_interaction_status(void);
s32 msg_send_and_wait_resp(msg_buf_info_s *msg_data);
s32 msg_cpy_to_user(void *user_buf, SEC_MODULE_CMD_S *user_cmd, const void *data, u32 data_len);
s32 msg_sec_module_cmd_cpy_to_user(void *user_buf, SEC_MODULE_CMD_S *user_cmd, const void *data, u32 data_len);
s32 msg_send_to_security_fw(void *msg, u32 msg_len, void *usr_buf, u32 usr_buf_len, u32 *rcv_len);
s32 msg_sec_module_cmd_handle(unsigned long buf);
void msg_dfx_dump(void *arg);

#endif /* _MSG_MAILBOX_H_ */
