// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "usr_data.h"
#include "hilink_api.h"
#include "scene_mgmt_gmac.h"
#include "scene_mgmt_sata.h"
#include "scene_mgmt_sgpio.h"
#include "scene_mgmt_serdes.h"
#include "scene_mgmt_uhub.h"
#include "scene_mgmt_gpu.h"
#include "scene_mgmt_irq.h"
#include "scene_mgmt_misc.h"
#include "scene_mgmt_wq.h"
#include "scene_mgmt_usr_api.h"
#include "scene_mgmt.h"

static ulong g_bypass = 0;
module_param(g_bypass, ulong, S_IRUGO);
MODULE_PARM_DESC(g_bypass, "bypass some modules, default=0\n\
                    bit 0: interrupt      \n\
                    bit 1: gmac           \n\
                    bit 2: sata           \n\
                    bit 3: uhub           \n\
                    bit 4: gpu            \n\
                    bit 5: misc           \n\
                    bit 6: scheduled task \n\
                    bit 7: serdes         \n\
                    bit 8: sgpio ");

static uint g_scene_mode = 1;
module_param(g_scene_mode, uint, S_IRUGO);
MODULE_PARM_DESC(g_scene_mode, "0:bmc scenario, 1:ic scenario, default=0");

static u32 g_host_type = 0;
module_param(g_host_type, uint, S_IRUGO);
MODULE_PARM_DESC(g_host_type, "g_host_type, 0:Single Host mode, 1:Dual Hosts mode, default=0");

/* 中断使能模块参数, bit顺序和dts中的中断顺序一致 */
static ulong g_irq_enable = 0x1;
module_param(g_irq_enable, ulong, S_IRUGO);
MODULE_PARM_DESC(g_irq_enable, "enable some irqs, default=0x1\n\
                    bit 0: host_gmac_ecc    \n\
                    bit 1: host_mdio_0      \n\
                    bit 2: host_mdio_1      \n\
                    bit 3: host_gmac2_tx    \n\
                    bit 4: host_gmac2_rx    \n\
                    bit 5: host_gmac2_err   \n\
                    bit 6: host_gmac3_tx    \n\
                    bit 7: host_gmac3_rx    \n\
                    bit 8: host_gmac3_err   \n\
                    bit 9: host_sata        \n\
                    bit 10: host_gpu_vce     ");

static u32 g_h10_usage = 9; /* H10_INDUSTRY_CTRL_SCENE_00 */
module_param(g_h10_usage, uint, S_IRUGO);
MODULE_PARM_DESC(g_h10_usage, "g_h10_usage, default=1\n\
                    1: H10_COMPUTING_SCENE_00   \n\
                    2: H10_COMPUTING_SCENE_01   \n\
                    3: H10_COMPUTING_SCENE_02   \n\
                    4: H10_STORAGE_SCENE_00     \n\
                    5: H10_STORAGE_SCENE_01     \n\
                    6: H10_TCE_SCENE_00         \n\
                    7: H10_TCE_SCENE_01         \n\
                    8: H10_CJB_SCENE_00         \n\
                    9: H10_INDUSTRY_CTRL_SCENE_00");

static u32 g_h25_usage = 5;
module_param(g_h25_usage, uint, S_IRUGO);
MODULE_PARM_DESC(g_h25_usage, "g_h25_usage, default=0   \n\
                    0: 1X2: pcie0 EP                    \n\
                    1: 2X1: pcie0 EP + pcie1 EP         \n\
                    2: 2X1: pcie0 EP + pcie1 RC         \n\
                    3: 1X2: pcie0 EP + pcie1 NONE         \n\
                    4: 2X1: pcie0 NONE + pcie1 EP         \n\
                    5: 2X1: pcie0 NONE + pcie1 RC         \n\
                    6: 2X1: pcie0 NONE + pcie1 NONE");

static const struct scene_mgmt_scene_tag g_scene_map[] = {
    [SCENE_MGMT_H25_USAGE_0] = {SCENE_MGMT_SINGLE_HOST, SCENE_MGMT_BMC_MODE, H25_PCIE_MODE_1X2},
    [SCENE_MGMT_H25_USAGE_1] = {SCENE_MGMT_DUAL_HOST,   SCENE_MGMT_BMC_MODE, H25_PCIE_MODE_2X1},
    [SCENE_MGMT_H25_USAGE_2] = {SCENE_MGMT_DUAL_HOST,   SCENE_MGMT_BMC_MODE, H25_PCIE_MODE_2X1},
    [SCENE_MGMT_H25_USAGE_3] = {SCENE_MGMT_SINGLE_HOST, SCENE_MGMT_BMC_MODE, H25_PCIE_MODE_1X2},
    [SCENE_MGMT_H25_USAGE_4] = {SCENE_MGMT_DUAL_HOST,   SCENE_MGMT_BMC_MODE, H25_PCIE_MODE_2X1},
    [SCENE_MGMT_H25_USAGE_5] = {SCENE_MGMT_SINGLE_HOST, SCENE_MGMT_IC_MODE,  H25_PCIE_MODE_2X1},
    [SCENE_MGMT_H25_USAGE_6] = {SCENE_MGMT_SINGLE_HOST, SCENE_MGMT_IC_MODE,  H25_PCIE_MODE_2X1},
};

struct scene_mgmt_priv g_priv;
static struct module_init_map_tag g_module_init_map[] = {
    { host_serdes_init, host_serdes_exit, NULL,                 NULL, SCENE_MGMT_BYPASS_SERDES, false, "serdes" },
    { host_gmac_init,  host_gmac_exit,  host_gmac_service_task, NULL, SCENE_MGMT_BYPASS_GMAC, false, "host_gmac" },
    { host_uhub_init,  host_uhub_exit,  NULL,                   host_uhub_dump,
        SCENE_MGMT_BYPASS_USB, false, "host_uhub" },
    { host_sata_init,  host_sata_exit,  NULL,                   NULL, SCENE_MGMT_BYPASS_SATA, false, "host_sata" },
    { host_gpu_init,   host_gpu_exit,   NULL,                   NULL, SCENE_MGMT_BYPASS_GPU, false, "host_gpu" },
    { host_irq_init,   host_irq_free,   NULL,                   NULL, SCENE_MGMT_BYPASS_IRQ, false, "host_irq" },
    { host_misc_init,  host_misc_exit,  NULL,                   NULL, SCENE_MGMT_BYPASS_MISC, false, "misc_dev" },
    { host_wq_init,    host_wq_exit,    NULL,                   NULL, SCENE_MGMT_BYPASS_WQ, false, "work_queue"},
    { host_sgpio_init, host_sgpio_exit, NULL,                   NULL, SCENE_MGMT_BYPASS_SGPIO, false, "host_sgpio"}
};

s32 host_pcie_int_pf_num_init(pcie_int_pf_num_cfg0_u cfg0, pcie_int_pf_num_cfg1_u cfg1)
{
    s32 ret;

    ret = host_subsys_reg_write(HOST_SUB_CSR_PCIE_INT_PF_NUM_CFG0, cfg0.val);
    if (ret) {
        LOG(LOG_ERROR, "host subsys reg write PCIE_INT_PF_NUM_CFG0 failed");
        return ret;
    }

    ret = host_subsys_reg_write(HOST_SUB_CSR_PCIE_INT_PF_NUM_CFG1, cfg1.val);
    if (ret) {
        LOG(LOG_ERROR, "host subsys reg write PCIE_INT_PF_NUM_CFG1 failed");
        return ret;
    }

    ret = host_subsys_reg_read_write(HOST_SUB_CSR_SATA_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                     (cfg0.bits.sata_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_SGMII0_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg0.bits.sgmii0_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_SGMII1_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg0.bits.sgmii1_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_UHUB0_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg0.bits.uhub0_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_UHUB1_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg0.bits.uhub1_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_UHUB2_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg1.bits.uhub2_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_UHUB3_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg1.bits.uhub3_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_USB3_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg1.bits.usb3_pf << PCIE_USRER_PF_BIT_SHIFT));
    ret += host_subsys_reg_read_write(HOST_SUB_CSR_USB2_PCIE_THROUGH, PCIE_USRER_PF_NUM_MASK,
                                      (cfg1.bits.usb2_pf << PCIE_USRER_PF_BIT_SHIFT));
    return ret;
}
EXPORT_SYMBOL(host_pcie_int_pf_num_init);

static void scene_mgmt_show_params(struct scene_mgmt_priv *priv)
{
    struct scene_mgmt_params *params = &priv->params;

    LOG(LOG_PRINT, "host mode: %u, scene mode: %u, bypass: %#x, irq_enable: %#x",
        scene_mgmt_get_host_type(), scene_mgmt_get_scene_mode(), params->bypass_bitmap, params->irq_enable_bitmap);
    LOG(LOG_PRINT, "h10_usage: %u, h25_usage: %u", params->h10_usage, params->h25_usage);
}

static s32 scene_mgmt_all_params(struct scene_mgmt_priv *priv)
{
    struct scene_mgmt_params *params = &priv->params;

    params->module_map_list = g_module_init_map;
    params->module_num = ARRAY_SIZE(g_module_init_map);

    if (g_host_type != SCENE_MGMT_SINGLE_HOST && g_host_type != SCENE_MGMT_DUAL_HOST) {
        LOG(LOG_ERROR, "The value(%u) of parameter g_host_type is unsupported.", g_host_type);
        return -EINVAL;
    }

    if (g_scene_mode != SCENE_MGMT_BMC_MODE && g_scene_mode != SCENE_MGMT_IC_MODE) {
        LOG(LOG_ERROR, "The value(%u) of parameter g_scene_mode is unsupported.", g_scene_mode);
        return -EINVAL;
    }

    if (g_h10_usage <= H10_SAMPLE_TEST_00 ||  g_h10_usage >= H10_APP_MODE_END) {
        LOG(LOG_ERROR, "The value(%u) of parameter g_h10_usage is unsupported.", g_h10_usage);
        return -EINVAL;
    }

    if (g_h25_usage > SCENE_MGMT_H25_USAGE_MAX) {
        LOG(LOG_ERROR, "The value(%u) of parameter g_h25_usage is unsupported.", g_h25_usage);
        return -EINVAL;
    }

    /* 工控场景bypass host gmac */
    if (g_scene_mode) {
        g_bypass |= SCENE_MGMT_BYPASS_GMAC;
    }

    params->scene_mode = g_scene_mode;
    params->host_type = g_host_type;
    params->bypass_bitmap = g_bypass;
    params->irq_enable_bitmap = g_irq_enable;
    params->h10_usage = g_h10_usage;
    params->h25_usage = g_h25_usage;

    priv->scene_map = g_scene_map;

    return 0;
}

u32 scene_mgmt_get_h25_usage(void)
{
    return g_priv.params.h25_usage;
}
EXPORT_SYMBOL(scene_mgmt_get_h25_usage);

s32 scene_mgmt_hilink_loopback_enable(enum scene_mgmt_h10_macro_type macro_type, bool enable)
{
    return scene_mgmt_serdes_loopback_enable(&g_priv, macro_type, enable);
}
EXPORT_SYMBOL(scene_mgmt_hilink_loopback_enable);

static void scene_mgmt_hw_config(struct scene_mgmt_priv *priv)
{
    u_boot_define_reg reg;

    sysctrl_reg_read(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, &reg.val);
    reg.bits.host_mode = priv->params.host_type;
    reg.bits.scene_mode = priv->params.scene_mode;
    (void)sysctrl_reg_write(SYSCTRL_CSR_BOOT_DEFINE_REG_OFFSET_ADDR, reg.val);
}

static s32 scene_mgmt_remove(struct platform_device *pdev)
{
    struct scene_mgmt_priv *priv = platform_get_drvdata(pdev);
    struct scene_mgmt_params *params = &priv->params;
    unsigned int i = priv->params.module_num;

    while (i-- > 0) {
        if (scene_mgmt_is_bypass(priv, params->module_map_list[i].bypass_bit)) {
            continue;
        }

        if (priv->params.module_map_list[i].init_succ == false) {
            continue;
        }

        LOG(LOG_PRINT, "remove moudle: %s", params->module_map_list[i].module_name);
        params->module_map_list[i].module_exit_fun(priv);
    }

    return 0;
}

static s32 scene_mgmt_probe(struct platform_device *pdev)
{
    struct scene_mgmt_priv *priv = &g_priv;
    s32 ret;
    u8 i;

    (void)memset_s(priv, sizeof(struct scene_mgmt_priv), 0,
                   sizeof(struct scene_mgmt_priv));
    ret = scene_mgmt_all_params(priv);
    if (ret) {
        return ret;
    }

    priv->pdev = pdev;
    platform_set_drvdata(pdev, priv);
    scene_mgmt_hw_config(priv);
    scene_mgmt_show_params(priv);
    for (i = 0; i < priv->params.module_num; i++) {
        if (scene_mgmt_is_bypass(priv, priv->params.module_map_list[i].bypass_bit)) {
            LOG(LOG_PRINT, "bypass moudle: %s", priv->params.module_map_list[i].module_name);
            continue;
        }

        LOG(LOG_PRINT, "init moudle: %s", priv->params.module_map_list[i].module_name);
        ret = priv->params.module_map_list[i].module_init_fun(priv);
        if (ret < 0) {
            /* 单模块初始化失败不退出， 继续初始化其余模块 */
            LOG(LOG_ERROR, "moudle %s init fail!", priv->params.module_map_list[i].module_name);
            continue;
        }

        priv->params.module_map_list[i].init_succ = true;
    }

    return 0;
}

static const struct of_device_id g_scene_mgmt_match[] = {
    { .compatible = "hisilicon, hisi-host-init" }, {}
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
