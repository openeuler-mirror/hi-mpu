// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer protocol Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef BT_PROTOCOL_H
#define BT_PROTOCOL_H

#include "bt_usr_api.h"

/* standard protocol */
#define BT_CSR_CTRL_OFFSET_ADDR       0x0
typedef union {
    struct {
        unsigned int clr_wr_ptr : 1;  /* [0] */
        unsigned int clr_rd_ptr : 1;  /* [1] */
        unsigned int h2b_ant : 1;     /* [2] */
        unsigned int b2h_ant : 1;     /* [3] */
        unsigned int bt_sms_ant : 1;  /* [4] */
        unsigned int oem0 : 1;        /* [5] */
        unsigned int h_busy : 1;      /* [6] */
        unsigned int b_busy : 1;      /* [7] */
        unsigned int reserved_0 : 24; /* [31..8] */
    } bits;
    unsigned int val;
} u_bt_ctrl;

#define BT_CSR_BMC2HOST_OFFSET_ADDR   0x4
typedef union {
    struct {
        unsigned int host2bmc : 8;    /* [7..0] */
        unsigned int reserved_0 : 24; /* [31..8] */
    } bits;
    unsigned int u32;
} u_bt_host2bmc;

#define BT_CSR_HOST2BMC_OFFSET_ADDR   0x4
typedef union {
    struct {
        unsigned int bmc2host : 8;    /* [7..0] */
        unsigned int reserved_0 : 24; /* [31..8] */
    } bits;
    unsigned int u32;
} u_bt_bmc2host;

#define BT_CSR_INTMASK_OFFSET_ADDR    0x8
typedef union {
    struct {
        unsigned int b2h_irq_en : 1;  /* [0] */
        unsigned int b2h_irq : 1;     /* [1] */
        unsigned int reserved_0 : 1;  /* [2] */
        unsigned int reserved_1 : 1;  /* [3] */
        unsigned int reserved_2 : 1;  /* [4] */
        unsigned int reserved_3 : 2;  /* [6..5] */
        unsigned int bmc_hwrst : 1;   /* [7] */
        unsigned int reserved_4 : 24; /* [31..8] */
    } bits;
    unsigned int u32;
} u_bt_intmask;

#define BT_CSR_BMC_INT_EN_OFFSET_ADDR 0xC
typedef union {
    struct {
        unsigned int h2b_int_en : 1;  /* [0] */
        unsigned int reserved_0 : 31; /* [31..1] */
    } bits;
    unsigned int u32;
} u_bmc_int_en;

typedef struct {
    unsigned char len;
    unsigned char lun : 2;
    unsigned char netfn : 6;
    unsigned char seq;
    unsigned char cmd;
} bt_message_s;

typedef struct {
    bt_message_s msg;
    unsigned char data[IPMI_MAX_MSG_LENGTH - sizeof(bt_message_s)];
} bt_request_s;

typedef struct {
    bt_message_s msg;
    unsigned char compcode;
    unsigned char data[(IPMI_MAX_MSG_LENGTH - sizeof(bt_message_s)) - 1];
} bt_response_s;

#define BT_MAX_RECV_TIMEOUT 0xffff
#define BT_MAX_SEND_TIMEOUT 0xffff

#define BT_DATA_MAX_SIZE  256

/* 最小BT请求大小 */
#define MIN_BTREQUEST_SIZE 3

/* 最小BT响应大小 */
#define MIN_BTRESPONSE_SIZE 4

/* 20个毫秒内，已经足够HOST完成对BMC响应的接收了 */
#define BT_TIMEOUT_WAIT_HOSTACK 2

/* 错误信息 */
#define BT_ERROR_RX_1       1
#define BT_ERROR_RX_2       2
#define BT_ERROR_TX_1       3
#define BT_ERROR_TX_2       4
#define BT_ERROR_SHORT      5
#define BT_ERROR_LONG       6
#define BT_ERROR_DISCARD    7
#define BT_ERROR_COPYTOUSER 8
#define BT_ERROR_COPYFRUSER 9
#define BT_ERROR_RESTARTSYS 10
#define BT_ERROR_TIMEOUT    11

/* 最大错误描述长度 */
#define MAX_ERRORDESC_SIZE 64

/* BT状态机 */
#define BT_STATE_IDLE     0
#define BT_STATE_RX_START 1
#define BT_STATE_RX_BYTES 2
#define BT_STATE_RX_END   3
#define BT_STATE_TX_WAIT  4
#define BT_STATE_TX_BYTES 5
#define BT_STATE_TX_END   6
#define BT_STATE_ERROR    7

#endif