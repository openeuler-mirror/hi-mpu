// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer physical handle Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/interrupt.h>
#include <linux/jiffies.h>
#include <linux/semaphore.h>
#include <linux/spinlock.h>
#include <linux/uaccess.h>
#include <linux/wait.h>

#include "comm_knl_api.h"
#include "bt_protocol.h"
#include "physic_bt_comm.h"

s32 bt_priv_init(struct device *dev, phy_bt_priv_s *priv_bt, u32 idx)
{
    priv_bt->base = devm_of_iomap(dev, dev->of_node, idx, NULL);
    if (IS_ERR(priv_bt->base)) {
        LOG(LOG_ERROR, "bt map resource failed");
        return -ENODEV;
    }
    init_mutex(&priv_bt->write_access_sem);
    init_mutex(&priv_bt->read_access_sem);
    spin_lock_init(&priv_bt->r_lock);
    spin_lock_init(&priv_bt->reg_lock);
    init_waitqueue_head(&priv_bt->rwait_queue);
    init_waitqueue_head(&priv_bt->wwait_queue);
    priv_bt->bt_id = idx;

    return 0;
}

static void physic_bt_set_busy(phy_bt_priv_s *bt_priv)
{
    u_bt_ctrl bt_ctrl;

    bt_ctrl.val = readl(bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
    if (bt_ctrl.bits.b_busy) {
        return;
    }

    bt_ctrl.val = 0;
    bt_ctrl.bits.b_busy = 1;

    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
}

static void physic_bt_clr_busy(phy_bt_priv_s *bt_priv)
{
    u_bt_ctrl bt_ctrl;

    bt_ctrl.val = readl(bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
    if (!bt_ctrl.bits.b_busy) {
        return;
    }

    bt_ctrl.val = 0;
    bt_ctrl.bits.b_busy = 0x1;

    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
}

static void physic_bt_clr_oem(phy_bt_priv_s *bt_priv)
{
    u_bt_ctrl bt_ctrl;

    bt_ctrl.val = readl(bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
    if (!bt_ctrl.bits.oem0) {
        return;
    }

    bt_ctrl.val = 0;
    bt_ctrl.bits.oem0 = 1;

    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
}

static void physic_bt_clr_h2b_ant(phy_bt_priv_s *bt_priv)
{
    u_bt_ctrl bt_ctrl;

    bt_ctrl.val = readl(bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
    if (!bt_ctrl.bits.h2b_ant) {
        return;
    }

    bt_ctrl.val = 0;
    bt_ctrl.bits.h2b_ant = 1;

    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
}

void physic_bt_set_sms_ant(void *p, u8 sms_ant)
{
    phy_bt_priv_s *bt_priv = p;
    unsigned long flags_reg;
    u_bt_ctrl bt_ctrl;

    bt_ctrl.val = 0;
    bt_ctrl.bits.bt_sms_ant = sms_ant ? 1 : 0;

    spin_lock_irqsave(&bt_priv->reg_lock, flags_reg);
    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
    spin_unlock_irqrestore(&bt_priv->reg_lock, flags_reg);
}

static u32 physic_bt_host_is_busy(phy_bt_priv_s *bt_priv)
{
    u_bt_ctrl bt_ctrl;

    bt_ctrl.val = readl(bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR) & 0xff;

    return bt_ctrl.bits.h_busy;
}

static u32 physic_bt_host_acked(phy_bt_priv_s *bt_priv)
{
    u_bt_ctrl bt_ctrl;

    bt_ctrl.val = readl(bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR) & 0xff;

    return !bt_ctrl.bits.b2h_ant;
}

static u32 physic_bt_recv_ready(phy_bt_priv_s *bt_priv)
{
    return bt_priv->state == BT_STATE_RX_END;
}

static u32 physic_bt_send_ready(phy_bt_priv_s *bt_priv)
{
    return (!physic_bt_host_is_busy(bt_priv) && (bt_priv->state == BT_STATE_TX_WAIT));
}


static long physic_bt_wait_host_acked_timeout(phy_bt_priv_s *bt_priv, long timeout)
{
    long timeout_val = timeout;

    if (!physic_bt_host_acked(bt_priv)) {
        while (1) {
            if (physic_bt_host_acked(bt_priv)) {
                break;
            }

            timeout_val = schedule_timeout(timeout_val);
            if (!timeout_val) {
                break;
            }
        }
    }

    return timeout_val;
}

irqreturn_t physic_bt_irq_handler(phy_bt_priv_s *bt_priv)
{
    unsigned long flags_read = 0;
    unsigned long flags_reg = 0;
    u_bt_ctrl bt_ctrl;
    u32 i, len;

    bt_request_s *bt_req = (bt_request_s *)&bt_priv->req;
    bt_message_s *request_msg = &bt_req->msg;

    spin_lock_irqsave(&bt_priv->reg_lock, flags_reg);

    physic_bt_clr_oem(bt_priv);

    bt_ctrl.val = readl(bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);
    if (!bt_ctrl.bits.h2b_ant) {
        goto isr_exit;
    }

    bt_priv->state = BT_STATE_RX_BYTES;

    physic_bt_set_busy(bt_priv);
    physic_bt_clr_h2b_ant(bt_priv);

    bt_ctrl.val = 0;
    bt_ctrl.bits.clr_rd_ptr = 1;
    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);

    mb();

    len = readl(bt_priv->base + BT_CSR_HOST2BMC_OFFSET_ADDR) & 0xff;
    if (len < MIN_BTREQUEST_SIZE) {
        LOG(LOG_ERROR, "bt req msg_len(%u) is invalid, bt state(%u).", len, bt_priv->state);
        len = MIN_BTREQUEST_SIZE;
    }

    spin_lock_irqsave(&bt_priv->r_lock, flags_read);

    request_msg->len = len & 0xff;
    for (i = 0; i < request_msg->len; i++) {
        *(((u8 *)bt_req) + i + 1) = readl(bt_priv->base + BT_CSR_HOST2BMC_OFFSET_ADDR) & 0xff;
    }

    bt_priv->state = BT_STATE_RX_END;
    /* 唤醒读系统调用 */
    wake_up_interruptible(&bt_priv->rwait_queue);

    spin_unlock_irqrestore(&bt_priv->r_lock, flags_read);

    physic_bt_clr_busy(bt_priv);

isr_exit:
    spin_unlock_irqrestore(&bt_priv->reg_lock, flags_reg);
    return IRQ_HANDLED;
}

s32 physic_bt_send_data_prepare(phy_bt_priv_s *bt_priv, const char *buf, u32 len,
                                u32 timeout, bt_response_s *bt_response)
{
    bt_message_s *response_msg = &bt_response->msg;

    if (!buf || !len || (len > sizeof(bt_response_s))) {
        LOG(LOG_ERROR, "bt(%u) write param invalid. len(%u).", bt_priv->bt_id, len);
        return -EINVAL;
    }

    if (copy_from_user(bt_response, buf, len)) {
        LOG(LOG_ERROR, "bt(%u) copy response msg from user failed, bt_state(%u).", bt_priv->bt_id, bt_priv->state);
        return -EINVAL;
    }

    if (response_msg->len < MIN_BTRESPONSE_SIZE) {
        LOG(LOG_ERROR, "bt(%u) rsp msg_len(%u) is invalid, bt_state(%u).",
            bt_priv->bt_id, response_msg->len, bt_priv->state);
        return -EINVAL;
    }

    if (timeout > BT_MAX_SEND_TIMEOUT) {
        LOG(LOG_ERROR, "bt(%u) rsp timeout(%u) is invalid, bt_state(%u).", bt_priv->bt_id, timeout, bt_priv->state);
        return -EINVAL;
    }

    return 0;
}

static s32 physic_bt_send_data_handle(phy_bt_priv_s *bt_priv, bt_response_s *bt_response)
{
    bt_message_s *response_msg = &bt_response->msg;
    unsigned long flag;
    u_bt_ctrl bt_ctrl;
    u32 i;

    spin_lock_irqsave(&bt_priv->reg_lock, flag);
    if (!physic_bt_send_ready(bt_priv)) {
        LOG(LOG_ERROR, "bt(%u) write rsp err, bt_state(%u).", bt_priv->bt_id, bt_priv->state);
        spin_unlock_irqrestore(&bt_priv->reg_lock, flag);
        return -EBADFD;
    }

    bt_priv->state = BT_STATE_TX_BYTES;
    physic_bt_set_busy(bt_priv);

    bt_ctrl.val = 0;
    bt_ctrl.bits.clr_wr_ptr = 1;
    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);

    writel(response_msg->len, bt_priv->base + BT_CSR_BMC2HOST_OFFSET_ADDR);

    for (i = 0; i < response_msg->len; i++) {
        writel(*(((u8 *)bt_response) + i + 1), bt_priv->base + BT_CSR_BMC2HOST_OFFSET_ADDR);
    }

    bt_ctrl.val = 0;
    bt_ctrl.bits.b2h_ant = 1;
    writel(bt_ctrl.val, bt_priv->base + BT_CSR_CTRL_OFFSET_ADDR);

    bt_priv->state = BT_STATE_IDLE;
    physic_bt_clr_busy(bt_priv);
    spin_unlock_irqrestore(&bt_priv->reg_lock, flag);

    return 0;
}

s32 physic_bt_send_data(void *p, const char *buf, u32 len, u32 timeout)
{
    bt_response_s bt_response = { 0 };
    phy_bt_priv_s *bt_priv = p;
    s64 wait_event_sts;
    u64 old_jiffies;
    s32 ret;

    if (down_interruptible(&bt_priv->write_access_sem)) {
        LOG(LOG_ERROR, "bt(%u) write sem busy.", bt_priv->bt_id);
        return -EINTR;
    }

    ret = physic_bt_send_data_prepare(bt_priv, buf, len, timeout, &bt_response);
    if (ret) {
        goto error_exit;
    }

    wait_event_sts = wait_event_interruptible_timeout(bt_priv->wwait_queue,
                                                      physic_bt_send_ready(bt_priv), (long)timeout);
    if (wait_event_sts < 0) {
        LOG(LOG_ERROR, "bt(%u) write rsp msg wait error, bt_state(%u).", bt_priv->bt_id, bt_priv->state);
        ret = -EINTR;
        goto error_exit;
    } else if (!wait_event_sts && !physic_bt_send_ready(bt_priv)) {
        LOG(LOG_ERROR, "bt(%u) write rsp msg timeout(%u), bt_state(%u).", bt_priv->bt_id, timeout, bt_priv->state);
        ret = -ETIMEDOUT;
        goto error_exit;
    }

    ret = physic_bt_send_data_handle(bt_priv, &bt_response);
    if (ret) {
        goto error_exit;
    }

    old_jiffies = jiffies;

    wait_event_sts = physic_bt_wait_host_acked_timeout(bt_priv, BT_TIMEOUT_WAIT_HOSTACK);
    if (!wait_event_sts) {
        LOG(LOG_INFO, "bt(%u) wait host timeout, state(%u) time(0x%llx)", bt_priv->bt_id,
            bt_priv->state, (jiffies - old_jiffies));
    }

    ret = (s32)len;
error_exit:
    up(&bt_priv->write_access_sem);
    return ret;
}

static s32 physic_bt_recv_data_handle(phy_bt_priv_s *bt_priv, char __user *buf, size_t count)
{
    unsigned long flag = 0;
    bt_request_s bt_req;
    s32 ret;

    spin_lock_irqsave(&bt_priv->r_lock, flag);

    if (!physic_bt_recv_ready(bt_priv)) {
        spin_unlock_irqrestore(&bt_priv->r_lock, flag);
        LOG(LOG_ERROR, "bt(%u) recv req msg state(%u) isn't BT_STATE_RX_END.", bt_priv->bt_id, bt_priv->state);
        return -EBADFD;
    }

    if ((bt_priv->req.msg.len + 1) > count) {
        spin_unlock_irqrestore(&bt_priv->r_lock, flag);
        LOG(LOG_ERROR, "bt(%u) recv req msg len(%u) isn't larger than count(%u).",
            bt_priv->bt_id, bt_priv->req.msg.len, count);
        return -EINVAL;
    }

    (void)memcpy_s(&bt_req, sizeof(bt_request_s), (void *)&bt_priv->req, sizeof(bt_request_s));

    bt_priv->state = BT_STATE_TX_WAIT;
    wake_up_interruptible(&bt_priv->wwait_queue);

    spin_unlock_irqrestore(&bt_priv->r_lock, flag);

    if (copy_to_user((char *)buf, (char *)&bt_req, (bt_req.msg.len + 1))) {
        LOG(LOG_ERROR, "bt(%u) copy req msg to user failed, bt_state(%u).", bt_priv->bt_id, bt_priv->state);
        return -EFAULT;
    }

    ret = (bt_req.msg.len + 1);

    return ret;
}

s32 physic_bt_recv_data(void *p, char __user *buf, size_t count, u32 timeout)
{
    phy_bt_priv_s *bt_priv = p;
    long wait_event_sts = 0;
    s32 ret = 0;

    if (down_interruptible(&bt_priv->read_access_sem)) {
        LOG(LOG_ERROR, "bt(%u) read sem busy.", bt_priv->bt_id);
        return -EINTR;
    }

    if (timeout > BT_MAX_RECV_TIMEOUT) {
        LOG(LOG_ERROR, "bt(%u) req timeout(%u) is invalid.", bt_priv->bt_id, timeout);
        ret = -EINVAL;
        goto error_exit;
    }

    wait_event_sts = wait_event_interruptible_timeout(bt_priv->rwait_queue,
                                                      physic_bt_recv_ready(bt_priv), (long)timeout);
    if (wait_event_sts < 0) {
        LOG(LOG_ERROR, "bt(%u) recv req msg ERESTARTSYS, bt_state(%u).", bt_priv->bt_id, bt_priv->state);
        ret = -EINTR;
        goto error_exit;
    } else if (!wait_event_sts && !physic_bt_recv_ready(bt_priv)) {
        LOG(LOG_INFO, "bt(%u) recv req msg timeout(%u), bt_state(%u).", bt_priv->bt_id, timeout, bt_priv->state);
        ret = -ETIMEDOUT;
        goto error_exit;
    }

    ret = physic_bt_recv_data_handle(bt_priv, buf, count);

error_exit:
    up(&bt_priv->read_access_sem);
    return ret;
}

s32 physic_bt_init(void *p)
{
    phy_bt_priv_s *bt_priv = p;
    unsigned long reg_flags, r_flags, i;

    spin_lock_irqsave(&bt_priv->reg_lock, reg_flags);
    spin_lock_irqsave(&bt_priv->r_lock, r_flags);
    /* read to clear fifo */
    for (i = 0; i < BT_DATA_MAX_SIZE; i++) {
        readl(bt_priv->base + BT_CSR_HOST2BMC_OFFSET_ADDR);
    }
    bt_priv->state = BT_STATE_IDLE;
    physic_bt_clr_busy(bt_priv);
    spin_unlock_irqrestore(&bt_priv->r_lock, r_flags);
    spin_unlock_irqrestore(&bt_priv->reg_lock, reg_flags);

    return 0;
}

s32 physic_bt_exit(void *p)
{
    phy_bt_priv_s *priv_bt = p;

    LOG(LOG_INFO, "bt:%u exit", priv_bt->bt_id);

    return 0;
}