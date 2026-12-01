// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __MSG_SAR_MAILBOX_H__
#define __MSG_SAR_MAILBOX_H__

typedef struct {
    msg_user_head_s hd;
    u8 slice_num;
    u8 slice_idx;
    u16 rsvd;
    u16 data_len;
    u8 data[MAILBOX_MAX_SLICE_DATA_SIZE];
    u32 usr_rsvd;
    u64 sn;
    u16 crc_16;
} __attribute__((packed)) sec_slice_send_msg_req_s; /* 2072byte */

typedef struct {
    msg_user_head_s hd;
    u16 resp_code;
    u8 receive_status;
    u8 slice_num;
    u16 rsvd;
    u64 sn;
    u16 crc_16;
} __attribute__((packed)) sec_slice_send_msg_resp_s; /* 20byte */

typedef struct {
    msg_user_head_s hd;
    u16 rsvd;
    u64 sn;
    u16 crc_16;
} __attribute__((packed)) sec_slice_receive_msg_req_s; /* 16byte */

typedef struct {
    msg_user_head_s hd;
    u16 resp_code;
    u8 slice_num;
    u8 slice_idx;
    u16 rsvd;
    u16 data_len;
    u8 data[MAILBOX_MAX_SLICE_DATA_SIZE];
    u16 usr_rsvd;
    u64 sn;
    u16 crc_16;
} __attribute__((packed)) sec_slice_receive_msg_resp_s; /* 2072byte */

s32 msg_sec_module_sar_cmd_handle(unsigned long buf);

#endif // __MSG_SAR_MAILBOX_H__