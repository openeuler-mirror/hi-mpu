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

#include "can_drv_core.h"

#include <linux/module.h>
#include <linux/clk.h>
#include <linux/of_device.h>
#include <linux/securec.h>
#include <linux/of_gpio.h>
#include <linux/mutex.h>
#include <linux/pinctrl/consumer.h>
#include <linux/sockios.h>

#include "log_api.h"
#include "can_drv_interrupt.h"
#include "can_drv_default_cfg.h"
#include "can_drv_fault_mgr.h"
#include "mttcan_usr_api.h"
#include "can_drv_reg.h"
#include "can_drv_dfx.h"

#ifdef UBMC_FLAGS
#include "dfx_module_api.h"
#endif

#include "can_drv_ioctl.h"

#define DEFAULT_BUSOFF_QUICK       50
#define DEFAULT_BUSOFF_SLOW        1000
#define BUSOFF_QUICK_TIMES         10
#define BUSOFF_REPORT_THRESHOLD    1

#define EXPECTED_RECONVER_MAX_TS 11000

static s32 mttcan_get_dts_info(struct mttcan_config *cfg, struct platform_device *pdev)
{
    struct device_node *dev_node = NULL;
    s32 ret;

    dev_node = pdev->dev.of_node;
    if (dev_node == NULL) {
        LOG(LOG_ERROR, "no device node is found.");
        return -EFAULT;
    }
    ret = of_property_read_u32(dev_node, "mttcan-id", &cfg->mttcan_id);
    if (ret != 0) {
        LOG(LOG_ERROR, "failed to get mttcan-id.");
        return ret;
    }

    if (cfg->mttcan_id >= MAX_CAN_NUN) {
        LOG(LOG_ERROR, "mttcan id(%u) out range [0, %u]", cfg->mttcan_id, MAX_CAN_NUN - 1);
        return -EFAULT;
    }

    ret = snprintf_s(cfg->can_name, sizeof(cfg->can_name), sizeof(cfg->can_name) - 1, "can%u", cfg->mttcan_id);
    if (ret < 0) {
        LOG(LOG_ERROR, "failed to snprintf_s can_name.");
        return ret;
    }

    cfg->irq = platform_get_irq(pdev, 0);
    if (cfg->irq < 0) {
        LOG(LOG_ERROR, "failed to get int1. irq = %d.", cfg->irq);
        return cfg->irq;
    }

    cfg->reg_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!cfg->reg_res) {
        LOG(LOG_ERROR, "failed to get reg-base.");
        return -EFAULT;
    }

    mttcan_dump_dts_info(cfg);

    return 0;
}

static struct net_device *mttcan_alloc_can_device(struct platform_device *pdev, struct mttcan_config *cfg)
{
    struct net_device *ndev = NULL;
    struct mttcan_priv *priv = NULL;
    s32 ret;

    ndev = alloc_candev(sizeof(struct mttcan_priv), cfg->echo_skb_max);
    if (!ndev) {
        LOG(LOG_ERROR, "alloc_candev failed!");
        return NULL;
    }

    priv = netdev_priv(ndev);
    priv->ndev = ndev;
    priv->dev = &pdev->dev;
    spin_lock_init(&priv->tx_lock);
    raw_spin_lock_init(&priv->tx_complete);
    mutex_init(&priv->flt_lock);
    mutex_init(&priv->reset_lock);

    ret = dev_alloc_name(ndev, (const char *)cfg->can_name);
    if (ret) {
        LOG(LOG_ERROR, "dev_alloc_name get can name failed! ret = %d", ret);
        free_candev(ndev);
        return NULL;
    }

    LOG(LOG_PRINT, "alloc %s device succeed.", ndev->name);

    return ndev;
}

static s32 mttcan_set_mram_parameter(struct mttcan_priv *priv, const struct mttcan_config *cfg)
{
    /* element size */
    priv->elmt_size.rxf0 = cfg->dsize[DSIZE_RXF0] + ELMT_HEADER_SIZE_RXB;
    priv->elmt_size.rxf1 = cfg->dsize[DSIZE_RXF1] + ELMT_HEADER_SIZE_RXB;
    priv->elmt_size.rxb = cfg->dsize[DSIZE_RXB] + ELMT_HEADER_SIZE_RXB;
    priv->elmt_size.txb = cfg->dsize[DSIZE_TXB] + ELMT_HEADER_SIZE_TXB;

    /* element parameter */
    priv->elmt_param[ELMT_SIDF].off = 0;
    priv->elmt_param[ELMT_SIDF].num = cfg->element_num[ELMT_SIDF];

    priv->elmt_param[ELMT_XIDF].off =
        priv->elmt_param[ELMT_SIDF].off + priv->elmt_param[ELMT_SIDF].num * ELMT_SIZE_SIDF;
    priv->elmt_param[ELMT_XIDF].num = cfg->element_num[ELMT_XIDF];

    priv->elmt_param[ELMT_RXF0].off =
        priv->elmt_param[ELMT_XIDF].off + priv->elmt_param[ELMT_XIDF].num * ELMT_SIZE_XIDF;
    priv->elmt_param[ELMT_RXF0].num = cfg->element_num[ELMT_RXF0];

    priv->elmt_param[ELMT_RXF1].off =
        priv->elmt_param[ELMT_RXF0].off + priv->elmt_param[ELMT_RXF0].num * ELMT_SIZE_RXB_MAX;
    priv->elmt_param[ELMT_RXF1].num = cfg->element_num[ELMT_RXF1];

    priv->elmt_param[ELMT_RXB].off =
        priv->elmt_param[ELMT_RXF1].off + priv->elmt_param[ELMT_RXF1].num * ELMT_SIZE_RXB_MAX;
    priv->elmt_param[ELMT_RXB].num = cfg->element_num[ELMT_RXB];

    priv->elmt_param[ELMT_TXEF].off =
        priv->elmt_param[ELMT_RXB].off + priv->elmt_param[ELMT_RXB].num * ELMT_SIZE_RXB_MAX;
    priv->elmt_param[ELMT_TXEF].num = cfg->element_num[ELMT_TXEF];

    priv->elmt_param[ELMT_TXB].off = priv->elmt_param[ELMT_TXEF].off + priv->elmt_param[ELMT_TXEF].num * ELMT_SIZE_TXEF;
    priv->elmt_param[ELMT_TXB].num = cfg->element_num[ELMT_TXB];

    priv->elmt_param[ELMT_TMC].off =
        priv->elmt_param[ELMT_TXB].off + priv->elmt_param[ELMT_TXB].num * ELMT_SIZE_TXB_MAX;
    priv->elmt_param[ELMT_TMC].num = cfg->element_num[ELMT_TMC];

    if (priv->elmt_param[ELMT_TMC].off + priv->elmt_param[ELMT_TMC].num * ELMT_SIZE_TRIG_MEM > BYTES_OF_MSG_RAM_MAX) {
        LOG(LOG_ERROR, "Incorrect size configuration for message ram!");
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_ioremap_resource(struct mttcan_priv *priv, const struct mttcan_config *cfg)
{
    void __iomem *reg_base = NULL;

    reg_base = devm_ioremap(priv->dev, cfg->reg_res->start, resource_size(cfg->reg_res));
    if (!reg_base) {
        LOG(LOG_ERROR, "No memory of reg_base is found!");
        return -ENOMEM;
    }

    priv->addr.reg_base = reg_base;
    priv->addr.mram_base = reg_base + MRAM_ADDR_OFFSET;

    return 0;
}

static void mttcan_set_restart_param(struct mttcan_priv *priv)
{
    priv->busoff_warning = false;
    priv->busoff_cfg_param.busoff_quick = DEFAULT_BUSOFF_QUICK;
    priv->busoff_cfg_param.busoff_slow = DEFAULT_BUSOFF_SLOW;
    priv->busoff_cfg_param.busoff_quick_times = BUSOFF_QUICK_TIMES;
    priv->busoff_cfg_param.busoff_report_threshold = BUSOFF_REPORT_THRESHOLD;

    return;
}

void mttcan_init_perf_record(struct mttcan_priv *priv)
{
    priv->can_perf_record[CAN_RECV].latency_threshold = RECV_THRESHOLD;
    priv->can_perf_record[CAN_XMIT].latency_threshold = XMIT_THRESHOLD;
    priv->can_perf_record[CAN_RECV].index = 0;
    priv->can_perf_record[CAN_XMIT].index = 0;

    return;
}

static s32 mttcan_alloc_kfifo(struct mttcan_priv *priv)
{
    s32 ret;

    ret = kfifo_alloc(&priv->rx_skb_kfifo, SKB_KFIFO_SIZE, GFP_KERNEL);
    if (ret) {
        LOG(LOG_ERROR, "rx kfifo_alloc failed.");
        return ret;
    }

    ret = kfifo_alloc(&priv->tx_skb_kfifo, SKB_KFIFO_SIZE, GFP_KERNEL);
    if (ret) {
        LOG(LOG_ERROR, "tx kfifo_alloc failed.");
        return ret;
    }

    return 0;
}

static s32 mttcan_rcv_queue_alloc(struct mttcan_priv *priv)
{
    u32 recvq_size;

    recvq_size = sizeof(frame_queue_s) + sizeof(struct canfd_frame) * (MTTCAN_RCV_QUEUE_MAX + 1);
    priv->rcv_queue = kzalloc(recvq_size, GFP_KERNEL);
    if (priv->rcv_queue == NULL) {
        LOG(LOG_ERROR, "kzalloc recv queue failed");
        return -ENOMEM;
    }
    priv->rcv_queue->total = MTTCAN_RCV_QUEUE_MAX + 1;
    spin_lock_init(&priv->rcv_queue->lock);

    return 0;
}

static void mttcan_clear_private_data(struct platform_device *pdev, struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    struct sk_buff *skb = NULL;

    tasklet_kill(&priv->tx_tasklet);
    tasklet_kill(&priv->rx_tasklet);

    if (kfifo_initialized(&priv->tx_skb_kfifo)) {
        while (kfifo_get(&priv->tx_skb_kfifo, &skb)) {
            kfree_skb(skb);
        }
        kfifo_free(&priv->tx_skb_kfifo);
    }
    if (kfifo_initialized(&priv->rx_skb_kfifo)) {
        while (kfifo_get(&priv->rx_skb_kfifo, &skb)) {
            kfree_skb(skb);
        }
        kfifo_free(&priv->rx_skb_kfifo);
    }

    if (priv->rcv_queue) {
        kfree(priv->rcv_queue);
        priv->rcv_queue = NULL;
    }

    platform_set_drvdata(pdev, NULL);
}

static s32 mttcan_set_private_data(struct net_device *ndev, struct mttcan_config *cfg, struct platform_device *pdev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    s32 ret;

    ret = mttcan_set_mram_parameter(priv, cfg);
    if (ret) {
        LOG(LOG_ERROR, "mttcan_config_message_ram failed.");
        return ret;
    }

    /* Get parameters of busoff restarting */
    mttcan_set_restart_param(priv);

    /* dedicated tx buffer mask */
    if (cfg->tx_element_num[TX_ELMT_BUF] > 0) {
        priv->dedicated_txb_mask = GEN_MASK(cfg->tx_element_num[TX_ELMT_BUF] - 1, 0);
    } else {
        priv->dedicated_txb_mask = 0;
    }

    ret = mttcan_ioremap_resource(priv, cfg);
    if (ret) {
        LOG(LOG_ERROR, "mttcan_ioremap_resource failed.");
        return ret;
    }

    (void)memcpy_s(&priv->cfg, sizeof(struct mttcan_config), cfg, sizeof(struct mttcan_config));

    priv->can.clock.freq = cfg->cclk_freq_hz;
    priv->irq = cfg->irq;

    platform_set_drvdata(pdev, ndev);
    SET_NETDEV_DEV(ndev, &pdev->dev);

    tasklet_init(&priv->rx_tasklet, mttcan_rx_push_skb, (unsigned long)(uintptr_t)priv);
    tasklet_init(&priv->tx_tasklet, mttcan_tx_push_skb, (unsigned long)(uintptr_t)priv);

    ret = mttcan_rcv_queue_alloc(priv);
    if (ret) {
        goto err_leave;
    }

    ret = mttcan_alloc_kfifo(priv);
    if (ret) {
        LOG(LOG_ERROR, "mttcan_alloc_kfifo failed. ret = %d", ret);
        goto err_leave;
    }

    mttcan_init_perf_record(priv);

    return 0;

err_leave:
    mttcan_clear_private_data(pdev, ndev);
    return ret;
}

static s32 mttcan_reset_mram(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 start, end, i;

    start = priv->elmt_param[ELMT_SIDF].off;
    end = priv->elmt_param[ELMT_TMC].off + priv->elmt_param[ELMT_TMC].num * ELMT_SIZE_TRIG_MEM;

    mutex_lock(&priv->flt_lock);
    for (i = start; i < end; i += BYTES_OF_WORD) {
        if (write_reg_and_report_fault(ndev, priv->addr.mram_base, i, 0) != 0) {
            mutex_unlock(&priv->flt_lock);
            LOG(LOG_ERROR, "reset message ram failed.");
            return -EFAULT;
        }
    }
    mutex_unlock(&priv->flt_lock);

    LOG(LOG_PRINT, "%s: reset message ram succeed.", ndev->name);

    return 0;
}

s32 mttcan_init(const struct net_device *ndev, u32 mttcan_id)
{
    s32 ret;

    ret = m_reset_handle(LP_SUBSYS_CSR_LPSC_SRST_REQ2_OFFSET_ADDR, BIT(CAN_FD_RESET_OFFSET + mttcan_id));
    if (ret) {
        LOG(LOG_ERROR, "%s:chip reset failed.", ndev->name);
        return ret;
    }

    ret = mttcan_reset_mram(ndev);
    if (ret) {
        LOG(LOG_ERROR, "mttcan_reset_mram failed.");
        return ret;
    }

    mttcan_print_revision(ndev);

    ret = mttcan_config_controller(ndev);
    if (ret) {
        LOG(LOG_ERROR, "mttcan_config_controller failed.");
    }

    return ret;
}

static s32 mttcan_set_normal_work_mode(const struct net_device *ndev)
{
    if (mttcan_set_loopback_mode(ndev, false) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_loopback_mode failed.", ndev->name);
        return -EFAULT;
    }

    if (mttcan_set_bus_monitor_mode(ndev, false) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_bus_monitor_mode failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_set_ext_loopback_mode(const struct net_device *ndev)
{
    if (mttcan_set_loopback_mode(ndev, true) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_loopback_mode failed.", ndev->name);
        return -EFAULT;
    }

    if (mttcan_set_bus_monitor_mode(ndev, false) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_bus_monitor_mode failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_set_bus_monitor(const struct net_device *ndev)
{
    if (mttcan_set_loopback_mode(ndev, false) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_loopback_mode failed.", ndev->name);
        return -EFAULT;
    }
    if (mttcan_set_bus_monitor_mode(ndev, true) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_bus_monitor_mode failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_set_int_loopback_mode(const struct net_device *ndev)
{
    if (mttcan_set_loopback_mode(ndev, true) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_loopback_mode failed.", ndev->name);
        return -EFAULT;
    }
    if (mttcan_set_bus_monitor_mode(ndev, true) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_bus_monitor_mode failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_set_one_shot_mode(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    if (priv->can.ctrlmode & CAN_CTRLMODE_ONE_SHOT) {
        if (mttcan_set_auto_retrans(ndev, false) != 0) {  /* disable automatic retransmission */
            LOG(LOG_ERROR, "%s: mttcan_set_auto_retrans failed.", ndev->name);
            return -EFAULT;
        }
    } else {
        if (mttcan_set_auto_retrans(ndev, true) != 0) {  /* enable automatic retransmission */
            LOG(LOG_ERROR, "%s: mttcan_set_auto_retrans failed.", ndev->name);
            return -EFAULT;
        }
    }

    return 0;
}

static s32 mttcan_set_canfd_mode(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    if (priv->can.ctrlmode & CAN_CTRLMODE_FD) {
        if (mttcan_enable_canfd(ndev, true) != 0) {
            LOG(LOG_ERROR, "%s: mttcan_enable_canfd failed.", ndev->name);
            return -EFAULT;
        }
    } else {
        if (mttcan_enable_canfd(ndev, false) != 0) {
            LOG(LOG_ERROR, "%s: mttcan_enable_canfd failed.", ndev->name);
            return -EFAULT;
        }
    }

    return 0;
}

static s32 mttcan_set_working_mode(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 ctrl_mode;

    ctrl_mode = priv->can.ctrlmode & CAN_CTRL_MODE_MASK;
    switch (ctrl_mode) {
        case NORMAL_WORK_MODE:
            if (mttcan_set_normal_work_mode(ndev) != 0) {
                LOG(LOG_ERROR, "%s: mttcan_set_normal_work_mode failed.", ndev->name);
                return -EFAULT;
            }
            break;

        case EXT_LOOPBACK_MODE:
            if (mttcan_set_ext_loopback_mode(ndev) != 0) {
                LOG(LOG_ERROR, "%s: mttcan_set_ext_loopback_mode failed.", ndev->name);
                return -EFAULT;
            }
            break;

        case BUS_MONITOR_MODE:
            if (mttcan_set_bus_monitor(ndev) != 0) {
                LOG(LOG_ERROR, "%s: mttcan_set_bus_monitor failed.", ndev->name);
                return -EFAULT;
            }
            break;

        case INT_LOOPBACK_MODE:
            if (mttcan_set_int_loopback_mode(ndev) != 0) {
                LOG(LOG_ERROR, "%s: mttcan_set_int_loopback_mode failed.", ndev->name);
                return -EFAULT;
            }
            break;

        default:
            /* The condition variable is of the enumeration type. */
            break;
    }

    if (mttcan_set_one_shot_mode(ndev) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_one_shot_mode failed.", ndev->name);
        return -EFAULT;
    }

    if (mttcan_set_canfd_mode(ndev) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_canfd_mode failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_wait_busoff_recover(const struct net_device *ndev)
{
    u32 ecr;
    u32 tx_berr_cnt;
    u32 try_index = 0;
    s64 busoff_delay_ts;
    s64 busoff_restart_ts;
    s64 busoff_wait_ts;
    struct mttcan_priv *priv = netdev_priv(ndev);

    /* waiting for bus-off sequence (129*11 bits) */
    while (try_index < BUSOFF_RECONVER_TIMEOUT_US) {
        ecr = mttcan_read_reg(&priv->addr, REG_ECR);
        tx_berr_cnt = (ecr & ECR_TEC_MASK) >> ECR_TEC_SHIFT;
        if (tx_berr_cnt < ERROR_PASSIVE_ERR_COUNTER) {
            goto busoff_delay;
        } else {
            udelay(1);
        }
        try_index++;
    }

    LOG(LOG_ERROR, "%s bus-off recover fail.", ndev->name);
    return -EFAULT;

busoff_delay:
    busoff_delay_ts = ktime_to_ns(ktime_get_real()) - priv->busoff_ts;
    LOG(LOG_INFO, "%s busoff_delay_ts = %llu", ndev->name, busoff_delay_ts);
    busoff_restart_ts = ((s64)priv->busoff_restart_ms * MS_TO_US * US_TO_NS);
    if (busoff_delay_ts < busoff_restart_ts) {
        busoff_wait_ts = (busoff_restart_ts - busoff_delay_ts) / US_TO_NS;
        if (busoff_wait_ts > EXPECTED_RECONVER_MAX_TS) {
            LOG(LOG_PRINT, "%s don't wait bus-off recover.", ndev->name);
            return 0;
        }
        LOG(LOG_INFO, "%s busoff_wait_ts = %llu", ndev->name, busoff_wait_ts);
        while (busoff_wait_ts != 0) {
            udelay(1);
            busoff_wait_ts--;
        }
    }

    return 0;
}

static void mttcan_set_start_state(u32 psr, struct mttcan_priv *priv)
{
    if (psr & PSR_BO_BIT) {
        priv->can.state = CAN_STATE_BUS_OFF;
    } else if (psr & PSR_EP_BIT) {
        priv->can.state = CAN_STATE_ERROR_PASSIVE;
    } else if (psr & PSR_EW_BIT) {
        priv->can.state = CAN_STATE_ERROR_WARNING;
    } else {
        priv->can.state = CAN_STATE_ERROR_ACTIVE;
    }

    return;
}

static s32 mttcan_start(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 psr = mttcan_read_reg(&priv->addr, REG_PSR); /* Protocol Status Register */
    s32 ret;

    /* set bit CCCR.INIT and CCCR.CCE */
    ret = mttcan_set_init_mode(ndev);
    if (unlikely(ret != 0)) {
        LOG(LOG_ERROR, "%s: mttcan_set_init_mode failed.", ndev->name);
        return ret;
    }

    if (mttcan_set_working_mode(ndev) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_working_mode failed.", ndev->name);
        return -EFAULT;
    }

    priv->tx_obj = 0;

    mttcan_clear_all_interrupt_flags(ndev);
    if (mttcan_enable_interrupts(ndev, INT_LINE_ALL) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_enable_interrupts failed.", ndev->name);
        return -EFAULT;
    }

    /* clear bit CCCR.INIT and CCCR.CCE */
    ret = mttcan_set_normal_mode(ndev);
    if (unlikely(ret != 0)) {
        LOG(LOG_ERROR, "%s: mttcan_set_normal_mode failed.", ndev->name);
        return ret;
    }

    mttcan_set_start_state(psr, priv);
    if (psr & PSR_BO_BIT) {
        ret = mttcan_wait_busoff_recover(ndev);
        if (ret) {
            LOG(LOG_ERROR, "%s mttcan_wait_busoff_recover fail.", ndev->name);
            return ret;
        }
        priv->can.state = CAN_STATE_ERROR_ACTIVE;
    }

    return 0;
}

void mttcan_rcvq_reset(struct mttcan_priv *priv)
{
    spin_lock_bh(&priv->rcv_queue->lock);
    priv->rcv_queue->head = 0;
    priv->rcv_queue->tail = 0;
    spin_unlock_bh(&priv->rcv_queue->lock);
}

static void mttcan_reset_kfifo(struct mttcan_priv *priv)
{
    struct sk_buff *skb = NULL;

    tasklet_disable(&priv->rx_tasklet);
    tasklet_disable(&priv->tx_tasklet);

    while (kfifo_get(&priv->rx_skb_kfifo, &skb)) {
        kfree_skb(skb);
    }

    while (kfifo_get(&priv->tx_skb_kfifo, &skb)) {
        kfree_skb(skb);
    }

    tasklet_enable(&priv->rx_tasklet);
    tasklet_enable(&priv->tx_tasklet);

    return;
}

static void mttcan_stop(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    s32 ret;

    priv->can.state = CAN_STATE_STOPPED;

    mttcan_disable_interrupts(ndev, INT_LINE_ALL);
    synchronize_irq(priv->irq);
    mttcan_reset_kfifo(priv);
    mttcan_rcvq_reset(priv);

    /* set bit CCCR.INIT and CCCR.CCE */
    ret = mttcan_set_init_mode(ndev);
    if (unlikely(ret != 0)) {
        LOG(LOG_ERROR, "%s: failed to set init mode.", priv->cfg.can_name);
    }

    return;
}

static s32 get_err_counter(const struct net_device *ndev, u32 *rx_err_cnt, u32 *tx_err_cnt)
{
    u32 ecr; /* Error Counter Register */
    u32 psr; /* Protocol Status Register */
    u32 rx_errors;
    u32 tx_errors;
    struct mttcan_priv *priv = NULL;

    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "Invalid input.");
        return -EFAULT;
    }

    priv = netdev_priv(ndev);
    psr = mttcan_read_reg(&priv->addr, REG_PSR);
    ecr = mttcan_read_reg(&priv->addr, REG_ECR);
    rx_errors = (ecr & ECR_REC_MASK) >> ECR_REC_SHIFT;
    tx_errors = (ecr & ECR_TEC_MASK) >> ECR_TEC_SHIFT;

    if (ecr & ECR_RP_BIT) {
        rx_errors += COUNTS_PER_BERR;
    }

    if (psr & PSR_BO_BIT) {
        tx_errors += COUNTS_PER_BERR;
    }

    *rx_err_cnt = rx_errors;
    *tx_err_cnt = tx_errors;

    return 0;
}

static s32 mttcan_get_berr_counter(const struct net_device *ndev, struct can_berr_counter *bec)
{
    u32 rx_err_cnt = 0;
    u32 tx_err_cnt = 0;
    s32 ret;

    ret = get_err_counter(ndev, &rx_err_cnt, &tx_err_cnt);
    if (ret) {
        LOG(LOG_ERROR, "Fail to get ret counter, errcode=%d", ret);
        return ret;
    }

    bec->rxerr = rx_err_cnt;
    bec->txerr = tx_err_cnt;

    return 0;
}

static s32 mttcan_set_mode(struct net_device *ndev, enum can_mode mode)
{
    s32 ret;

    if (mode != CAN_MODE_START) {
        LOG(LOG_WARN, "%s:unsupported mode %d.", ndev->name, mode);
        return -EOPNOTSUPP;
    }

    ret = mttcan_start(ndev);
    if (ret) {
        LOG(LOG_ERROR, "%s start failed.", ndev->name);
        return ret;
    }
    netif_wake_queue(ndev);

    return 0;
}

s32 mttcan_open(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    s32 ret;

    mutex_lock(&priv->reset_lock);
    ret = open_candev(ndev);
    if (unlikely(ret != 0)) {
        LOG(LOG_ERROR, "device open failed.");
        goto exit;
    }

    ret = request_irq(priv->irq, mttcan_isr_lite, IRQF_SHARED, ndev->name, (void *)ndev);
    if (unlikely(ret != 0)) {
        LOG(LOG_ERROR, "failed to request tx interrupt.");
        goto exit_close_candev;
    }

    ret = mttcan_start(ndev);
    if (ret != 0) {
        LOG(LOG_ERROR, "mttcan start failed.");
        goto exit_free_irq;
    }
    
    netif_start_queue(ndev);

    mutex_unlock(&priv->reset_lock);
    LOG(LOG_PRINT, "open device %s success.", ndev->name);

    return 0;

exit_free_irq:
    free_irq(priv->irq, ndev);
exit_close_candev:
    close_candev(ndev);
exit:
    mutex_unlock(&priv->reset_lock);
    return ret;
}

s32 mttcan_close(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    netif_stop_queue(ndev);

    mutex_lock(&priv->reset_lock);
    mttcan_stop(ndev);
    free_irq(priv->irq, ndev);
    mutex_unlock(&priv->reset_lock);

    close_candev(ndev);

    LOG(LOG_PRINT, "device %s has been closed success.", ndev->name);

    return 0;
}

static u32 mttcan_get_send_flag(struct sk_buff *skb)
{
    u32 flags = 0;

    if (can_is_canfd_skb(skb)) {
        flags |= MTTCAN_SEND_FLAG_FD;
    }

    return flags;
}

static netdev_tx_t mttcan_start_xmit(struct sk_buff *skb, struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 flags;
    bool is_inval_skb;
    s32 ret;

    if (priv->multi_frame != 0) {
        LOG(LOG_ERROR, "multi frame enabled, use multi frame interface to send frame");
        kfree_skb(skb);
        return NETDEV_TX_OK;
    }

    /* 如果为inval，can_dropped_invalid_skb 内部会丢包 */
    is_inval_skb = can_dropped_invalid_skb(ndev, skb);
    if (unlikely(is_inval_skb == true)) {
        LOG(LOG_INFO, "%s: invalid skb is dropped.", ndev->name);
        return NETDEV_TX_OK;
    }

    /*
     * if mttcan is in bus monitoring mode,
     * the M_TTCAN is able to receive valid data frames and valid remote frames,
     * but cannot start a transmission.
     */
    if (unlikely((priv->can.ctrlmode & CAN_CTRL_MODE_MASK) == BUS_MONITOR_MODE)) {
        LOG(LOG_ERROR, "%s: can't start a transmission in bus monitoring mode.", ndev->name);
        kfree_skb(skb);
        return NETDEV_TX_OK;
    }

    if (!netif_carrier_ok(ndev) || (priv->can.state == CAN_STATE_SLEEPING)) {
        LOG(LOG_ERROR, "%s: dev busy", ndev->name);
        return NETDEV_TX_BUSY;
    }

    flags = mttcan_get_send_flag(skb);

    /* write message to dedicated tx buffer or tx fifo/queue */
    ret = mttcan_write_tx_message(ndev, skb, (struct canfd_frame *)skb->data, flags);
    if (unlikely(ret != 0)) {
        return NETDEV_TX_BUSY;
    }
    
    return 0;
}

s32 mttcan_cmd_send_one(struct net_device *ndev, mttcan_send_frame_s *frame)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    static unsigned long log_jiffies = 0;

    if (mttcan_working(priv) == false) {
        if (time_after(jiffies, log_jiffies)) {
            log_jiffies = jiffies + msecs_to_jiffies(10);  /* 10ms打印一次 */
            LOG(LOG_ERROR, "%s in err state: %u", ndev->name, priv->can.state);
        }
        return -EFAULT;
    }

    return mttcan_write_tx_message(ndev, NULL, &frame->cfd_frame, frame->flags);
}

static s32 mttcan_ioctl(struct net_device *ndev, struct ifreq *ifr, s32 cmd)
{
    s32 ret;

    switch (cmd) {
        case SIOCDEVPRIVATE:
            ret = mttcan_cmd_handler(ndev, ifr);
            break;
        default:
            LOG(LOG_ERROR, "cmd is invalid.(cmd=%d)", cmd);
            ret = -EINVAL;
            break;
    }

    return ret;
}

static s32 mttcan_change_mtu(struct net_device *dev, s32 new_mtu)
{
    s32 ret;

    ret = can_change_mtu(dev, new_mtu);
    if (ret) {
        LOG(LOG_ERROR, "change %s mtu failed, mtu: %d, ret: %d", dev->name, new_mtu, ret);
    }
    return ret;
}

static const struct net_device_ops can_drv_netdev_ops = {
    .ndo_open = mttcan_open,
    .ndo_stop = mttcan_close,
    .ndo_change_mtu = mttcan_change_mtu,
    .ndo_start_xmit = mttcan_start_xmit,
    .ndo_do_ioctl = mttcan_ioctl,
};

static const struct can_bittiming_const mttcan_bittiming_const_nominal = {
    .tseg1_min = TSEG1_MIN, /* Time segment 1 = prop_seg + phase_seg1 */
    .tseg1_max = TSEG1_MAX,
    .tseg2_min = TSEG2_MIN, /* Time segment 2 = phase_seg2 */
    .tseg2_max = TSEG2_MAX,
    .brp_min = BRP_MIN,
    .brp_max = BRP_MAX,
    .brp_inc = BRP_INC,
    .sjw_max = SJW_MAX,
    .name = KBUILD_MODNAME,
};

static const struct can_bittiming_const mttcan_bittiming_const_data = {
    .tseg1_min = FD_TSEG1_MIN, /* Time segment 1 = prop_seg + phase_seg1 */
    .tseg1_max = FD_TSEG1_MAX,
    .tseg2_min = FD_TSEG2_MIN, /* Time segment 2 = phase_seg2 */
    .tseg2_max = FD_TSEG2_MAX,
    .brp_min = FD_BRP_MIN,
    .brp_max = FD_BRP_MAX,
    .brp_inc = FD_BRP_INC,
    .sjw_max = FD_SJW_MAX,
    .name = KBUILD_MODNAME,
};

static s32 mttcan_register_can_device(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    priv->can.bittiming.bitrate = 1000000; /* 1000000 means baudrate is 1M */
    priv->can.data_bittiming.bitrate = 1000000; /* 1000000 means baudrate is 1M */
    priv->can.bittiming_const = &mttcan_bittiming_const_nominal;
    priv->can.data_bittiming_const = &mttcan_bittiming_const_data;
    priv->can.do_get_berr_counter = mttcan_get_berr_counter;     /* Data transmission error counting */
    priv->can.do_set_mode = mttcan_set_mode;                     /* Mode settings */
    priv->can.do_set_bittiming = mttcan_set_bittiming;           /* Bit rate settings */
    priv->can.do_set_data_bittiming = mttcan_set_data_bittiming; /* Data bit rate settings */
    priv->can.ctrlmode_supported = CAN_CTRLMODE_FD | CAN_CTRLMODE_LOOPBACK | CAN_CTRLMODE_LISTENONLY |
                                   CAN_CTRLMODE_BERR_REPORTING | CAN_CTRLMODE_ONE_SHOT;
    priv->old_bittiming.bitrate = 1000000; /* 1000000 means baudrate is 1M */
    priv->old_data_bittiming.bitrate = 1000000; /* 1000000 means baudrate is 1M */
    
    ndev->netdev_ops = &can_drv_netdev_ops;
    ndev->flags |= (IFF_NOARP | IFF_ECHO); /* support local echo */

    return register_candev(ndev);
}

static s32 mttcan_probe_init(struct mttcan_config *cfg, struct platform_device *pdev)
{
    s32 ret;

    ret = mttcan_get_dts_info(cfg, pdev);
    if (ret) {
        LOG(LOG_ERROR, "mttcan_get_device_info failed!");
        return -ENODEV;
    }

    mttcan_set_default_cfg(cfg);

    return 0;
}

#ifdef UBMC_FLAGS
static void mttcan_dfx_dump(void *arg)
{
    struct net_device *ndev = (struct net_device *)arg;
    struct mttcan_priv *priv = NULL;
    u32 rx_err_cnt = 0;
    u32 tx_err_cnt = 0;

    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "Invalid ndev.");
        return;
    }

    priv = netdev_priv(ndev);
    (void)get_err_counter(ndev, &rx_err_cnt, &tx_err_cnt);
    LOG(LOG_PRINT, "mttcan-can%u dfx dump", priv->cfg.mttcan_id);
    KBOX_MSG(KBOX_DUMP, "can state: %u\n", priv->can.state);
    KBOX_MSG(KBOX_DUMP, "bus error cnt: %u\n", priv->can.can_stats.bus_error);
    KBOX_MSG(KBOX_DUMP, "error warning cnt: %u\n", priv->can.can_stats.error_warning);
    KBOX_MSG(KBOX_DUMP, "error passive cnt: %u\n", priv->can.can_stats.error_passive);
    KBOX_MSG(KBOX_DUMP, "bus off total cnt: %u\n", priv->can.can_stats.bus_off);
    KBOX_MSG(KBOX_DUMP, "bus off warning: %s consecutive times: %u/%u\n", priv->busoff_warning ? "true" : "false",
             priv->busoff_counter, priv->busoff_cfg_param.busoff_report_threshold);
    KBOX_MSG(KBOX_DUMP, "rxerr: %u txerr: %u\n", rx_err_cnt, tx_err_cnt);
    KBOX_MSG(KBOX_DUMP, "bitrate:%u dbitrate:%u\n", priv->can.bittiming.bitrate, priv->can.data_bittiming.bitrate);
    /* bit0: Loopback mode */
    /* bit1: Listen-only mode */
    /* bit2: Triple sampling mode */
    /* bit3: One-Shot mode */
    /* bit4: Bus-error reporting */
    /* bit5: CAN FD mode */
    /* bit6: Ignore missing CAN ACKs */
    /* bit7: CAN FD in non-ISO mode */
    KBOX_MSG(KBOX_DUMP, "ctrl mode 0x%x mtu: %u\n", priv->can.ctrlmode, ndev->mtu);

    return;
}
#endif

static s32 plat_drv_probe_main(struct platform_device *pdev, struct net_device *ndev, struct mttcan_config *cfg)
{
    s32 ret;

    ret = mttcan_set_private_data(ndev, cfg, pdev);
    if (ret != 0) {
        LOG(LOG_ERROR, "mttcan_set_private_data failed!");
        ret = -ENODEV;
        goto exit_free;
    }

    ret = mttcan_init(ndev, cfg->mttcan_id);
    if (ret != 0) {
        LOG(LOG_ERROR, "mttcan_init failed!");
        goto exit_clear_drvdata;
    }

#ifdef UBMC_FLAGS
    ret = dfx_dump_register(cfg->can_name, cfg->mttcan_id + DFX_DUMP_IDX_MTTCAN0, mttcan_dfx_dump, ndev);
    if (ret) {
        LOG(LOG_ERROR, "mttcan dfx dump register failed, ret(%d)!", ret);
        goto exit_clear_drvdata;
    }
#endif

    /* Register can network device */
    ret = mttcan_register_can_device(ndev);
    if (ret != 0) {
        LOG(LOG_ERROR, "mttcan_register_can_device failed!");
#ifdef UBMC_FLAGS
        goto exit_dfx_dump_unregister;
    #else
        goto exit_clear_drvdata;
    #endif
    }

    (void)dev_set_name(&pdev->dev, "%s", cfg->can_name);
    pdev->name = dev_name(&pdev->dev);
    LOG(LOG_PRINT, "mttcan init ok");

    return 0;

#ifdef UBMC_FLAGS
exit_dfx_dump_unregister:
    dfx_dump_unregister(cfg->mttcan_id + DFX_DUMP_IDX_MTTCAN0);
#endif

exit_clear_drvdata:
    mttcan_clear_private_data(pdev, ndev);

exit_free:
    free_candev(ndev);
    LOG(LOG_ERROR, "plat_drv_probe failed!");

    return ret;
}

static s32 plat_drv_probe(struct platform_device *pdev)
{
    struct net_device *ndev = NULL;
    struct mttcan_config cfg = {0};
    s32 ret;

    LOG(LOG_PRINT, "mttcan init ...");
    if (mttcan_probe_init(&cfg, pdev)) {
        LOG(LOG_ERROR, "mttcan_probe_init failed!");
        return -ENODEV;
    }

    ndev = mttcan_alloc_can_device(pdev, &cfg);
    if (!ndev) {
        LOG(LOG_ERROR, "mttcan_alloc_can_device failed!");
        return -ENOMEM;
    }

    ret = plat_drv_probe_main(pdev, ndev, &cfg);
    if (ret != 0) {
        return ret;
    }

    return 0;
}

static s32 plat_drv_remove(struct platform_device *pdev)
{
    struct net_device *ndev = platform_get_drvdata(pdev);
    struct mttcan_priv *priv = NULL;

    if (ndev == NULL) {
        return 0;
    }
    priv = netdev_priv(ndev);
    unregister_candev(ndev);
    
    #ifdef UBMC_FLAGS
    dfx_dump_unregister(priv->cfg.mttcan_id + DFX_DUMP_IDX_MTTCAN0);
    #endif

    mttcan_clear_private_data(pdev, ndev);
    free_candev(ndev);
    return 0;
}

static s32 mttcan_resume_bitrate(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    if (priv->can.bittiming.bitrate != 0) {
        if (mttcan_set_bittiming(ndev) != 0) {
            LOG(LOG_ERROR, "%s: mttcan_set_bittiming failed.", ndev->name);
            return -EFAULT;
        }
    }

    if ((priv->can.ctrlmode & CAN_CTRLMODE_FD) && (priv->can.data_bittiming.bitrate != 0)) {
        if (mttcan_set_data_bittiming(ndev) != 0) {
            LOG(LOG_ERROR, "%s: mttcan_set_data_bittiming failed.", ndev->name);
            return -EFAULT;
        }
    }

    return 0;
}

static s32 plat_drv_resume(struct device *dev)
{
    struct net_device *ndev = NULL;
    struct mttcan_priv *priv = NULL;
    s32 ret;

    LOG(LOG_PRINT, "mttcan %s resume", dev->init_name ? dev->init_name : "");
    ndev = dev_get_drvdata(dev);
    priv = netdev_priv(ndev);

    mutex_lock(&priv->reset_lock);
    ret = mttcan_init(ndev, priv->cfg.mttcan_id);
    if (ret != 0) {
        LOG(LOG_ERROR, "mttcan init failed.");
        goto leave;
    }

    if (mttcan_resume_bitrate(ndev) != 0) {
        LOG(LOG_ERROR, "mttcan_resume_bitrate failed.");
        ret = -EFAULT;
        goto leave;
    }

    if (netif_running(ndev)) {
        ret = open_candev(ndev);
        if (ret) {
            LOG(LOG_ERROR, "mttcan open failed, ret: %d", ret);
            goto leave;
        }
        ret = mttcan_start(ndev);
        if (ret != 0) {
            LOG(LOG_ERROR, "mttcan start failed.");
            goto leave;
        }
        netif_device_attach(ndev);
        netif_start_queue(ndev);
    } else {
        priv->can.state = CAN_STATE_STOPPED;
        if (mttcan_set_working_mode(ndev) != 0) {
            LOG(LOG_ERROR, "mttcan_set_working_mode failed.");
            ret = -EFAULT;
            goto leave;
        }
    }
    LOG(LOG_PRINT, "mttcan has resumed.");

    ret = 0;
leave:
    mutex_unlock(&priv->reset_lock);
    return ret;
}

static void mttcan_stop_work(struct net_device *ndev)
{
    s32 ret;

    if (netif_running(ndev)) {
        netif_stop_queue(ndev);
        netif_device_detach(ndev);
        /* wait time at most WAIT_FOR_TX_HANDLE_US + 100 us */
        usleep_range(WAIT_FOR_TX_HANDLE_US, WAIT_FOR_TX_HANDLE_US + 100);
        ret = mttcan_wait_clock_stop_ack(ndev);
        if (ret) {
            LOG(LOG_WARN, "%s: mttcan wait clock stop timeout", ndev->name);
        }
        mttcan_stop(ndev);
        close_candev(ndev);
    }

    return;
}

/**
* plat_drv_suspend - Power Down or sleep mode.
* brief: according to MTTCAN user manual v330 3.1.8 chapter.
*
* In case of a heavily disturbed CAN bus, it may happen that idle state is
* never reached and CCCR.INIT is therefore not set by the M_TTCAN. This
* situation can be detected by polling PSR.ACT. In case the M_CAN does
* not enter idle state, the software can write CCCR.INIT = 1 which stops
* CAN communication of the M_TTCAN immediately, regardless whether there
* is a transmission/reception ongoing or not.
*/
static s32 plat_drv_suspend(struct device *dev)
{
    struct net_device *ndev = NULL;
    struct mttcan_priv *priv = NULL;

    LOG(LOG_PRINT, "mttcan %s suspend", dev->init_name ? dev->init_name : "");
    ndev = dev_get_drvdata(dev);
    priv = netdev_priv(ndev);

    mutex_lock(&priv->reset_lock);
    mttcan_stop_work(ndev);
    priv->can.state = CAN_STATE_SLEEPING;
    mutex_unlock(&priv->reset_lock);
    LOG(LOG_PRINT, "mttcan is suspended.");

    return 0;
}

static void plat_drv_shutdown(struct platform_device *pdev)
{
    struct net_device *ndev = platform_get_drvdata(pdev);
    struct mttcan_priv *priv = netdev_priv(ndev);

    mttcan_stop_work(ndev);
    priv->can.state = CAN_STATE_STOPPED;
    LOG(LOG_PRINT, "%s:mttcan is shutdown.", ndev->name);

    return;
}

/*
 * aos not support freeze thaw poweroff restore
 */
static const struct dev_pm_ops can_drv_pm_ops = {
    .suspend = plat_drv_suspend,
    .resume = plat_drv_resume,
    .freeze = plat_drv_suspend,
    .thaw = plat_drv_resume,
    .poweroff = plat_drv_suspend,
    .restore = plat_drv_resume,
};

static const struct of_device_id can_drv_of_table[] = {
    { .compatible = "hisilicon, hisi-canbus" }, {}
};

static struct platform_driver mttcan_driver = {
    .driver = {
        .name = KBUILD_MODNAME,
        .owner = THIS_MODULE,
        .of_match_table = can_drv_of_table,
        .pm = &can_drv_pm_ops,
    },
    .probe = plat_drv_probe,
    .remove = plat_drv_remove,
    .shutdown = plat_drv_shutdown,
};

module_platform_driver(mttcan_driver);

MODULE_AUTHOR("Huawei Technologies Co., Ltd.");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("CAN Driver for M_TTCAN Controller");
