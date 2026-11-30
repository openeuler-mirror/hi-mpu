// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb module interrupt handle
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/spinlock.h>
#include <linux/slab.h>
#include "comm_knl_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "ipmb_addr_define.h"
#include "hisi_ipmb.h"
#include "hisi_ipmb_interrupt.h"

#define IPMB_LOG_LIMIT_PERIOD_MS        (1 * 60 * 1000)   /* 1min */
#define IPMB_LOG_LIMIT_CNT              20

static s32 ipmb_except_handle(ipmb_mgr_s *p_ipmb_mgr, u32 bus_id, u32 int_status, void __iomem *ipmb_base_addr)
{
    u32 status;

    /* bit3 bit8 */
    if (int_status & SR_STATUS) {
        status = readl(ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
        if ((status & IPMB_CTR_CORE_EN) == 0) {
            /* 与海思对齐，此种异常这样处理ok，否则会持续出现错误中断;海思约束禁止单独dis core */
            p_ipmb_mgr->ipmb_err_info[bus_id].core_dis_cnt++;
            ipmb_core_enable(bus_id);
        }
        return -EFAULT;
    }

    return 0;
}

static void ipmb_irq_send_comp_handler(ipmb_mgr_s *p_ipmb_mgr, u32 bus_id)
{
    p_ipmb_mgr->ipmb_data_buf.w_flag[bus_id] = 1;
    wake_up_interruptible(&p_ipmb_mgr->ipmb_devp.ipmb_w_wait[bus_id]);
    p_ipmb_mgr->send_irq_time = jiffies;
}

static void ipmb_irq_recv_comp_handler(ipmb_mgr_s *p_ipmb_mgr, void __iomem *ipmb_base_addr, u32 bus_id)
{
    pipmb_queue_s p_ipmb_queue = NULL;
    pipmb_msg p_ipmb_msg;
    u32 data_len;

    p_ipmb_queue = &p_ipmb_mgr->ipmb_data_buf.ipmb_msg_queue[bus_id];

    spin_lock(&p_ipmb_mgr->ipmb_devp.ipmb_r_lock[bus_id]);
    data_len = ipmb_get_rx_fifo_len(ipmb_base_addr);
    if (data_len == 0) {
        spin_unlock(&p_ipmb_mgr->ipmb_devp.ipmb_r_lock[bus_id]);
        p_ipmb_mgr->ipmb_err_info[bus_id].recv_num_zero_cnt++;
        return;
    }
    if (p_ipmb_queue->vld == false) {
        spin_unlock(&p_ipmb_mgr->ipmb_devp.ipmb_r_lock[bus_id]);
        p_ipmb_mgr->ipmb_err_info[bus_id].recv_queue_invld_cnt++;
        return;
    }

    p_ipmb_msg = &p_ipmb_queue->ipmb_msg_buf[p_ipmb_queue->head];
    p_ipmb_msg->bus = bus_id;
    p_ipmb_msg->len = (u8)data_len;
    ipmb_fifo_read(ipmb_base_addr, p_ipmb_msg->buf, (u8)data_len);

    p_ipmb_queue->head = (p_ipmb_queue->head + 1) % MAX_IPMB_MSG_NUM;
    if (p_ipmb_queue->head == p_ipmb_queue->tail) {
        p_ipmb_queue->tail = (p_ipmb_queue->tail + 1) % MAX_IPMB_MSG_NUM;
    } else {
        p_ipmb_queue->cnt++;
    }

    spin_unlock(&p_ipmb_mgr->ipmb_devp.ipmb_r_lock[bus_id]);
    wake_up_interruptible(&p_ipmb_mgr->ipmb_check_wait);
    wake_up_interruptible(&p_ipmb_mgr->ipmb_devp.ipmb_r_wait[bus_id]);

    return;
}

static void ipmb_err_sta_collect(ipmb_mgr_s *p_ipmb_mgr, u32 bus_id, u32 int_status)
{
    p_ipmb_mgr->ipmb_err_info[bus_id].intr_time_out_flag_cnt += (int_status & IPMB_TM_FLAG);
    p_ipmb_mgr->ipmb_err_info[bus_id].intr_sda_hi_cnt += (int_status & IPMB_SDA_HI);
    p_ipmb_mgr->ipmb_err_info[bus_id].intr_scl_hi_cnt += (int_status & IPMB_SCL_HI);
    p_ipmb_mgr->ipmb_err_info[bus_id].intr_sda_lo_cnt += (int_status & IPMB_SDA_LO);
    p_ipmb_mgr->ipmb_err_info[bus_id].intr_scl_lo_cnt += (int_status & IPMB_SCL_LO);
    p_ipmb_mgr->ipmb_err_info[bus_id].intr_sto_except_flag_cnt += (int_status & IPMB_STO_EXCEPT);
    p_ipmb_mgr->ipmb_err_info[bus_id].intr_trans_busy_cnt += (int_status & IPMB_TRANS_BUSY);
}

irqreturn_t ipmb_irq_handler(s32 irq, void *dev_id)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    void __iomem *ipmb_base_addr;
    static unsigned long log_jiffies = 0;
    u32 bus_id = *((u32 *)dev_id);
    u32 reg_status;

    if (bus_id >= ipmb_mgr->max_ipmb_bus_num) {
        LOG(LOG_ERROR, "ipmb bus = %u out of range[0,%u]", bus_id, IPMB_MAX_CHANNEL);
        return IRQ_HANDLED;
    }

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    reg_status = readl(ipmb_base_addr + IPMB_SR_OFFSET_ADDR);
    /* 清中断 */
    writel(IPMB_CLR_INTR, ipmb_base_addr + IPMB_CR_OFFSET_ADDR);

    /* 记录中断状态供上层处理(SR: bit3/bit8; MTSR_TEST: bit4) */
    ipmb_mgr->ipmb_data_buf.sr_status[bus_id] = reg_status & SR_STATUS;
    ipmb_mgr->ipmb_data_buf.mtsr_test[bus_id] = readl(ipmb_base_addr + IPMB_MTSR_TEST_OFFSET_ADDR) & MTSR_LOSS;

    /* 接收完成和发送完成不需要打印 */
    if ((reg_status & (~(IPMB_SR_TRANS_FLG | IPMB_SR_RCV_FLG))) != 0) {
        if (time_after(jiffies, log_jiffies)) {
            log_jiffies = jiffies + msecs_to_jiffies(1000);  /* 1000ms打印一次，防止刷屏 */
            LOG(LOG_ERROR, "ipmb bus[%u] err sta 0x%x", bus_id, reg_status);
        }
        ipmb_err_sta_collect(ipmb_mgr, bus_id, reg_status);
    }

    if (ipmb_except_handle(ipmb_mgr, bus_id, reg_status, ipmb_base_addr)) {
        return IRQ_HANDLED;
    }

    /* 发送完成中断标志 */
    if ((reg_status & IPMB_SR_TRANS_FLG) != 0) {
        ipmb_irq_send_comp_handler(ipmb_mgr, bus_id);
    }

    /* 接收完成中断标志 */
    if ((reg_status & IPMB_SR_RCV_FLG) != 0) {
        ipmb_irq_recv_comp_handler(ipmb_mgr, ipmb_base_addr, bus_id);
    }

    return IRQ_HANDLED;
}

void ipmb_dfx_dump(void *arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_err_info_s *err = NULL;
    u32 i;

    LOG(LOG_PRINT, "ipmb dfx dump");
    for (i = 0; i < MAX_IPMB_BUS_NUM; i++) {
        err = &ipmb_mgr->ipmb_err_info[i];
        KBOX_MSG(KBOX_DUMP, "IPMB[%u]-CRD<%llu>|TMO<%llu>|DAH<%llu>|CLH<%llu>|DAL<%llu>|CLL<%llu>|STO<%llu>|BSY<%llu>"\
                 "|RNZ<%llu>|RQI<%llu>\n", i, err->core_dis_cnt, err->intr_time_out_flag_cnt, err->intr_sda_hi_cnt,
                 err->intr_scl_hi_cnt, err->intr_sda_lo_cnt, err->intr_scl_lo_cnt, err->intr_sto_except_flag_cnt,
                 err->intr_trans_busy_cnt, err->recv_num_zero_cnt, err->recv_queue_invld_cnt);
    }
    (void)arg; /* for code check */

    return;
}