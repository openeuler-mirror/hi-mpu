// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HISPORT_EXTERN_INTR_H
#define HISPORT_EXTERN_INTR_H

#define INT_MSG_SIZE 8
#define INT_DATA_SIZE 6
#define INT_QUEUE_DEPTH 128
#define MSG_WIDTH_IN_REG 4

typedef struct {
    u8 flag[INT_MSG_SIZE];
    u8 int_info[INT_MSG_SIZE];
    u8 int_data[INT_DATA_SIZE];
} int_message;

typedef struct {
    int_message buf[INT_QUEUE_DEPTH];
    volatile u32 head;
    volatile u32 tail;
    spinlock_t queue_lock;
} int_rx_queue_s;

typedef struct {
    int_rx_queue_s rx_queue;
    u64 rx_drop;
} hisport_int_s;

#define HIS_INT_INFO_GET(base, idx) ((readl(base) >> ((idx) * 8)) & 0xff)

void his_extern_int_interrupt_handler(void *dev);
s32 hisport_extern_int_read(void *dev, unsigned long arg);
s32 extern_int_resource_init(void *dev);

#endif