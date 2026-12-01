// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/ioctl.h>
#include <linux/jiffies.h>
#include <linux/kthread.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/poll.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include <linux/stat.h>

#include "comm_knl_api.h"
#include "mctp_usr_api.h"
#include "log_api.h"
#include "mctp_int.h"
#include "mctp_hw.h"
#include "mctp_reg_ctrl.h"
#include "mctp_config.h"
#include "mctp_priv.h"
#include "dfx_module_api.h"
#include "mctp_core.h"

static uint g_mctp0_mode = EP_MODE;
module_param(g_mctp0_mode, uint, S_IRUGO);
MODULE_PARM_DESC(g_mctp0_mode, "mctp0 mode: 0, EP mode; 1, RC mode.");
static uint g_mctp1_mode = EP_MODE;
module_param(g_mctp1_mode, uint, S_IRUGO);
MODULE_PARM_DESC(g_mctp1_mode, "mctp1 mode: 0, EP mode; 1, RC mode.");
static uint g_mctp0_enable = 1;
module_param(g_mctp0_enable, uint, S_IRUGO);
MODULE_PARM_DESC(g_mctp0_enable, "mctp0 enable: 0, disable; 1, enable.");
static uint g_mctp1_enable = 1;
module_param(g_mctp1_enable, uint, S_IRUGO);
MODULE_PARM_DESC(g_mctp1_enable, "mctp1 enable: 0, disable; 1, enable.");


u32 get_mctp0_mode(void)
{
    return g_mctp0_mode;
}

u32 get_mctp1_mode(void)
{
    return g_mctp1_mode;
}

static s32 mctp_open(struct inode *inode, struct file *filp)
{
    mctp_device_s *mctp_dev = NULL;
    cdev_st *cdev_tmp = container_of(inode->i_cdev, cdev_st, cdev);
 
    mctp_dev = container_of(cdev_tmp, mctp_device_s, mctp_cdev);
    if (mctp_dev) {
        filp->private_data = mctp_dev;
    } else {
        LOG(LOG_ERROR, "mctp file can not find");
        filp->private_data = NULL;
        return -ENODEV;
    }
 
    return 0;
}
 
static s32 mctp_release(struct inode *inode, struct file *filp)
{
    filp->private_data = NULL;
 
    return 0;
}

static s32 mctp_ioctl_ops_check(mctp_device_s *mctp_dev)
{
    if (!mctp_dev) {
        LOG(LOG_ERROR, "can not find mctp_dev");
        return -ENODEV;
    }

    if (!mctp_dev->priv.ops.reinit || !mctp_dev->priv.ops.read_statistics) {
        LOG(LOG_ERROR, "function reinit or read_statistics is null");
        return -EINVAL;
    }

    return 0;
}

static long mctp_ioctl(struct file *filp, u32 command, unsigned long arg)
{
    mctp_device_s *mctp_dev = filp->private_data;
    mctp_ops_s *mctp_ops = NULL;
    long ret = 0;

    ret = mctp_ioctl_ops_check(mctp_dev);
    if (ret) {
        return ret;
    }
    mctp_ops = &mctp_dev->priv.ops;
    
    switch (command) {
        case MCTP_CMD_REINIT:
            ret = mctp_ops->reinit(mctp_dev, true);
            break;
        case MCTP_CMD_STATISTICS:
            ret = mctp_ops->read_statistics(mctp_dev, arg);
            break;
        case MCTP_CMD_CONFIG_TABLE:
            ret = mctp_cmd_config_table(mctp_dev, arg);
            break;
        case MCTP_CMD_CONFIG_EID_TABLE:
            ret = mctp_cmd_config_eid_table(mctp_dev, arg);
            break;
        case MCTP_CMD_CONFIG_INFO:
            ret = mctp_cmd_read_config_info(mctp_dev, arg);
            break;
        default:
            LOG(LOG_ERROR, "mctp cmd(0x%x) isn't support.", command);
            ret = -EINVAL;
    }

    return ret;
}
 
static const struct file_operations g_mctp_fops = {
    .owner = THIS_MODULE,
    .open = mctp_open,
    .release = mctp_release,
    .read = mctp_receive,
    .write = mctp_send,
    .unlocked_ioctl = mctp_ioctl,
};

static s32 mctp_get_id(mctp_device_s *mctp_dev)
{
    int ret;

    ret = device_property_read_u32(mctp_dev->dev, "mctp_id", &mctp_dev->id);
    if (ret) {
        LOG(LOG_ERROR, "read mctp_id err %d", ret);
        return ret;
    }
    if (mctp_dev->id >= MCTP_PORT_NUM) {
        LOG(LOG_ERROR, "invalid mctp_id (%u).", mctp_dev->id);
        return -EINVAL;
    }

    return 0;
}

static s32 mctp_param_check(void)
{
    if (g_mctp0_mode > RC_MODE || g_mctp1_mode > RC_MODE ||
        g_mctp0_enable > 1 || g_mctp1_enable > 1) {
        LOG(LOG_ERROR, "invalid module_param (%u/%u/%u/%u).",
            g_mctp0_mode, g_mctp0_enable, g_mctp1_mode, g_mctp1_enable);
        return -EINVAL;
    }

    return 0;
}

static s32 mctp_base_addr_remap(struct platform_device *pdev, mctp_device_s *mctp_dev)
{
    struct resource *res = NULL;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "platform_get_resource failed");
        return -ENODEV;
    }
    mctp_dev->priv.base_addr = devm_ioremap_resource(mctp_dev->dev, res);
    if (IS_ERR(mctp_dev->priv.base_addr)) {
        LOG(LOG_ERROR, "map source failed");
        return PTR_ERR(mctp_dev->priv.base_addr);
    }

    return 0;
}

static int mctp_probe(struct platform_device *pdev)
{
    u32 mctp_enable[] = {g_mctp0_enable, g_mctp1_enable};
    mctp_device_s *mctp_dev = NULL;
    int ret;

    /* 入参校验 */
    if (mctp_param_check()) {
        return -EINVAL;
    }

    mctp_dev = devm_kzalloc(&pdev->dev, sizeof(mctp_device_s), GFP_KERNEL);
    if (!mctp_dev) {
        LOG(LOG_ERROR, "devm_kzalloc failed");
        return -ENOMEM;
    }
    mctp_dev->dev = &pdev->dev;

    /* 获取mctp的id */
    if (mctp_get_id(mctp_dev)) {
        return -EINVAL;
    }
    if (!mctp_enable[mctp_dev->id]) {
        LOG(LOG_PRINT, "mctp[%u] disabled.", mctp_dev->id);
        devm_kfree(&pdev->dev, mctp_dev);
        mctp_dev = NULL;
        return 0;
    }

    /* 物理地址映射虚拟地址 */
    ret = mctp_base_addr_remap(pdev, mctp_dev);
    if (ret) {
        return ret;
    }

    /* 初始化MCTP */
    ret = init_mctp_dev(mctp_dev);
    if (ret) {
        return ret;
    }

    /* 中断注册 */
    ret = mctp_irq_register(pdev, mctp_dev);
    if (ret) {
        goto exit;
    }
    
    platform_set_drvdata(pdev, mctp_dev);
    /* 创建设备 */
    ret = comm_init_dev(&mctp_dev->mctp_cdev, &g_mctp_fops, mctp_dev->id? MCTP1_CDEV_NAME : MCTP0_CDEV_NAME);
    if (ret) {
        LOG(LOG_ERROR, "cdev init failed");
        goto exit;
    }

    LOG(LOG_PRINT, "mctp[%u] probe success!", mctp_dev->id);
    return 0;

exit:
    set_mctp_intrpt_msk(mctp_dev->priv.base_addr, 0, MCTP_DEFAULT_INT_MSK);
    mctp_dump_unregister(mctp_dev);

    return ret;
}
 
static s32 mctp_remove(struct platform_device *pdev)
{
    u32 mctp_enable[] = {g_mctp0_enable, g_mctp1_enable};
    mctp_device_s *mctp_dev = platform_get_drvdata(pdev);
    
    if (!mctp_dev || !mctp_enable[mctp_dev->id]) {
        return 0;
    }
    
    set_mctp_intrpt_msk(mctp_dev->priv.base_addr, 0, MCTP_DEFAULT_INT_MSK);
    comm_cleanup_dev(&mctp_dev->mctp_cdev);
    tasklet_kill(&mctp_dev->priv.intr.recv_tasklet);
    mctp_delete_config_list(mctp_dev);
    mctp_dump_unregister(mctp_dev);
    platform_set_drvdata(pdev, NULL);
 
    return 0;
}
 
static const struct of_device_id g_mctp_match[] = {
    { .compatible = "hisilicon, hisi_mctp_driver" }, {}
};
 
static struct platform_driver g_mctp_driver = {
    .driver = {
        .name = DEV_MCTP_NAME,
        .of_match_table = g_mctp_match,
    },
 
    .probe = mctp_probe,
    .remove = mctp_remove,
};
module_platform_driver(g_mctp_driver);
 
MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("HiSilicon mctp controller driver");