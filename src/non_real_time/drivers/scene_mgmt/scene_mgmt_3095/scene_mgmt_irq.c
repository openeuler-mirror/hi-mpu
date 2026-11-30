// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: irq init
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_comm.h"
#include "scene_mgmt_gmac.h"
#include "scene_mgmt_sata.h"
#include "scene_mgmt_uhub.h"
#include "scene_mgmt_gpu.h"
#include "scene_mgmt_serdes.h"
#include "scene_mgmt_usr_api.h"
#include "scene_mgmt_irq.h"

static const char *g_host_irq_name_str_map[] = {
    [HOST_IRQ_GMAC_ECC] = "host_gmac_ecc",
    [HOST_IRQ_MDIO_0] = "host_mdio_0",
    [HOST_IRQ_MDIO_1] = "host_mdio_1",
    [HOST_IRQ_GMAC2_TX] = "host_gmac2_tx",
    [HOST_IRQ_GMAC2_RX] = "host_gmac2_rx",
    [HOST_IRQ_GMAC2_ERR] = "host_gmac2_err",
    [HOST_IRQ_GMAC3_TX] = "host_gmac3_tx",
    [HOST_IRQ_GMAC3_RX] = "host_gmac3_rx",
    [HOST_IRQ_GMAC3_ERR] = "host_gmac3_err",
    [HOST_IRQ_SATA] = "host_sata",
    [HOST_IRQ_SERDES] = "hilink10cc_ecc",
    [HOST_IRQ_MAX] = "unknow",
};

/* 数组的顺序要与dts的中断顺序一致 */
static struct scene_mgmt_irq_map_tag g_host_irq_map[] = {
    { HOST_IRQ_GMAC_ECC,   SCENE_MGMT_BYPASS_GMAC,   host_gmac_ecc_irq_handle       },
    { HOST_IRQ_MDIO_0,     SCENE_MGMT_BYPASS_GMAC,   host_gmac_mdio_0_irq_handle    },
    { HOST_IRQ_MDIO_1,     SCENE_MGMT_BYPASS_GMAC,   host_gmac_mdio_1_irq_handle    },
    { HOST_IRQ_GMAC2_TX,   SCENE_MGMT_BYPASS_GMAC,   NULL                           }, /* 只打印日志 */
    { HOST_IRQ_GMAC2_RX,   SCENE_MGMT_BYPASS_GMAC,   NULL                           }, /* 只打印日志 */
    { HOST_IRQ_GMAC2_ERR,  SCENE_MGMT_BYPASS_GMAC,   NULL                           }, /* 只打印日志 */
    { HOST_IRQ_GMAC3_TX,   SCENE_MGMT_BYPASS_GMAC,   NULL                           }, /* 只打印日志 */
    { HOST_IRQ_GMAC3_RX,   SCENE_MGMT_BYPASS_GMAC,   NULL                           }, /* 只打印日志 */
    { HOST_IRQ_GMAC3_ERR,  SCENE_MGMT_BYPASS_GMAC,   NULL                           }, /* 只打印日志 */
    { HOST_IRQ_SATA,       SCENE_MGMT_BYPASS_SATA,   NULL                           }, /* 只打印日志 */
    { HOST_IRQ_SERDES,     SCENE_MGMT_BYPASS_SERDES, serdes_hilink10_ecc_irq_handle },
};

/* 若模块参数中该中断被禁用或者中断所属模块被bypass, 则该中断被禁用 */
bool scene_mgmt_irq_is_disabled(struct scene_mgmt_priv *priv, enum scene_mgmt_irq_name name)
{
    u32 i;

    for (i = 0; i < ARRAY_SIZE(g_host_irq_map); i++) {
        if (g_host_irq_map[i].name == name) {
            return !test_bit(i, &priv->params.irq_enable_bitmap);
        }
    }

    return true;
}

static const char* scene_mgmt_irq_name_str(const struct scene_mgmt_irq_map_tag* irq_tag)
{
    int name = irq_tag->name;

    if (name >= HOST_IRQ_MAX || g_host_irq_name_str_map[name] == NULL) {
        return g_host_irq_name_str_map[HOST_IRQ_MAX];
    }

    return g_host_irq_name_str_map[name];
}

static irqreturn_t host_irq_handle(s32 irq, void *data)
{
    struct scene_mgmt_priv *priv = data;
    struct host_irq_priv *irq_priv = &priv->irq_priv;
    s32 i;

    if (irq < 0) {
        LOG(LOG_ERROR, "invalid irq number: %d", irq);
        return IRQ_NONE;
    }

    for (i = 0; i < irq_priv->irq_count; i++) {
        if (irq_priv->irq_map[i].num == (u32)irq) {
            LOG(LOG_PRINT, "recv irq: %u, name: %s", irq, scene_mgmt_irq_name_str(&irq_priv->irq_map[i]));
            if (irq_priv->irq_map[i].irq_proc == NULL) {
                return IRQ_HANDLED;
            }

            return irq_priv->irq_map[i].irq_proc(irq, data);
        }
    }

    LOG(LOG_ERROR, "recv an unknown irq: %u", irq);
    return IRQ_NONE;
}

s32 host_irq_init(struct scene_mgmt_priv *priv)
{
    struct device_node *node = priv->pdev->dev.of_node;
    struct host_irq_priv *irq_priv = &priv->irq_priv;
    struct of_phandle_args irq;
    s32 i;
    u32 irq_num;
    s32 ret;

    /* 获取中断数量 */
    while (!of_irq_parse_one(node, irq_priv->irq_count, &irq)) {
        irq_priv->irq_count++;
    }

    if (irq_priv->irq_count != ARRAY_SIZE(g_host_irq_map)) {
        LOG(LOG_ERROR, "irq count expect(%u), actually(%u)", ARRAY_SIZE(g_host_irq_map),  irq_priv->irq_count);
        irq_priv->irq_count = 0;
        return -EINVAL;
    }

    irq_priv->irq_map = g_host_irq_map;
    for (i = 0; i < irq_priv->irq_count; i++) {
        /* 若模块参数中该中断被禁用或者中断所属模块被bypass, 则不申请改中断 */
        if (scene_mgmt_irq_is_disabled(priv, irq_priv->irq_map[i].name)) {
            continue;
        }

        irq_num = irq_of_parse_and_map(node, i);
        if (irq_num == 0) {
            LOG(LOG_ERROR, "parse_and_map irq failed, name: %s", scene_mgmt_irq_name_str(&irq_priv->irq_map[i]));
            continue;
        }

        /* 注册中断 */
        ret = request_irq(irq_num, host_irq_handle, 0, scene_mgmt_irq_name_str(&irq_priv->irq_map[i]), priv);
        if (ret != 0) {
            LOG(LOG_ERROR, "request_irq failed, name: %s, ret = %d",
                scene_mgmt_irq_name_str(&irq_priv->irq_map[i]), ret);
            irq_dispose_mapping(irq_num);
            continue;
        }

        LOG(LOG_PRINT, "irq %s request success", scene_mgmt_irq_name_str(&irq_priv->irq_map[i]));
        irq_priv->irq_map[i].num = irq_num;
    }

    return 0;
}

void host_irq_free(struct scene_mgmt_priv *priv)
{
    struct host_irq_priv *irq_priv = &priv->irq_priv;
    s32 i;

    for (i = 0; i < irq_priv->irq_count; i++) {
        if (irq_priv->irq_map[i].num == 0) {
            continue;
        }

        free_irq(irq_priv->irq_map[i].num, priv);
        irq_dispose_mapping(irq_priv->irq_map[i].num);
        irq_priv->irq_map[i].num = 0;
    }
}
