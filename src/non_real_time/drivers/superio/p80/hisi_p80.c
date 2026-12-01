// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: P80 driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/errno.h>
#include <linux/mm.h>
#include <linux/delay.h>
#include <linux/sched.h>
#include <linux/jiffies.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/kthread.h>
#include <linux/init.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/poll.h>
#include <linux/cdev.h>
#include <linux/ioctl.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>

#include "c80_csr_addr_define.h"
#include "comm_knl_api.h"
#include "bdinfo.h"
#include "p80_usr_api.h"
#include "hisi_p80.h"

static s32 p80_espi_inused(void)
{
    s32 pch_proto = bdinfo_get_host_pchproto();

    return (pch_proto == BDINFO_HOST_PCHPROTO_ESPI) ? 1 : 0;
}

static s32 p80_recv_data(p80_private_s *priv, s8 __user *buf, size_t count)
{
    s32 ret = 0;
    u32 i = 0;
    u32 data = 0;
    u8 tmp_data[MAX_CARD80_DATA_LEN] = { 0 };

    if (down_interruptible(&priv->read_access_sem)) {
        LOG(LOG_ERROR, "p80 down read_access_sem failed");
        return -EINTR;
    }

    data = ioread32(priv->base_addr + C80_CSR_WRADDR_OFFSET_ADDR);
    data = (data - 1) & 0xFF;
    iowrite32(data, priv->base_addr + C80_CSR_CURR_ADDR_OFFSET_ADDR);

    while (i < count) {
        data = ioread32(priv->base_addr + C80_CSR_DAT_PRE_OFFSET_ADDR);
        /* 从后往前 */
        tmp_data[(count - 1) - i] = (u8)(data & 0xff);
        i++;
    }

    if (copy_to_user((char *)buf, tmp_data, count)) {
        LOG(LOG_ERROR, "p80 copy data to user failed");
        ret = -EFAULT;
        goto error_exit;
    }

    ret = (s32)count;
error_exit:
    up(&priv->read_access_sem);
    return ret;
}

static u32 p80_get_offset(p80_private_s *priv)
{
    u32 data;

    data = ioread32(priv->base_addr + C80_CSR_WRADDR_OFFSET_ADDR);

    return (data & 0xff);
}

static u32 p80_get_curdata(p80_private_s *priv)
{
    u32 data;

    data = ioread32(priv->base_addr + C80_CSR_DAT_OFFSET_ADDR);

    return (data & 0xff);
}

static long p80_ioctl_read(p80_private_s *priv, u32 cmd, unsigned long arg)
{
    p80_buffer_info_s pbi;
    int ret;

    if (copy_from_user(&pbi, (void *)(uintptr_t)arg, sizeof(p80_buffer_info_s))) {
        LOG(LOG_ERROR, "p80 cmd(%u) copy user_file failed", cmd);
        return -EFAULT;
    }

    if (!pbi.buffer) {
        LOG(LOG_ERROR, "p80 cmd(%u) buff is NULL", cmd);
        return -EINVAL;
    }

    if (pbi.len != CUR_CARD80_DATA_LEN) {
        LOG(LOG_ERROR, "p80 cmd(%u) len(%u) isn't 256", cmd, pbi.len);
        return -EINVAL;
    }

    ret = p80_recv_data(priv, (s8 __user *)pbi.buffer, pbi.len);
    if (ret <= 0) {
        LOG(LOG_ERROR, "p80 recv data failed");
        return -EFAULT;
    }

    pbi.len = (u32)ret;

    if (copy_to_user((void __user *)(uintptr_t)arg, &pbi, sizeof(p80_buffer_info_s))) {
        LOG(LOG_ERROR, "p80 cmd(%u) copy to user_file failed", cmd);
        return -EFAULT;
    }

    return 0;
}

static long p80_ioctl_get(p80_private_s *priv, u32 cmd, unsigned long arg)
{
    u32 value;

    switch (cmd) {
        case P80_CMD_GETOFFSET:
            value = p80_get_offset(priv);
            break;
        case P80_CMD_GETCURDATA:
            value = p80_get_curdata(priv);
            break;
        default:
            return -EINVAL;
        }

    if (copy_to_user((void __user *)(uintptr_t)arg, &value, sizeof(u32))) {
        LOG(LOG_ERROR, "copy to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 p80_open(struct inode *inode, struct file *filp)
{
    p80_private_s *priv = NULL;
    cdev_st *cdev_tmp = container_of(inode->i_cdev, cdev_st, cdev);

    priv = container_of(cdev_tmp, p80_private_s, p80_cdev);
    if (priv) {
        filp->private_data = priv;
    } else {
        LOG(LOG_ERROR, "p80 file can not find");
        filp->private_data = NULL;
        return -ENODEV;
    }

    return 0;
}

static long p80_ioctl(struct file *filp, u32 cmd, unsigned long arg)
{
    s32 ret = 0;
    p80_private_s *priv = NULL;

    priv = filp->private_data;
    if (!priv) {
        LOG(LOG_ERROR, "P80 priv can not be null.");
        return -ENODEV;
    }

    switch (cmd) {
        case P80_CMD_INIT:
        case P80_CMD_CLOSE:
            break;
        case P80_CMD_READ:
            ret = p80_ioctl_read(priv, cmd, arg);
            break;
        case P80_CMD_GETOFFSET:
        case P80_CMD_GETCURDATA:
            ret = p80_ioctl_get(priv, cmd, arg);
            break;
        default:
            LOG(LOG_ERROR, "p80 cmd(%u) isn't support", cmd);
            ret = -EINVAL;
            break;
    }

    return ret;
}

static const struct file_operations g_p80_fops = {
    .owner = THIS_MODULE,
    .open = p80_open,
    .unlocked_ioctl = p80_ioctl,
};

static int p80_probe(struct platform_device *pdev)
{
    p80_private_s *priv = NULL;
    u32 idx = p80_espi_inused() ? P80_ESPI_NODE_OFFSET : P80_LPC_NODE_OFFSET;
    int ret;

    priv = devm_kzalloc(&pdev->dev, sizeof(p80_private_s), GFP_KERNEL);
    if (!priv) {
        return -ENOMEM;
    }

    ret = of_property_read_u32(pdev->dev.of_node, "p80_group", &(priv->p80_group));
    if (ret || priv->p80_group >= P80_GROUP_MAX) {
        LOG(LOG_ERROR, "dts p80_group parameter is incorrect!");
        return -ENODEV;
    }

    if (!p80_espi_inused() && priv->p80_group == P80_GROUP_1) {
        devm_kfree(&pdev->dev, priv);
        return 0;
    }

    LOG(LOG_PRINT, "p80 use %s!", p80_espi_inused() ? "eSPI" : "LPC");

    priv->dev = &pdev->dev;
    priv->base_addr = devm_of_iomap(priv->dev, priv->dev->of_node, priv->p80_group ? 0 : idx, NULL);
    if (IS_ERR(priv->base_addr)) {
        LOG(LOG_ERROR, "p80 failed to ioremap!");
        return -ENOMEM;
    }

    init_mutex(&priv->read_access_sem);

    ret = comm_init_dev(&priv->p80_cdev, &g_p80_fops, priv->p80_group ? DEV_ESPI1_P80_KER_NAME : DEV_P80_KER_NAME);
    if (ret) {
        LOG(LOG_ERROR, "p80 comm_init_dev err(%d)", ret);
        return -EFAULT;
    }

    platform_set_drvdata(pdev, priv);

    return ret;
}

static int p80_remove(struct platform_device *pdev)
{
    p80_private_s *priv = platform_get_drvdata(pdev);

    if (priv) {
        comm_cleanup_dev(&priv->p80_cdev);
    }
    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id g_p80_match[] = {
    { .compatible = "hisilicon, hisi-p80" }, {}
};

static struct platform_driver g_p80_driver = {
    .driver = {
        .name = DEV_P80_KER_NAME,
        .of_match_table = g_p80_match,
    },

    .probe = p80_probe,
    .remove = p80_remove,
};
module_platform_driver(g_p80_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("p80 driver");
