// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer espi Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/errno.h>
#include <linux/of_irq.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include "comm_knl_api.h"
#include "bt_protocol.h"
#include "physic_bt_comm.h"
#include "bt_adapter.h"
#include "bt_core.h"
#include "espi_lpc_bt.h"

static irqreturn_t espi_lpc_bt_isr(s32 irq, void *p)
{
    phy_bt_priv_s *priv = p;

    return physic_bt_irq_handler(priv);
}

static void espi_lpc_bt_ops_init(bt_dev_s *bt_dev)
{
    bt_dev->ops.init = physic_bt_init;
    bt_dev->ops.exit = physic_bt_exit;
    bt_dev->ops.read = physic_bt_recv_data;
    bt_dev->ops.write = physic_bt_send_data;
    bt_dev->ops.set_atn = physic_bt_set_sms_ant;
}

static s32 bt_on_lpc_raise(unsigned long para)
{
    bt_dev_s *bt_dev = (bt_dev_s *)(uintptr_t)para;
    u32 i;

    for (i = 0; i < ESPI_LPC_BT_MAX; i++) {
        (void)physic_bt_init(bt_dev->priv[i]);
    }

    return 0;
}

static void espi_lpc_irq_free(bt_dev_s *bt_dev)
{
    phy_bt_priv_s *priv_bt = NULL;
    u32 i;

    for (i = 0; i < bt_dev->priv_count; i++) {
        priv_bt = (phy_bt_priv_s *)(bt_dev->priv[i]);
        if (priv_bt->irq) {
            free_irq(priv_bt->irq, priv_bt);
        }
        priv_bt->irq = 0;
    }
}

static s32 espi_lpc_priv_resource_init(bt_dev_s *bt_dev)
{
    phy_bt_priv_s *priv_bt = NULL;
    u32 i, tmp_irq;

    for (i = 0; i < bt_dev->priv_count; i++) {
        bt_dev->priv[i] = devm_kzalloc(bt_dev->dev, sizeof(phy_bt_priv_s), GFP_KERNEL);
        if (!bt_dev->priv[i]) {
            LOG(LOG_ERROR, "bt priv alloc failed");
            return -ENOMEM;
        }
        priv_bt = (phy_bt_priv_s *)(bt_dev->priv[i]);

        if (bt_priv_init(bt_dev->dev, priv_bt, i)) {
            LOG(LOG_ERROR, "espi_lpc bt priv:%u init failed", i);
            return -ENODEV;
        }
    }

    for (i = 0; i < bt_dev->priv_count; i++) {
        priv_bt = (phy_bt_priv_s *)(bt_dev->priv[i]);
        tmp_irq = irq_of_parse_and_map(bt_dev->dev->of_node, i);
        if (!tmp_irq) {
            LOG(LOG_ERROR, "bt parse irq failed.");
            goto err_exit;
        }

        if (request_irq(tmp_irq, espi_lpc_bt_isr, 0, dev_name(bt_dev->dev), priv_bt)) {
            LOG(LOG_ERROR, "bt request irq%u failed.", tmp_irq);
            goto err_exit;
        }

        priv_bt->irq = tmp_irq;
    }

    return 0;

err_exit:
    espi_lpc_irq_free(bt_dev);
    return -ENODEV;
}

s32 espi_lpc_bt_init(bt_dev_s *bt_dev)
{
    subsys_rst_callbacks_s rst_handle = { NULL };

    bt_dev->priv_count = ESPI_LPC_BT_MAX;

    bt_dev->priv = devm_kzalloc(bt_dev->dev, sizeof(void *) * bt_dev->priv_count, GFP_KERNEL);
    if (!bt_dev->priv) {
        LOG(LOG_ERROR, "bt dev priv alloc failed");
        return -ENOMEM;
    }

    if (espi_lpc_priv_resource_init(bt_dev)) {
        LOG(LOG_ERROR, "espi_lpc bt resource init failed");
        return -ENOMEM;
    }

    espi_lpc_bt_ops_init(bt_dev);

    rst_handle.raise_handle = bt_on_lpc_raise;
    if (subsys_rst_callback_register(bt_dev->group_id ? SUBSYS_RST_HOST1 : SUBSYS_RST_HOST,
                                     CB_ID_BT, &rst_handle, (u64)(uintptr_t)bt_dev)) {
        LOG(LOG_ERROR, "register bt(%u) rst callback failed", bt_dev->group_id);
        espi_lpc_irq_free(bt_dev);
        return -EINVAL;
    }

    return 0;
}

void espi_lpc_bt_deinit(bt_dev_s *bt_dev)
{
    subsys_rst_callbacks_s rst_handle = { NULL };

    espi_lpc_irq_free(bt_dev);
    if (subsys_rst_callback_register(bt_dev->group_id ? SUBSYS_RST_HOST1 : SUBSYS_RST_HOST,
                                     CB_ID_BT, &rst_handle, 0)) {
        LOG(LOG_ERROR, "unregister bt(%u) rst callback failed", bt_dev->group_id);
    }
}