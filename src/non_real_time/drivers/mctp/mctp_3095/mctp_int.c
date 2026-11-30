// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/device.h>

#include "comm_knl_api.h"
#include "../include/usr_api/mctp_usr_api.h"
#include "log_api.h"
#include "mctp_hw.h"
#include "mctp_reg_ctrl.h"
#include "mctp_config.h"
#include "mctp_priv.h"
#include "mctp_core.h"
#include "mctp_int.h"

static irqreturn_t mctp_irq_handler(int irq, void *data)
{
    mctp_device_s *mctp_dev = (mctp_device_s *)data;
    u32 int_stat, int_mask, int_set;
    unsigned long rx_flags = 0;
    unsigned long flags = 0;

    spin_lock_irqsave(&mctp_dev->reglock, flags);
    get_mctp_intrpt_sta(mctp_dev->priv.base_addr, 0, &int_stat);
    get_mctp_intrpt_set(mctp_dev->priv.base_addr, 0, &int_set);
    int_stat &= SPI2_INTR_MAP;
    int_set &= (~int_stat);
    clean_mctp_intrpt_source(mctp_dev->priv.base_addr, 0, int_stat);
    clean_mctp_intrpt_set(mctp_dev->priv.base_addr, 0, int_set);
    if (int_stat & MCTP_TX_MSG_CPL_INT_STS) {
        mctp_dev->priv.queue.write_pending = 0;
        wake_up_interruptible(&mctp_dev->priv.queue.wwait_queue);
    }
    if (int_stat & MCTP_RX_MCTP_MSG_CPL_INT_STS) {
        spin_lock_irqsave(&mctp_dev->priv.queue.rx_reglock, rx_flags);
        get_mctp_intrpt_msk(mctp_dev->priv.base_addr, 0, &int_mask);
        int_mask |= MCTP_RX_MCTP_MSG_CPL_INT_MASK;
        set_mctp_intrpt_msk(mctp_dev->priv.base_addr, 0, int_mask);
        spin_unlock_irqrestore(&mctp_dev->priv.queue.rx_reglock, rx_flags);
        tasklet_schedule(&mctp_dev->priv.intr.recv_tasklet);
    }
    spin_unlock_irqrestore(&mctp_dev->reglock, flags);

    return IRQ_HANDLED;
}

static irqreturn_t mctp_error_irq_handler(int irq, void *data)
{
    mctp_device_s *mctp_dev = (mctp_device_s *)data;
    unsigned long flags = 0;
    u32 int_stat, int_set;

    spin_lock_irqsave(&mctp_dev->reglock, flags);
    get_mctp_intrpt_sta(mctp_dev->priv.base_addr, 0, &int_stat);
    get_mctp_intrpt_set(mctp_dev->priv.base_addr, 0, &int_set);
    int_stat &= SPI3_INTR_MAP;
    int_set &= (~int_stat);
    clean_mctp_intrpt_source(mctp_dev->priv.base_addr, 0, int_stat);
    clean_mctp_intrpt_set(mctp_dev->priv.base_addr, 0, int_set);
    if (int_stat & MCTP_TX_HED_ERR_INT_STS) {
        LOG(LOG_ERROR, "mctp[%u] tx head error interrupt", mctp_dev->id);
        mctp_dev->priv.queue.error_info.packets_tx_head_error++;
    }
    if (int_stat & MCTP_RX_AXI_ERR_INT_STS) {
        LOG(LOG_ERROR, "mctp[%u] rx axi error interrupt", mctp_dev->id);
        mctp_dev->priv.queue.error_info.packets_rx_axi_err++;
    }
    if (int_stat & MCTP_TX_AXI_ERR_INT_STS) {
        LOG(LOG_ERROR, "mctp[%u] tx axi error interrupt", mctp_dev->id);
        mctp_dev->priv.queue.error_info.packets_tx_axi_err++;
    }
    if (int_stat & MCTP_RX_BUFF_FULL_DROP_INT_STS) {
        LOG(LOG_ERROR, "mctp[%u] rx buff full interrupt", mctp_dev->id);
        mctp_dev->priv.queue.error_info.packets_rx_buff_full_drop++;
    }
    if (int_stat & MCTP_RX_TLP_ERR_DROP_INT_STS) {
        LOG(LOG_ERROR, "mctp[%u] rx tlp error interrupt", mctp_dev->id);
        mctp_dev->priv.queue.error_info.packets_rx_tlp_err_drop++;
    }
    if (int_stat & MCTP_TX_ALLOC_BUFF_FAIL_DROP_INT_STS) {
        LOG(LOG_ERROR, "mctp[%u] tx alloc buff fail interrupt", mctp_dev->id);
        mctp_dev->priv.queue.error_info.packets_alloc_buff_fail_drop++;
    }
    if (int_stat & MCTP_TX_LEN_ERR_DROP_INT_STS) {
        LOG(LOG_ERROR, "mctp[%u] tx len error interrupt", mctp_dev->id);
        mctp_dev->priv.queue.error_info.packets_tx_len_err_drop++;
    }
    spin_unlock_irqrestore(&mctp_dev->reglock, flags);

    return IRQ_HANDLED;
}

s32 mctp_irq_register(void *platform_dev, void *dev)
{
    struct platform_device *pdev = platform_dev;
    mctp_device_s *mctp_dev = dev;
    int ret, irq0, irq1;

    irq0 = platform_get_irq(pdev, 0);
    irq1 = platform_get_irq(pdev, 1);
    if (irq0 < 0 || irq1 < 0) {
        LOG(LOG_ERROR, "get irq failed:%d %d", irq0, irq1);
        return -EINVAL;
    }
    ret = devm_request_irq(mctp_dev->dev, irq0, mctp_irq_handler, 0, dev_name(mctp_dev->dev), mctp_dev);
    if (ret) {
        LOG(LOG_ERROR, "irq0 request failed");
        return ret;
    }
    ret = devm_request_irq(mctp_dev->dev, irq1, mctp_error_irq_handler, 0, dev_name(mctp_dev->dev), mctp_dev);
    if (ret) {
        LOG(LOG_ERROR, "irq1 request failed");
    }

    return ret;
}

static inline u32 mctp_get_queue_count_int(u32 head, u32 tail, u32 size)
{
    return (tail + size - head) % size;
}

static s32 mctp_intr_rx_queue_push(void *dev, void __iomem *base_addr, mctp_queue_info_s *info,
                                   mctp_push_info_s *push_info)
{
    mctp_int_rx_queue_s *queue = NULL;
    mctp_device_s *mctp_dev = dev;
    unsigned long flags = 0;
    u32 rx_left_len = 0;
    u8 *queue_from = NULL;
    u8 *from = NULL;
    s32 ret = 0;

    if (push_info->queue_idx >= MAX_QUEUE_COUNT) {
        LOG(LOG_ERROR, "mctp intr queue_idx is invalid, queue_idx=%u", push_info->queue_idx);
        return -EINVAL;
    }
    queue = &mctp_dev->config_info.rx_queue[push_info->queue_idx];

    spin_lock_irqsave(&queue->queue_lock, flags);
    if (mctp_get_queue_count_int(queue->head, queue->tail, MCTP_MAX_RQ_NUM) >= MCTP_MAX_RQ_NUM - 1) {
        ret = -EFAULT;
        goto exit;
    }

    from = (u8 *)(uintptr_t)(base_addr + push_info->head * info->unit_size);
    queue_from = (u8 *)(uintptr_t)queue->buf[queue->tail];
    /* 如果rx队列剩余长度不够，需要分段拷贝 */
    rx_left_len = (info->queue_depth - push_info->head) * info->unit_size;
    if (push_info->data_len > rx_left_len) {
        if (memcpy_s(queue_from, MCTP_MAX_PACKET_SIZE, from, rx_left_len)) {
            LOG(LOG_ERROR, "mctp intr first memcpy fail, len=%u", rx_left_len);
            ret = -EFAULT;
            goto exit;
        }
        from = (u8 *)(uintptr_t)(base_addr);
        queue_from = (u8 *)(uintptr_t)(queue_from + rx_left_len);
        if (memcpy_s(queue_from, MCTP_MAX_PACKET_SIZE, from, push_info->data_len - rx_left_len)) {
            LOG(LOG_ERROR, "mctp intr second memcpy fail, len=%u", push_info->data_len - rx_left_len);
            ret = -EFAULT;
            goto exit;
        }
    } else {
        if (memcpy_s(queue_from, MCTP_MAX_PACKET_SIZE, from, push_info->data_len)) {
            LOG(LOG_ERROR, "mctp intr memcpy fail, len=%u", push_info->data_len);
            ret = -EFAULT;
            goto exit;
        }
    }
    
    queue->tail = (queue->tail + 1) % MCTP_MAX_RQ_NUM;

exit:
    spin_unlock_irqrestore(&queue->queue_lock, flags);

    return ret;
}

s32 mctp_intr_rx_queue_pop_user(void *queue_info, u8 *queue_data, u32 data_len)
{
    mctp_int_rx_queue_s *queue = queue_info;
    unsigned long flags = 0;
    s32 ret = 0;
    u8 *from;

    spin_lock_irqsave(&queue->queue_lock, flags);
    if (mctp_get_queue_count_int(queue->head, queue->tail, MCTP_MAX_RQ_NUM) == 0) {
        ret = -EAGAIN;
        goto exit;
    }
    
    from = queue->buf[queue->head];
    if (memcpy_s(queue_data, MCTP_MAX_PACKET_SIZE, from, data_len)) {
        LOG(LOG_ERROR, "mctp rx queue pop memcpy fail, data_len=%u", data_len);
        ret = -EFAULT;
        goto exit;
    }

    queue->head = (queue->head + 1) % MCTP_MAX_RQ_NUM;
exit:
    spin_unlock_irqrestore(&queue->queue_lock, flags);

    return ret;
}

static void mctp_category_vdm_packet(mctp_hisi_header_s *p_vdm_head_rx, u32 *packet_class)
{
    if ((p_vdm_head_rx->th.som == 1) && (p_vdm_head_rx->th.eom == 1)) {
        *packet_class = SINGLE_PACKET;
    } else if ((p_vdm_head_rx->th.som == 1) && (p_vdm_head_rx->th.eom == 0)) {
        *packet_class = HEAD_PACKET;
    } else if ((p_vdm_head_rx->th.som == 0) && (p_vdm_head_rx->th.eom == 1)) {
        *packet_class = TAIL_PACKET;
    } else {
        *packet_class = MIDDLE_PACKET;
    }
}

static bool mctp_vdm_head_check(mctp_verify_msg_s *verify_msg, mctp_hisi_header_s *p_vdm_head_rx)
{
    if ((verify_msg->msg_tag == p_vdm_head_rx->th.msg_tag) &&
        (verify_msg->tag_owner == p_vdm_head_rx->th.to) &&
        (verify_msg->source_ep_id == p_vdm_head_rx->th.src_eid)) {
        return true;
    }
    return false;
}

static s32 mctp_get_msgdata(void *dev, mctp_hisi_header_s *p_vdm_head_rx, mctp_int_msg_data_s *msg_data,
                            u32 packet_class)
{
    mctp_msg_head_s *msg_head = (mctp_msg_head_s *)((u8 *)p_vdm_head_rx + sizeof(mctp_hisi_header_s));
    mctp_device_s *mctp_dev = dev;
    mctp_int_s *intr = &mctp_dev->priv.intr;

    if (msg_data->find_verify_msg_index && msg_data->verify_msg_index < MCTP_MAX_VERIFY_NUM) {
        msg_data->msg_type = intr->rx_verify_msg[msg_data->verify_msg_index].msg_type;
        msg_data->eid = p_vdm_head_rx->th.src_eid;
        /* 本次多包数据已发送完成，清除数组中的verify_msg */
        if (packet_class == TAIL_PACKET) {
            intr->rx_verify_msg[msg_data->verify_msg_index].msg_tag = 0;
            intr->rx_verify_msg[msg_data->verify_msg_index].tag_owner = 0;
            intr->rx_verify_msg[msg_data->verify_msg_index].source_ep_id = 0;
            intr->rx_verify_msg[msg_data->verify_msg_index].msg_type = 0;
            intr->rx_verify_msg[msg_data->verify_msg_index].is_use = 0;
        }
    } else if (packet_class == HEAD_PACKET && msg_data->find_first_no_use_index &&
               msg_data->first_no_use_index < MCTP_MAX_VERIFY_NUM) {
        /* 收到一次新的多包发送，将新的verify_msg存入数组 */
        msg_data->msg_type = msg_head->type;
        msg_data->eid = p_vdm_head_rx->th.src_eid;
        intr->rx_verify_msg[msg_data->first_no_use_index].msg_tag = p_vdm_head_rx->th.msg_tag;
        intr->rx_verify_msg[msg_data->first_no_use_index].tag_owner = p_vdm_head_rx->th.to;
        intr->rx_verify_msg[msg_data->first_no_use_index].source_ep_id = p_vdm_head_rx->th.src_eid;
        intr->rx_verify_msg[msg_data->first_no_use_index].msg_type = msg_head->type;
        intr->rx_verify_msg[msg_data->first_no_use_index].is_use = 1;
    } else {
        LOG(LOG_ERROR, "verify msg: %u, %u, %u, %u, %u", packet_class, msg_data->find_verify_msg_index,
            msg_data->verify_msg_index, msg_data->find_first_no_use_index, msg_data->first_no_use_index);
        return -EFAULT;
    }

    return 0;
}

static s32 mctp_rx_msg_verify(void *dev, mctp_hisi_header_s *p_vdm_head_rx, mctp_int_msg_data_s *msg_data,
                              mctp_packet_class_e packet_class)
{
    mctp_msg_head_s *msg_head = (mctp_msg_head_s *)((u8 *)p_vdm_head_rx + sizeof(mctp_hisi_header_s));
    mctp_device_s *mctp_dev = dev;
    mctp_int_s *intr = &mctp_dev->priv.intr;
    s32 ret;
    u32 i;

    /* 单包数据直接写入队列 */
    if (packet_class == SINGLE_PACKET) {
        msg_data->msg_type = msg_head->type;
        msg_data->eid = p_vdm_head_rx->th.src_eid;
        goto post_process;
    }
    /* 多包数据需校验后写入队列 */
    for (i = 0; i < MCTP_MAX_VERIFY_NUM; i++) {
        /* 记录第一个未使用的verify_msg的index */
        if (!msg_data->find_first_no_use_index && intr->rx_verify_msg[i].is_use == 0) {
            msg_data->first_no_use_index = i;
            msg_data->find_first_no_use_index = true;
        }
        /* 在已经记录的verify_msg中是否有与当前信息匹配的verify_msg */
        if (mctp_vdm_head_check(&intr->rx_verify_msg[i], p_vdm_head_rx)) {
            msg_data->verify_msg_index = i;
            msg_data->find_verify_msg_index = true;
            break;
        }
    }
    /* 找不到匹配的verify_msg且保存verify_msg的数组也已满，返回错误 */
    if (!msg_data->find_verify_msg_index && !msg_data->find_first_no_use_index) {
        LOG(LOG_ERROR, "mctp verify msg array is full.");
        return -EFAULT;
    }
    /* 获取该信息的msg_type和eid写入msg_data */
    ret = mctp_get_msgdata(mctp_dev, p_vdm_head_rx, msg_data, packet_class);
    if (ret) {
        LOG(LOG_ERROR, "mctp get msgdata failed.");
        return ret;
    }

post_process:
    if (msg_data->msg_type == MCTP_CONTROL) {
        msg_data->eid = DEFAULT_EID_VAL;
    }
    return 0;
}

static s32 mctp_get_data_queue_idx(void *dev, u8 *from, u32 *queue_index)
{
    mctp_msgtype_table_s *msgtype_table = NULL;
    mctp_msgtype_table_s *tmp_node = NULL;
    u32 packet_class = INVALID_PACKET;
    mctp_device_s *mctp_dev = dev;
    mctp_hisi_header_s *rx_head;
    s32 ret;
    mctp_int_msg_data_s msg_data = {
        .msg_type = 0,
        .eid = 0,
        .find_first_no_use_index = false,
        .find_verify_msg_index = false,
        .first_no_use_index = MCTP_MAX_VERIFY_NUM,
        .verify_msg_index = MCTP_MAX_VERIFY_NUM,
    };

    rx_head = (mctp_hisi_header_s *)from;
    /* 确定数据类别：单包数据，多包数据的头包、中间包和尾包 */
    mctp_category_vdm_packet(rx_head, &packet_class);
    /* 校验数据包并获取当前包的msgtype和eid */
    ret = mctp_rx_msg_verify(mctp_dev, rx_head, &msg_data, packet_class);
    if (ret) {
        LOG(LOG_ERROR, "mctp get data queue idx failed.");
        return ret;
    }
    /* 根据msgtype和eid确定对应的data队列 */
    list_for_each_entry_safe(msgtype_table, tmp_node, &mctp_dev->config_info.config_list, msg_type_list) {
        if (match_mctp_msg(msg_data.msg_type, msg_data.eid, msgtype_table)) {
            *queue_index = msgtype_table->count;
            return 0;
        }
    }
    LOG(LOG_ERROR, "there is no matched msgtype_table.");
    return -EFAULT;
}

static bool get_rx_queue_head_tail(mctp_device_s *mctp_dev, mctp_queue_info_s *queue_info,
                                   mctp_push_info_s *push_info, unsigned long *flags)
{
    spin_lock_irqsave(&queue_info->rx_reglock, *flags);
    
    get_mctp_rx_queue_head(mctp_dev->priv.base_addr, 0, &push_info->head);
    get_mctp_rx_queue_tail(mctp_dev->priv.base_addr, 0, &push_info->tail);
    
    if (push_info->head >= queue_info->queue_depth || push_info->tail >= queue_info->queue_depth) {
        LOG(LOG_ERROR, "mctp rx queue head/tail error: %u/%u",
            push_info->head, push_info->tail);
        queue_info->cout_drop++;
        spin_unlock_irqrestore(&queue_info->rx_reglock, *flags);
        return false;
    }
    return true;
}

static void process_rx_packet(mctp_device_s *mctp_dev, mctp_queue_info_s *queue_info,
                              mctp_push_info_s *push_info, u32 *consumed_cnt, s32 *add_cnt)
{
    unsigned long config_flags = 0;
    mctp_hisi_header_s *rx_head;
    u8 *from = NULL;

    push_info->head = (push_info->head + *consumed_cnt) % queue_info->queue_depth;
    from = (u8 *)(uintptr_t)(queue_info->rx_vir_base + push_info->head * queue_info->unit_size);
    rx_head = (mctp_hisi_header_s *)from;

    push_info->data_len = rx_head->ph.length * MCTP_ALIGN_BASE + MCTP_MSG_HEAD_LEN;
    *consumed_cnt = DIV_ROUND_UP(push_info->data_len, queue_info->unit_size);
    *add_cnt -= (s32)*consumed_cnt;
    queue_info->cout_in++;

    if (push_info->data_len < MCTP_MIN_PACKET_SIZE ||
        push_info->data_len > MCTP_MAX_PACKET_SIZE) {
        LOG(LOG_ERROR, "mctp rx data len error: %u, head: %u",
            push_info->data_len, push_info->head);
        queue_info->cout_drop++;
        return;
    }

    spin_lock_irqsave(&mctp_dev->config_info.lock, config_flags);
    if (mctp_get_data_queue_idx(mctp_dev, from, &push_info->queue_idx)) {
        queue_info->cout_drop++;
        spin_unlock_irqrestore(&mctp_dev->config_info.lock, config_flags);
        return;
    }
    
    if (mctp_intr_rx_queue_push(mctp_dev, queue_info->rx_vir_base, queue_info, push_info)) {
        queue_info->cout_drop++;
    }
    spin_unlock_irqrestore(&mctp_dev->config_info.lock, config_flags);
}

static void clear_rx_interrupt(mctp_device_s *mctp_dev)
{
    u32 int_mask = 0;
    get_mctp_intrpt_msk(mctp_dev->priv.base_addr, 0, &int_mask);
    int_mask &= (~MCTP_RX_MCTP_MSG_CPL_INT_MASK);
    set_mctp_intrpt_msk(mctp_dev->priv.base_addr, 0, int_mask);
}

static void mctp_rx_interrupt_handler(unsigned long data)
{
    mctp_device_s *mctp_dev = (mctp_device_s *)(uintptr_t)data;
    mctp_queue_info_s *queue_info = &mctp_dev->priv.queue;
    mctp_push_info_s push_info = {0};
    unsigned long flags = 0;
    u32 consumed_cnt = 0;
    s32 add_cnt = 0;

    if (!get_rx_queue_head_tail(mctp_dev, queue_info, &push_info, &flags)) {
        return;
    }

    add_cnt = (s32)mctp_get_queue_count_int(push_info.head, push_info.tail,
                                            queue_info->queue_depth);

    while (add_cnt > 0) {
        process_rx_packet(mctp_dev, queue_info, &push_info, &consumed_cnt, &add_cnt);
        if (push_info.data_len < MCTP_MIN_PACKET_SIZE ||
            push_info.data_len > MCTP_MAX_PACKET_SIZE) {
            break;
        }
    }

    set_mctp_rx_queue_head(mctp_dev->priv.base_addr, 0, push_info.tail);
    clear_rx_interrupt(mctp_dev);
    spin_unlock_irqrestore(&queue_info->rx_reglock, flags);
}

void init_mctp_interrupt(void *dev)
{
    mctp_device_s *mctp_dev = dev;
    mctp_int_s *intr = &mctp_dev->priv.intr;

    tasklet_init(&intr->recv_tasklet, mctp_rx_interrupt_handler, (uintptr_t)mctp_dev);
    (void)memset_s(intr->rx_verify_msg, sizeof(intr->rx_verify_msg), 0, sizeof(intr->rx_verify_msg));
}