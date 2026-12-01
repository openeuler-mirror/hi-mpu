// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * msg coprocessor
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "msg_scm3_user_api.h"
#include "scmi_msg.h"
#include "crc16.h"
#include "msg_coprocessor.h"

#define MSG_TOUT_DEF            1000

static scmi_copro_msg_device_info_s g_copro_msg_dev_info = {
    .scmi_base = NULL,
    .msg_dev = NULL,
    .msg_dev_name = SEC_MODULE_COPROCESSOR_DEVNAME,
    .msg_copro_virq = 0,
};

static scmi_command_s g_scmi_msg = { 0 };
static u32 g_doorbell_status;
static u64 g_copro_msg_sn = 0;

static s32 msg_user_data_check(SEC_MODULE_CMD_S *user_cmd)
{
    if (user_cmd->s_len > SCMI_MAX_DATA_LEN - CRC_DATA_LEN) {
        LOG(LOG_ERROR, "tx_len overflow 0x%x!", user_cmd->s_len);
        return -MSG_COPRO_TX_LEN_OVERFLOW_ERROR;
    } else if (user_cmd->s_len < MSG_COPRO_TX_MIN_SIZE) {
        LOG(LOG_ERROR, "tx_len underflow 0x%x!", user_cmd->s_len);
        return -MSG_COPRO_TX_LEN_UNDERFLOW_ERROR;
    } else if (user_cmd->r_len < MSG_COPRO_RX_MIN_SIZE) {
        LOG(LOG_ERROR, "rx_len underflow 0x%x!", user_cmd->r_len);
        return -MSG_COPRO_RX_LEN_UNDERFLOW_ERROR;
    } else if (user_cmd->r_buff == NULL) {
        LOG(LOG_ERROR, "rx_buffer NULL error");
        return -MSG_COPRO_RX_BUFFER_NULL_ERROR;
    } else if (user_cmd->s_buff == NULL) {
        LOG(LOG_ERROR, "tx_buffer NULL error");
        return -MSG_COPRO_TX_BUFFER_NULL_ERROR;
    }

    return 0;
}

static s32 msg_coprocessor_cpy_to_user(void *user_buf, SEC_MODULE_CMD_S *user_cmd, const void *data, u32 rcv_len)
{
    s32 ret;

    if ((user_cmd->r_len == 0) || (rcv_len > user_cmd->r_len)) {
        LOG(LOG_ERROR, "user_cmd r_len is invalid, r_len=%u, rcv_len=%u", user_cmd->r_len, rcv_len);
        return -MSG_COPRO_CP_TO_USER_CMD_ERROR;
    }

    user_cmd->r_len = rcv_len;
    ret = (s32)copy_to_user((void *)(user_cmd->r_buff), data, user_cmd->r_len);
    if (ret != 0) {
        LOG(LOG_ERROR, "msg copy_to_user user_data error %d", ret);
        return -MSG_COPRO_CP_TO_USER_CMD_ERROR;
    }

    ret = (s32)copy_to_user(user_buf, (void *)user_cmd, sizeof(SEC_MODULE_CMD_S));
    if (ret != 0) {
        LOG(LOG_ERROR, "msg copy_to_user user_data structure error %d", ret);
        return -MSG_COPRO_CP_TO_USER_DATA_ERROR;
    }

    return 0;
}

static u64 coprocessor_get_header_val(void)
{
    return readq((void *)(g_copro_msg_dev_info.scmi_base + SCMI_MBX_DR_0_REG));
}

static u64 coprocessor_get_msg_sn(void)
{
    return readq((void *)(g_copro_msg_dev_info.scmi_base + SCMI_MBX_DR_0_REG + sizeof(scmi_header_s)));
}

static void msg_scmi_active_tasklet(unsigned long data)
{
    scmi_header_s scmi_head = { 0 };
    unsigned long flags;

    spin_lock_irqsave(&g_copro_msg_dev_info.msg_lock, flags);
    get_scmi_msg(g_copro_msg_dev_info.scmi_base, &g_scmi_msg);
    scmi_head.val = coprocessor_get_header_val();
    g_copro_msg_dev_info.rcv_len = scmi_head.header.data_len;
    g_copro_msg_dev_info.msg_sn = coprocessor_get_msg_sn();
    spin_unlock_irqrestore(&g_copro_msg_dev_info.msg_lock, flags);

    complete(&g_copro_msg_dev_info.msg_completion);
}

static void linx_to_a55_msg_common_reply(u8 *user_data_addr, s32 error_code, u32 *user_data_len)
{
    coremsg_resp_s *user_data_out = (coremsg_resp_s *)user_data_addr;
    u8 *crc_addr = NULL;

    user_data_out->err_code = error_code;
    *user_data_len = sizeof(coremsg_resp_s);
    crc_addr = user_data_addr + sizeof(coremsg_resp_s) - CRC_DATA_LEN;
    dal_cal_crc16(user_data_addr, (u16)(sizeof(coremsg_resp_s) - CRC_DATA_LEN), (u16 *)crc_addr);

    return;
}

static inline u32 msg_get_rx_queue_count(u32 head, u32 tail, u32 size)
{
    return (tail + size - head) % size;
}

static s32 msg_rx_queue_push(msg_rx_queue_s *queue, msg_payload_s *msg)
{
    unsigned long flags = 0;
    s32 ret = 0;

    spin_lock_irqsave(&queue->queue_lock, flags);
    if (msg_get_rx_queue_count(queue->head, queue->tail, MSG_QUEUE_DEPTH) >= MSG_QUEUE_DEPTH - 1) {
        LOG(LOG_ERROR, "msg copro rx queue full");
        ret = -ENOMEM;
        goto exit;
    }

    if (memcpy_s(&queue->buf[queue->tail], sizeof(msg_payload_s), msg, sizeof(msg_payload_s))) {
        ret = -EFAULT;
        goto exit;
    }

    queue->tail = (queue->tail + 1) % MSG_QUEUE_DEPTH;

exit:
    spin_unlock_irqrestore(&queue->queue_lock, flags);
    return ret;
}

static s32 msg_rx_queue_pop_user(msg_rx_queue_s *queue, unsigned long arg)
{
    msg_payload_s tmp_msg = { 0 };
    unsigned long flags = 0;

    spin_lock_irqsave(&queue->queue_lock, flags);
    if (msg_get_rx_queue_count(queue->head, queue->tail, MSG_QUEUE_DEPTH) == 0) {
        spin_unlock_irqrestore(&queue->queue_lock, flags);
        return -EAGAIN;
    }

    if (memcpy_s(&tmp_msg, sizeof(msg_payload_s), &queue->buf[queue->head], sizeof(msg_payload_s))) {
        spin_unlock_irqrestore(&queue->queue_lock, flags);
        return -EFAULT;
    }

    queue->head = (queue->head + 1) % MSG_QUEUE_DEPTH;
    spin_unlock_irqrestore(&queue->queue_lock, flags);

    if (copy_to_user((void __user*)(uintptr_t)arg, &tmp_msg, sizeof(msg_payload_s))) {
        LOG(LOG_ERROR, "hisport stream rx copy to user failed.");
        return -EFAULT;
    }

    return 0;
}

static void msg_scmi_reactive_tasklet(unsigned long data)
{
    scmi_command_s mailbox_data = { 0 };
    msg_payload_s msg_payload = { 0 };
    u32 db_status = g_doorbell_status;
    msg_rx_int_s *msg_rx_int = NULL;
    u64 msg_sn;

    get_scmi_msg(g_copro_msg_dev_info.scmi_base, &mailbox_data);
    if (mailbox_data.header.data_len > SCMI_MAX_DATA_LEN) {
        LOG(LOG_ERROR, "linx_to_a55 msg len is too long:0x%x\n", mailbox_data.header.data_len);
        linx_to_a55_msg_common_reply(msg_payload.buf, MSG_COPRO_RX_MSG_OVERFLOW_ERROR, &msg_payload.buf_len);
        goto exit;
    }

    msg_payload.buf_len = mailbox_data.header.data_len;
    msg_sn = mailbox_data.header.sn;

    if (memcpy_s(msg_payload.buf, SCMI_MAX_DATA_LEN, mailbox_data.header.data, msg_payload.buf_len)) {
        LOG(LOG_ERROR, "copy data from mailbox to buf fail");
    }

    if (dal_check_crc16((u8 *)msg_payload.buf, (u16)msg_payload.buf_len)) {
        LOG(LOG_ERROR, "crc16 check err");
        linx_to_a55_msg_common_reply(msg_payload.buf, MSG_COPRO_CRC_CHECK_ERROR, &msg_payload.buf_len);
        goto exit;
    }

    msg_rx_int = g_copro_msg_dev_info.rx_intr;
    if (msg_rx_queue_push(&msg_rx_int->rx_queue, &msg_payload)) {
        LOG(LOG_ERROR, "msg_rx_queue_push failed: %llu.", msg_rx_int->rx_drop);
        msg_rx_int->rx_drop++;
        linx_to_a55_msg_common_reply(msg_payload.buf, MSG_COPRO_ENQUEUE_ERROR, &msg_payload.buf_len);
    } else {
        linx_to_a55_msg_common_reply(msg_payload.buf, MSG_COPRO_SUCCESS, &msg_payload.buf_len);
    }

exit:
    if (memcpy_s(mailbox_data.header.data, SCMI_MAX_DATA_LEN, msg_payload.buf, msg_payload.buf_len)) {
        LOG(LOG_ERROR, "copy data from buf to mailbox fail");
    }
    mailbox_data.header.data_len = msg_payload.buf_len;
    mailbox_data.header.status = LINX_TO_A55;
    mailbox_data.header.sn = msg_sn;
    set_scmi_msg(g_copro_msg_dev_info.scmi_base, &mailbox_data);

    /* clear busy status */
    writel(db_status, (void *)(g_copro_msg_dev_info.scmi_base + SCMI_NOTIFYINT_SET_REG));
}

static irqreturn_t scmi_handle(int irq, void *arg)
{
    scmi_header_s scmi_head = { 0 };
    u32 state;
    u32 val;

    g_doorbell_status = readl((void *)g_copro_msg_dev_info.scmi_base + SCMI_DOORBELL_REG);
    writel(g_doorbell_status, (void *)(g_copro_msg_dev_info.scmi_base + SCMI_DOORBELL_MSK_REG));
    writel(g_doorbell_status, (void *)(g_copro_msg_dev_info.scmi_base + SCMI_DOORBELL_CLR_REG));

    scmi_head.val = coprocessor_get_header_val();
    state = scmi_head.header.status;
    if (state == A55_TO_LINX) {
        tasklet_schedule(&g_copro_msg_dev_info.active_tasklet);
    } else if (state == LINX_TO_A55) {
        tasklet_schedule(&g_copro_msg_dev_info.reactive_tasklet);
    } else {
        LOG(LOG_ERROR, "state error: %u", state);
    }

    val = readl((void *)(g_copro_msg_dev_info.scmi_base + SCMI_DOORBELL_MSK_REG)) & (~g_doorbell_status);
    writel(val, (void *)(g_copro_msg_dev_info.scmi_base + SCMI_DOORBELL_MSK_REG));

    return IRQ_HANDLED;
}

static s32 msg_coprocessor_rcv_data_check(u32 *rcv_len, scmi_command_s *scmi_msg)
{
    unsigned long flags;
    u64 rcv_msg_sn;

    spin_lock_irqsave(&g_copro_msg_dev_info.msg_lock, flags);
    (void)memcpy_s(scmi_msg, sizeof(scmi_command_s), &g_scmi_msg, sizeof(scmi_command_s));
    rcv_msg_sn = g_copro_msg_dev_info.msg_sn;
    *rcv_len = g_copro_msg_dev_info.rcv_len;
    spin_unlock_irqrestore(&g_copro_msg_dev_info.msg_lock, flags);

    if (rcv_msg_sn != g_copro_msg_sn) {
        LOG(LOG_ERROR, "copro send_msg sn 0x%llx is not equal to rcv_msg sn 0x%llx", g_copro_msg_sn, rcv_msg_sn);
        return -MSG_COPRO_SN_ERROR;
    }

    if ((*rcv_len < CRC_DATA_LEN) || (*rcv_len > SCMI_MAX_DATA_LEN)) {
        return -MSG_COPRO_RX_MSG_OVERFLOW_ERROR;
    }

    if (dal_check_crc16((u8 *)scmi_msg->header.data, *rcv_len)) {
        LOG(LOG_ERROR, "crc16 check err");
        return -MSG_COPRO_CRC_CHECK_ERROR;
    }

    return 0;
}

static s32 msg_coprocessor_module_cmd_handle(unsigned long buf)
{
    SEC_MODULE_CMD_S user_cmd = { 0 };
    scmi_command_s scmi_msg = { 0 };
    u8 *crc_addr = NULL;
    u32 rcv_len = 0;
    u16 crc_value;
    s32 ret;

    mutex_lock(&g_copro_msg_dev_info.lock);
    if (copy_from_user(&user_cmd, (void *)(uintptr_t)buf, sizeof(SEC_MODULE_CMD_S))) {
        LOG(LOG_ERROR, "msg cmd copy_from_user fail!");
        ret = -MSG_COPRO_CP_FROM_USER_CMD_ERROR;
        goto unlock_exit;
    }

    ret = msg_user_data_check(&user_cmd);
    if (ret != 0) {
        goto unlock_exit;
    }

    if (copy_from_user(scmi_msg.header.data, (void *)(user_cmd.s_buff), user_cmd.s_len)) {
        LOG(LOG_ERROR, "msg cmd copy_from_user fail!");
        ret = -MSG_COPRO_CP_FROM_USER_DATA_ERROR;
        goto unlock_exit;
    }

    /* 计算发送消息crc16 */
    dal_cal_crc16((u8 *)scmi_msg.header.data, user_cmd.s_len, &crc_value);
    crc_addr = (u8 *)scmi_msg.header.data + user_cmd.s_len;
    *(u16 *)crc_addr = crc_value;

    scmi_msg.header.data_len = user_cmd.s_len + CRC_DATA_LEN;
    scmi_msg.header.status = A55_TO_LINX;
    scmi_msg.header.sn = ++g_copro_msg_sn;

    reinit_completion(&g_copro_msg_dev_info.msg_completion);
    ret = send_msg_to_coprocessor(g_copro_msg_dev_info.scmi_base, &scmi_msg, 0);
    if (ret != 0) {
        goto unlock_exit;
    }

    ret = (s32)wait_for_completion_timeout(&g_copro_msg_dev_info.msg_completion, msecs_to_jiffies(MSG_TOUT_DEF));
    if (ret <= 0) {
        ret = -MSG_COPRO_RX_TIME_OUT_ERROR;
        goto unlock_exit;
    }

    ret = msg_coprocessor_rcv_data_check(&rcv_len, &scmi_msg);
    if (ret) {
        goto unlock_exit;
    }

    ret = msg_coprocessor_cpy_to_user((void *)(uintptr_t)buf, &user_cmd, scmi_msg.header.data, rcv_len);

unlock_exit:
    clear_scmi_busy(g_copro_msg_dev_info.scmi_base, 0);
    mutex_unlock(&g_copro_msg_dev_info.lock);

    return ret;
}

static s32 msg_coprocessor_rx_read(unsigned long buf)
{
    msg_rx_int_s *msg_rx_int = NULL;
    s32 ret;

    msg_rx_int = g_copro_msg_dev_info.rx_intr;
    for (;;) {
        ret = msg_rx_queue_pop_user(&msg_rx_int->rx_queue, buf);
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

static long msg_coprocessor_ioctl(struct file *file, u32 cmd, unsigned long buf)
{
    s32 ret;

    switch (cmd) {
        case SEC_MODULE_COPRO_CMD_TX_RX:
            ret = msg_coprocessor_module_cmd_handle(buf);
            break;
        case SEC_MODULE_COPRO_CMD_MSG_READ:
            ret = msg_coprocessor_rx_read(buf);
            break;
        default:
            LOG(LOG_ERROR, "msg cmd(0x%x-0x%x) isn't support!", cmd, _IOC_NR(cmd));
            return -MSG_COPRO_IO_CMD_NOT_SUPPORT;
    }

    if (ret) {
        LOG(LOG_ERROR, "msg cmd(0x%x-0x%x) handle error, ret=%d", cmd, _IOC_NR(cmd), ret);
        return ret;
    }

    return 0;
}

static const struct file_operations g_msg_coprocessor_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = msg_coprocessor_ioctl,
};

static s32 msg_coprocessor_irq_init(struct device_node *node)
{
    s32 ret;

    g_copro_msg_dev_info.msg_copro_virq = irq_of_parse_and_map(node, 0);
    if (!g_copro_msg_dev_info.msg_copro_virq) {
        LOG(LOG_ERROR, "msg_copro_virq:failed to get irq");
        return -EINVAL;
    }

    ret = request_irq(g_copro_msg_dev_info.msg_copro_virq, scmi_handle, 0, "lp_scmi", NULL);
    if (ret != 0) {
        LOG(LOG_ERROR, "coprocessor Linx170 interrupt already in use!");
        return ret;
    }

    return 0;
}

static void msg_coprocessor_init(void)
{
    init_scmi(g_copro_msg_dev_info.scmi_base);
    tasklet_init(&g_copro_msg_dev_info.active_tasklet, msg_scmi_active_tasklet, 0);
    tasklet_init(&g_copro_msg_dev_info.reactive_tasklet, msg_scmi_reactive_tasklet, 0);
    init_completion(&g_copro_msg_dev_info.msg_completion);
    mutex_init(&g_copro_msg_dev_info.lock);
    spin_lock_init(&g_copro_msg_dev_info.msg_lock);
}

static s32 msg_coprocessor_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;

    g_copro_msg_dev_info.msg_dev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (g_copro_msg_dev_info.msg_dev == NULL) {
        LOG(LOG_ERROR, "msg_dev kzalloc err!");
        return -ENOMEM;
    }

    /* scmi基地址 */
    g_copro_msg_dev_info.scmi_base = of_iomap(node, 0);
    if (g_copro_msg_dev_info.scmi_base == NULL) {
        LOG(LOG_ERROR, "fail to map lp_scmi addr");
        ret = -EIO;
        goto err_exit1;
    }

    g_copro_msg_dev_info.rx_intr = (msg_rx_int_s *)vzalloc(sizeof(msg_rx_int_s));
    if (g_copro_msg_dev_info.rx_intr == NULL) {
        LOG(LOG_ERROR, "rx_intr vzalloc err!");
        ret = -ENOMEM;
        goto err_exit2;
    }

    msg_coprocessor_init();

    ret = msg_coprocessor_irq_init(node);
    if (ret != 0) {
        goto err_exit3;
    }

    ret = comm_init_dev(g_copro_msg_dev_info.msg_dev, &g_msg_coprocessor_fops,
        g_copro_msg_dev_info.msg_dev_name);
    if (ret != 0) {
        LOG(LOG_ERROR, "sec_scmi_coprocessor_module comm_init failed(%d)!", ret);
        goto err_exit4;
    }

    return 0;

err_exit4:
    free_irq(g_copro_msg_dev_info.msg_copro_virq, NULL);

err_exit3:
    vfree(g_copro_msg_dev_info.rx_intr);
    g_copro_msg_dev_info.rx_intr = NULL;

err_exit2:
    iounmap(g_copro_msg_dev_info.scmi_base);

err_exit1:
    kfree(g_copro_msg_dev_info.msg_dev);
    g_copro_msg_dev_info.msg_dev = NULL;

    return ret;
}

static int msg_coprocessor_remove(struct platform_device *pdev)
{
    if (g_copro_msg_dev_info.msg_dev != NULL) {
        comm_cleanup_dev(g_copro_msg_dev_info.msg_dev);
        kfree(g_copro_msg_dev_info.msg_dev);
        g_copro_msg_dev_info.msg_dev = NULL;
    }

    if (g_copro_msg_dev_info.scmi_base != NULL) {
        exit_scmi(g_copro_msg_dev_info.scmi_base);
        iounmap(g_copro_msg_dev_info.scmi_base);
    }

    if (g_copro_msg_dev_info.rx_intr != NULL) {
        vfree(g_copro_msg_dev_info.rx_intr);
        g_copro_msg_dev_info.rx_intr = NULL;
    }

    free_irq(g_copro_msg_dev_info.msg_copro_virq, NULL);
    tasklet_kill(&g_copro_msg_dev_info.active_tasklet);
    tasklet_kill(&g_copro_msg_dev_info.reactive_tasklet);

    return 0;
}

static const struct of_device_id g_msg_coprocessor_match[] = {
    { .compatible = "hisilicon, hisi-msg_coprocessor" }, {}
};

static struct platform_driver g_msg_coprocessor_driver = {
    .driver = {
        .name = SEC_MODULE_COPROCESSOR_DEVNAME,
        .of_match_table = g_msg_coprocessor_match,
    },

    .probe = msg_coprocessor_probe,
    .remove = msg_coprocessor_remove,
};
module_platform_driver(g_msg_coprocessor_driver);

MODULE_AUTHOR("ZC");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("msg coprocessor driver");
