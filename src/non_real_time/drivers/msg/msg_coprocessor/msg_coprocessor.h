// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * msg coprocessor
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _MSG_COPRO_H_
#define _MSG_COPRO_H_

/* IO ctrl error type */
typedef enum {
    MSG_COPRO_SUCCESS = 0,
    MSG_COPRO_TX_LEN_OVERFLOW_ERROR,                   /* no more than 4KB */
    MSG_COPRO_TX_LEN_UNDERFLOW_ERROR,                  /* no less than 6B */
    MSG_COPRO_RX_MSG_OVERFLOW_ERROR,                   /* MSG len exceed RX len */
    MSG_COPRO_RX_LEN_UNDERFLOW_ERROR,                  /* no less than 8B */
    MSG_COPRO_TX_TIME_OUT_ERROR = 5,                   /* TX time out for queue full */
    MSG_COPRO_RX_TIME_OUT_ERROR,                       /* RX time out for waiting long time */
    MSG_COPRO_TX_BUFFER_NULL_ERROR,
    MSG_COPRO_RX_BUFFER_NULL_ERROR,
    MSG_COPRO_GET_DATA_BUFFER_ERROR,                   /* get data buffer for core communication error */
    MSG_COPRO_CP_FROM_USER_CMD_ERROR = 10,
    MSG_COPRO_CP_FROM_USER_DATA_ERROR,
    MSG_COPRO_CP_TO_USER_CMD_ERROR,
    MSG_COPRO_CP_TO_USER_DATA_ERROR,
    MSG_COPRO_IO_CMD_NOT_SUPPORT,
    MSG_COPRO_CRC_CHECK_ERROR = 15,
    MSG_COPRO_ENQUEUE_ERROR,
    MSG_COPRO_SN_ERROR,
    MSG_COPRO_COMM_INTERNAL_ERROR,
} sec_copro_error_code_e;

#define MSG_COPRO_TX_MIN_SIZE        8
#define MSG_COPRO_RX_MIN_SIZE        12

#define A55_TO_LINX  0x6
#define LINX_TO_A55  0x5

typedef struct {
    u8 buf[SCMI_MAX_DATA_LEN];
    u32 buf_len;
} msg_payload_s;

#define MSG_QUEUE_DEPTH 256
typedef struct {
    msg_payload_s buf[MSG_QUEUE_DEPTH];
    volatile u32 head;
    volatile u32 tail;
    spinlock_t queue_lock;
} msg_rx_queue_s;

typedef struct {
    msg_rx_queue_s rx_queue;
    u64 rx_drop;
} msg_rx_int_s;

typedef struct {
    void __iomem *scmi_base;
    cdev_st *msg_dev; /* 设备结构体指针 */
    const s8 *msg_dev_name; /* 设备名称 */
    u32 msg_copro_virq;
    struct tasklet_struct active_tasklet;
    struct tasklet_struct reactive_tasklet;
    struct completion msg_completion;
    struct mutex lock;
    spinlock_t msg_lock;
    u32 rcv_len;
    u64 msg_sn;
    msg_rx_int_s *rx_intr;
} scmi_copro_msg_device_info_s;

#endif /* _MSG_COPRO_H_ */
