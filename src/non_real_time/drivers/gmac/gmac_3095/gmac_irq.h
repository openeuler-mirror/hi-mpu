// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Gmac interrupt header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _GMAC_IRQ_H_
#define _GMAC_IRQ_H_

#include "gmac.h"

irqreturn_t gmac_interrupt_handle(s32 irq, void *dev_id);
void gmac_interrupt_handle_rx_intrpt(struct net_device *dev);
void gmac_interrupt_handle_buf_avl(struct net_device *dev);
void gmac_interrupt_handle_mii_fifo_err(struct net_device *dev);
void gmac_interrupt_handle_pcs_rxff_err(struct net_device *dev);
void gmac_interrupt_handle_pcs_txff_err(struct net_device *dev);
void gmac_interrupt_handle_app_rxff_err(struct net_device *dev);
void gmac_interrupt_handle_app_txff_err(struct net_device *dev);
void gmac_interrupt_handle_mac_fifo_err(struct net_device *dev);
void gmac_interrupt_handle_tx_bd(struct net_device *dev);
void gmac_interrupt_handle_tx_ahb_err(struct net_device *dev);
void gmac_interrupt_handle_tx_release_err(struct net_device *dev);
void gmac_interrupt_handle_tx_drop_err(struct net_device *dev);
void gmac_interrupt_handle_rx_drop_err(struct net_device *dev);
void gmac_interrupt_handle_rx_ahb_err(struct net_device *dev);
void gmac_interrupt_handle_rbreq_err(struct net_device *dev);
void gmac_interrupt_handle_we_err(struct net_device *dev);
s32 gmac_irq_init(struct platform_device *platform_dev, struct net_device *net_dev, u32 mac_num);
s32 gmac_irq_init1(struct platform_device *platform_dev, struct net_device *net_dev, u32 mac_num);
void gmac_free_irq(struct platform_device *platform_dev, u32 mac_num);
irqreturn_t gmac_interrupt_handle_tx(s32 irq, void *dev_id);
irqreturn_t gmac_interrupt_handle_rx(s32 irq, void *dev_id);
#endif
