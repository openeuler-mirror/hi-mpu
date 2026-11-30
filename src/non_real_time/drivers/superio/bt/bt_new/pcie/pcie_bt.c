// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer pcie Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/jiffies.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include "comm_knl_api.h"
#include "bt_protocol.h"
#include "bt_adapter.h"
#include "physic_bt_comm.h"
#include "pcie_bt.h"
#include "gpio_ker.h"
#include "bt_core.h"

static s32 pcie_bt_priv_init(struct device *dev, phy_bt_priv_s *priv_bt, u32 idx)
{
    if (bt_priv_init(dev, priv_bt, idx)) {
        LOG(LOG_ERROR, "bt priv:%u init failed", idx);
        return -ENODEV;
    }

    if (priv_bt->bt_id == 0) {
        priv_bt->param.b2h_irq_pin = HISI_BTC_B2H_INT_PIN_A;
    } else {
        priv_bt->param.b2h_irq_pin = HISI_BTC_B2H_INT_PIN_B;
    }

    /* h2b参数配置 */
    priv_bt->param.h2b_irq_pin = HISI_BTC_H2B_INT_PIN;
    priv_bt->param.h2b_reset_irq_pin = HISI_BTC_H2B_RESET_PIN;
    priv_bt->param.h2b_data_offset = HISI_BTC_H2B_DATA_OFFSET;
    priv_bt->param.h2b_ctrl_offset = HISI_BTC_H2B_CTRL_OFFSET;

    /* b2h参数配置 */
    priv_bt->param.b2h_reset_irq_pin = HISI_BTC_B2H_RESET_PIN;
    priv_bt->param.b2h_ctrl_offset = HISI_BTC_B2H_CTRL_OFFSET;
    priv_bt->param.b2h_data_offset = HISI_BTC_B2H_DATA_OFFSET;

    return 0;
}

static bool btc_can_recv(phy_bt_priv_s *priv_bt)
{
    u32 val;

    val = readl(priv_bt->base + priv_bt->param.h2b_ctrl_offset) & 0xff;

    return (val == HISI_BTC_WRITE_DONE);
}

static s32 btc_h2b_isr_handle(void *arg)
{
    unsigned long flag = 0;
    bt_dev_s *dev = arg;
    u32 btc_id;

    for (btc_id = 0; btc_id < PCIE_BTC_MAX; btc_id++) {
        spin_lock_irqsave(&((phy_bt_priv_s *)dev->priv[btc_id])->r_lock, flag);
        if (btc_can_recv(dev->priv[btc_id])) { /* 业务中断 */
            ((phy_bt_priv_s *)dev->priv[btc_id])->state = BT_STATE_RX_BYTES;
            wake_up_interruptible(&((phy_bt_priv_s *)dev->priv[btc_id])->rwait_queue);
        }
        spin_unlock_irqrestore(&((phy_bt_priv_s *)dev->priv[btc_id])->r_lock, flag);
    }

    return 0;
}

static s32 btc_h2b_int_pin_init(bt_dev_s *dev)
{
    u32 btc_id = 0; /* 两路BTC公用中断管脚，通过配置0路管脚来管理 */
    s32 ret;

    /* 配置管脚复用 */
    (void)gpio_config(((phy_bt_priv_s *)dev->priv[btc_id])->param.h2b_irq_pin);

    /* host->bmc 的业务中断，上升沿触发 */
    (void)gpio_isr_stop(((phy_bt_priv_s *)dev->priv[btc_id])->param.h2b_irq_pin);
    ret = gpio_isr_register(((phy_bt_priv_s *)dev->priv[btc_id])->param.h2b_irq_pin, RISING_EDGE,
                            btc_h2b_isr_handle, (void *)dev);
    if (ret) {
        LOG(LOG_ERROR, "register h2b int gpio irq failed.");
        return ret;
    }
    (void)gpio_isr_start(((phy_bt_priv_s *)dev->priv[btc_id])->param.h2b_irq_pin);

    return 0;
}

static void btc_b2h_reset_pin_op(phy_bt_priv_s *btc_priv, u8 pull_up)
{
    /* 拉高reset管脚，确保一定有下降沿，触发host初始化BTC，脉冲宽度需大于 host btc 25 cycle (工作在250M) */
    if (pull_up) {
        (void)gpio_write(btc_priv->param.b2h_reset_irq_pin, GPIO_LEVEL_HIGH);
        udelay(HISI_BTC_B2H_RESET_KEEP_TIME);
        (void)gpio_write(btc_priv->param.b2h_reset_irq_pin, GPIO_LEVEL_LOW);
        udelay(HISI_BTC_B2H_RESET_KEEP_TIME);
    } else {
        /* 释放reset管脚 */
        (void)gpio_write(btc_priv->param.b2h_reset_irq_pin, GPIO_LEVEL_HIGH);
        udelay(HISI_BTC_B2H_RESET_KEEP_TIME);
    }

    return;
}

static void hibtc_state_init(phy_bt_priv_s *btc_priv)
{
    unsigned long flag = 0;

    spin_lock_irqsave(&btc_priv->r_lock, flag);

    memset_io(btc_priv->base + btc_priv->param.h2b_data_offset, 0x0, HISI_BTC_DATA_SIZE);
    writel(HISI_BTC_READ_DONE, btc_priv->base + btc_priv->param.h2b_ctrl_offset);
    writel(HISI_BTC_READ_DONE, btc_priv->base + btc_priv->param.b2h_ctrl_offset);
    btc_priv->state = BT_STATE_IDLE;

    spin_unlock_irqrestore(&btc_priv->r_lock, flag);
}

static s32 btc_h2b_reset_handle(void *arg)
{
    bt_dev_s *btc_dev = arg;

    phy_bt_priv_s *btc_priv1 = (phy_bt_priv_s *)btc_dev->priv[1]; /* 用于BTC1的状态机恢复 */
    phy_bt_priv_s *btc_priv = (phy_bt_priv_s *)btc_dev->priv[0];  /* 管脚管理用BTC0 */

    /* bmc复位处理中，需拉低管脚；硬件通过b2h_reset_irq_pin管脚状态判断BMC是否在复位，所以此处先拉低管脚再屏蔽中断 */
    (void)gpio_write(btc_priv->param.b2h_reset_irq_pin, GPIO_LEVEL_LOW);
    (void)gpio_isr_stop(btc_priv->param.h2b_reset_irq_pin);

    /* 两路BTC状态机恢复 */
    hibtc_state_init(btc_priv);
    hibtc_state_init(btc_priv1);

    /* bmc软件已准备好，释放管脚 */
    (void)gpio_write(btc_priv->param.b2h_reset_irq_pin, GPIO_LEVEL_HIGH);

    /* 若该中断函数处理时，由于host-cpld管脚是双向的控制的，BTC已释放h2b管脚，bmc复位处理流程中，bmc拉低、拉高b2h管脚，
     * 会重新产生一个h2b的下降沿，触发bmc的reset中断。这里需要清除中断，避免恶性循环。
     */
    (void)gpio_isr_clean(btc_priv->param.h2b_reset_irq_pin);
    (void)gpio_isr_start(btc_priv->param.h2b_reset_irq_pin);

    return 0;
}

static s32 btc_reset_irq_pin_init(bt_dev_s *bt_dev)
{
    /* 两路BTC公用复位管脚，此处配置0路BTC来管理复位管脚 */
    phy_bt_priv_s *btc_priv = bt_dev->priv[0];
    s32 ret;

    (void)gpio_config(btc_priv->param.h2b_reset_irq_pin);
    (void)gpio_config(btc_priv->param.b2h_reset_irq_pin);

    btc_b2h_reset_pin_op(btc_priv, BTC_PULL_UP);

    /* host reset bmc的管脚，下降沿触发, 管脚默认高电平 */
    (void)gpio_isr_stop(btc_priv->param.h2b_reset_irq_pin);
    ret = gpio_isr_register(btc_priv->param.h2b_reset_irq_pin, FALLING_EDGE,
                            btc_h2b_reset_handle, (void *)bt_dev);
    if (ret) {
        LOG(LOG_ERROR, "register btc reset gpio irq failed.");
        return ret;
    }
    (void)gpio_isr_start(btc_priv->param.h2b_reset_irq_pin);

    btc_b2h_reset_pin_op(btc_priv, BTC_PULL_DOWN);

    return 0;
}

static void btc_b2h_int_pin_init(phy_bt_priv_s *btc_priv)
{
    /* 配置管脚复用 */
    (void)gpio_config(btc_priv->param.b2h_irq_pin);

    /* bmc->host的业务中断管脚，设置为低电平 */
    (void)gpio_write(btc_priv->param.b2h_irq_pin, GPIO_LEVEL_LOW);

    return;
}

void btc_h2b_int_pin_exit(phy_bt_priv_s *btc_priv)
{
    (void)gpio_isr_stop(btc_priv->param.h2b_irq_pin);
    (void)gpio_isr_unregister(btc_priv->param.h2b_irq_pin);

    return;
}

static void btc_reset_irq_pin_exit(phy_bt_priv_s *btc_priv)
{
    (void)gpio_isr_stop(btc_priv->param.h2b_reset_irq_pin);
    (void)gpio_isr_unregister(btc_priv->param.h2b_reset_irq_pin);

    return;
}

static s32 hibtc_priv_irq_init(bt_dev_s *bt_dev)
{
    s32 i, ret;

    ret = btc_h2b_int_pin_init(bt_dev);   /* H2B 中断初始化 */
    if (ret) {
        LOG(LOG_ERROR, "btc h2b int gpio irq init failed.");
        return ret;
    }

    ret = btc_reset_irq_pin_init(bt_dev); /* 复位中断初始化 */
    if (ret) {
        btc_h2b_int_pin_exit((phy_bt_priv_s *)bt_dev->priv[0]);
        LOG(LOG_ERROR, "btc reset gpio irq init failed.");
        return ret;
    }

    for (i = 0; i < PCIE_BTC_MAX; i++) {
        btc_b2h_int_pin_init(bt_dev->priv[i]); /* B2H 中断初始化 */
    }

    return 0;
}

static bool btc_recv_ready(phy_bt_priv_s *btc_priv)
{
    return (btc_priv->state == BT_STATE_RX_BYTES);
}

static bool btc_send_ready(phy_bt_priv_s *btc_priv)
{
    return (btc_priv->state == BT_STATE_TX_WAIT);
}

static bool hibtc_xfer_is_ready(phy_bt_priv_s *btc_priv, u32 dir)
{
    if (dir == BTC_READ) {
        return btc_recv_ready(btc_priv);
    }

    return btc_send_ready(btc_priv);
}

static void btc_send_irq_to_host(phy_bt_priv_s *btc_priv)
{
    /*
     * host btc采样上升沿检测中断，默认状态下应保持b2h中断脚为低电平（host btc的逻辑实现原因，btc逻辑默认b2h中断是低状态，
     * 如果b2h管脚默认为高电平，则host复位后，host btc会采样到一次低到高的上升沿）
     */
    (void)gpio_write(btc_priv->param.b2h_irq_pin, GPIO_LEVEL_LOW);
    udelay(HISI_BTC_B2H_IRQ_KEEP_TIME);
    (void)gpio_write(btc_priv->param.b2h_irq_pin, GPIO_LEVEL_HIGH);
    udelay(HISI_BTC_B2H_IRQ_KEEP_TIME);
    (void)gpio_write(btc_priv->param.b2h_irq_pin, GPIO_LEVEL_LOW);

    return;
}

static s32 hibtc_recv_data_handle(void *priv_data, char __user *buf, size_t count)
{
    phy_bt_priv_s *btc_priv = priv_data;
    bt_request_s btc_req = { 0 };
    unsigned long flag = 0;
    s32 ret;

    spin_lock_irqsave(&btc_priv->r_lock, flag);
    if (!btc_can_recv(btc_priv)) {
        LOG(LOG_ERROR, "error:btc lb is not ready, host not write done.");
        ret = -EBADFD;
        goto error_exit;
    }

    memcpy_fromio(&btc_req.msg, btc_priv->base + btc_priv->param.h2b_data_offset, sizeof(bt_message_s));
    if ((btc_req.msg.len + 1) > count) {
        LOG(LOG_ERROR, "recv req msg len(0x%x) can't larger than count(0x%lx).", btc_req.msg.len, count);
        ret = -EINVAL;
        goto error_exit;
    }

    if (btc_req.msg.len < MIN_BTREQUEST_SIZE) {
        LOG(LOG_ERROR, "btc(%u) recv param invalid. len(%u)", btc_priv->bt_id, btc_req.msg.len);
        ret = -EINVAL;
        goto error_exit;
    }

    memcpy_fromio(&btc_req, btc_priv->base + btc_priv->param.h2b_data_offset, btc_req.msg.len + 1);

    writel(HISI_BTC_READ_DONE, btc_priv->base + btc_priv->param.h2b_ctrl_offset);
    btc_send_irq_to_host(btc_priv);
    btc_priv->state = BT_STATE_TX_WAIT;
    wake_up_interruptible(&btc_priv->wwait_queue);
    spin_unlock_irqrestore(&btc_priv->r_lock, flag);

    if (copy_to_user((char *)buf, (char *)&btc_req, btc_req.msg.len + 1)) {
        LOG(LOG_ERROR, "copy req msg to user failed.");
        return -EFAULT;
    }

    return btc_req.msg.len + 1;

error_exit:
    writel(HISI_BTC_READ_DONE, btc_priv->base + btc_priv->param.h2b_ctrl_offset);
    btc_send_irq_to_host(btc_priv);
    spin_unlock_irqrestore(&btc_priv->r_lock, flag);

    return ret;
}

static s32 hibtc_recv_data(void *priv_data, char __user *buf, size_t count, u32 timeout)
{
    phy_bt_priv_s *priv = priv_data;
    s64 wait_event_sts;
    s32 ret;

    /* 保证只有1个进程在读 */
    if (down_interruptible(&priv->read_access_sem)) {
        LOG(LOG_ERROR, "btc(%u) read sem busy.", priv->bt_id);
        return -EINTR;
    }

    if (timeout > BT_MAX_RECV_TIMEOUT) {
        LOG(LOG_ERROR, "btc(%u) req timeout(%u) is invalid, btc_state(%u).", priv->bt_id, timeout, priv->state);
        ret = -EINVAL;
        goto error_exit;
    }

    /* 等待收到HOST的请求 */
    wait_event_sts = wait_event_interruptible_timeout(priv->rwait_queue, hibtc_xfer_is_ready(priv, BTC_READ),
        msecs_to_jiffies(timeout));
    if (wait_event_sts < 0) {
        LOG(LOG_ERROR, "btc(%u) recv req msg ERESTARTSYS, btc_state(%u).", priv->bt_id, priv->state);
        ret = -EINTR;
        goto error_exit;
    } else if (!wait_event_sts && !hibtc_xfer_is_ready(priv, BTC_READ)) {
        LOG(LOG_INFO, "btc(%u) recv req msg timeout(%u), btc_state(%u).", priv->bt_id, timeout, priv->state);
        ret = -ETIMEDOUT;
        goto error_exit;
    }

    ret = hibtc_recv_data_handle(priv, buf, count);

error_exit:
    up(&priv->read_access_sem);

    return ret;
}

static bool btc_can_send(phy_bt_priv_s *btc_priv)
{
    u32 val;

    val = readl(btc_priv->base + btc_priv->param.b2h_ctrl_offset) & 0xff;

    return (val == HISI_BTC_READ_DONE);
}

static s32 hibtc_send_data_handle(phy_bt_priv_s *priv_data, bt_response_s *btc_response)
{
    phy_bt_priv_s *btc_priv = priv_data;
    unsigned long flag = 0;

    spin_lock_irqsave(&btc_priv->r_lock, flag);
    if (!btc_can_send(btc_priv)) {
        LOG(LOG_ERROR, "BTC can't send data, host not read done.");
        spin_unlock_irqrestore(&btc_priv->r_lock, flag);
        return -EBADFD;
    }

    memcpy_toio(btc_priv->base + btc_priv->param.b2h_data_offset, btc_response, sizeof(bt_response_s));

    writel(HISI_BTC_WRITE_DONE, btc_priv->base + btc_priv->param.b2h_ctrl_offset);
    btc_send_irq_to_host(btc_priv);
    btc_priv->state = BT_STATE_IDLE;
    spin_unlock_irqrestore(&btc_priv->r_lock, flag);

    return 0;
}

static s32 btc_send_data_prepare(phy_bt_priv_s *btc_priv, const char *buf,
                                 u32 len, u32 timeout, bt_response_s *btc_response)
{
    bt_message_s *response_msg = &btc_response->msg;

    if (!buf || !len || (len > sizeof(bt_response_s))) {
        LOG(LOG_ERROR, "btc(%u) write param invalid, len(%u)", btc_priv->bt_id, len);
        return -EINVAL;
    }

    /* 把BTC响应从用户空间拷贝到内核空间 */
    if (copy_from_user(btc_response, buf, len)) {
        LOG(LOG_ERROR, "btc(%u) copy response msg from user failed, btc_state(%u).", btc_priv->bt_id, btc_priv->state);
        return -EINVAL;
    }

    /* 长度判断 */
    if (response_msg->len < MIN_BTRESPONSE_SIZE) {
        LOG(LOG_ERROR, "btc(%u) rsp msg_len(%u) is invalid, btc_state(%u).", btc_priv->bt_id, response_msg->len,
            btc_priv->state);
        return -EINVAL;
    }

    /* 超时时间 */
    if (timeout > BT_MAX_SEND_TIMEOUT) {
        LOG(LOG_ERROR, "btc(%u) rsp timeout(%u) is invalid, btc_state(%u).", btc_priv->bt_id, timeout, btc_priv->state);
        return -EINVAL;
    } else {
        return 0;
    }
}

static s32 hibtc_send_data(void *p, const char *buf, u32 len, u32 timeout)
{
    bt_response_s btc_response = { 0 };
    phy_bt_priv_s *btc_priv = p;
    s64 wait_event_sts;
    s32 ret;

    /* 保证只有1个进程在写 */
    if (down_interruptible(&btc_priv->write_access_sem)) {
        LOG(LOG_ERROR, "btc(%u) write sem busy.", btc_priv->bt_id);
        return -EINTR;
    }

    ret = btc_send_data_prepare(btc_priv, buf, len, timeout, &btc_response);
    if (ret) {
        goto error_exit;
    }

    /* 判断收数据和HOST的状态 */
    wait_event_sts = wait_event_interruptible_timeout(btc_priv->wwait_queue,
        hibtc_xfer_is_ready(btc_priv, BTC_WRITE), msecs_to_jiffies(timeout));
    if (wait_event_sts < 0) {
        LOG(LOG_ERROR, "btc(%u) write rsp msg wait error, btc_state(%u).", btc_priv->bt_id, btc_priv->state);
        ret = -EINTR;
        goto error_exit;
    } else if (!wait_event_sts && !hibtc_xfer_is_ready(btc_priv, BTC_WRITE)) {
        LOG(LOG_ERROR, "btc(%u) write rsp msg timeout(%u), btc_state(%u).", btc_priv->bt_id, timeout, btc_priv->state);
        ret = -ETIMEDOUT;
        goto error_exit;
    }

    ret = hibtc_send_data_handle(btc_priv, &btc_response);
    if (ret) {
        goto error_exit;
    }

    ret = (s32)len;
error_exit:
    up(&btc_priv->write_access_sem);
    return ret;
}

static s32 hibtc_init(void *priv_data)
{
    phy_bt_priv_s *btc_priv = priv_data;
    unsigned long flag = 0;

    spin_lock_irqsave(&btc_priv->r_lock, flag);

    /* BMC拉高拉低b2h管脚时会产生一个h2b中断，此处屏蔽h2b_reset_irq_pin，避免产生中断反射 */
    (void)gpio_isr_stop(btc_priv->param.h2b_reset_irq_pin);

    btc_b2h_reset_pin_op(btc_priv, BTC_PULL_UP);
    btc_b2h_reset_pin_op(btc_priv, BTC_PULL_DOWN);

    (void)gpio_isr_clean(btc_priv->param.h2b_reset_irq_pin);
    (void)gpio_isr_start(btc_priv->param.h2b_reset_irq_pin);

    memset_io(btc_priv->base + btc_priv->param.h2b_data_offset, 0x0, HISI_BTC_DATA_SIZE);
    writel(HISI_BTC_READ_DONE, btc_priv->base + btc_priv->param.h2b_ctrl_offset);
    writel(HISI_BTC_READ_DONE, btc_priv->base + btc_priv->param.b2h_ctrl_offset);
    btc_priv->state = BT_STATE_IDLE;

    spin_unlock_irqrestore(&btc_priv->r_lock, flag);

    return 0;
}

static s32 hibtc_channel_exit(void *priv_data)
{
    phy_bt_priv_s *priv = NULL;

    priv = priv_data;

    if (priv->bt_id >= PCIE_BTC_MAX) {
        return -EINVAL;
    }

    return 0;
}

static void hibtc_set_sms_ant(void *priv_data, u8 sms_ant)
{
    phy_bt_priv_s *btc_priv = priv_data;
    unsigned long flag = 0;

    spin_lock_irqsave(&btc_priv->r_lock, flag);

    writel(HISI_BTC_SMS_ATN, btc_priv->base + btc_priv->param.b2h_ctrl_offset);
    btc_send_irq_to_host(btc_priv);

    spin_unlock_irqrestore(&btc_priv->r_lock, flag);

    return;
}

static void pcie_bt_ops_init(bt_dev_s *bt_dev)
{
    bt_dev->ops.read = hibtc_recv_data;
    bt_dev->ops.write = hibtc_send_data;
    bt_dev->ops.init = hibtc_init;
    bt_dev->ops.exit = hibtc_channel_exit;
    bt_dev->ops.set_atn = hibtc_set_sms_ant;
}

s32 pcie_bt_init(bt_dev_s *bt_dev)
{
    phy_bt_priv_s *priv_bt = NULL;
    u32 i;

    bt_dev->priv_count = PCIE_BTC_MAX;

    bt_dev->priv = devm_kzalloc(bt_dev->dev, sizeof(void *) * bt_dev->priv_count, GFP_KERNEL);
    if (!bt_dev->priv) {
        LOG(LOG_ERROR, "btc priv alloc failed.");
        return -ENOMEM;
    }

    for (i = 0; i < bt_dev->priv_count; i++) {
        bt_dev->priv[i] = devm_kzalloc(bt_dev->dev, sizeof(phy_bt_priv_s), GFP_KERNEL);
        if (!bt_dev->priv[i]) {
            LOG(LOG_ERROR, "btc priv[%u] alloc failed.", i);
            return -ENOMEM;
        }
        priv_bt = (phy_bt_priv_s *)(bt_dev->priv[i]);
        if (pcie_bt_priv_init(bt_dev->dev, priv_bt, i)) {
            LOG(LOG_ERROR, "pcie bt priv:%u init failed", i);
            return -ENODEV;
        }
    }

    if (hibtc_priv_irq_init(bt_dev)) {
        LOG(LOG_ERROR, "btc priv irq init failed.");
        return -ENODEV;
    }

    pcie_bt_ops_init(bt_dev);

    return 0;
}

void pcie_bt_deinit(bt_dev_s *bt_dev)
{
    btc_h2b_int_pin_exit((phy_bt_priv_s *)bt_dev->priv[0]);
    btc_reset_irq_pin_exit((phy_bt_priv_s *)bt_dev->priv[0]);
}