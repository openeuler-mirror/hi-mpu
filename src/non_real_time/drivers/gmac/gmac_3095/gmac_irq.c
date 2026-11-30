// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Gmac interrupt
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/platform_device.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/io.h>
#include "gmac_csr_addr_define.h"
#include "pcu_csr_addr_define.h"
#include "gmac_c_union_define.h"
#include "pcu_c_union_define.h"
#include "comm_knl_api.h"
#include "gmac.h"
#include "gmac_hw.h"
#include "eth_tx.h"
#include "eth_rx.h"
#include "ethtool.h"
#include "gmac_irq.h"

static gmac_irq_map_s g_gmac_irq_map[MAX_GMAC_IRQ_NUM] = {0};

/* 中断dfx集中处理 */
const intr_disp_info_s g_gmac_err_src[] = {
    { BIT_MASK(14), 0, 0,           NULL },                                 /* Packet transmission is interrupted. */
    { BIT_MASK(15), 0, IRQ_HANDLED, gmac_interrupt_handle_mii_fifo_err },   /* MAC MII FIFO error interrupt */
    { BIT_MASK(16), 0, IRQ_HANDLED, gmac_interrupt_handle_pcs_rxff_err },   /* MAC pcs rxfifo error interrupt */
    { BIT_MASK(17), 0, IRQ_HANDLED, gmac_interrupt_handle_pcs_txff_err },   /* MAC pcs txfifo error interrupt */
    { BIT_MASK(18), 0, IRQ_HANDLED, gmac_interrupt_handle_app_rxff_err },   /* MAC app rxfifo error interrupt */
    { BIT_MASK(19), 0, IRQ_HANDLED, gmac_interrupt_handle_app_txff_err },   /* MAC app txfifo error interrupt */
    { BIT_MASK(20), 0, 0,           NULL },                                 /* Mask the MEM read/write parity check error interrupt. */
    { BIT_MASK(21), 0, IRQ_HANDLED, gmac_interrupt_handle_tx_ahb_err },     /* Status of TX bus error interrupts. */
    { BIT_MASK(22), 0, IRQ_HANDLED, gmac_interrupt_handle_buf_avl },        /* Threshold interrupt */
    { BIT_MASK(23), 0, IRQ_HANDLED, gmac_interrupt_handle_tx_release_err }, /* BMU release failure interrupt in the TX direction */
    { BIT_MASK(24), 0, IRQ_HANDLED, gmac_interrupt_handle_tx_bd },          /* Transmit configuration threshold interrupt */
    { BIT_MASK(25), 0, IRQ_HANDLED, gmac_interrupt_handle_tx_drop_err },    /* Transmit frame loss interrupt. */
    { BIT_MASK(26), 0, IRQ_HANDLED, gmac_interrupt_handle_rx_drop_err },    /* Receive frame loss interrupt. */
    { BIT_MASK(27), 0, IRQ_HANDLED, gmac_interrupt_handle_rx_intrpt },      /* Packet receiving is interrupted. */
    { BIT_MASK(28), 0, IRQ_HANDLED, gmac_interrupt_handle_rx_ahb_err },     /* RX bus error interrupt status */
    { BIT_MASK(29), 0, IRQ_HANDLED, gmac_interrupt_handle_mac_fifo_err },   /* MAC internal FIFO empty and full error status interrupt */
    { BIT_MASK(30), 0, IRQ_HANDLED, gmac_interrupt_handle_rbreq_err },      /* Receive buffer application failure interrupt. */
    { BIT_MASK(31), 0, IRQ_HANDLED, gmac_interrupt_handle_we_err },         /* Write work descriptor failure interrupt. */
};


irqreturn_t gmac_interrupt_handle(s32 irq, void *dev_id)
{
    struct net_device *net_dev = (struct net_device *)dev_id;
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(net_dev);
    u_cf_intrpt_stat intr_status;
    u_cf_intrpt_msk intr_mask;
    u_cf_intrpt_clr intr_clr;
    irqreturn_t irq_ret = IRQ_NONE;
    unsigned long base_addr = net_dev->base_addr;
    u32 i;

    /* Get interrupt status */
    GMAC_REG_READ((base_addr + PCU_CSR_CF_INTRPT_STAT_OFFSET_ADDR), intr_status.val);

    for (i = 0; i < sizeof(g_gmac_err_src) / sizeof(intr_disp_info_s); i++) {
        spin_lock(&gmac_priv->mac_lock);
        GMAC_REG_READ((base_addr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), intr_mask.val);
        if ((intr_mask.val & g_gmac_err_src[i].intr_mask)
            && (intr_status.val & g_gmac_err_src[i].intr_mask)) {
            /* 屏蔽中断 */
            intr_mask.val = intr_mask.val & (~g_gmac_err_src[i].intr_mask);
            GMAC_REG_WRITE((base_addr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), intr_mask.val);

            intr_clr.val = g_gmac_err_src[i].intr_mask;
            GMAC_REG_WRITE((base_addr + PCU_CSR_CF_INTRPT_CLR_OFFSET_ADDR), intr_clr.val);

            mb();

            if (g_gmac_err_src[i].intr_proc != NULL) {
                g_gmac_err_src[i].intr_proc(net_dev);
            }

            /*  当中断屏蔽为RX或tx cfg水线中断时中断不开启 */
            if ((g_gmac_err_src[i].intr_mask == BIT_MASK(27)) || /* bit27 rx 中断 */
                (g_gmac_err_src[i].intr_mask == BIT_MASK(24))) { /* bit24 tx 水线中断 */
                spin_unlock(&gmac_priv->mac_lock);
                continue;
            }

            /* 开启中断 */
            GMAC_REG_READ((base_addr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), intr_mask.val);
            intr_mask.val = intr_mask.val | g_gmac_err_src[i].intr_mask;
            GMAC_REG_WRITE((base_addr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), intr_mask.val);
        }
        spin_unlock(&gmac_priv->mac_lock);

        if (g_gmac_err_src[i].intr_ret != IRQ_NONE) {
            irq_ret = g_gmac_err_src[i].intr_ret;
        }
    }

    return irq_ret;
}

void gmac_interrupt_handle_rx_intrpt(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    /* Schedule NAPI Packet Receiving */
    napi_schedule(&gmac_priv->napi);

    return;
}

void gmac_interrupt_handle_buf_avl(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    gmac_priv->status.rx_fifo_errors++;

    return;
}

void gmac_interrupt_handle_tx_bd(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    tasklet_schedule(&gmac_priv->tx_free_tasklet);
    return;
}

void gmac_interrupt_handle_mii_fifo_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u) handle mac_mii_fifo_err!", gmac_priv->id);

    (void)gmac_hw_core_reset(gmac_priv->id);
    return;
}

void gmac_interrupt_handle_pcs_rxff_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u) handle mac_pcs_rxff_err!", gmac_priv->id);

    (void)gmac_hw_core_reset(gmac_priv->id);
    return;
}

void gmac_interrupt_handle_pcs_txff_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u) handle mac_pcs_txff_err!", gmac_priv->id);

    (void)gmac_hw_core_reset(gmac_priv->id);
    return;
}

void gmac_interrupt_handle_app_rxff_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u) handle mac_app_rxff_err!", gmac_priv->id);

    (void)gmac_hw_core_reset(gmac_priv->id);
    return;
}

void gmac_interrupt_handle_app_txff_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u) handle mac_app_txff_err!", gmac_priv->id);

    (void)gmac_hw_core_reset(gmac_priv->id);
    return;
}

void gmac_interrupt_handle_mac_fifo_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u) handle mac_fifo_err!", gmac_priv->id);

    (void)gmac_hw_core_reset(gmac_priv->id);
    return;
}

void gmac_interrupt_handle_tx_ahb_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u): Tx direction bus error", gmac_priv->id);
    return;
}

void gmac_interrupt_handle_tx_release_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u): Tx direction free BMU failed", gmac_priv->id);
    return;
}

void gmac_interrupt_handle_tx_drop_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u): Tx direction frame droped error", gmac_priv->id);
    return;
}

void gmac_interrupt_handle_rx_drop_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u): Rx direction frame droped error", gmac_priv->id);
    return;
}

void gmac_interrupt_handle_rx_ahb_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u): Rx direction bus error", gmac_priv->id);
    return;
}

void gmac_interrupt_handle_rbreq_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u): Alloc rx mem failed", gmac_priv->id);
    return;
}

void gmac_interrupt_handle_we_err(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    LOG(LOG_ERROR, "gmac(%u): Write work desc failed", gmac_priv->id);
    return;
}

irqreturn_t gmac_interrupt_handle_tx(s32 irq, void *dev_id)
{
    struct net_device *dev = (struct net_device *)dev_id;
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    /* Mask interrupts */
    GMAC_REG_WRITE((dev->base_addr + PCU_CSR_CF_IND_TXINT_MSK_OFFSET_ADDR), 0);

    tasklet_schedule(&gmac_priv->tx_free_tasklet);

    /* Clear Interrupt Source */
    GMAC_REG_WRITE((dev->base_addr + PCU_CSR_CF_IND_TXINT_CLR_OFFSET_ADDR), 1);

    return IRQ_HANDLED;
}

irqreturn_t gmac_interrupt_handle_rx(s32 irq, void *dev_id)
{
    struct net_device *dev = (struct net_device *)dev_id;
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    /* Mask interrupts */
    GMAC_REG_WRITE((dev->base_addr + PCU_CSR_CF_IND_RXINT_MSK_OFFSET_ADDR), 0);

    /* Schedule NAPI Packet Receiving */
    napi_schedule(&gmac_priv->napi);

    /* Clear Interrupt Source */
    GMAC_REG_WRITE((dev->base_addr + PCU_CSR_CF_IND_RXINT_CLR_OFFSET_ADDR), 1);

    return IRQ_HANDLED;
}

s32 gmac_irq_init(struct platform_device *platform_dev, struct net_device *net_dev, u32 mac_num)
{
    s32 ret;
    u32 irq_num;
    struct device_node *node = platform_dev->dev.of_node;

    /* Get irq num */
    irq_num = irq_of_parse_and_map(node, mac_num);
    if (!irq_num) {
        LOG(LOG_ERROR, "mac(%u) error irq irq_of_parse_and_map failed", mac_num);
        return -EPERM;
    }

    ret = request_irq(irq_num, gmac_interrupt_handle, 0, platform_dev->name, net_dev);
    if (ret) {
        LOG(LOG_ERROR, "mac(%u) error irq request_irq failed, ret = %d", mac_num, ret);
        return -EPERM;
    }
    g_gmac_irq_map[mac_num].irq_num = irq_num;
    g_gmac_irq_map[mac_num].net_dev = net_dev;

    return GMAC_OK;
}

static int gmac_get_interrupt_id(s32 *id_tx, s32 *id_rx, u32 mac_num)
{
    switch (mac_num) {
        case ETH2:
            *id_tx = ETH2_TX_INTER_ID;
            *id_rx = ETH2_RX_INTER_ID;
            break;
        case ETH3:
            *id_tx = ETH3_TX_INTER_ID;
            *id_rx = ETH3_RX_INTER_ID;
            break;
        case ETH4:
            *id_tx = ETH4_TX_INTER_ID;
            *id_rx = ETH4_RX_INTER_ID;
            break;
        case ETH5:
            *id_tx = ETH5_TX_INTER_ID;
            *id_rx = ETH5_RX_INTER_ID;
            break;
        default:
            return -EINVAL;
    }

    return 0;
}

s32 gmac_irq_init1(struct platform_device *platform_dev, struct net_device *net_dev, u32 mac_num)
{
    s32 ret, id_tx, id_rx;
    u32 irq_num;
    struct device_node *node = platform_dev->dev.of_node;

    ret = gmac_get_interrupt_id(&id_tx, &id_rx, mac_num);
    if (ret) {
        LOG(LOG_ERROR, "mac(%u) faield to get interrupt id", mac_num);
        return ret;
    }

    /* Get MAC-tx interrupt ID */
    irq_num = irq_of_parse_and_map(node, id_tx);
    if (!irq_num) {
        LOG(LOG_ERROR, "mac(%u) tx irq irq_of_parse_and_map failed", mac_num);
        return -EPERM;
    }

    ret = request_irq(irq_num, gmac_interrupt_handle_tx, 0, platform_dev->name, net_dev);
    if (ret) {
        LOG(LOG_ERROR, "mac(%u) tx irq request_irq failed, ret = %d", mac_num, ret);
        return -EPERM;
    }
    g_gmac_irq_map[id_tx].irq_num = irq_num;
    g_gmac_irq_map[id_tx].net_dev = net_dev;

    /* 获取mac-rx中断号 */
    irq_num = irq_of_parse_and_map(node, id_rx);
    if (!irq_num) {
        LOG(LOG_ERROR, "mac(%u) rx irq irq_of_parse_and_map failed", mac_num);
        free_irq(g_gmac_irq_map[id_tx].irq_num, g_gmac_irq_map[id_tx].net_dev);
        g_gmac_irq_map[id_tx].irq_num = 0;
        return -EPERM;
    }

    ret = request_irq(irq_num, gmac_interrupt_handle_rx, 0, platform_dev->name, net_dev);
    if (ret) {
        LOG(LOG_ERROR, "mac(%u) rx irq request_irq failed, ret = %d", mac_num, ret);
        free_irq(g_gmac_irq_map[id_tx].irq_num, g_gmac_irq_map[id_tx].net_dev);
        g_gmac_irq_map[id_tx].irq_num = 0;
        return -EPERM;
    }
    g_gmac_irq_map[id_rx].irq_num = irq_num;
    g_gmac_irq_map[id_rx].net_dev = net_dev;

    return GMAC_OK;
}

void gmac_free_irq(struct platform_device *platform_dev, u32 mac_num)
{
    s32 id_tx, id_rx;

    /* free rmii/sgmii common irq */
    if (g_gmac_irq_map[mac_num].irq_num) {
        free_irq(g_gmac_irq_map[mac_num].irq_num, g_gmac_irq_map[mac_num].net_dev);
        g_gmac_irq_map[mac_num].irq_num = 0;
    }

    if (!gmac_is_rmii_port(mac_num)) {
        /* free sgmii tx/rx irq */
        (void)gmac_get_interrupt_id(&id_tx, &id_rx, mac_num);
        if (g_gmac_irq_map[id_rx].irq_num) {
            free_irq(g_gmac_irq_map[id_rx].irq_num, g_gmac_irq_map[id_rx].net_dev);
            g_gmac_irq_map[id_rx].irq_num = 0;
        }

        if (g_gmac_irq_map[id_tx].irq_num) {
            free_irq(g_gmac_irq_map[id_tx].irq_num, g_gmac_irq_map[id_tx].net_dev);
            g_gmac_irq_map[id_tx].irq_num = 0;
        }
    }
}
