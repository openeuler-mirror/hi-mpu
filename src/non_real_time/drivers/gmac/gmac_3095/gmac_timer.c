// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GMAC Timer and Scheduled Task
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/etherdevice.h>
#include <linux/platform_device.h>
#include <linux/netdevice.h>
#include <linux/delay.h>
#include <linux/timer.h>
#include <linux/kthread.h>
#include <linux/workqueue.h>
#include <linux/jiffies.h>
#include "comm_knl_api.h"
#include "gmac_csr_addr_define.h"
#include "pcu_csr_addr_define.h"
#include "gmac_c_union_define.h"
#include "pcu_c_union_define.h"
#include "gmac.h"
#include "gmac_timer.h"

static struct timer_list g_gmac_rx_timer;
static struct workqueue_struct *g_gmac_wq = NULL;
static struct delayed_work g_gmac_delayed_work;

static void gmac_txrx_timer_handle(struct timer_list *tl)
{
    u8 i;
    struct net_device *net_dev = NULL;
    gmac_private_s *gmac_priv = NULL;

    for (i = gmac_specs.min_sgmii_mac_id; i <= gmac_specs.max_sgmii_mac_id; i++) {
        if (!g_gmac_dev->mac_devs[i]) {
            continue;
        }

        net_dev = g_gmac_dev->mac_devs[i];
        gmac_priv = (gmac_private_s *)netdev_priv(net_dev);
        if (!gmac_priv->opened) {
            continue;
        }

        /* Enable rx interrupt */
        GMAC_REG_WRITE((net_dev->base_addr + PCU_CSR_CF_IND_RXINT_MSK_OFFSET_ADDR), 1);
    }

    g_gmac_rx_timer.expires = (unsigned long)(jiffies_64 + msecs_to_jiffies(RX_TIMER_BLANK));
    add_timer(&g_gmac_rx_timer);

    return;
}

void gmac_rx_timer_close(void)
{
    (void)del_timer_sync(&g_gmac_rx_timer);
}

void gmac_rx_timer_init(void)
{
    timer_setup(&g_gmac_rx_timer, gmac_txrx_timer_handle, 0);

    g_gmac_rx_timer.expires = (unsigned long)(jiffies_64 + msecs_to_jiffies(RX_TIMER_BLANK));
    add_timer(&g_gmac_rx_timer);
}

static void gmac_delaywork_handle(struct work_struct *work)
{
    u32 gmac_id;

    for (gmac_id = 0; gmac_id < gmac_specs.max_gmac_number; gmac_id++) {
        (void)gmac_link_handle(gmac_id);
        gmac_update_txrx_stats(gmac_id);
    }

    (void)queue_delayed_work(g_gmac_wq, &g_gmac_delayed_work, msecs_to_jiffies(GMAC_DELAYED_WORK_TIMEOUT));

    return;
}

s32 gmac_delaywork_init(void)
{
    /* create workqueue */
    g_gmac_wq = create_workqueue("gmac_queue");
    if (!g_gmac_wq) {
        return -ENOMEM;
    }

    INIT_DELAYED_WORK(&g_gmac_delayed_work, gmac_delaywork_handle);

    (void)queue_delayed_work(g_gmac_wq, &g_gmac_delayed_work, msecs_to_jiffies(GMAC_DELAYED_WORK_TIMEOUT));

    return 0;
}

void gmac_delaywork_remove(void)
{
    if (g_gmac_wq) {
        cancel_delayed_work_sync(&g_gmac_delayed_work);
        flush_delayed_work(&g_gmac_delayed_work);
        destroy_workqueue(g_gmac_wq);
        g_gmac_wq = NULL;
        msleep(1000); /* sleep 1000 ms */
    }
}
