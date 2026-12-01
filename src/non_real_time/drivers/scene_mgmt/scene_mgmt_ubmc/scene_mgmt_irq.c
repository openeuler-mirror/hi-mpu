// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: irq init
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_comm.h"
#include "scene_mgmt_gmac.h"
#include "scene_mgmt_serdes.h"
#include "scene_mgmt_ubmc_usr_api.h"
#include "scene_mgmt_irq.h"

/* 数组的顺序要与dts的中断顺序一致 */
static struct scene_mgmt_irq_map_tag g_host_irq_map[] = {
    { "host_gmac_ecc",   host_gmac_ecc_irq_handle,        host_gmac_ecc_irq_enable,       0 },
    { "host_mdio_0",     NULL,                            NULL,                           0 },
    { "host_mdio_1",     NULL,                            NULL,                           0 },
    { "host_gmac2_tx",   NULL,                            NULL,                           0 },
    { "host_gmac2_rx",   NULL,                            NULL,                           0 },
    { "host_gmac2_err",  NULL,                            NULL,                           0 },
    { "host_gmac3_tx",   NULL,                            NULL,                           0 },
    { "host_gmac3_rx",   NULL,                            NULL,                           0 },
    { "host_gmac3_err",  NULL,                            NULL,                           0 },
    { "host_sata",       NULL,                            NULL,                           0 },
    { "hilink10cc_ecc",  serdes_hilink10_ecc_irq_handle,  serdes_hilink10_ecc_irq_enable, 0 },
};

static irqreturn_t host_irq_handle(s32 irq, void *data)
{
    struct scene_mgmt_priv *priv = data;
    struct host_irq_priv *irq_priv = &priv->irq_priv;
    u32 i;

    for (i = 0; i < irq_priv->irq_count; i++) {
        if (irq_priv->irq_map[i].num != (u32)irq) {
            continue;
        }

        if (irq_priv->irq_map[i].irq_proc != NULL) {
            return irq_priv->irq_map[i].irq_proc(irq, data);
        }

        return IRQ_HANDLED;
    }

    return IRQ_NONE;
}

s32 host_irq_init(struct scene_mgmt_priv *priv)
{
    struct device_node *node = priv->pdev->dev.of_node;
    struct host_irq_priv *irq_priv = &priv->irq_priv;
    struct of_phandle_args irq;
    u32 i, irq_num;
    s32 ret;

    /* 获取中断数量 */
    while (!of_irq_parse_one(node, irq_priv->irq_count, &irq)) {
        irq_priv->irq_count++;
    }

    if (irq_priv->irq_count != ARRAY_SIZE(g_host_irq_map)) {
        LOG(LOG_ERROR, "irq count expect(%u), actually(%u)", ARRAY_SIZE(g_host_irq_map), irq_priv->irq_count);
        irq_priv->irq_count = 0;
        return -EINVAL;
    }

    irq_priv->irq_map = g_host_irq_map;
    irq_priv->priv = priv;
    for (i = 0; i < irq_priv->irq_count; i++) {
        if (irq_priv->irq_map[i].irq_proc == NULL || irq_priv->irq_map[i].irq_enable == NULL) {
            continue;
        }

        irq_num = irq_of_parse_and_map(node, i);
        if (irq_num == 0) {
            LOG(LOG_ERROR, "parse_and_map irq failed, name: %s", irq_priv->irq_map[i].name);
            continue;
        }

        /* 注册中断 */
        ret = request_irq(irq_num, host_irq_handle, 0, irq_priv->irq_map[i].name, priv);
        if (ret != 0) {
            LOG(LOG_ERROR, "request_irq failed, name: %s, ret = %d", irq_priv->irq_map[i].name, ret);
            continue;
        }

        LOG(LOG_PRINT, "irq %s request success", irq_priv->irq_map[i].name);
        irq_priv->irq_map[i].num = irq_num;

        /* 开中断 */
        irq_priv->irq_map[i].irq_enable(true);
    }

    return 0;
}

void host_irq_free(struct scene_mgmt_priv *priv)
{
    struct host_irq_priv *irq_priv = &priv->irq_priv;
    u32 i;

    for (i = 0; i < irq_priv->irq_count; i++) {
        if (irq_priv->irq_map[i].num == 0) {
            continue;
        }

        /* 关中断 */
        irq_priv->irq_map[i].irq_enable(false);

        free_irq(irq_priv->irq_map[i].num, priv);
        irq_priv->irq_map[i].num = 0;
    }
}
