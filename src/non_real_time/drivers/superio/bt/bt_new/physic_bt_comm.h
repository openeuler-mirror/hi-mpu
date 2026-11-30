// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer physic handler Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef PHYSIC_BT_COMM_H
#define PHYSIC_BT_COMM_H

typedef struct {
    /* btc采用gpio中断，需要对应pin脚 */
    u32 b2h_reset_irq_pin;
    u32 h2b_reset_irq_pin;
    u32 b2h_irq_pin;
    u32 h2b_irq_pin;
    u32 b2h_ctrl_offset;
    u32 h2b_ctrl_offset;
    u32 b2h_data_offset;
    u32 h2b_data_offset;
} btc_param_s;

typedef struct {
    void __iomem *base;
    u16 bt_id;
    volatile u32 state;
    volatile bt_request_s req;
    struct semaphore write_access_sem;
    struct semaphore read_access_sem;
    wait_queue_head_t rwait_queue;
    wait_queue_head_t wwait_queue;
    spinlock_t r_lock;
    spinlock_t reg_lock;
    btc_param_s param;
    void *parent;
    u32 irq;
} phy_bt_priv_s;

s32 physic_bt_send_data(void *bt_priv, const char *buf, u32 len, u32 timeout);
s32 physic_bt_recv_data(void *bt_priv, char __user *buf, size_t count, u32 timeout);
void physic_bt_set_sms_ant(void *bt_priv, u8 sms_ant);
s32 physic_bt_init(void *bt_priv);
s32 physic_bt_exit(void *bt_priv);
irqreturn_t physic_bt_irq_handler(phy_bt_priv_s *bt_priv);
s32 physic_bt_send_data_prepare(phy_bt_priv_s *bt_priv, const char *buf, u32 len,
                                u32 timeout, bt_response_s *bt_response);
s32 bt_priv_init(struct device *dev, phy_bt_priv_s *priv_bt, u32 idx);

#endif