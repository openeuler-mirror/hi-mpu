// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C dev driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/miscdevice.h>
#include <linux/i3c/master.h>

#include "comm_knl_api.h"
#include "i3c_master_ops.h"
#include "i3c_master_api.h"
#include "i3c_master_dev.h"

static irqreturn_t i3c_dev_isr(int irq, void *dev_id)
{
    hibmc_i3c_master *master = dev_id;

    return hs_i3c_master_irq_handler(master);
}

static const struct file_operations g_i3c_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = i3c_dev_ioctl,
};

static void i3c_master_hot_join(struct work_struct *work)
{
    hibmc_i3c_master *master = container_of(work, hibmc_i3c_master, hj_work);
    struct i3c_entdaa_info info = {0};

    i3c_bus_lock(&master->base.bus);
    (void)i3c_master_endaa_locked(&master->base, &info);
    i3c_bus_unlock(&master->base.bus);
    printk_ratelimited("The hot-join dev dyn_addr is 0x%x get pid is 0x%llx\n", info.assign_addr, info.pid);
}

static int i3c_platdrv_generate_devinfo(struct platform_device *pdev, hibmc_i3c_master *master, u32 id)
{
    s32 ret;
    s32 irq;

    master->irq = -1;
    master->regbase = devm_of_iomap(&pdev->dev, pdev->dev.of_node, id, NULL);
    if (IS_ERR(master->regbase)) {
        LOG(LOG_ERROR, "no mem for i3c%u regbase", id);
        return PTR_ERR(master->regbase);
    }

    irq = platform_get_irq(pdev, id);
    if (irq < 0) {
        LOG(LOG_ERROR, "get i3c%u irq failed", id);
        return irq;
    }

    ret = request_irq(irq, i3c_dev_isr, 0, dev_name(&pdev->dev), master);
    if (ret) {
        LOG(LOG_ERROR, "devm request irq failed(%d)", ret);
        return ret;
    }

    master->irq = irq;
    master->maxdevs = I3C_MAX_DEVS;
    master->core_clk = I3C_CORE_CLK;

    INIT_LIST_HEAD(&master->xferqueue.list);
    spin_lock_init(&master->xferqueue.lock);

    INIT_WORK(&master->hj_work, i3c_master_hot_join);
    master->base.wq = alloc_workqueue("i3c_wq_%d", 0, 0, id);
    if (!master->base.wq) {
        ret = -ENOMEM;
        LOG(LOG_ERROR, "alloc_workqueue failed");
    }

    return ret;
}

static void i3c_master_free_wq(i3c_host_priv_info *priv)
{
    u32 index;

    for (index = 0; index < I3C_MASTER_NUM; index++) {
        if (!priv->master[index]) {
            continue;
        }

        if (priv->master[index]->base.wq) {
            destroy_workqueue(priv->master[index]->base.wq);
        }

        if (priv->master[index]->irq >= 0) {
            free_irq(priv->master[index]->irq, priv->master[index]);
        }
    }
}

static int i3c_dev_probe(struct platform_device *pdev)
{
    i3c_host_priv_info *priv = NULL;
    u32 index;
    s32 ret;

    priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
    if (!priv) {
        LOG(LOG_ERROR, "kzalloc i3c priv mem failed");
        return -ENOMEM;
    }

    for (index = 0; index < I3C_MASTER_NUM; index++) {
        priv->master[index] = devm_kzalloc(&pdev->dev, sizeof(hibmc_i3c_master), GFP_KERNEL);
        if (!priv->master[index]) {
            LOG(LOG_WARN, "kzalloc i3c%u master failed", index);
            continue;
        }

        ret = i3c_platdrv_generate_devinfo(pdev, priv->master[index], index);
        if (ret) {
            LOG(LOG_ERROR, "i3c platdrv generate fail");
            goto exit;
        }

        ret = i3c_master_controller_init(&priv->master[index]->base);
        if (ret) {
            LOG(LOG_ERROR, "i3c controller init fail");
            goto exit;
        }
    }

    priv->pdev = pdev;

    priv->miscdev.minor = MISC_DYNAMIC_MINOR;
    priv->miscdev.name = DEV_I3C_NAME;
    priv->miscdev.fops = &g_i3c_fops;
    priv->miscdev.parent = &pdev->dev;
    ret = misc_register(&priv->miscdev);
    if (ret) {
        LOG(LOG_ERROR, "misc register failed");
        goto exit;
    }

    platform_set_drvdata(pdev, priv);

    return 0;

exit:
    i3c_master_free_wq(priv);
    return ret;
}

static int i3c_dev_remove(struct platform_device *pdev)
{
    i3c_host_priv_info *priv = platform_get_drvdata(pdev);
    u32 index;
    s32 ret;

    misc_deregister(&priv->miscdev);

    for (index = 0; index < I3C_MASTER_NUM; index++) {
        if (!priv->master[index]) {
            continue;
        }

        if (priv->master[index]->base.init_done) {
            (void)i3c_master_ccc_cmd(&priv->master[index]->base, I3C_BROADCAST_ADDR, NULL, 0,
                                     I3C_CCC_WRITE, I3C_CCC_RSTDAA(TRUE));
        }

        if (priv->master[index]->base.wq) {
            destroy_workqueue(priv->master[index]->base.wq);
        }

        if (priv->master[index]->irq >= 0) {
            free_irq(priv->master[index]->irq, priv->master[index]);
        }

        ret = i3c_master_unregister(&priv->master[index]->base);
        if (ret) {
            LOG(LOG_ERROR, "unregister index[%u] failed, ret = 0x%x", index, ret);
        }
    }

    return 0;
}

static const struct of_device_id g_i3c_dev_ids[] = {{.compatible = "hisilicon, hisi-i3c"}, {}};

static struct platform_driver g_i3c_dev_platform_driver = {
    .probe = i3c_dev_probe,
    .remove = i3c_dev_remove,
    .driver =
        {
            .name = "i3c",
            .of_match_table = g_i3c_dev_ids,
        },
};

module_platform_driver(g_i3c_dev_platform_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("i3c driver");