// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "usr_data.h"
#include "hilink_api.h"
#include "dfx_module_api.h"
#include "scene_mgmt_gmac.h"
#include "scene_mgmt_sata.h"
#include "scene_mgmt_serdes.h"
#include "scene_mgmt_uhub.h"
#include "scene_mgmt_irq.h"
#include "scene_mgmt_misc.h"
#include "scene_mgmt_usr_api.h"
#include "scene_mgmt_host_rst.h"

static const struct module_init_map_tag g_module_init_map[] = {
    { host_irq_init,   host_irq_free,   "host_irq" },
    { host_misc_init,  host_misc_exit,  "misc_dev" },
    { host_rst_init,   host_rst_exit,   "host_rst" },
};

static const struct module_dfx_map_tag g_module_dfx_map[] = {
    { serdes_dump, "serdes" },
    { host_gmac_dump, "host gmac" },
    { host_sata_dump, "host sata" },
    { host_uhub_dump, "host uhub" },
};

struct scene_mgmt_priv g_priv;

s32 scene_mgmt_hilink_loopback_enable(enum scene_mgmt_h10_macro_type macro_type, bool enable)
{
    return scene_mgmt_serdes_loopback_enable((u32)macro_type, (u32)enable);
}
EXPORT_SYMBOL(scene_mgmt_hilink_loopback_enable);

static void scene_mgmt_get_current_config(struct scene_mgmt_priv *priv)
{
    struct scene_mgmt_params *params = &priv->params;
    s32 ret;

    /* A55下不直接使用 h10_usage 和 h25_uasge, 只作为dfx使用， 因此不做参数检验 */
    ret = usr_data_read(SCENE_MGMT_H10_USAGE, &params->h10_usage);
    if (ret) {
        LOG(LOG_ERROR, "failed to read env param h10_usage, ret = %d", ret);
        params->h10_usage = H10_COMPUTING_SCENE_00;
    }

    ret = usr_data_read(SCENE_MGMT_H25_USAGE, &params->h25_usage);
    if (ret) {
        LOG(LOG_ERROR, "failed to read env param h25_usage");
        params->h25_usage = SCENE_MGMT_H25_USAGE_0;
    }

    params->host_type = scene_mgmt_get_host_type();
    params->scene_mode = scene_mgmt_get_scene_mode();
    return;
}

static void scene_mgmt_dfx_dump(void *arg)
{
    u32 i;

    KBOX_MSG(KBOX_DUMP, "host mode: %u, scene mode: %u\n",
             scene_mgmt_get_host_type(), scene_mgmt_get_scene_mode());
    KBOX_MSG(KBOX_DUMP, "h10_usage: %u, h25_usage: %u\n",
             g_priv.params.h10_usage, g_priv.params.h25_usage);
    KBOX_MSG(KBOX_DUMP, "host0 reseted: %u, host1 reseted: %u\n",
             scene_mgmt_get_host0_reset_done(), scene_mgmt_get_host1_reset_done());

    for (i = 0; i < ARRAY_SIZE(g_module_dfx_map); i++) {
        LOG(LOG_PRINT, "%s dfx dump", g_module_dfx_map[i].module_name);
        g_module_dfx_map[i].dfx_dump(&g_priv);
    }
    (void)arg; /* for code check */
}

static s32 scene_mgmt_remove(struct platform_device *pdev)
{
    struct scene_mgmt_priv *priv = platform_get_drvdata(pdev);
    u32 i;

    dfx_dump_unregister(DFX_DUMP_IDX_SCENE_MGMT);

    for (i = priv->params.module_num; i > 0; i--) {
        LOG(LOG_PRINT, "remove moudle: %s", priv->params.module_map_list[i - 1].module_name);
        priv->params.module_map_list[i - 1].module_exit_fun(priv);
    }

    return 0;
}

static s32 scene_mgmt_probe(struct platform_device *pdev)
{
    struct scene_mgmt_priv *priv = &g_priv;
    s32 ret;
    u32 i;

    (void)memset_s(priv, sizeof(struct scene_mgmt_priv), 0, sizeof(struct scene_mgmt_priv));

    priv->pdev = pdev;
    priv->params.module_map_list = g_module_init_map;
    priv->params.module_num = ARRAY_SIZE(g_module_init_map);
    scene_mgmt_get_current_config(priv);
    platform_set_drvdata(pdev, priv);

    scene_mgmt_show_params(priv);
    for (i = 0; i < priv->params.module_num; i++) {
        ret = priv->params.module_map_list[i].module_init_fun(priv);
        if (ret) {
            LOG(LOG_ERROR, "failed to init: %s", priv->params.module_map_list[i].module_name);
        }
    }

    ret = dfx_dump_register("scene_mgmt", DFX_DUMP_IDX_SCENE_MGMT, scene_mgmt_dfx_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "failed to register scene_mgmt dfx dump, ret = %d", ret);
    }

    return 0;
}

static const struct of_device_id g_scene_mgmt_match[] = {
    { .compatible = "hisilicon, hisi-scene_mgmt" }, {}
};

static struct platform_driver g_scene_mgmt_driver = {
    .driver = {
        .name = DEV_SCENE_MGMT_KER_NAME,
        .of_match_table = g_scene_mgmt_match,
    },

    .probe = scene_mgmt_probe,
    .remove = scene_mgmt_remove,
};
module_platform_driver(g_scene_mgmt_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("scene mgmt driver");
