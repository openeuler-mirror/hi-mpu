// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef MCTP_INT_H
#define MCTP_INT_H

#define MCTP_MAX_VERIFY_NUM      200

typedef enum {
    SINGLE_PACKET = 0,
    HEAD_PACKET = 1,
    MIDDLE_PACKET = 2,
    TAIL_PACKET = 3,
    INVALID_PACKET = 4,
} mctp_packet_class_e;

typedef struct {
    unsigned char msg_type;
    int eid;
    bool find_first_no_use_index;
    bool find_verify_msg_index;
    u32 first_no_use_index;
    u32 verify_msg_index;
} mctp_int_msg_data_s;

typedef struct {
    u32 data_len;
    u32 head;
    u32 tail;
    u32 queue_idx;
} mctp_push_info_s;

typedef struct {
    unsigned char is_use;
    unsigned char tag_owner;
    unsigned char msg_tag;
    unsigned char source_ep_id;
    unsigned char msg_type;
} mctp_verify_msg_s;

typedef struct {
    mctp_verify_msg_s rx_verify_msg[MCTP_MAX_VERIFY_NUM];
    struct tasklet_struct recv_tasklet;
} mctp_int_s;

void init_mctp_interrupt(void *dev);
s32 mctp_irq_register(void *platform_dev, void *dev);
s32 mctp_intr_rx_queue_pop_user(void *queue_info, u8 *queue_data, u32 data_len);

#endif