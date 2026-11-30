// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: KCS driver.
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
#include <linux/mm.h>
#include <linux/uaccess.h>
#include <linux/sched.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/poll.h>
#include <linux/jiffies.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/kthread.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>

#include <asm/io.h>

#include "bdinfo.h"
#include "hisi_kcs_hw.h"
#include "hisi_kcs.h"

static s32 kcs_dev_open(struct inode *inode, struct file *filp)
{
    kcs_dev_s *kcs_dev = NULL;
    cdev_st *cdev_tmp = container_of(inode->i_cdev, cdev_st, cdev);

    kcs_dev = container_of(cdev_tmp, kcs_dev_s, kcs_cdev);
    if (kcs_dev) {
        filp->private_data = kcs_dev;
    } else {
        LOG(LOG_ERROR, "kcs file can not find");
        filp->private_data = NULL;
        return -ENODEV;
    }

    return 0;
}

static int kcs_espi_inused(void)
{
    s32 pch_proto = bdinfo_get_host_pchproto();

    return (pch_proto == BDINFO_HOST_PCHPROTO_ESPI) ? 1 : 0;
}

static irqreturn_t kcs_irq(int irq, void *dev_id)
{
    kcs_priv_s *priv_kcs = (kcs_priv_s *)dev_id;
    u_kcs_status kcs_status;
    unsigned long flag = 0;

    spin_lock_irqsave(&priv_kcs->reg_lock, flag);
    kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
    if (kcs_status.bits.ibf) {
        if (kcs_status.bits.com_datan) {
            kcs_command(priv_kcs);
        } else {
            kcs_data(priv_kcs, &kcs_status);
        }
    }
    spin_unlock_irqrestore(&priv_kcs->reg_lock, flag);

    return IRQ_HANDLED;
}

static s32 kcs_resource_init(kcs_dev_s *kcs_dev)
{
    u32 idx = kcs_espi_inused() ? KCS_ESPI_NODE_OFFSET : KCS_LPC_NODE_OFFSET;
    kcs_priv_s *priv_kcs = NULL;
    u32 i;

    init_waitqueue_head(&kcs_dev->check_queue);

    for (i = 0; i < MAX_KCS_NUM; i++) {
        priv_kcs = &kcs_dev->kcs_priv[i];
        priv_kcs->base = devm_of_iomap(kcs_dev->dev, kcs_dev->dev->of_node,
                                        kcs_dev->kcs_group ? i : (idx + i), NULL);
        if (IS_ERR(priv_kcs->base)) {
            LOG(LOG_ERROR, "kcs map resource failed");
            return -ENODEV;
        }
        init_mutex(&priv_kcs->write_access_sem);
        init_mutex(&priv_kcs->read_access_sem);
        init_waitqueue_head(&priv_kcs->rwait_queue);
        init_waitqueue_head(&priv_kcs->wwait_queue);
        spin_lock_init(&priv_kcs->r_lock);
        spin_lock_init(&priv_kcs->reg_lock);
        priv_kcs->kcs_id = i;
    }

    return 0;
}

static void kcs_free_irq(kcs_dev_s *kcs_dev)
{
    kcs_priv_s *priv_kcs = NULL;
    u32 i;

    for (i = 0; i < MAX_KCS_NUM; i++) {
        priv_kcs = &kcs_dev->kcs_priv[i];
        if (priv_kcs->irq) {
            free_irq(priv_kcs->irq, priv_kcs);
            priv_kcs->irq= 0;
        }
    }
}

static s32 kcs_request_irq(kcs_dev_s *kcs_dev)
{
    kcs_priv_s *priv_kcs = NULL;
    u32 tmp_irq;
    static const char *irq_name[MAX_KCS_NUM] = {
        "kcs0",
        "kcs1",
        "kcs2",
        "kcs3",
    };
    static const char *espi1_irq_name[MAX_KCS_NUM] = {
        "espi1_kcs0",
        "espi1_kcs1",
        "espi1_kcs2",
        "espi1_kcs3",
    };
    s32 ret;
    u32 i;

    for (i = 0; i < MAX_KCS_NUM; i++) {
        priv_kcs = &kcs_dev->kcs_priv[i];
        tmp_irq = irq_of_parse_and_map(kcs_dev->dev->of_node, i);
        if (!tmp_irq) {
            LOG(LOG_ERROR, "kcs:%u parse irq failed.", i);
            goto err_exit;
        }

        ret = request_irq(tmp_irq, kcs_irq, 0, kcs_dev->kcs_group ? espi1_irq_name[i] : irq_name[i], priv_kcs);
        if (ret) {
            LOG(LOG_ERROR, "kcs:%u request irq failed.", i);
            goto err_exit;
        }

        priv_kcs->irq = tmp_irq;
    }

    return 0;
err_exit:
    kcs_free_irq(kcs_dev);
    return -EINVAL;
}

static s32 kcs_on_lpc_raise(unsigned long para)
{
    kcs_dev_s *kcs_dev = (kcs_dev_s *)(uintptr_t)para;
    u32 i;

    for (i = 0; i < MAX_KCS_NUM; i++) {
        kcs_init(kcs_dev, i);
    }

    return 0;
}

static long kcs_ioctl(struct file *filp, u32 cmd, unsigned long arg)
{
    kcs_dev_s *kcs_dev = NULL;
    int ret;

    kcs_dev = filp->private_data;
    if (!kcs_dev) {
        LOG(LOG_ERROR, "can not find kcs dev");
        return -ENODEV;
    }

    switch (cmd) {
        case KCS_CMD_INIT:
            ret = kcs_ioctl_init(kcs_dev, cmd, arg);
            break;
        case KCS_CMD_CLOSE:
            ret = kcs_ioctl_close(kcs_dev, cmd, arg);
            break;
        case KCS_CMD_READ:
        case KCS_CMD_WRITE:
            ret = kcs_ioctl_transfer(kcs_dev, cmd, arg);
            break;
        case KCS_CMD_SETATN:
            ret = kcs_ioctl_setatn(kcs_dev, cmd, arg);
            break;
        case KCS_CMD_CHECK:
            ret = kcs_ioctl_check(kcs_dev, cmd, arg);
            break;
        default:
            LOG(LOG_ERROR, "kcs cmd(%u) isn't support!", _IOC_NR(cmd));
            ret = -EINVAL;
            break;
    }

    return ret;
}

const struct file_operations g_kcs_fops = {
    .open = kcs_dev_open,
    .owner = THIS_MODULE,
    .unlocked_ioctl = kcs_ioctl,
};

static void kcs_subsys_rst_callback_unregister(kcs_dev_s *kcs_dev)
{
    subsys_rst_callbacks_s rst_handle = { NULL };

    if (subsys_rst_callback_register(kcs_dev->kcs_group ? SUBSYS_RST_HOST1 : SUBSYS_RST_HOST,
                                     CB_ID_KCS, &rst_handle, 0)) {
        LOG(LOG_ERROR, "unregister kcs(%u) rst callback failed", kcs_dev->kcs_group);
    }
}

static int kcs_probe(struct platform_device *pdev)
{
    kcs_dev_s *kcs_dev = devm_kzalloc(&pdev->dev, sizeof(kcs_dev_s), GFP_KERNEL);
    subsys_rst_callbacks_s rst_handle = { NULL };
    s32 ret;

    if (!kcs_dev) {
        return -ENOMEM;
    }

    kcs_dev->dev = &pdev->dev;

    ret = of_property_read_u32(pdev->dev.of_node, "kcs_group", &(kcs_dev->kcs_group));
    if (ret || kcs_dev->kcs_group >= KCS_GROUP_MAX) {
        LOG(LOG_ERROR, "dts kcs_group parameter is incorrect!");
        return -ENODEV;
    }

    if (!kcs_espi_inused() && kcs_dev->kcs_group == KCS_GROUP_1) {
        devm_kfree(&pdev->dev, kcs_dev);
        return 0;
    }

    LOG(LOG_PRINT, "kcs use %s!", kcs_espi_inused() ? "eSPI" : "LPC");

    ret = kcs_resource_init(kcs_dev);
    if (ret) {
        LOG(LOG_ERROR, "kcs resource init failed(%d)!", ret);
        return ret;
    }

    ret = kcs_request_irq(kcs_dev);
    if (ret) {
        LOG(LOG_ERROR, "kcs request irq(%d)", ret);
        return ret;
    }

    rst_handle.raise_handle = kcs_on_lpc_raise;
    ret = subsys_rst_callback_register(kcs_dev->kcs_group ? SUBSYS_RST_HOST1 : SUBSYS_RST_HOST,
                                       CB_ID_KCS, &rst_handle, (u64)(uintptr_t)kcs_dev);
    if (ret) {
        LOG(LOG_ERROR, "register kcs(%u) rst callback failed", kcs_dev->kcs_group);
        kcs_free_irq(kcs_dev);
        return ret;
    }

    ret = comm_init_dev(&kcs_dev->kcs_cdev, &g_kcs_fops, kcs_dev->kcs_group ?
                        DEV_ESPI1_KCS_KER_NAME : DEV_KCS_KER_NAME);
    if (ret) {
        LOG(LOG_ERROR, "kcs comm_init_dev failed(%d)", ret);
        kcs_subsys_rst_callback_unregister(kcs_dev);
        kcs_free_irq(kcs_dev);
        return ret;
    }

    platform_set_drvdata(pdev, kcs_dev);
    LOG(LOG_PRINT, "kcs init ok!");

    return ret;
}

static int kcs_remove(struct platform_device *pdev)
{
    kcs_dev_s *kcs_dev = platform_get_drvdata(pdev);

    if (kcs_dev) {
        kcs_subsys_rst_callback_unregister(kcs_dev);
        kcs_free_irq(kcs_dev);
        comm_cleanup_dev(&kcs_dev->kcs_cdev);
    }

    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id g_kcs_match[] = {
    { .compatible = "hisilicon, hisi-kcs" }, {}
};

static struct platform_driver g_kcs_driver = {
    .driver = {
        .name = DEV_KCS_KER_NAME,
        .of_match_table = g_kcs_match,
    },

    .probe = kcs_probe,
    .remove = kcs_remove,
};
module_platform_driver(g_kcs_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("kcs driver");
