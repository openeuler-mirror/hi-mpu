// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "log_api.h"
#include "can_drv_core.h"
#include "can_drv_fault_mgr.h"
#include "can_drv_interrupt.h"

#define PROT_ERR_TYPE        2
#define PROT_ERR_LOCATION    3

#define MAX_WEIGHT          64
#define CAN_ERR_STAT        1
#define CAN_TX_ERR          6
#define CAN_RX_ERR          7

#define DELAY2_MS  (2 * 1000 * 1000)
#define DELAY5_MS  (5 * 1000 * 1000)

#define RESTART_ADVANCE_MS 11

void mttcan_clear_all_interrupt_flags(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    /* flags of register ir and ttir are cleared by writing '1' */
    mttcan_write_reg(&priv->addr, REG_IR, REG_IR_MASK);
    mttcan_write_reg(&priv->addr, REG_TTIR, REG_TTIR_MASK);

    return;
}

static void mttcan_ack_interrputs(const struct net_device *ndev, u32 ack)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);

    mttcan_write_reg(&priv->addr, REG_IR, ack);
    mb();

    return;
}

s32 mttcan_enable_interrupts(const struct net_device *ndev, u32 intr_sel)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 ie = mttcan_read_reg(&priv->addr, REG_IE);
    u32 ile = mttcan_read_reg(&priv->addr, REG_ILE);
    u32 txie;

    ie |= INT_ENABLE;
    ile |= intr_sel;
    /* enable tx interrupt */
    txie = GEN_MASK(priv->elmt_param[ELMT_TXB].num - 1, 0);
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TXBTIE, txie) != 0) {
        LOG(LOG_ERROR, "write REG_TXBTIE failed.");
        return -EFAULT;
    }
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TXBCIE, txie) != 0) {
        LOG(LOG_ERROR, "write REG_TXBCIE failed.");
        return -EFAULT;
    }

    /* enable interrupt */
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_IE, ie) != 0) {
        LOG(LOG_ERROR, "enable interrupt failed.");
        return -EFAULT;
    }

    /* enable interrupt line */
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_ILE, ile) != 0) {
        LOG(LOG_ERROR, "enable interrupt line failed.");
        return -EFAULT;
    }

    return 0;
}

void mttcan_disable_interrupts(const struct net_device *ndev, u32 intr_sel)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 ie = mttcan_read_reg(&priv->addr, REG_IE);
    u32 ile = mttcan_read_reg(&priv->addr, REG_ILE);
    ie &= ~INT_ENABLE;
    ile &= ~intr_sel;

    /* disable interrupt line */
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_ILE, ile) != 0) {
        LOG(LOG_WARN, "disable interrupt line failed.");
    }

    /* disable interrupt */
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_IE, ie) != 0) {
        LOG(LOG_WARN, "disable interrupt failed.");
    }

    return;
}

static void mttcan_busoff_report_fault(struct mttcan_priv *priv, enum event_direct event)
{
    switch (event) {
        case EVENT_DIRECT_ASSERT:
            if (!priv->busoff_warning && (priv->busoff_counter >= priv->busoff_cfg_param.busoff_report_threshold)) {
                priv->busoff_warning = true;
            }
            break;
        case EVENT_DIRECT_DEASSERT:
            if (priv->busoff_warning) {
                priv->busoff_warning = false;
            }
            break;
        default:
            LOG(LOG_ERROR, "mttcan busoff report fault failed, event_direct is %d.", event);
            break;
    }

    return;
}

static void mttcan_set_restart_delay(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    s32 restart_ts;

    if (priv->busoff_counter < priv->busoff_cfg_param.busoff_quick_times) {
        priv->busoff_restart_ms = (s32)(priv->busoff_cfg_param.busoff_quick);
        restart_ts = (s32)(priv->busoff_cfg_param.busoff_quick) - RESTART_ADVANCE_MS;
    } else {
        priv->busoff_restart_ms = (s32)(priv->busoff_cfg_param.busoff_slow);
        restart_ts = (s32)(priv->busoff_cfg_param.busoff_slow) - RESTART_ADVANCE_MS;
    }

    if (restart_ts <= 0) {
        restart_ts = 1;
    }
    priv->can.restart_ms = restart_ts;
    priv->busoff_counter++;

    return;
}

static void mttcan_change_state_to_bus_off(struct net_device *ndev, struct can_frame *cf)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    if (netif_carrier_ok(ndev)) {
        netif_stop_queue(ndev);
        priv->can.can_stats.bus_off++;
        mttcan_disable_interrupts(ndev, INT_LINE_ALL);
        cf->can_id |= CAN_ERR_BUSOFF;
        mttcan_set_restart_delay(ndev);
        can_bus_off(ndev);
        priv->busoff_ts = ktime_to_ns(ktime_get_real());
    } else {
        LOG(LOG_INFO, "%s is in busoff, no need to repeat processing", ndev->name);
    }

    return;
}

static void mttcan_change_state_to_other(struct net_device *ndev, struct can_frame *cf)
{
    u32 ecr;
    struct can_berr_counter bec;
    struct mttcan_priv *priv = netdev_priv(ndev);

    ecr = mttcan_read_reg(&priv->addr, REG_ECR); /* Error Counter Register */
    bec.rxerr = (ecr & ECR_REC_MASK) >> ECR_REC_SHIFT;
    bec.txerr = (ecr & ECR_TEC_MASK) >> ECR_TEC_SHIFT;
    if (priv->can.state == CAN_STATE_ERROR_PASSIVE) {
        priv->can.can_stats.error_passive++;
        /* Receive Error Passive */
        if (ecr & ECR_RP_BIT) {
            cf->data[CAN_ERR_STAT] |= CAN_ERR_CRTL_RX_PASSIVE;
        }

        if (bec.txerr > CAN_ERR_PASSIVE_CNT) {
            cf->data[CAN_ERR_STAT] |= CAN_ERR_CRTL_TX_PASSIVE;
        }
    } else {
        priv->can.can_stats.error_warning++;
        cf->data[CAN_ERR_STAT] = (bec.txerr > bec.rxerr) ? CAN_ERR_CRTL_TX_WARNING : CAN_ERR_CRTL_RX_WARNING;
    }

    cf->can_id |= CAN_ERR_CRTL;
    cf->data[CAN_TX_ERR] = bec.txerr;
    cf->data[CAN_RX_ERR] = bec.rxerr;

    return;
}

static void mttcan_change_state(struct net_device *ndev, enum can_state new_error_type)
{
    struct sk_buff *skb = NULL;
    struct can_frame *cf = NULL;
    struct mttcan_priv *priv = netdev_priv(ndev);
    struct net_device_stats *ndev_stats = &ndev->stats;
    u32 ret;

    if (unlikely(new_error_type == priv->can.state)) {
        return;
    }

    skb = alloc_can_err_skb(ndev, &cf);
    if (unlikely(skb == NULL)) {
        LOG(LOG_ERROR, "%s: failed to alloc can skb of state change.", ndev->name);
        return;
    }

    priv->can.state = new_error_type;
    if (new_error_type == CAN_STATE_BUS_OFF) {
        mttcan_change_state_to_bus_off(ndev, cf);
    } else {
        mttcan_change_state_to_other(ndev, cf);
    }

    ndev_stats->rx_bytes += CAN_ERR_DLC;
    ndev_stats->rx_packets++;
    ret = kfifo_put(&priv->tx_skb_kfifo, (const struct sk_buff *)skb);
    if (ret == 0) {
        priv->status_cnt.tx_kfifo_full_cnt++;
        kfree_skb(skb);
    }

    return;
}

static void mttcan_handle_state_error(struct net_device *ndev, u32 irq, u32 protocol_status)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 psr = protocol_status;

    if (irq & IR_EW_BIT) {
        if (psr & PSR_EW_BIT) {
            mttcan_change_state(ndev, CAN_STATE_ERROR_WARNING);
        } else {
            priv->can.state = CAN_STATE_ERROR_ACTIVE;
        }
    }

    if (irq & IR_EP_BIT) {
        if (psr & PSR_EP_BIT) {
            mttcan_change_state(ndev, CAN_STATE_ERROR_PASSIVE);
        } else if (psr & PSR_EW_BIT) {
            mttcan_change_state(ndev, CAN_STATE_ERROR_WARNING);
        } else {
            priv->can.state = CAN_STATE_ERROR_ACTIVE;
        }
    }

    if ((irq & IR_BO_BIT) && (psr & PSR_BO_BIT)) {
        mttcan_change_state(ndev, CAN_STATE_BUS_OFF);
        mttcan_busoff_report_fault(priv, EVENT_DIRECT_ASSERT);
    }

    return;
}

static struct can_frame *mttcan_alloc_err_can_frame(struct net_device *ndev, u32 irq, u32 protocol_status,
    struct sk_buff **skb, u32 *err_type)
{
    struct can_frame *cf = NULL;

    if (irq & IR_PEA_BIT) {
        *err_type = (protocol_status & PSR_LEC_MASK) >> PSR_LEC_SHIFT;
    } else if (irq & IR_PED_BIT) {
        *err_type = (protocol_status & PSR_DLEC_MASK) >> PSR_DLEC_SHIFT;
    }

    if ((*err_type == LEC_TYPE_NO_ERROR) || (*err_type == LEC_TYPE_NO_CHANGE)) {
        LOG(LOG_ERROR, "%s: No bus error occurred.", ndev->name);
        return NULL;
    }

    *skb = alloc_can_err_skb(ndev, &cf);
    if (unlikely(*skb == NULL)) {
        LOG(LOG_ERROR, "%s: alloc_can_err_skb failed.", ndev->name);
        return NULL;
    }

    /* error class (mask) in can_id */
    cf->can_id |= CAN_ERR_PROT | CAN_ERR_BUSERROR;

    /* error in CAN protocol (type) / data[2] */
    cf->data[PROT_ERR_TYPE] = CAN_ERR_PROT_UNSPEC;

    /* error in CAN protocol (location) / data[3] */
    cf->data[PROT_ERR_LOCATION] = CAN_ERR_PROT_LOC_UNSPEC;

    return cf;
}

static void mttcan_package_err_frame(u32 err_type, struct can_frame *cf,
    struct mttcan_priv *priv, struct net_device_stats *ndev_stats)
{
    switch (err_type) {
        case LEC_TYPE_STUFF_ERROR:
            cf->data[PROT_ERR_TYPE] |= CAN_ERR_PROT_STUFF;
            priv->status_cnt.lec_type_stuff_err_cnt++;
            ndev_stats->rx_errors++;
            break;
        case LEC_TYPE_FORM_ERROR:
            cf->data[PROT_ERR_TYPE] |= CAN_ERR_PROT_FORM;
            priv->status_cnt.lec_type_form_err_cnt++;
            ndev_stats->rx_errors++;
            break;
        case LEC_TYPE_ACK_ERROR:
            cf->data[PROT_ERR_LOCATION] |= (CAN_ERR_PROT_LOC_ACK | CAN_ERR_PROT_LOC_ACK_DEL);
            priv->status_cnt.lec_type_ack_err_cnt++;
            ndev_stats->tx_errors++;
            break;
        case LEC_TYPE_BIT1_ERROR:
            cf->data[PROT_ERR_TYPE] |= CAN_ERR_PROT_BIT1;
            priv->status_cnt.lec_type_bit1_err_cnt++;
            ndev_stats->tx_errors++;
            break;
        case LEC_TYPE_BIT0_ERROR:
            cf->data[PROT_ERR_TYPE] |= CAN_ERR_PROT_BIT0;
            priv->status_cnt.lec_type_bit0_err_cnt++;
            ndev_stats->tx_errors++;
            break;
        case LEC_TYPE_CRC_ERROR:
            cf->data[PROT_ERR_LOCATION] |= (CAN_ERR_PROT_LOC_CRC_SEQ | CAN_ERR_PROT_LOC_CRC_DEL);
            priv->status_cnt.lec_type_crc_err_cnt++;
            ndev_stats->rx_errors++;
            break;
        default:
            priv->status_cnt.unknow_err_cnt++;
            break;
    }

    return;
}

static void mttcan_report_bus_error(struct net_device *ndev, u32 irq, u32 protocol_status)
{
    u32 err_type = LEC_TYPE_NO_ERROR; /* Last Error Code */
    struct mttcan_priv *priv = netdev_priv(ndev);
    struct net_device_stats *ndev_stats = &ndev->stats;
    struct sk_buff *skb = NULL;
    u32 ret;

    struct can_frame *cf = mttcan_alloc_err_can_frame(ndev, irq, protocol_status, &skb, &err_type);
    if (unlikely(cf == NULL)) {
        LOG(LOG_ERROR, "%s:mttcan_alloc_err_can_frame failed.", ndev->name);
        return;
    }
    mttcan_package_err_frame(err_type, cf, priv, ndev_stats);
    ndev_stats->rx_packets++;
    ndev_stats->rx_bytes += CAN_ERR_DLC;
    priv->can.can_stats.bus_error++;
    ret = kfifo_put(&priv->tx_skb_kfifo, (const struct sk_buff *)skb);
    if (ret == 0) {
        priv->status_cnt.tx_kfifo_full_cnt++;
        kfree_skb(skb);
    }

    return;
}

static void mttcan_handle_fifo_lost(struct net_device *ndev, u32 irq)
{
    struct net_device_stats *ndev_stats = &ndev->stats;
    struct sk_buff *skb = NULL;
    struct can_frame *cf = NULL;
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 ret;

    skb = alloc_can_err_skb(ndev, &cf);
    if (unlikely(skb == NULL)) {
        LOG(LOG_ERROR, "%s:mttcan_handle_fifo_lost failed.", ndev->name);
        return;
    }

    cf->can_id |= CAN_ERR_CRTL;
    cf->data[1] = CAN_ERR_CRTL_RX_OVERFLOW;
    ndev_stats->rx_errors++;
    ndev_stats->rx_over_errors++;

    ret = kfifo_put(&priv->rx_skb_kfifo, (const struct sk_buff *)skb);
    if (ret == 0) {
        priv->status_cnt.rx_kfifo_full_cnt++;
        kfree_skb(skb);
    }

    return;
}

static void mttcan_handle_tx_event_fifo_lost(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    LOG(LOG_ERROR, "%s: tx event fifo lost", ndev->name);
    priv->status_cnt.tx_fifo_lost_err_cnt++;

    return;
}

static void read_rx_msg(struct net_device *ndev, s32 weight, u32 irq)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    s32 packets = 0;

    if (irq & INT_FIFO_LOST) {
        mttcan_handle_fifo_lost(ndev, irq);
        irq |= (IR_RF0N_BIT | IR_RF1N_BIT | IR_DRX_BIT);
        priv->status_cnt.rx_fifo_lost_err_cnt++;
    }

    if (irq & (IR_RF0F_BIT | IR_RF0W_BIT | IR_RF0N_BIT)) {
        packets += mttcan_read_rx_fifo(ndev, 0, weight);
    }

    if (irq & (IR_RF1F_BIT | IR_RF1W_BIT | IR_RF1N_BIT)) {
        packets += mttcan_read_rx_fifo(ndev, 1, weight - packets);
    }

    if (irq & IR_DRX_BIT) {
        packets += mttcan_read_rx_buffer(ndev, weight - packets);
    }
}

static void check_skb_delay(struct sk_buff* skb, struct mttcan_priv *priv)
{
    u32 index;
    s64 ns_delta;

    ns_delta = ktime_to_ns(ktime_get_real()) - ktime_to_ns(skb->tstamp);
    if (DELAY2_MS <= ns_delta && ns_delta < DELAY5_MS) {
        priv->status_cnt.rx_tasklet_delay2ms_cnt++;
    } else if (ns_delta >= DELAY5_MS) {
        priv->status_cnt.rx_tasklet_delay5ms_cnt++;
    }

    index = priv->can_perf_record[CAN_RECV].index;
    if (ns_delta >= priv->can_perf_record[CAN_RECV].latency_threshold) {
        if (index >= PERF_RECORD_SIZE) {
            index = 0;
        }
        priv->can_perf_record[CAN_RECV].data[index].start_time = ktime_to_ns(skb->tstamp);
        priv->can_perf_record[CAN_RECV].data[index].latency = ns_delta;
        index++;
    }
    priv->can_perf_record[CAN_RECV].index = index;

    skb->tstamp = (ktime_t)0;

    return;
}

static void mttcan_insert_recv_frame(struct mttcan_priv *priv, struct sk_buff* skb)
{
    u32 frame_len = (skb->protocol == htons(ETH_P_CAN)) ? sizeof(struct can_frame) : sizeof(struct canfd_frame);
    frame_queue_s *rcvq = priv->rcv_queue;

    spin_lock(&rcvq->lock);
    /* 当队列满时，丢弃旧的数据 */
    if ((rcvq->tail + 1) % rcvq->total == rcvq->head) {
        priv->ndev->stats.rx_dropped++;
        goto leave;
    }

    if (memcpy_s(&rcvq->frames[rcvq->tail], sizeof(struct canfd_frame), skb->data, frame_len) != 0) {
        LOG(LOG_ERROR, "memcpy failed, dstlen: %u, srclen: %u", sizeof(struct canfd_frame), frame_len);
        goto leave;
    }

    rcvq->tail = (rcvq->tail + 1) % rcvq->total;
    priv->status_cnt.rx_pkt_to_rcv_queue++;
    LOG(LOG_INFO, "%s recv queue head: %u, tail: %u, total: %u",
        priv->ndev->name, rcvq->head, rcvq->tail, rcvq->total);

leave:
    spin_unlock(&rcvq->lock);
    kfree_skb(skb);
}

void mttcan_rx_push_skb(unsigned long priv_ptr)
{
    struct sk_buff* skb = NULL;
    struct mttcan_priv *priv;
    priv = (struct mttcan_priv *)(uintptr_t)priv_ptr;

    while (kfifo_get(&priv->rx_skb_kfifo, &skb)) {
        check_skb_delay(skb, priv);
        if (priv->multi_frame) {
            mttcan_insert_recv_frame(priv, skb);
        } else {
            (void)netif_receive_skb(skb);
            priv->status_cnt.rx_pkt_to_netif++;
        }
    }
}

void mttcan_tx_push_skb(unsigned long priv_ptr)
{
    struct sk_buff* skb = NULL;
    struct mttcan_priv *priv;

    priv = (struct mttcan_priv *)(uintptr_t)priv_ptr;
    while (kfifo_get(&priv->tx_skb_kfifo, &skb)) {
        if (priv->multi_frame) {
            kfree_skb(skb);
        } else {
            (void)netif_receive_skb(skb);
        }
    }
}

static void mttcan_handle_rx_isr(s32 irq0, void *dev)
{
    struct net_device *ndev = (struct net_device *)dev;
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 ir;
    u32 irq;

    ir = mttcan_read_reg(&priv->addr, REG_IR);
    irq = ir & INT_RX_BIT;
    mttcan_ack_interrputs(ndev, irq);
    read_rx_msg(ndev, MAX_WEIGHT, irq);

    if (priv->cfg.tasklet_schedule_type == TASKLET_HI_SCHEDULE) {
        tasklet_hi_schedule(&priv->rx_tasklet);
    } else {
        tasklet_schedule(&priv->rx_tasklet);
    }
}

static void mttcan_handle_tx_isr(s32 irq1, void *dev)
{
    u32 ir; /* Interrupt Register */
    u32 psr; /* Protocol Status Register */
    u32 status_ir1;
    struct net_device *ndev = (struct net_device *)dev;
    struct mttcan_priv *priv = netdev_priv(ndev);

    ir = mttcan_read_reg(&priv->addr, REG_IR);
    psr = mttcan_read_reg(&priv->addr, REG_PSR);
    status_ir1 = ir & INT_TX_BIT;
    mttcan_ack_interrputs(ndev, status_ir1);

    if (status_ir1 & INT_ERR_STATUS) {
        mttcan_handle_state_error(ndev, status_ir1, psr);
    }

    if ((status_ir1 & INT_ERR_PROTO) && (priv->can.ctrlmode & CAN_CTRLMODE_BERR_REPORTING)) {
        mttcan_report_bus_error(ndev, status_ir1, psr);
    }

    if (status_ir1 & INT_TX) {
        if (status_ir1 & (IR_TEFW_BIT | IR_TEFN_BIT | IR_TEFL_BIT | IR_TEFF_BIT)) {
            mttcan_tx_event(ndev);
        }

        if (status_ir1 & IR_TC_BIT) {
            priv->busoff_counter = 0;
            mttcan_busoff_report_fault(priv, EVENT_DIRECT_DEASSERT);
            mttcan_tx_complete(ndev);
        }

        if (status_ir1 & IR_TEFL_BIT) {
            mttcan_handle_tx_event_fifo_lost(ndev);
        }
    }

    mttcan_tx_cancel_finish(ndev);
    /* hi schedule or normal schedule */
    if (priv->cfg.tasklet_schedule_type == TASKLET_HI_SCHEDULE) {
        tasklet_hi_schedule(&priv->tx_tasklet);
    } else {
        tasklet_schedule(&priv->tx_tasklet);
    }
    if (netif_queue_stopped(ndev)) {
        if (priv->can.state != CAN_STATE_BUS_OFF) {
            netif_wake_queue(ndev);
        }
    }
}

/* interrupt service routine 1 for lite */
irqreturn_t mttcan_isr_lite(s32 irq, void *dev)
{
    struct net_device *ndev = (struct net_device *)dev;
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 irq_status;

    irq_status = mttcan_read_reg(&priv->addr, REG_IR);
    if ((irq_status & INT_RX_BIT) != 0) {
        mttcan_handle_rx_isr(irq, dev);
    }

    if ((irq_status & INT_TX_BIT) != 0) {
        mttcan_handle_tx_isr(irq, dev);
    }

    LOG(LOG_INFO, "%s irq_status = 0x%x.", ndev->name, irq_status);

    return IRQ_HANDLED;
}
