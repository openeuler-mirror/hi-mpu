// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer LocalBus Driver.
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
#include "gpio_ker.h"
#include "bt_core.h"
#include "localbus_bt.h"

static u32 g_int_threshold = BTC_DEFAULT_THRESHOLD;
module_param(g_int_threshold, uint, 0600);
static u32 g_pin_select = BTC_DEFAULT_PIN_GROUP;
module_param(g_pin_select, uint, 0400);
MODULE_PARM_DESC(g_pin_select, "can be set to 0 or 1. default: 0; 1 means pin113 111 is selected");

static btc_reg_info g_btc_lb_dev_table[] = {
    {BTC0, BTC_LB_CHAN0_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(0), BIT(0)},
    {BTC1, BTC_LB_CHAN1_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(1), BIT(1)},
    {BTC2, BTC_LB_CHAN2_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(2), BIT(2)},
    {BTC3, BTC_LB_CHAN3_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(3), BIT(3)},
    {BTC4, BTC_LB_CHAN4_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(4), BIT(4)},
    {BTC5, BTC_LB_CHAN5_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(5), BIT(5)},
    {BTC6, BTC_LB_CHAN6_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(6), BIT(6)},
    {BTC7, BTC_LB_CHAN7_OFFSET, BTC_LB_RST_REG0_OFFSET, BTC_LB_INT_STAT_REG0_OFFSET, BIT(7), BIT(7)},
    {BTC8, BTC_LB_CHAN8_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(0), BIT(0)},
    {BTC9, BTC_LB_CHAN9_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(1), BIT(1)},
    {BTC10, BTC_LB_CHAN10_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(2), BIT(2)},
    {BTC11, BTC_LB_CHAN11_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(3), BIT(3)},
    {BTC12, BTC_LB_CHAN12_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(4), BIT(4)},
    {BTC13, BTC_LB_CHAN13_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(5), BIT(5)},
    {BTC14, BTC_LB_CHAN14_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(6), BIT(6)},
    {BTC15, BTC_LB_CHAN15_OFFSET, BTC_LB_RST_REG1_OFFSET, BTC_LB_INT_STAT_REG1_OFFSET, BIT(7), BIT(7)},
};

static btc_lb_pin_info g_btc_lb_pin_table[] = {
    {HISI_LB_BTC_H2B_INT_PIN, HISI_LB_BTC_H2B_RESET_PIN, H2B_RESET_IRQ_PIN_OFFSET},
    {HISI_LB_BTC_H2B_INT_PIN113, HISI_LB_BTC_H2B_RESET_PIN111, H2B_RESET_IRQ_PIN111_OFFSET},
};

static void __iomem *g_lb_bt_base = NULL;

static bool btc_lb_recv_ready(phy_bt_priv_s *btc_priv)
{
    return (btc_priv->state == BT_STATE_RX_END);
}

static bool btc_lb_send_ready(phy_bt_priv_s *btc_priv)
{
    u_btc_ctrl btc_ctrl;

    btc_ctrl.val = readb(btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);

    return ((!btc_ctrl.bits.h_busy) && (btc_priv->state == BT_STATE_TX_WAIT));
}

static void btc_clr_h2b_ant(void *priv_data)
{
    phy_bt_priv_s *btc_priv = priv_data;
    u_btc_ctrl btc_ctrl;

    btc_ctrl.val = readb(btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
    if (!btc_ctrl.bits.h2b_ant) {
        return;
    }

    btc_ctrl.val = 0;
    btc_ctrl.bits.h2b_ant = 1;
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
}

static void btc_clr_oem(void *priv_data)
{
    u_btc_ctrl btc_ctrl;
    phy_bt_priv_s *btc_priv = priv_data;

    btc_ctrl.val = readb(btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
    if (!btc_ctrl.bits.oem0) {
        return;
    }

    btc_ctrl.val = 0;
    btc_ctrl.bits.oem0 = 1;
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
}

static void btc_clr_busy(void *priv_data)
{
    phy_bt_priv_s *btc_priv = priv_data;
    u_btc_ctrl btc_ctrl;

    btc_ctrl.val = readb(btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
    if (!btc_ctrl.bits.b_busy) {
        return;
    }

    btc_ctrl.val = 0;
    btc_ctrl.bits.b_busy = 0x1;
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
}

static void btc_set_busy(void *priv_data)
{
    phy_bt_priv_s *btc_priv = priv_data;
    u_btc_ctrl btc_ctrl;

    btc_ctrl.val = readb(btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
    if (btc_ctrl.bits.b_busy) {
        return;
    }

    btc_ctrl.val = 0;
    btc_ctrl.bits.b_busy = 1;
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
}

static bool btc_xfer_is_ready(void *priv, u32 dir)
{
    phy_bt_priv_s *btc_priv = priv;

    if (dir == BT_READ) {
        return btc_lb_recv_ready(btc_priv);
    }

    return btc_lb_send_ready(btc_priv);
}

static s32 btc_lb_recv_data_handle(void *priv_data, char __user *buf, size_t count)
{
    s32 ret;
    unsigned long flag = 0;
    bt_request_s btc_req = { 0 };
    phy_bt_priv_s *btc_priv = priv_data;

    spin_lock_irqsave(&btc_priv->r_lock, flag);
    if (!btc_lb_recv_ready(btc_priv)) {
        LOG(LOG_ERROR, "error:btc lb is not ready, host not write done.");
        ret = -EBADFD;
        goto out;
    }

    /* 判断长度 */
    if ((btc_priv->req.msg.len + 1) > count) {
        LOG(LOG_ERROR, "recv req msg len(0x%x) can't larger than count(0x%lx).", btc_priv->req.msg.len, count);
        ret = -EINVAL;
        goto out;
    }

    /* 拷贝数据 */
    (void)memcpy_s(&btc_req, sizeof(bt_request_s), (void *)&btc_priv->req, sizeof(bt_request_s));

    btc_priv->state = BT_STATE_TX_WAIT;
    wake_up_interruptible(&btc_priv->wwait_queue);

    spin_unlock_irqrestore(&btc_priv->r_lock, flag);

    if (copy_to_user(buf, &btc_req, btc_req.msg.len + 1)) {
        LOG(LOG_ERROR, "copy req msg to user failed.");
        return -EFAULT;
    }

    return btc_req.msg.len + 1;

out:
    spin_unlock_irqrestore(&btc_priv->r_lock, flag);

    return ret;
}

static s32 btc_lb_recv_data(void *p, char __user *buf, size_t count, u32 timeout)
{
    phy_bt_priv_s *priv = p;
    long wait_event_sts;
    s32 ret;

    /* 保证只有1个进程在读 */
    if (down_interruptible(&priv->read_access_sem)) {
        LOG(LOG_ERROR, "bt(%u) read sem busy.", priv->bt_id);
        return -EINTR;
    }

    if (timeout > BT_MAX_RECV_TIMEOUT) {
        LOG(LOG_ERROR, "bt(%u) req timeout(%u) is invalid, bt_state(%u).", priv->bt_id, timeout, priv->state);
        ret = -EINVAL;
        goto error_exit;
    }

    wait_event_sts = wait_event_interruptible_timeout(priv->rwait_queue, btc_xfer_is_ready(priv, BT_READ),
                                                      (long)timeout);
    if (wait_event_sts < 0) {
        LOG(LOG_ERROR, "bt(%u) recv req msg ERESTARTSYS, bt_state(%u).", priv->bt_id, priv->state);
        ret = -EINTR;
        goto error_exit;
    } else if (!wait_event_sts && ! btc_xfer_is_ready(priv, BT_READ)) {
        LOG(LOG_INFO, "bt(%u) recv req msg timeout(%u), bt_state(%u).", priv->bt_id, timeout, priv->state);
        ret = -ETIMEDOUT;
        goto error_exit;
    }

    ret = btc_lb_recv_data_handle(priv, buf, count);

error_exit:
    up(&priv->read_access_sem);
    return ret;
}

static inline u32 btc_host_acked(phy_bt_priv_s *btc_priv)
{
    u_btc_ctrl btc_ctrl;

    btc_ctrl.val = readb(btc_priv->base + HISI_BTC_LB_CTRL_OFFSET) & 0xff;

    return !btc_ctrl.bits.b2h_ant;
}

static long btc_wait_host_acked_timeout(phy_bt_priv_s *btc_priv, long timeout)
{
    long timeout_val = timeout;

    if (!btc_host_acked(btc_priv)) {
        while (1) {
            if (btc_host_acked(btc_priv)) {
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

static s32 btc_lb_send_data_handle(void *priv, void *response)
{
    bt_response_s *btc_response = (bt_response_s *)response;
    phy_bt_priv_s *btc_priv = (phy_bt_priv_s *)priv;
    bt_message_s *response_msg = &btc_response->msg;
    u_btc_ctrl btc_ctrl;
    unsigned long flag = 0;
    u32 i;

    spin_lock_irqsave(&btc_priv->reg_lock, flag);
    if (!btc_lb_send_ready(btc_priv)) {
        LOG(LOG_ERROR, "BTC can't send data, host not read done.");
        spin_unlock_irqrestore(&btc_priv->reg_lock, flag);
        return -EBADFD;
    }

    btc_priv->state = BT_STATE_TX_BYTES;
    btc_set_busy(btc_priv);

    /* 发送BT响应 */
    btc_ctrl.val = 0;
    btc_ctrl.bits.clr_wr_ptr = 1;
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);

    /* 先写数据长度 */
    writeb(response_msg->len, btc_priv->base + HISI_BTC_LB_DATA_BUFFER_OFFSET);
    for (i = 0; i < response_msg->len; i++) {
        writeb(*(((u8 *)btc_response) + i + 1), btc_priv->base + HISI_BTC_LB_DATA_BUFFER_OFFSET);
    }

    btc_ctrl.val = 0;
    btc_ctrl.bits.b2h_ant = 1;
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);

    /* 置IDLE状态 */
    btc_priv->state = BT_STATE_IDLE;
    btc_clr_busy(btc_priv);

    spin_unlock_irqrestore(&btc_priv->reg_lock, flag);

    return 0;
}

static s32 btc_lb_send_data(void *p, const char *buf, u32 len, u32 timeout)
{
    bt_response_s bt_response = { 0 };
    phy_bt_priv_s *btc_priv = p;
    s64 wait_event_sts;
    u64 old_jiffies;
    s32 ret;

    if (down_interruptible(&btc_priv->write_access_sem)) {
        LOG(LOG_ERROR, "bt(%u) write sem busy.", btc_priv->bt_id);
        return -EINTR;
    }

    ret = physic_bt_send_data_prepare(btc_priv, buf, len, timeout, &bt_response);
    if (ret) {
        goto error_exit;
    }

    wait_event_sts = wait_event_interruptible_timeout(btc_priv->wwait_queue,
                                                      btc_xfer_is_ready(btc_priv, BT_WRITE), (long)timeout);
    if (wait_event_sts < 0) {
        LOG(LOG_ERROR, "bt(%u) write rsp msg wait error, bt_state(%u).", btc_priv->bt_id, btc_priv->state);
        ret = -EINTR;
        goto error_exit;
    } else if (!wait_event_sts && !btc_xfer_is_ready(btc_priv, BT_WRITE)) {
        LOG(LOG_ERROR, "bt(%u) write rsp msg timeout(%u), bt_state(%u).", btc_priv->bt_id, timeout, btc_priv->state);
        ret = -ETIMEDOUT;
        goto error_exit;
    }

    ret = btc_lb_send_data_handle(btc_priv, &bt_response);
    if (ret) {
        goto error_exit;
    }

    old_jiffies = jiffies;

    wait_event_sts = btc_wait_host_acked_timeout(btc_priv, BT_TIMEOUT_WAIT_HOSTACK);
    if (!wait_event_sts) {
        LOG(LOG_INFO, "bt(%u) wait host timeout, state(%u) time(0x%llx)", btc_priv->bt_id,
            btc_priv->state, (jiffies - old_jiffies));
    }

    ret = (s32)len;
error_exit:
    up(&btc_priv->write_access_sem);
    return ret;
}

static s32 btc_lb_init(void *priv_data)
{
    phy_bt_priv_s *btc_priv = priv_data;
    unsigned long reg_flags, r_flags;
    u32 i;

    spin_lock_irqsave(&btc_priv->reg_lock, reg_flags);
    spin_lock_irqsave(&btc_priv->r_lock, r_flags);

    /* dummy read 256 bytes. clear junk data in FIFO */
    for (i = 0; i < HISI_BTC_DATA_SIZE; i++) {
        readb(btc_priv->base + HISI_BTC_LB_DATA_BUFFER_OFFSET);
    }

    btc_priv->state = BT_STATE_IDLE;
    btc_clr_busy(btc_priv);

    spin_unlock_irqrestore(&btc_priv->r_lock, r_flags);
    spin_unlock_irqrestore(&btc_priv->reg_lock, reg_flags);

    return 0;
}

static void btc_lb_set_sms_ant(void *priv_data, u8 sms_ant)
{
    phy_bt_priv_s *btc_priv = priv_data;
    u_btc_ctrl btc_ctrl;
    unsigned long flag;

    btc_ctrl.val = 0;
    btc_ctrl.bits.btc_sms_ant = sms_ant ? 1 : 0;
    spin_lock_irqsave(&btc_priv->reg_lock, flag);
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
    spin_unlock_irqrestore(&btc_priv->reg_lock, flag);
}

static void localbus_bt_priv_init(struct device *dev, phy_bt_priv_s *priv_bt, u32 idx)
{
    btc_reg_info *reg_info = NULL;

    reg_info = &g_btc_lb_dev_table[idx];
    priv_bt->base = g_lb_bt_base + reg_info->reg_btc_offset;

    init_mutex(&priv_bt->write_access_sem);
    init_mutex(&priv_bt->read_access_sem);
    spin_lock_init(&priv_bt->r_lock);
    spin_lock_init(&priv_bt->reg_lock);
    init_waitqueue_head(&priv_bt->rwait_queue);
    init_waitqueue_head(&priv_bt->wwait_queue);
    priv_bt->bt_id = idx;

    priv_bt->param.h2b_irq_pin = g_btc_lb_pin_table[g_pin_select].h2b_irq_pin;
    priv_bt->param.h2b_reset_irq_pin = g_btc_lb_pin_table[g_pin_select].h2b_reset_irq_pin;
}

static s32 btc_irq_storm_check(u32 *isr_cnt, unsigned long *timeout, u32 pin)
{
    unsigned long tmp_jiffies;

    (*isr_cnt)++;
    if (*isr_cnt == 1) { /* 首次中断和达到threshold进入时需要刷新timeout */
        *timeout = jiffies + msecs_to_jiffies(BTC_MESURE_TIME_DEFAULT);
    } else if (*isr_cnt >= g_int_threshold) {
        *isr_cnt = 0;
        tmp_jiffies = jiffies;
        if (time_before(tmp_jiffies, *timeout)) {
            (void)gpio_isr_clean(pin);
            LOG(LOG_ERROR, "Trigger interrupt storm, closes pin(%u) interrupt, remain(%lu/100)s)",
                pin, (*timeout - tmp_jiffies));

            return -EINTR;
        }
    }

    return 0;
}

static s32 btc_irq_process(void *priv_data)
{
    s32 i;
    u32 len;
    unsigned long flags_reg = 0;
    unsigned long flags_read = 0;
    u_bt_ctrl btc_ctrl;
    phy_bt_priv_s *btc_priv = priv_data;
    bt_request_s *btc_req = (bt_request_s *)&btc_priv->req;
    bt_message_s *request_msg = &btc_req->msg;

    spin_lock_irqsave(&btc_priv->reg_lock, flags_reg);

    btc_clr_oem(btc_priv);

    btc_ctrl.val = readb(btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);
    if (!btc_ctrl.bits.h2b_ant) {
        goto ISR_EXIT;
    }

    btc_priv->state = BT_STATE_RX_BYTES;

    btc_set_busy(priv_data);
    btc_clr_h2b_ant(priv_data);

    /* 读数据到请求中 */
    btc_ctrl.val = 0;
    btc_ctrl.bits.clr_rd_ptr = 1;
    writeb(btc_ctrl.val, btc_priv->base + HISI_BTC_LB_CTRL_OFFSET);

    len = readb(btc_priv->base + HISI_BTC_LB_DATA_BUFFER_OFFSET);
    if (len < MIN_BTREQUEST_SIZE) {
        LOG(LOG_ERROR, "btc(%u) req msg_len(%u) is invalid, btc state(%u).", btc_priv->bt_id, len, btc_priv->state);
        len = MIN_BTREQUEST_SIZE;
    }

    spin_lock_irqsave(&btc_priv->r_lock, flags_read);

    request_msg->len = len & 0xff;
    for (i = 0; i < request_msg->len; i++) {
        *(((u8 *)btc_req) + i + 1) = readb(btc_priv->base + HISI_BTC_LB_DATA_BUFFER_OFFSET);
    }

    btc_priv->state = BT_STATE_RX_END;
    /* 唤醒读系统调用 */
    wake_up_interruptible(&btc_priv->rwait_queue);

    spin_unlock_irqrestore(&btc_priv->r_lock, flags_read);

    btc_clr_busy(priv_data);

ISR_EXIT:
    spin_unlock_irqrestore(&btc_priv->reg_lock, flags_reg);
    return 0;
}

static s32 btc_irq(void *arg)
{
    bt_dev_s *btc_dev = arg;
    static unsigned long timeout = 0;
    phy_bt_priv_s *btc_priv;
    static u32 isr_cnt = 0;
    u8 int_status;
    u32 i;

    btc_priv = (phy_bt_priv_s *)btc_dev->priv[0];

    (void)gpio_isr_stop(btc_priv->param.h2b_irq_pin);

    if (btc_irq_storm_check(&isr_cnt, &timeout, btc_priv->param.h2b_irq_pin)) {
        return 0;
    }

    for (i = 0; i < LOCALBUS_BTC_MAX; i++) {
        int_status = readb(g_lb_bt_base + g_btc_lb_dev_table[i].reg_int_offset);
        if (int_status & g_btc_lb_dev_table[i].int_mask) {
            (void)btc_irq_process((void *)btc_dev->priv[i]);
            break;
        }
    }
    (void)gpio_isr_start(btc_priv->param.h2b_irq_pin);

    return 0;
}

static s32 btc_lb_int_pin_init(bt_dev_s *btc_dev)
{
    phy_bt_priv_s *priv = (phy_bt_priv_s *)btc_dev->priv[0]; /* 由于pin脚不够，采用中断汇聚 */
    s32 ret;

    /* 配置管脚复用 */
    (void)gpio_config(priv->param.h2b_irq_pin);

    /* host->bmc 的业务中断，高电平触发 */
    (void)gpio_isr_stop(priv->param.h2b_irq_pin);
    ret = gpio_isr_register(priv->param.h2b_irq_pin, GPIO_LEVEL_HIGH, btc_irq, (void *)btc_dev);
    if (ret) {
        LOG(LOG_ERROR, "register h2b int gpio irq failed.");
        return ret;
    }
    (void)gpio_isr_start(priv->param.h2b_irq_pin);

    return 0;
}

static s32 btc_lb_reset_isr_process(phy_bt_priv_s *btc_priv)
{
    s32 ret;

    ret = btc_lb_init((void *)btc_priv);
    /* 写0x80清复位中断 */
    writeb(BTC_LB_RST_MASK, btc_priv->base + HISI_BTC_LB_INTMASK_OFFSET);

    return ret;
}

static s32 btc_lb_reset_isr(void *arg)
{
    bt_dev_s *btc_dev = arg;
    phy_bt_priv_s *priv;
    btc_reg_info *reg_info = NULL;
    static unsigned long timeout = 0;
    static u32 rst_isr_cnt = 0;
    u32 i;

    priv = (phy_bt_priv_s *)btc_dev->priv[0];

    (void)gpio_isr_stop(priv->param.h2b_reset_irq_pin);
    if (btc_irq_storm_check(&rst_isr_cnt, &timeout, priv->param.h2b_reset_irq_pin)) {
        return 0;
    }

    for (i = 0; i < LOCALBUS_BTC_MAX; i++) {
        reg_info = &g_btc_lb_dev_table[i];
        if (readb(g_lb_bt_base + reg_info->reg_rst_offset) & reg_info->rst_mask) {
            (void)btc_lb_reset_isr_process((phy_bt_priv_s *)btc_dev->priv[i]);
        }
    }
    (void)gpio_isr_start(priv->param.h2b_reset_irq_pin);

    return 0;
}

static s32 btc_lb_reset_irq_pin_init(bt_dev_s *btc_dev)
{
    phy_bt_priv_s *btc_priv = (phy_bt_priv_s *)btc_dev->priv[0]; /* 由于pin脚不够，采用中断汇聚 */
    void __iomem *io_config_base;
    s32 ret;
    u32 val;

    /* 当前gpio中断触发方式为高电平触发，BMC单独上电时GPIO61管脚默认为高电平，而此时TCE硬件无法控制电平，所以软件规避 */
    io_config_base = devm_ioremap(btc_dev->dev, IO_CONFIG_BASE_ADDR, IO_CONFIG_BASE_SIZE);
    if (!io_config_base) {
        LOG(LOG_ERROR, "error with ioremap\n");
        return -ENOMEM;
    }
    val = readl(io_config_base + g_btc_lb_pin_table[g_pin_select].h2b_reset_padmg_offset);
    val &= ~PADMAG_PULL_MASK;
    val |= PADMAG_PULLDOWN;
    writel(val, io_config_base + g_btc_lb_pin_table[g_pin_select].h2b_reset_padmg_offset);

    /* 配置管脚复用 */
    (void)gpio_config(btc_priv->param.h2b_reset_irq_pin);

    /* host reset bmc的管脚，高电平触发, 管脚默认低电平 */
    (void)gpio_isr_stop(btc_priv->param.h2b_reset_irq_pin);
    ret = gpio_isr_register(btc_priv->param.h2b_reset_irq_pin, GPIO_LEVEL_HIGH, btc_lb_reset_isr, (void *)btc_dev);
    if (ret) {
        LOG(LOG_ERROR, "register btc reset gpio irq failed.");
        return ret;
    }
    (void)gpio_isr_start(btc_priv->param.h2b_reset_irq_pin);

    return 0;
}

static void btc_lb_int_pin_exit(phy_bt_priv_s *btc_priv)
{
    (void)gpio_isr_stop(btc_priv->param.h2b_irq_pin);
    (void)gpio_isr_unregister(btc_priv->param.h2b_irq_pin);

    return;
}

static void btc_lb_reset_irq_pin_exit(phy_bt_priv_s *btc_priv)
{
    (void)gpio_isr_stop(btc_priv->param.h2b_reset_irq_pin);
    (void)gpio_isr_unregister(btc_priv->param.h2b_reset_irq_pin);

    return;
}

static s32 localbus_priv_irq_init(bt_dev_s *btc_dev)
{
    s32 ret;

    ret = btc_lb_int_pin_init(btc_dev);   /* H2B 中断初始化 */
    if (ret) {
        LOG(LOG_ERROR, "int gpio irq failed.");
        return ret;
    }

    ret = btc_lb_reset_irq_pin_init(btc_dev); /* 复位中断初始化 */
    if (ret) {
        btc_lb_int_pin_exit((phy_bt_priv_s *)btc_dev->priv[0]);
        LOG(LOG_ERROR, "register btc reset gpio irq failed.");
    }

    return ret;
}

static void localbus_bt_ops_init(bt_dev_s *bt_dev)
{
    bt_dev->ops.read = btc_lb_recv_data;
    bt_dev->ops.write = btc_lb_send_data;
    bt_dev->ops.init = btc_lb_init;
    bt_dev->ops.exit = physic_bt_exit;
    bt_dev->ops.set_atn = btc_lb_set_sms_ant;
}

s32 localbus_bt_init(bt_dev_s *bt_dev)
{
    phy_bt_priv_s *priv_bt = NULL;
    s32 ret;
    u32 i;

    if (g_pin_select >= ARRAY_SIZE(g_btc_lb_pin_table)) {
        LOG(LOG_ERROR, "pin select(%u) is invalid.", g_pin_select);
        return -EINVAL;
    }

    bt_dev->priv_count = LOCALBUS_BTC_MAX;
    g_lb_bt_base = devm_of_iomap(bt_dev->dev, bt_dev->dev->of_node, 0, NULL);
    if (IS_ERR(g_lb_bt_base)) {
        LOG(LOG_ERROR, "localbus bt map resource failed");
        return -ENODEV;
    }

    bt_dev->priv = devm_kzalloc(bt_dev->dev, sizeof(void *) * bt_dev->priv_count, GFP_KERNEL);
    if (!bt_dev->priv) {
        LOG(LOG_ERROR, "localbus bt dev priv alloc failed");
        return -ENOMEM;
    }
    for (i = 0; i < bt_dev->priv_count; i++) {
        bt_dev->priv[i] = devm_kzalloc(bt_dev->dev, sizeof(phy_bt_priv_s), GFP_KERNEL);
        if (!bt_dev->priv[i]) {
            LOG(LOG_ERROR, "localbus bt dev priv alloc failed");
            return -ENOMEM;
        }
        priv_bt = (phy_bt_priv_s *)(bt_dev->priv[i]);
        localbus_bt_priv_init(bt_dev->dev, priv_bt, i);
    }

    ret = localbus_priv_irq_init(bt_dev);
    if (ret) {
        LOG(LOG_ERROR, "localbus bt irq init failed");
        return ret;
    }

    localbus_bt_ops_init(bt_dev);

    return ret;
}

void localbus_bt_deinit(bt_dev_s *bt_dev)
{
    btc_lb_int_pin_exit((phy_bt_priv_s *)bt_dev->priv[0]);
    btc_lb_reset_irq_pin_exit((phy_bt_priv_s *)bt_dev->priv[0]);
}