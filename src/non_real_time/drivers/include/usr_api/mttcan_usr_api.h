// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mttcan module user interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __MTTCAN_USR_API_H_
#define __MTTCAN_USR_API_H_

#define MTTCAN_IOC_MAGIC                'm'

#define MTTCAN_CMD_RESET            _IOW(MTTCAN_IOC_MAGIC, 0, mttcan_cmd_header_s)
#define MTTCAN_CMD_SET_SIDFC        _IOW(MTTCAN_IOC_MAGIC, 1, mttcan_cmd_header_s)
#define MTTCAN_CMD_GET_SIDFC        _IOR(MTTCAN_IOC_MAGIC, 1, mttcan_cmd_header_s)
#define MTTCAN_CMD_SET_XIDFC        _IOW(MTTCAN_IOC_MAGIC, 2, mttcan_cmd_header_s)
#define MTTCAN_CMD_GET_XIDFC        _IOR(MTTCAN_IOC_MAGIC, 2, mttcan_cmd_header_s)
#define MTTCAN_CMD_SET_MULTIF       _IOW(MTTCAN_IOC_MAGIC, 3, mttcan_cmd_header_s)
#define MTTCAN_CMD_GET_MULTIF       _IOR(MTTCAN_IOC_MAGIC, 3, mttcan_cmd_header_s)
#define MTTCAN_CMD_SEND             _IOW(MTTCAN_IOC_MAGIC, 4, mttcan_cmd_header_s)
#define MTTCAN_CMD_RECEIVE          _IOR(MTTCAN_IOC_MAGIC, 4, mttcan_cmd_header_s)
#define MTTCAN_CMD_GET_STATUS       _IOR(MTTCAN_IOC_MAGIC, 5, mttcan_cmd_header_s)

#define MTTCAN_MULTI_SEND_MAX           10
#define MTTCAN_MULTI_RECV_MAX           128

#define MTTCAN_SEND_FLAG_FD         BIT(0)

#define MTTCAN_FLT_CFG_DIS        0
#define MTTCAN_FLT_CFG_ACC        1
#define MTTCAN_FLT_CFG_REJ        3

#define MTTCAN_FLT_TYPE_RANGE        0
#define MTTCAN_FLT_TYPE_DUAL         1
#define MTTCAN_FLT_TYPE_MASK         2

typedef union {
    struct {
        u32 id1 : 29;
        u32 cfg : 3;        /* 0: disable; 1: accept; 3: reject */
        u32 id2 : 29;
        u32 rsvd : 1;
        u32 type : 2;       /* 0: range; 1: dual; 2: mask */
    };
    struct {
        u32 v0;
        u32 v1;
    };
    u64 val;
} mttcan_cmd_xid_filter_u;

typedef union {
    struct {
        u32 id2 : 11;
        u32 rsvd : 5;
        u32 id1 : 11;
        u32 cfg : 3;        /* 0: disable; 1: accept; 3: reject */
        u32 type : 2;       /* 0: range; 1: dual; 2: mask */
    };
    u32 val;
} mttcan_cmd_sid_filter_u;

typedef struct {
    u32 flags;      /* 发送标记，使用掩码MTTCAN_SEND_FLAG_XXX */
    union {
        struct canfd_frame cfd_frame;
        struct can_frame c_frame;
    };
} mttcan_send_frame_s;

typedef struct {
    u64 lec_type_stuff_err_cnt;
    u64 lec_type_form_err_cnt;
    u64 lec_type_ack_err_cnt;
    u64 lec_type_bit0_err_cnt;
    u64 lec_type_bit1_err_cnt;
    u64 lec_type_crc_err_cnt;
    u64 rx_fifo_lost_err_cnt;
    u64 rx_kfifo_full_cnt;
    u64 unknow_err_cnt;
    u64 tx_buffer_full_err_cnt;
    u64 tx_kfifo_full_cnt;
    u64 rx_tasklet_delay2ms_cnt;
    u64 rx_tasklet_delay5ms_cnt;
    u64 tx_fifo_lost_err_cnt;
    u64 rx_pkt_to_netif;
    u64 rx_pkt_to_rcv_queue;
} mttcan_status_cnt_s;

typedef struct {
    u32 cmd;
    union {
        u32 flt_idx;    /* 配置filter的索引 */
        u32 flt_num;    /* 指定获取filter的数量，需要等于支持过滤规则的数量 */
        u32 multi;      /* 是否使能多帧收发 */
        u32 fnum;       /* 指定收发帧的数量 */
    };
    void *buf;
} mttcan_cmd_header_s;

#define SID_FILTER_ELEMENT_NUM  32
#define XID_FILTER_ELEMENT_NUM  16

#endif
