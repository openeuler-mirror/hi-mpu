// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: WDI driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/platform_device.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>

#include "host_wdi_c_union_define.h"
#include "host_wdi_csr_addr_define.h"
#include "comm_knl_api.h"
#include "wdi_usr_api.h"
#include "bdinfo.h"
#include "hisi_wdi.h"

static int wdi_espi_inused(void)
{
    s32 pch_proto = bdinfo_get_host_pchproto();

    return (pch_proto == BDINFO_HOST_PCHPROTO_ESPI) ? 1 : 0;
}

static long wdi_ioctl_irq(wdi_private_s *priv, unsigned long arg)
{
    u_wdi_sp1_reg wdi_sp1;
    u_wdi_sp2_reg wdi_sp2;
    u_wdi_irm_reg wdi_irm;
    u_wdi_sta_reg wdi_sta;
    wdi_config_s config;

    if (copy_from_user(&config, (void __user *)(uintptr_t)arg, sizeof(wdi_config_s))) {
        LOG(LOG_ERROR, "wdi copy user_file failed!");
        return -EFAULT;
    }

    if ((WDI_PIM_NONE != config.pim) && (WDI_PIM_NMI != config.pim) &&
        (WDI_PIM_SMI != config.pim) && (WDI_PIM_IRQ != config.pim)) {
        LOG(LOG_ERROR, "wdi pim(0x%x) is invalid!", config.pim);
        return -EINVAL;
    }

    if (down_interruptible(&priv->wdi_access_sem)) {
        LOG(LOG_ERROR, "wdi down wdi sem failed!");
        return -EINTR;
    }

    wdi_sp1.val = ioread32(priv->base_addr + HOST_WDI_CSR_SP1_REG_OFFSET_ADDR);
    wdi_sp1.bits.wdi_sp1_reg = config.sp1;
    iowrite32(wdi_sp1.val, priv->base_addr + HOST_WDI_CSR_SP1_REG_OFFSET_ADDR);

    wdi_sp2.val = ioread32(priv->base_addr + HOST_WDI_CSR_SP2_REG_OFFSET_ADDR);
    wdi_sp2.bits.wdi_sp2_reg = config.sp2;
    iowrite32(wdi_sp2.val, priv->base_addr + HOST_WDI_CSR_SP2_REG_OFFSET_ADDR);

    wdi_irm.val = ioread32(priv->base_addr + HOST_WDI_CSR_IRM_REG_OFFSET_ADDR);
    wdi_irm.bits.pim = config.pim;
    wdi_irm.bits.ta = config.ta;
    iowrite32(wdi_irm.val, priv->base_addr + HOST_WDI_CSR_IRM_REG_OFFSET_ADDR);

    wdi_sta.val = ioread32(priv->base_addr + HOST_WDI_CSR_STA_REG_OFFSET_ADDR);
    wdi_sta.bits.wpto = config.wpto;
    wdi_sta.bits.tu = config.tu;
    iowrite32(wdi_sta.val, priv->base_addr + HOST_WDI_CSR_STA_REG_OFFSET_ADDR);

    up(&priv->wdi_access_sem);

    return 0;
}

static long wdi_ioctl(struct file *files, u32 cmd, unsigned long arg)
{
    long ret;
    wdi_private_s *priv = NULL;

    priv = files->private_data;
    if (!priv) {
        LOG(LOG_ERROR, "wdi priv can not be null.");
        return -ENODEV;
    }

    switch (cmd) {
        case WDI_CMD_IRQ:
            ret = wdi_ioctl_irq(priv, arg);
            break;
        default:
            LOG(LOG_ERROR, "wdi cmd(%u) isn't support!", _IOC_NR(cmd));
            ret = -EINVAL;
            break;
    }

    return ret;
}

static int wdi_open(struct inode *inode, struct file *file)
{
    wdi_private_s *priv = NULL;
    cdev_st *cdev_tmp = container_of(inode->i_cdev, cdev_st, cdev);

    priv = container_of(cdev_tmp, wdi_private_s, wdi_cdev);
    if (priv) {
        file->private_data = priv;
    } else {
        LOG(LOG_ERROR, "wdi file can not find");
        file->private_data = NULL;
        return -ENODEV;
    }

    return 0;
}

static int wdi_release(struct inode *inode, struct file *file)
{
    file->private_data = NULL;

    return 0;
}

static const struct file_operations g_wdi_fops = {
    .owner = THIS_MODULE,
    .open = wdi_open,
    .release = wdi_release,
    .unlocked_ioctl = wdi_ioctl,
};

static int wdi_probe(struct platform_device *pdev)
{
    u32 idx = wdi_espi_inused() ? WDI_ESPI_NODE_OFFSET : WDI_LPC_NODE_OFFSET;
    wdi_private_s *priv = NULL;
    int ret;

    priv = devm_kzalloc(&pdev->dev, sizeof(wdi_private_s), GFP_KERNEL);
    if (!priv) {
        return -ENOMEM;
    }
    priv->dev = &pdev->dev;

    ret = of_property_read_u32(pdev->dev.of_node, "wdi_group", &(priv->wdi_group));
    if (ret || priv->wdi_group >= WDI_GROUP_MAX) {
        LOG(LOG_ERROR, "dts wdi_group parameter is incorrect!");
        return -ENODEV;
    }

    if (!wdi_espi_inused() && priv->wdi_group == WDI_GROUP_1) {
        devm_kfree(&pdev->dev, priv);
        return 0;
    }

    LOG(LOG_PRINT, "wdi use %s!", wdi_espi_inused() ? "eSPI" : "LPC");

    priv->base_addr = devm_of_iomap(priv->dev, priv->dev->of_node, priv->wdi_group ? 0 : idx, NULL);
    if (IS_ERR(priv->base_addr)) {
        LOG(LOG_ERROR, "wdi map resource failed");
        return -ENODEV;
    }

    init_mutex(&priv->wdi_access_sem);

    ret = comm_init_dev((cdev_st *)&priv->wdi_cdev, &g_wdi_fops,
                        priv->wdi_group ? DEV_ESPI1_WDI_KER_NAME : DEV_WDI_KER_NAME);
    if (ret) {
        LOG(LOG_ERROR, "wdi comm_init_dev fail(0x%d)!", ret);
        return -EFAULT;
    }

    platform_set_drvdata(pdev, priv);

    return ret;
}

static int wdi_remove(struct platform_device *pdev)
{
    wdi_private_s *priv = platform_get_drvdata(pdev);

    if (priv) {
        comm_cleanup_dev((cdev_st *)&priv->wdi_cdev);
    }
    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id g_wdi_match[] = {
    { .compatible = "hisilicon, hisi-wdi" }, {}
};

static struct platform_driver g_wdi_driver = {
    .driver = {
        .name = DEV_WDI_KER_NAME,
        .of_match_table = g_wdi_match,
    },

    .probe = wdi_probe,
    .remove = wdi_remove,
};
module_platform_driver(g_wdi_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("WDI device module");