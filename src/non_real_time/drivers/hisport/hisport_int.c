// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/jiffies.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>

#include "comm_knl_api.h"
#include "log_api.h"
#include "hisport_hw.h"
#include "hisport_core.h"
#include "hisport_int.h"

s32 extern_int_resource_init(void *dev)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_int_s *intr = NULL;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return -EINVAL;
    }

    intr = devm_kzalloc(hisport_dev->dev, sizeof(hisport_int_s), GFP_KERNEL);
    if (!intr) {
        LOG(LOG_ERROR, "hisport intr kzalloc failed");
        return -ENOMEM;
    }

    spin_lock_init(&intr->rx_queue.queue_lock);
    hisport_dev->intr = intr;

    return 0;
}

static inline u32 int_get_rx_queue_count(u32 head, u32 tail, u32 size)
{
    return (tail + size - head) % size;
}

static s32 intr_rx_queue_push(int_rx_queue_s *queue, int_message *from)
{
    unsigned long flags = 0;
    s32 ret = 0;

    spin_lock_irqsave(&queue->queue_lock, flags);
    if (int_get_rx_queue_count(queue->head, queue->tail, INT_QUEUE_DEPTH) >= INT_QUEUE_DEPTH - 1) {
        LOG(LOG_ERROR, "hisport intr rx queue full");
        ret = -ENOMEM;
        goto exit;
    }

    if (memcpy_s(&queue->buf[queue->tail], sizeof(int_message),
                 from, sizeof(int_message))) {
        LOG(LOG_ERROR, "hisport intr rx queue push memcpy_s failed");
        ret = -EFAULT;
        goto exit;
    }

    queue->tail = (queue->tail + 1) % INT_QUEUE_DEPTH;

exit:
    spin_unlock_irqrestore(&queue->queue_lock, flags);
    return ret;
}

static s32 intr_rx_queue_pop_user(int_rx_queue_s *queue, unsigned long arg)
{
    int_message tmp_msg = { 0 };
    unsigned long flags = 0;

    spin_lock_irqsave(&queue->queue_lock, flags);
    if (int_get_rx_queue_count(queue->head, queue->tail, INT_QUEUE_DEPTH) == 0) {
        spin_unlock_irqrestore(&queue->queue_lock, flags);
        return -EAGAIN;
    }

    if (memcpy_s(&tmp_msg, sizeof(int_message),
                 &queue->buf[queue->head], sizeof(int_message))) {
        LOG(LOG_ERROR, "hisport intr rx queue pop user memcpy_s failed");
        spin_unlock_irqrestore(&queue->queue_lock, flags);
        return -EFAULT;
    }

    queue->head = (queue->head + 1) % INT_QUEUE_DEPTH;
    spin_unlock_irqrestore(&queue->queue_lock, flags);

    if (copy_to_user((void __user*)(uintptr_t)arg, &tmp_msg, sizeof(int_message))) {
        LOG(LOG_ERROR, "hisport stream rx copy to user failed.");
        return -EFAULT;
    }

    return 0;
}


void his_extern_int_interrupt_handler(void *dev)
{
    u32 i, int_flag, info_offset, data_offset, idx;
    hisport_dev_s *hisport_dev = dev;
    int_message msg_buf = { 0 };
    hisport_int_s *intr = NULL;

    if (!hisport_dev->intr) {
        LOG(LOG_ERROR, "can not find hisport_dev intr");
        return;
    }
    intr = (hisport_int_s *)hisport_dev->intr;

    int_flag = readl(hisport_dev->base + CPLD_INT_FLAG);
    for (i = 0; i < INT_MSG_SIZE; i++) {
        if (int_flag & BIT(i)) {
            int_flag |= BIT(i + CPLD_INT_FLAG_TX_OFFSET);
            msg_buf.flag[i] = 1;
        }
        info_offset = (i < MSG_WIDTH_IN_REG) ? CPLD_INT_INFO_0 : CPLD_INT_INFO_1;
        data_offset = (i < MSG_WIDTH_IN_REG) ? CPLD_INT_DATA_0 : CPLD_INT_DATA_1;
        idx = (i < MSG_WIDTH_IN_REG) ? i : i - MSG_WIDTH_IN_REG;
        msg_buf.int_info[i] = HIS_INT_INFO_GET(hisport_dev->base + info_offset, idx);
        if (i < INT_DATA_SIZE) {
            msg_buf.int_data[i] = HIS_INT_INFO_GET(hisport_dev->base + data_offset, idx);
        }
    }

    if (intr_rx_queue_push(&intr->rx_queue, &msg_buf)) {
        intr->rx_drop++;
        LOG(LOG_ERROR, "hisport intr rx queue push failed cnt: %llu.", intr->rx_drop);
    }

    /* send clean cpld intr frame */
    writel(int_flag, hisport_dev->base + CPLD_INT_FLAG);
    /* clean cpld intr */
    writel(INT_CPLD_INT, hisport_dev->base + HIS_COMMON_INT);

    return;
}

s32 hisport_extern_int_read(void *dev, unsigned long arg)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_int_s *intr = NULL;
    s32 ret;

    if (!hisport_dev->intr) {
        LOG(LOG_ERROR, "can not find hisport_dev intr");
        return -EINVAL;
    }
    intr = (hisport_int_s *)hisport_dev->intr;

    for (;;) {
        ret = intr_rx_queue_pop_user(&intr->rx_queue, arg);
        if (ret == -EAGAIN) {
            if (!signal_pending(current)) {
                /* sleep 10 ms */
                msleep(10);
                continue;
            }
            return -ERESTARTSYS;
        }
        break;
    }

    return ret;
}