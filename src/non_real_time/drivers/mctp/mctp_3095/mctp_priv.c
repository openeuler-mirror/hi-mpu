// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/kthread.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/poll.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include <linux/stat.h>

#include "comm_knl_api.h"
#include "mctp_usr_api.h"
#include "log_api.h"
#include "mctp_int.h"
#include "mctp_hw.h"
#include "mctp_reg_ctrl.h"
#include "mctp_config.h"
#include "mctp_core.h"
#include "dfx_module_api.h"
#include "mctp_priv.h"

static inline u32 mctp_get_queue_count(u32 head, u32 tail, u32 size)
{
    return (tail + size - head) % size;
}

static u32 get_mctp_unit_mod(u32 unit_size)
{
    switch (unit_size) {
        case MCTP_UNIT_SIZE_MIN:
            return BYTES128;
        case MCTP_UNIT_SIZE_MID:
            return BYTES256;
        case MCTP_UNIT_SIZE_MAX:
            return BYTES512;
        default:
            return BYTES128;
    }
}

static bool is_queue_idle(void __iomem *base_addr, u32 queue_id, u8 operation)
{
    unsigned long timeout = jiffies + msecs_to_jiffies(100); /* 100ms */
    u8 flag;

    while (time_before(jiffies, timeout)) {
        /* operation=1 means TX side, operation=0 means RX side */
        if (operation) {
            flag = get_dfx_tx_queue_sta(base_addr, queue_id) & TX_QUEUE_IDLE;
        } else {
            flag = get_dfx_rx_queue_sta(base_addr, queue_id) & RX_QUEUE_IDLE;
        }
        if (flag) {
            return true;
        }
    }

    return false;
}

static s32 mctp_tx_reg_reset(void __iomem *base_addr, u32 queue_id, mctp_queue_info_s *queue, bool is_reinit)
{
    unsigned long tx_flags = 0;

    set_mctp_tx_reset(base_addr, queue_id, 1);
    if (is_reinit && !is_queue_idle(base_addr, queue_id, 1)) {
        LOG(LOG_ERROR, "mctp tx reset wait timeout");
        return -ETIMEDOUT;
    }
    spin_lock_irqsave(&queue->tx_reglock, tx_flags);
    set_mctp_tx_queue_tail(base_addr, queue_id, 0);
    spin_unlock_irqrestore(&queue->tx_reglock, tx_flags);
    set_mctp_tx_reset(base_addr, queue_id, 0);
    set_tx_abort_quit(base_addr, queue_id, 1);
    set_tx_abort_quit(base_addr, queue_id, 0);

    return 0;
}

static s32 mctp_rx_reg_reset(void __iomem *base_addr, u32 queue_id, mctp_queue_info_s *queue, bool is_reinit)
{
    unsigned long rx_flags = 0;

    set_mctp_rx_reset(base_addr, queue_id, 1);
    if (is_reinit && !is_queue_idle(base_addr, queue_id, 0)) {
        LOG(LOG_ERROR, "mctp rx reset wait timeout");
        return -ETIMEDOUT;
    }
    spin_lock_irqsave(&queue->rx_reglock, rx_flags);
    set_mctp_rx_queue_head(base_addr, queue_id, 0);
    spin_unlock_irqrestore(&queue->rx_reglock, rx_flags);
    set_mctp_rx_reset(base_addr, queue_id, 0);

    return 0;
}

static s32 mctp_queue_tx_init(void __iomem *base_addr, mctp_queue_info_s *queue, bool is_reinit)
{
    u64 tx_addr = queue->tx_q_base;
    u32 reg;
    s32 ret;

    ret = mctp_tx_reg_reset(base_addr, 0, queue, is_reinit);
    if (ret) {
        return ret;
    }

    reg = (u32)(tx_addr & 0xFFFFFFFF);
    set_mctp_tx_base_addr_low(base_addr, 0, reg);
    reg = (u32)((tx_addr >> HIGH_ADDRESS_OFFSET) & 0xFFFFFFFF);
    set_mctp_tx_base_addr_high(base_addr, 0, reg);
    set_mctp_tx_queue_depth(base_addr, 0, queue->queue_depth);

    return 0;
}

static s32 mctp_queue_rx_init(void __iomem *base_addr, mctp_queue_info_s *queue, bool is_reinit)
{
    u64 rx_addr = queue->rx_q_base;
    u32 reg, full_th;
    s32 ret;

    ret = mctp_rx_reg_reset(base_addr, 0, queue, is_reinit);
    if (ret) {
        return ret;
    }

    reg = (u32)(rx_addr & 0xFFFFFFFF);
    set_mctp_rx_base_addr_low(base_addr, 0, reg);
    reg = (u32)((rx_addr >> HIGH_ADDRESS_OFFSET) & 0xFFFFFFFF);
    set_mctp_rx_base_addr_high(base_addr, 0, reg);
    full_th = DIV_ROUND_UP(MCTP_MAX_PACKET_SIZE, queue->unit_size);
    set_mctp_rx_afull_threshold(base_addr, 0, full_th);
    set_mctp_rx_queue_depth(base_addr, 0, queue->queue_depth);

    return 0;
}

/* mctp的queue相关信息初始化 */
static s32 init_mctp_queue_info(mctp_device_s *mctp_dev)
{
    mctp_queue_info_s *queue;

    queue = &mctp_dev->priv.queue;
    /* 每个MCTP的保留内存为64KB,TX和RX各使用32K */
    if (mctp_dev->id == 0) {
        queue->rx_q_base = MCTP_RSV_BASE_ADDR0;
        queue->mode = get_mctp0_mode();
    } else {
        queue->rx_q_base = MCTP_RSV_BASE_ADDR1;
        queue->mode = get_mctp1_mode();
    }
    queue->rx_vir_base = devm_ioremap(mctp_dev->dev, queue->rx_q_base, MCTP_QUEUE_SIZE);
    if (!queue->rx_vir_base) {
        LOG(LOG_ERROR, "mctp rx_vir_base devm_ioremap fail!");
        return -EFAULT;
    }
    queue->tx_q_base = queue->rx_q_base + MCTP_QUEUE_SIZE;
    queue->tx_vir_base = devm_ioremap(mctp_dev->dev, queue->tx_q_base, MCTP_QUEUE_SIZE);
    if (!queue->tx_vir_base) {
        LOG(LOG_ERROR, "mctp tx_vir_base devm_ioremap fail!");
        return -EFAULT;
    }
    spin_lock_init(&queue->rx_reglock);
    spin_lock_init(&queue->tx_reglock);
    queue->unit_size = MCTP_UNIT_SIZE_MIN;
    queue->queue_depth = MCTP_QUEUE_SIZE / MCTP_UNIT_SIZE_MIN;
    queue->write_pending = 0;
    init_waitqueue_head(&queue->wwait_queue);
    queue->cout_in = 0;
    queue->cout_out = 0;
    queue->cout_drop = 0;
    queue->error_info.packets_tx_len_err_drop = 0;
    queue->error_info.packets_alloc_buff_fail_drop = 0;
    queue->error_info.packets_rx_tlp_err_drop = 0;
    queue->error_info.packets_rx_buff_full_drop = 0;
    queue->error_info.packets_tx_axi_err = 0;
    queue->error_info.packets_rx_axi_err = 0;
    queue->error_info.packets_tx_head_error = 0;

    return 0;
}

/* 硬件寄存器初始化 */
static s32 init_mctp_reg(void *dev, bool is_reinit)
{
    mctp_device_s *mctp_dev = dev;
    unsigned long rx_flags = 0;
    unsigned long flags = 0;
    mctp_queue_info_s *queue;
    void __iomem *base_addr;
    s32 ret = 0;

    queue = &mctp_dev->priv.queue;
    base_addr = mctp_dev->priv.base_addr;

    ret = down_interruptible(&mctp_dev->reg_init_sem);
    if (ret) {
        LOG(LOG_ERROR, "init_mctp_reg down_interruptible fail!! error code: %d", ret);
        return -EIO;
    }
    set_mctp_queue_work_mode(base_addr, 0, queue->mode);
    set_mctp_queue_ep_mapping(base_addr, 0, 0);
    set_mctp_queue_msg_type(base_addr, 0, MCTP_MSG);
    set_mctp_queue_unit(base_addr, 0, get_mctp_unit_mod(queue->unit_size));
    set_int_type_ctrl(base_addr, 0, 0);
    set_int_mode_sel(base_addr, 0, 0);
    set_mctp_intrpt_mapping(base_addr, 0, MCTP_DEFAULT_INT_MAPPING);

    spin_lock_irqsave(&mctp_dev->reglock, flags);
    spin_lock_irqsave(&queue->rx_reglock, rx_flags);
    set_mctp_intrpt_msk(base_addr, 0, 0);
    spin_unlock_irqrestore(&queue->rx_reglock, rx_flags);
    clean_mctp_intrpt_source(base_addr, 0, MCTP_DEFAULT_INT_MSK);
    clean_mctp_intrpt_set(base_addr, 0, 0);
    spin_unlock_irqrestore(&mctp_dev->reglock, flags);

    if (mctp_queue_rx_init(base_addr, queue, is_reinit)) {
        ret = -EINVAL;
        goto exit;
    }
    if (mctp_queue_tx_init(base_addr, queue, is_reinit)) {
        ret = -EINVAL;
        goto exit;
    }
    set_dfx_mctp_err_pkt_cnt(base_addr, 0);
    set_dfx_tx_all_pkt_cnt(base_addr, 0);
    set_dfx_rx_all_pkt_cnt(base_addr, 0);
    set_dfx_tx_pkt_num(base_addr, 0, 0);
    set_dfx_rx_pkt_num(base_addr, 0, 0);

    set_mctp_tx_en(base_addr, 0, 0x1);
    set_mctp_rx_en(base_addr, 0, 0x1);
    LOG(LOG_PRINT, "mctp queue init_mctp_reg success!");

exit:
    up(&mctp_dev->reg_init_sem);
    return ret;
}

static s32 mctp_write_complete(mctp_queue_info_s *queue)
{
    return !queue->write_pending;
}

static s32 check_tx_queue_status(mctp_device_s *mctp_dev, mctp_queue_info_s *queue,
                                 u32 *head, u32 *tail, unsigned long *flags)
{
    u32 unsend_cnt;
    spin_lock_irqsave(&queue->tx_reglock, *flags);
    get_mctp_tx_queue_head(mctp_dev->priv.base_addr, 0, head);
    get_mctp_tx_queue_tail(mctp_dev->priv.base_addr, 0, tail);

    unsend_cnt = mctp_get_queue_count(*head, *tail, queue->queue_depth);
    if (*head >= queue->queue_depth || *tail >= queue->queue_depth ||
        unsend_cnt == (queue->queue_depth - 1)) {
        LOG(LOG_ERROR, "mctp tx queue full or head/tail error: %u/%u", *head, *tail);
        spin_unlock_irqrestore(&queue->tx_reglock, *flags);
        return -ENOMEM;
    }
    return 0;
}

static s32 copy_data_to_tx_queue(mctp_queue_info_s *queue, u8 *write_buf, u32 data_len,
                                 u32 tail, unsigned long flags)
{
    u8 __iomem *tx_addr = queue->tx_vir_base + tail * queue->unit_size;
    u32 tx_left_len = queue->unit_size * (queue->queue_depth - tail);

    if (data_len > tx_left_len) {
        /* 跨队列边界，分两次写入 */
        if (memcpy_s(tx_addr, MCTP_MAX_PACKET_SIZE, write_buf, tx_left_len)) {
            LOG(LOG_ERROR, "mctp tx queue first memcpy fail");
            spin_unlock_irqrestore(&queue->tx_reglock, flags);
            return -EFAULT;
        }
        
        tx_addr = queue->tx_vir_base;
        if (memcpy_s(tx_addr, MCTP_MAX_PACKET_SIZE, write_buf + tx_left_len,
                     data_len - tx_left_len)) {
            LOG(LOG_ERROR, "mctp tx queue second memcpy fail");
            spin_unlock_irqrestore(&queue->tx_reglock, flags);
            return -EFAULT;
        }
    } else {
        /* 无需跨边界，一次写入 */
        if (memcpy_s(tx_addr, MCTP_MAX_PACKET_SIZE, write_buf, data_len)) {
            LOG(LOG_ERROR, "mctp tx queue memcpy fail");
            spin_unlock_irqrestore(&queue->tx_reglock, flags);
            return -EFAULT;
        }
    }
    return 0;
}

static void update_tx_queue_tail(mctp_device_s *mctp_dev, mctp_queue_info_s *queue,
                                 u32 *tail, u32 data_len)
{
    u32 add_cnt = DIV_ROUND_UP(data_len, queue->unit_size);
    *tail = (*tail + add_cnt) % queue->queue_depth;
    
    queue->write_pending = 1;
    set_mctp_tx_queue_tail(mctp_dev->priv.base_addr, 0, *tail);
}

static s32 wait_for_tx_completion(mctp_queue_info_s *queue)
{
    s64 wait_st = wait_event_interruptible_timeout(
        queue->wwait_queue,
        mctp_write_complete(queue),
        (long)msecs_to_jiffies(MCTP_TX_TIMEOUT)
    );
    if (wait_st < 0) {
        LOG(LOG_ERROR, "mctp send wait err, wait_st=%lld", wait_st);
        return -EINTR;
    }
    
    if (!wait_st) {
        LOG(LOG_ERROR, "mctp send wait timeout");
        return -ETIMEDOUT;
    }
    
    return 0;
}

static s32 mctp_send_liner(void *dev, u8 *write_buf, u32 data_len)
{
    mctp_device_s *mctp_dev = dev;
    mctp_queue_info_s *queue = &mctp_dev->priv.queue;
    unsigned long flags = 0;
    u32 head, tail;
    s32 ret;

    /* 1. 检查队列状态 */
    ret = check_tx_queue_status(mctp_dev, queue, &head, &tail, &flags);
    if (ret != 0) {
        return ret;
    }

    /* 2. 将数据复制到发送队列 */
    ret = copy_data_to_tx_queue(queue, write_buf, data_len, tail, flags);
    if (ret != 0) {
        return ret;
    }

    /* 3. 更新队列尾指针 */
    update_tx_queue_tail(mctp_dev, queue, &tail, data_len);
    spin_unlock_irqrestore(&queue->tx_reglock, flags);

    /* 4. 统计发送计数 */
    queue->cout_out++;

    /* 5. 等待发送完成 */
    return wait_for_tx_completion(queue);
}

static bool is_bus_id_invalid(mctp_device_s *mctp_dev)
{
    u32 val;

    val = readl(mctp_dev->priv.pcie_core_addr + PCIE_CORE_MODE_SEL_OFF);
    if (val & BIT(0)) { /* BIT0: 0-PCIE EP, 1-PCIE-RC 作为RC时bus id可能为0 */
        return false;
    }

    val = readl(mctp_dev->priv.pcie_tl_addr + PCIE_TL_CFGSPACE_BDF_OFF);
    if (val & 0xFF) { /* 0xFF: 低8bit为bus id */
        return false;
    }

    if (mctp_dev->priv.queue.invalid_bus_id_cnt < MAX_PRINT_INVALID_BUS_ID_CNT) {
        LOG(LOG_ERROR, "bus id(0x%x) is invalid, cnt = %u.", val, mctp_dev->priv.queue.invalid_bus_id_cnt);
    }
    mctp_dev->priv.queue.invalid_bus_id_cnt++;

    return true;
}

ssize_t mctp_send(struct file *filp, const char __user *buf, size_t len, loff_t *arg)
{
    mctp_device_s *mctp_dev = filp->private_data;
    u8 w_buf[MCTP_MAX_PACKET_SIZE] = {0};
    mctp_hisi_header_s *tx_head = (mctp_hisi_header_s *)w_buf;
    ssize_t ret;

    if (!mctp_dev || !buf) {
        LOG(LOG_ERROR, "mctp_send Input parameter error: !mctp_dev %d, !buf %d", !mctp_dev, !buf);
        return -EINVAL;
    }

    if (is_bus_id_invalid(mctp_dev)) {
        return -EAGAIN;
    }

    /*  保证只有1个进程在写 */
    if (down_interruptible(&mctp_dev->msg_send_sem)) {
        LOG(LOG_ERROR, "down_interruptible fail!!");
        return -EIO;
    }

    if (len < MCTP_MIN_PACKET_SIZE || len > MCTP_MAX_PACKET_SIZE) {
        LOG(LOG_ERROR, "tx size %d is invalid", (int)len);
        up(&mctp_dev->msg_send_sem);
        return -EINVAL;
    }

    if (copy_from_user(w_buf, buf, len)) {
        LOG(LOG_ERROR, "mctp_send Copy user_file fail!");
        up(&mctp_dev->msg_send_sem);
        return -EFAULT;
    }

    if (tx_head->ph.vdm_code != MCTP_PH_VDMCODE ||
        tx_head->ph.vendor != MCTP_PH_VENDERID ||
        tx_head->ph.msg_code != MCTP_PH_MSGCODE) {
        LOG(LOG_ERROR, "Unsupported message type! vdm_code=0x%x, vendor=0x%x, msg_code=0x%x",
            tx_head->ph.vdm_code, tx_head->ph.vendor, tx_head->ph.msg_code);
        up(&mctp_dev->msg_send_sem);
        return -EFAULT;
    }

    ret = mctp_send_liner(mctp_dev, w_buf, len);
    if (ret) {
        up(&mctp_dev->msg_send_sem);
        return ret;
    }
    up(&mctp_dev->msg_send_sem);

    return (ssize_t)len;
}

ssize_t mctp_receive(struct file *filp, char __user *buf, size_t len, loff_t *arg)
{
    mctp_device_s *mctp_dev = filp->private_data;
    u8 queue_data[MCTP_MAX_PACKET_SIZE] = {0};
    mctp_msgtype_table_s *msgtype_table = NULL;
    mctp_msgtype_table_s *tmp_node = NULL;
    unsigned long flags = 0;
    ssize_t ret_pop;
    u32 data_queue_id = 0;

    if (!mctp_dev || !buf) {
        LOG(LOG_ERROR, "mctp_receive failed, input parameter error: !mctp_dev %d, !buf %d", !mctp_dev, !buf);
        return -EINVAL;
    }

    if (len != MCTP_MAX_PACKET_SIZE) {
        LOG(LOG_ERROR, "buf len(%u) is invalid, it should be %u", len, MCTP_MAX_PACKET_SIZE);
        return -EINVAL;
    }

    for (;;) {
        /* 匹配PID，找到表项里面对应进程读的pid信息，取出entry */
        spin_lock_irqsave(&mctp_dev->config_info.lock, flags);
        list_for_each_entry_safe(msgtype_table, tmp_node, &mctp_dev->config_info.config_list, msg_type_list)
        {
            if (msgtype_table->pid == current->tgid) {
                data_queue_id = msgtype_table->count;
                goto found;
            }
        }
        spin_unlock_irqrestore(&mctp_dev->config_info.lock, flags);
        LOG(LOG_ERROR, "Can't find msgtype in table! currentpid(%d)", current->tgid);
        return -EINVAL;
found:
        ret_pop = mctp_intr_rx_queue_pop_user(&mctp_dev->config_info.rx_queue[data_queue_id],
                                              queue_data, sizeof(queue_data));
        spin_unlock_irqrestore(&mctp_dev->config_info.lock, flags);
        if (ret_pop == -EAGAIN) {
            if (!signal_pending(current)) {
                msleep(10);
                continue;
            }
            return -ERESTARTSYS;
        } else if (ret_pop) {
            return -EFAULT;
        }
        if (copy_to_user(buf, queue_data, MCTP_MAX_PACKET_SIZE)) {
            LOG(LOG_ERROR, "mctp rx copy to user failed.");
            return -EFAULT;
        }
        break;
    }

    return (ssize_t)len;
}

static s32 mctp_read_queue_statistics(mctp_device_s *mctp_dev, mctp_statistics_s *pstats)
{
    mctp_queue_info_s *queue;

    if (!mctp_dev || !pstats) {
        LOG(LOG_ERROR, "mctp_read_queue_statistics input parameter error: !mctp_dev %d, !pstats %d",
            !mctp_dev, !pstats);
        return -EINVAL;
    }

    queue = &mctp_dev->priv.queue;
    pstats->packets_in = queue->cout_in;
    pstats->packets_in_drop = queue->cout_drop;
    pstats->packets_out = queue->cout_out;
    pstats->packets_out_reg_all = get_dfx_tx_all_pkt_cnt(mctp_dev->priv.base_addr);
    pstats->packets_out_reg = get_dfx_tx_pkt_num(mctp_dev->priv.base_addr, 0);
    pstats->packets_in_reg_all = get_dfx_rx_all_pkt_cnt(mctp_dev->priv.base_addr);
    pstats->packets_in_reg = get_dfx_rx_pkt_num(mctp_dev->priv.base_addr, 0);
    pstats->packets_err_cnt = get_dfx_mctp_err_pkt_cnt(mctp_dev->priv.base_addr);
    pstats->packets_rx_buff_full_drop_reg = get_pcie_dfx_rbd_ack_cnt2(mctp_dev->priv.pcie_ap_global_addr);

    pstats->error_info.packets_tx_len_err_drop = queue->error_info.packets_tx_len_err_drop;
    pstats->error_info.packets_alloc_buff_fail_drop = queue->error_info.packets_alloc_buff_fail_drop;
    pstats->error_info.packets_rx_tlp_err_drop = queue->error_info.packets_rx_tlp_err_drop;
    pstats->error_info.packets_rx_buff_full_drop = queue->error_info.packets_rx_buff_full_drop;
    pstats->error_info.packets_tx_axi_err = queue->error_info.packets_tx_axi_err;
    pstats->error_info.packets_rx_axi_err = queue->error_info.packets_rx_axi_err;
    pstats->error_info.packets_tx_head_error = queue->error_info.packets_tx_head_error;
    
    return 0;
}

static void mctp_dfx_print(mctp_statistics_s *stats, mctp_queue_info_s *queue)
{
    MCTP_DUMP_MSG(" recv packets: 0x%08llx\n send packets: 0x%08llx\n",
                  stats->packets_in, stats->packets_out);
    MCTP_DUMP_MSG(" all send packets(reg): 0x%08llx\n success send packets(reg): 0x%08llx\n",
                  stats->packets_out_reg_all, stats->packets_out_reg);
    MCTP_DUMP_MSG(" all recv packets(reg): 0x%08llx\n success recv packets(reg): 0x%08llx\n",
                  stats->packets_in_reg_all, stats->packets_in_reg);
    MCTP_DUMP_MSG(" drop for rx buff full(reg): 0x%08llx", stats->packets_rx_buff_full_drop_reg);
    MCTP_DUMP_MSG(" drop for error(reg): 0x%08llx\n drop for head error: 0x%08llx\n",
                  stats->packets_err_cnt, stats->error_info.packets_tx_head_error);
    MCTP_DUMP_MSG(" drop for rx axi error: 0x%08llx\n drop for tx axi error: 0x%08llx\n",
                  stats->error_info.packets_rx_axi_err, stats->error_info.packets_tx_axi_err);
    MCTP_DUMP_MSG(" drop for rx buff full: 0x%08llx\n drop for rx tlp error: 0x%08llx\n",
                  stats->error_info.packets_rx_buff_full_drop, stats->error_info.packets_rx_tlp_err_drop);
    MCTP_DUMP_MSG(" drop for alloc buff fail: 0x%08llx\n drop for tx len error: 0x%08llx\n",
                  stats->error_info.packets_alloc_buff_fail_drop, stats->error_info.packets_tx_len_err_drop);
    MCTP_DUMP_MSG(" drop invalid bus id packet fail: 0x%08llx\n", queue->invalid_bus_id_cnt);
}

static void mctp_dfx_dump(void *arg)
{
    mctp_device_s *mctp_dev = (mctp_device_s *)arg;
    mctp_statistics_s stats = {0};
    s32 ret;

    if (!mctp_dev) {
        MCTP_DUMP_MSG("mctp_dev is null\n");
        return;
    }

    ret = mctp_read_queue_statistics(mctp_dev, &stats);
    if (ret) {
        MCTP_DUMP_MSG("mctp stats read fail!!, no dump.\n");
        return;
    }
    mctp_dfx_print(&stats, &mctp_dev->priv.queue);
}

/* 读取mctp的数据统计情况 */
static s32 mctp_read_statistics(void *dev, unsigned long arg)
{
    mctp_statistics_s pstats_new = {0};
    mctp_device_s *mctp_dev = dev;

    if (!mctp_dev) {
        LOG(LOG_ERROR, "mctp_read_statistics input parameter error.");
        return -EINVAL;
    }

    if (mctp_read_queue_statistics(mctp_dev, &pstats_new)) {
        return -EFAULT;
    }

    if (copy_to_user((void*)(uintptr_t)arg, &pstats_new, sizeof(mctp_statistics_s))) {
        LOG(LOG_ERROR, "Copy file to user fail!!!");
        return -EFAULT;
    }

    return 0;
}

static s32 init_pcie_ap_global(mctp_device_s *mctp_dev)
{
    if (mctp_dev->id == 0) {
        mctp_dev->priv.pcie_tl_addr = devm_ioremap(mctp_dev->dev, PCIE_TL_REG_ADDR0, PCIE_TL_REG_SIZE);
        mctp_dev->priv.pcie_core_addr = devm_ioremap(mctp_dev->dev, PCIE_CORE_REG_ADDR0, PCIE_CORE_REG_SIZE);
        mctp_dev->priv.pcie_ap_global_addr = devm_ioremap(mctp_dev->dev, PCIE_AP_GLOBAL_ADDR0, PCIE_AP_GLOBAL_SIZE);
    } else if (mctp_dev->id == 1) {
        mctp_dev->priv.pcie_tl_addr = devm_ioremap(mctp_dev->dev, PCIE_TL_REG_ADDR1, PCIE_TL_REG_SIZE);
        mctp_dev->priv.pcie_core_addr = devm_ioremap(mctp_dev->dev, PCIE_CORE_REG_ADDR1, PCIE_CORE_REG_SIZE);
        mctp_dev->priv.pcie_ap_global_addr = devm_ioremap(mctp_dev->dev, PCIE_AP_GLOBAL_ADDR1, PCIE_AP_GLOBAL_SIZE);
    } else {
        LOG(LOG_ERROR, "mctp id is invalid! %u", mctp_dev->id);
        return -EINVAL;
    }
    if (!mctp_dev->priv.pcie_ap_global_addr || !mctp_dev->priv.pcie_tl_addr || !mctp_dev->priv.pcie_core_addr) {
        LOG(LOG_ERROR, "pcie_ap_global_addr/pcie_tl_addr/pcie_core_addr devm_ioremap fail!");
        return -EFAULT;
    }

    return 0;
}

static s32 init_mctp_priv(void *dev)
{
    mctp_device_s *mctp_dev = dev;
    s32 ret;

    /* mctp queue的硬件初始化 */
    ret = init_mctp_queue_info(mctp_dev);
    if (ret) {
        return ret;
    }
    ret = init_mctp_reg(mctp_dev, false);
    if (ret) {
        return ret;
    }

    /* 映射PCIE_AP_GLOBAL寄存器基地址，用于读取MCTP由于FIFO满溢出的统计寄存器数据 */
    ret = init_pcie_ap_global(mctp_dev);
    if (ret) {
        return ret;
    }

    /* 中断信息初始化 */
    init_mctp_interrupt(mctp_dev);
    
    return 0;
}

static s32 mctp_ops_set(mctp_priv_s *mctp_priv)
{
    if (!mctp_priv) {
        LOG(LOG_ERROR, "mctp_ops_set input parameter error");
        return -EINVAL;
    }

    mctp_priv->ops.reinit = init_mctp_reg;
    mctp_priv->ops.read_statistics = mctp_read_statistics;

    return 0;
}

s32 init_mctp_dev(void *dev)
{
    mctp_device_s *mctp_dev = dev;
    s32 ret;

    if (!mctp_dev) {
        LOG(LOG_ERROR, "mctp_default_init input parameter error");
        return -EINVAL;
    }

    /* 信号量初始化 */
    init_mutex(&mctp_dev->msg_send_sem);
    init_mutex(&mctp_dev->reg_init_sem);
    spin_lock_init(&mctp_dev->reglock);

    /* 私有变量初始化 */
    ret = init_mctp_priv(mctp_dev);
    if (ret) {
        return ret;
    }

    /* 私有函数挂载，probe执行 */
    ret = mctp_ops_set(&mctp_dev->priv);
    if (ret) {
        return ret;
    }

    /* config信息初始化 */
    ret = init_mctp_config(&mctp_dev->config_info);
    if (ret) {
        return ret;
    }

    if (dfx_dump_register(mctp_dev->id ? "mctp1" : "mctp0",
                          mctp_dev->id ? DFX_DUMP_IDX_MCTP1 : DFX_DUMP_IDX_MCTP0, mctp_dfx_dump, mctp_dev)) {
        LOG(LOG_ERROR, "mctp[%u] dump register fail", mctp_dev->id);
        return -EFAULT;
    }

    return 0;
}

void mctp_dump_unregister(void *dev)
{
    mctp_device_s *mctp_dev = dev;

    dfx_dump_unregister(mctp_dev->id ? DFX_DUMP_IDX_MCTP1 : DFX_DUMP_IDX_MCTP0);
}