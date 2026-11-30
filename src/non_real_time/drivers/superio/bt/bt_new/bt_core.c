// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer core Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include "comm_knl_api.h"
#include "bdinfo.h"
#include "bt_adapter.h"
#include "pcie/pcie_bt.h"
#include "ucmi/ucmi_bt.h"
#include "espi_lpc/espi_lpc_bt.h"
#include "localbus/localbus_bt.h"
#include "bt_protocol.h"
#include "physic_bt_comm.h"
#include "bt_core.h"

static u32 g_bt_type = BT_ESPI;
module_param(g_bt_type, uint, 0400);
MODULE_PARM_DESC(g_bt_type, "bt type select");

static bool bt_check_if_use(bt_type_e bt_type)
{
    s32 val;

    val = bdinfo_get_host_pchproto();
    if (val && (bt_type == BT_ESPI) && (bt_type == g_bt_type)) {
        return true;
    } else if ((!val) && (bt_type != BT_ESPI) && (bt_type == g_bt_type)) {
        return true;
    } else {
        return false;
    }
}

static s32 bt_init_from_type(bt_dev_s *bt_dev, bt_type_e bt_type)
{
    switch (bt_type) {
        case BT_LPC:
        case BT_ESPI:
            return espi_lpc_bt_init(bt_dev);
        case BT_UCMI:
            return ucmi_bt_init(bt_dev);
        case BT_PCIE:
            return pcie_bt_init(bt_dev);
        case BT_LOCALBUS:
            return localbus_bt_init(bt_dev);
        default:
            LOG(LOG_ERROR, "invalid bt type:%u", bt_type);
            return -EINVAL;
    }

    return 0;
}

static void bt_deinit_from_type(bt_dev_s *bt_dev, bt_type_e bt_type)
{
    switch (bt_type) {
        case BT_LPC:
        case BT_ESPI:
            espi_lpc_bt_deinit(bt_dev);
            break;
        case BT_UCMI:
            ucmi_bt_deinit(bt_dev);
            break;
        case BT_PCIE:
            pcie_bt_deinit(bt_dev);
            break;
        case BT_LOCALBUS:
            localbus_bt_deinit(bt_dev);
            break;
        default:
            LOG(LOG_ERROR, "invalid bt type:%u", bt_type);
    }

    return;
}

static s32 bt_dev_open(struct inode *inode, struct file *filp)
{
    cdev_st *cdev_tmp = container_of(inode->i_cdev, cdev_st, cdev);
    bt_dev_s *bt_dev = NULL;

    bt_dev = container_of(cdev_tmp, bt_dev_s, bt_cdev);
    if (bt_dev) {
        filp->private_data = bt_dev;
    } else {
        LOG(LOG_ERROR, "bt file can not find");
        filp->private_data = NULL;
        return -ENODEV;
    }

    return 0;
}

static long bt_ioctl(struct file *pfile, unsigned int cmd, unsigned long arg)
{
    bt_dev_s *bt_dev = NULL;

    bt_dev = pfile->private_data;
    if (!bt_dev) {
        LOG(LOG_ERROR, "can not find bt dev");
        return -ENODEV;
    }

    switch (cmd) {
        case BT_CMD_INIT:
            return bt_adapter_init(bt_dev, arg);
        case BT_CMD_CLOSE:
            return bt_adapter_exit(bt_dev, arg);
        case BT_CMD_READ:
            return bt_adapter_read(bt_dev, arg);
        case BT_CMD_WRITE:
            return bt_adapter_write(bt_dev, arg);
        case BT_CMD_SETATN:
            return bt_adapter_async_notify(bt_dev, arg);
        default:
            LOG(LOG_ERROR, "bt cmd(%u) isn't support.", _IOC_NR(cmd));
            return -EINVAL;
    }

    return 0;
}

static const struct file_operations g_bt_fops = {
    .open = bt_dev_open,
    .unlocked_ioctl = bt_ioctl,
    .owner = THIS_MODULE,
};

static int bt_core_probe(struct platform_device *pdev)
{
    bt_dev_s *bt_dev = NULL;
    s32 ret;

    bt_dev = devm_kzalloc(&pdev->dev, sizeof(bt_dev_s), GFP_KERNEL);
    if (!bt_dev) {
        return -ENOMEM;
    }

    ret = of_property_read_u32(pdev->dev.of_node, "group", &(bt_dev->group_id));
    if (ret || bt_dev->group_id >= BT_MAX_GROUP) {
        LOG(LOG_ERROR, "dts group parameter is incorrect,ret(%d), id(%u).", ret, bt_dev->group_id);
        return -ENODEV;
    }

    ret = of_property_read_u32(pdev->dev.of_node, "bt_type", &(bt_dev->bt_type));
    if (ret || bt_dev->bt_type >= BDINFO_HOST_PCHPROTO_UNKNOWN) {
        LOG(LOG_ERROR, "dts bt_type parameter is incorrect,ret(%d), bt_type(%u).", ret, bt_dev->bt_type);
        return -ENODEV;
    }

    if (!bt_check_if_use(bt_dev->bt_type)) {
        devm_kfree(&pdev->dev, bt_dev);
        return 0;
    }

    bt_dev->dev = &pdev->dev;

    ret = bt_init_from_type(bt_dev, bt_dev->bt_type);
    if (ret) {
        LOG(LOG_ERROR, "bt type:%u group:%u init failed", bt_dev->bt_type, bt_dev->group_id);
        return ret;
    }

    ret = comm_init_dev(&bt_dev->bt_cdev, &g_bt_fops, bt_dev->group_id ? "bt1" : "bt");
    if (ret) {
        bt_deinit_from_type(bt_dev, bt_dev->bt_type);
        LOG(LOG_ERROR, "btc comm_init_dev failed(%d)!", ret);
        return ret;
    }

    platform_set_drvdata(pdev, bt_dev);
    LOG(LOG_PRINT, "bt type:%u group:%u init success", bt_dev->bt_type, bt_dev->group_id);

    return 0;
}

static int bt_remove(struct platform_device *pdev)
{
    bt_dev_s *bt_dev = platform_get_drvdata(pdev);

    if (bt_dev) {
        comm_cleanup_dev(&bt_dev->bt_cdev);
        bt_deinit_from_type(bt_dev, bt_dev->bt_type);
    }
    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id g_bt_match[] = {
    { .compatible = "hisilicon,ucmi,bt" },
    { .compatible = "hisilicon,lpc,bt" },
    { .compatible = "hisilicon,espi,bt" },
    { .compatible = "hisilicon,pcie,btc" },
    { .compatible = "hisilicon,localbus,btc" },
    {}
};

static struct platform_driver g_bt_driver = {
    .driver = {
        .name = "bt_new",
        .of_match_table = g_bt_match,
    },

    .probe = bt_core_probe,
    .remove = bt_remove,
};
module_platform_driver(g_bt_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("HiSilicon bt controller driver");