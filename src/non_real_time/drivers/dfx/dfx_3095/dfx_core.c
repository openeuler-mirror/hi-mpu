// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx callback framework interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include "comm_knl_api.h"
#include "dfx_callback_framework.h"
#include "dfx_info_record/dfx_dump_adapter.h"
#include "dfx_lastword_record/dfx_lastword_adapter.h"
#include "dfx_misc_func/dfx_misc.h"
#include "dfx_misc_func/dfx_misc_gmac.h"
#include "dfx_misc_func/dfx_misc_vce.h"
#include "dfx_pcie/dfx_pcie.h"
#include "dfx_ddr/dfx_ddr.h"
#include "dfx_core.h"

static dfx_core_mgn_s g_dfx_mgn = { 0 };

s32 dfx_core_register_user_func(dfx_user_func_s *func, u32 func_num)
{
    u32 i;

    if (down_interruptible(&g_dfx_mgn.dfx_access_sem)) {
        LOG(LOG_ERROR, "dfx down_interruptible err");
        return -EBUSY;
    }

    if ((func_num > DFX_CORE_MAX_FUNC) || (g_dfx_mgn.func_table.total > DFX_CORE_MAX_FUNC - func_num)) {
        LOG(LOG_ERROR, "dfx register user func error, func num is full.");
        up(&g_dfx_mgn.dfx_access_sem);
        return -ENOMEM;
    }

    for (i = 0; i < func_num; i++) {
        g_dfx_mgn.func_table.user_func[g_dfx_mgn.func_table.total + i].command = func[i].command;
        g_dfx_mgn.func_table.user_func[g_dfx_mgn.func_table.total + i].routine = func[i].routine;
    }

    g_dfx_mgn.func_table.total += func_num;
    up(&g_dfx_mgn.dfx_access_sem);

    return 0;
}

static long dfx_core_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    s32 ret = -EINVAL;
    u32 i;

    if (down_interruptible(&g_dfx_mgn.dfx_access_sem)) {
        LOG(LOG_ERROR, "dfx down_interruptible err");
        return -EBUSY;
    }

    for (i = 0; i < g_dfx_mgn.func_table.total; i++) {
        if (g_dfx_mgn.func_table.user_func[i].command == cmd) {
            ret = g_dfx_mgn.func_table.user_func[i].routine(cmd, arg);
            break;
        }
    }
    up(&g_dfx_mgn.dfx_access_sem);

    return ret;
}

const struct file_operations g_dfx_core_ops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = dfx_core_ioctl,
};

static s32 dfx_core_inner_init(dfx_core_priv_s *priv)
{
    s32 ret;

    ret = dfx_misc_vce_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx vce init failed!, ret:%d", ret);
        return ret;
    }

    ret = dfx_ddr_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx ddr init failed!, ret:%d", ret);
        return ret;
    }

    ret = dfx_pcie_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx pcie init failed!, ret:%d", ret);
        return ret;
    }

    ret = dfx_dump_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx dump init failed!, ret:%d", ret);
        return ret;
    }

    ret = dfx_lastword_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx lastword init failed!, ret:%d", ret);
        goto lastword_err;
    }

    ret = dfx_misc_init();
    if (ret) {
        LOG(LOG_ERROR, "dfx misc init failed!, ret:%d", ret);
        goto misc_err;
    }

    ret = dfx_misc_gmac_init(priv);
    if (ret) {
        LOG(LOG_ERROR, "dfx gmac init failed!, ret:%d", ret);
        goto misc_gmac_err;
    }

    return 0;

misc_gmac_err:
    dfx_misc_exit();
misc_err:
    dfx_lastword_exit();
lastword_err:
    dfx_dump_exit();
    return ret;
}

static void dfx_core_inner_exit(dfx_core_priv_s *priv)
{
    dfx_misc_gmac_exit(priv);
    dfx_pcie_exit();
    dfx_misc_exit();
    dfx_lastword_exit();
    dfx_dump_exit();
}

static s32 __init dfx_core_init(dfx_core_priv_s *priv)
{
    init_mutex(&g_dfx_mgn.dfx_access_sem);

    if (dfx_core_inner_init(priv)) {
        LOG(LOG_ERROR, "dfx core inner init failed!");
        return -EFAULT;
    }

    if (comm_init_dev(&g_dfx_mgn.dfx_cdev, &g_dfx_core_ops, DEV_DFX_CORE_NAME)) {
        LOG(LOG_ERROR, "dfx_dev creat dev failed!");
        dfx_core_inner_exit(priv);
        return -EFAULT;
    }

    return 0;
}

static void __exit dfx_core_exit(dfx_core_priv_s *priv)
{
    comm_cleanup_dev(&g_dfx_mgn.dfx_cdev);

    if (priv) {
        dfx_core_inner_exit(priv);
    }
}

static s32 dfx_core_remove(struct platform_device *pdev)
{
    dfx_core_priv_s *priv = platform_get_drvdata(pdev);

    dfx_core_exit(priv);

    return 0;
}

static s32 dfx_core_probe(struct platform_device *pdev)
{
    dfx_core_priv_s *priv;

    priv = devm_kzalloc(&pdev->dev, sizeof(dfx_core_priv_s), GFP_KERNEL);
    if (priv == NULL) {
        LOG(LOG_ERROR, "dfx core probe failed, failed to kzalloc mem!");
        return -ENOMEM;
    }

    priv->pdev = pdev;
    platform_set_drvdata(pdev, priv);

    return dfx_core_init(priv);
}

static const struct of_device_id g_dfx_core_match[] = {
    { .compatible = "hisilicon, hisi-hp-init" }, {}
};

static struct platform_driver g_dfx_core_driver = {
    .driver = {
        .name = DEV_DFX_CORE_NAME,
        .of_match_table = g_dfx_core_match,
    },

    .probe = dfx_core_probe,
    .remove = dfx_core_remove,
};
module_platform_driver(g_dfx_core_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("dfx driver");