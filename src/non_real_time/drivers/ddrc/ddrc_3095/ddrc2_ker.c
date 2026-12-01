// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ddrc driver interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include "comm_knl_api.h"
#include "ddrc2_cmd.h"
#include "ddrc2_ker.h"

static cdev_st *g_ddrc2_dev = NULL;
static void __iomem *g_ddrc_subsys_qic_sec_reg = NULL;
static void __iomem *g_ddrc_subsys_csr_reg     = NULL;
static void __iomem *g_ddrc_iecc_reg           = NULL;
static void __iomem *g_ddr_subsys_reg = NULL;
void __iomem *g_ddrc_dmc_reg = NULL;
void __iomem *g_ddrc_phy_reg = NULL;
u32 g_ddrc_sec_intr_virq = 0;

static ddrc_ioctl_func_table_s g_ddrc_ioctls[] = {
    { .cmd = DDRC_GET_MARGIN,             .func = ddrc_cmd_get_margin,         },
    { .cmd = DDRC_GET_EXMBIST_STATUS,     .func = ddrc_cmd_get_exmbist_status, },
    { .cmd = DDRC_GET_REFRESH_PARAM,      .func = ddrc_cmd_get_refresh_param, },
    { .cmd = DDRC_GET_EYESCAN_RESULT,     .func = ddrc_cmd_get_eyescan, },
    { .cmd = DDRC_GET_CA_MARGIN_RESULT,   .func = ddrc_cmd_get_ca_margin, },
    { .cmd = DDRC_ECC_ERR_INJ,            .func = ddrc_cmd_ecc_err_inj, }, /* very danger!!! use it carefully! */
    { .cmd = DDRC_GET_RETRAIN_LOG,        .func = ddrc_cmd_get_retrain_log, },
    { .cmd = DDRC_GET_UCE_ADDR_LOG,       .func = ddrc_cmd_uce_addr_log, },
};

static long ddrc_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    s32 ret;
    u32 i;

    if (comm_ioc_parm_check(cmd, (void __user *)(uintptr_t)arg, DDRC_IOC_MAGIC, DDRC_CMD_MAXNR)) {
        LOG(LOG_ERROR, "ddrc cmd(0x%x) ioc parm check failed!", cmd);
        return -EFAULT;
    }

    for (i = 0; i < ARRAY_SIZE(g_ddrc_ioctls); i++) {
        if (cmd == g_ddrc_ioctls[i].cmd) {
            break;
        }
    }

    if (i == ARRAY_SIZE(g_ddrc_ioctls)) {
        LOG(LOG_ERROR, "ddrc cmd(0x%x) not support!", _IOC_NR(cmd));
        return -EINVAL;
    }

    ret = g_ddrc_ioctls[i].func(cmd, arg);
    if (ret) {
        LOG(LOG_ERROR, "ddrc exec cmd(0x%x) failed!", _IOC_NR(cmd));
        return ret;
    }

    return 0;
}

const struct file_operations g_ddrc_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = ddrc_ioctl,
};

static void ddrc_ecc_intr_isr(void)
{
    u32 iecc_intsts;

    iecc_intsts = readl(g_ddrc_iecc_reg + DDRC_IECC_INTSTS_REG);
    if (get_bit(iecc_intsts, DDRC_IECC_SERR_RINT)) {
        LOG(LOG_ERROR, "[DDR] ddr single ecc error.");
    }

    if (get_bit(iecc_intsts, DDRC_IECC_DERR_RINT)) {
        LOG(LOG_ERROR, "[DDR] ddr double ecc error.");
    }

    /* clear DDR SUBSYS intr */
    writel(DDR_SUBSYS_INT_CLR_MASK, g_ddrc_subsys_csr_reg + DDR_SUBSYS_INT_STATUS);
    /* clear IECC intr */
    writel(DDRC_IECC_INT_CLR_MASK, g_ddrc_iecc_reg + DDRC_IECC_RINT_REG);
}

static irqreturn_t ddrc_int_handler(s32 irq, void *dev_id)
{
    u32 ddr_subsys_int_st;

    ddr_subsys_int_st = readl(g_ddrc_subsys_csr_reg + DDR_SUBSYS_INT_STATUS);
    /* ecc handler */
    if (get_bit(ddr_subsys_int_st, DDRC_INT)) {
        ddrc_ecc_intr_isr();
    }

    return IRQ_HANDLED;
}

static s32 ddrc_secure_intr_init(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    struct resource *res = NULL;
    u32 virq = 0;
    s32 ret = 0;

    /* 注册中断处理函数 */
    virq = irq_of_parse_and_map(node, 0);
    if (!virq) {
        LOG(LOG_ERROR, "irq_of_parse_and_map failed!");
        return -EFAULT;
    }

    ret = request_irq(virq, (irq_handler_t)ddrc_int_handler, 0, "ddrc intr", NULL);
    if (ret) {
        LOG(LOG_ERROR, "request ddrc intr irq failed(%d)", ret);
        return -EFAULT;
    }
    g_ddrc_sec_intr_virq = virq;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "resource error");
        return -ENOMEM;
    }

    g_ddr_subsys_reg = ioremap(res->start, resource_size(res));
    if (!g_ddr_subsys_reg) {
        LOG(LOG_ERROR, "ioremap failed");
        return -ENOMEM;
    }

    g_ddrc_subsys_csr_reg = g_ddr_subsys_reg + DDRC_SUBSYS_OFFSET;
    g_ddrc_subsys_qic_sec_reg = g_ddr_subsys_reg + DDRC_SEC_BASE_REG + DDRC_SUBSYS_OFFSET;
    g_ddrc_iecc_reg = g_ddr_subsys_reg + DDRC_IECC_BASE_REG + DDRC_SUBSYS_OFFSET;
    g_ddrc_dmc_reg = g_ddr_subsys_reg + DDRC_DMC_BASE_REG + DDRC_SUBSYS_OFFSET;
    g_ddrc_phy_reg = g_ddr_subsys_reg;
    LOG(LOG_PRINT, "secure intr init success");
    return 0;
}

static int ddrc_probe(struct platform_device *pdev)
{
    int ret;
    ret = ddrc_secure_intr_init(pdev);
    if (ret) {
        LOG(LOG_ERROR, "ddr intr init failed!");
        goto err_irq_mmap;
    }

    g_ddrc2_dev = (cdev_st *)kzalloc(sizeof(cdev_st), GFP_KERNEL);
    if (g_ddrc2_dev == NULL) {
        LOG(LOG_ERROR, "g_ddrc2_dev kzalloc err, is a null pointer!");
        ret = -ENOMEM;
        goto err_irq_mmap;
    }

    ret = comm_init_dev(g_ddrc2_dev, &g_ddrc_fops, DEV_DDRC_NAME);
    if (ret) {
        LOG(LOG_ERROR, "comm_init_dev err!");
        ret = -EFAULT;
        goto err_init_dev;
    }
    LOG(LOG_PRINT, "ddrc probe success");
    return 0;
err_init_dev:
    if (g_ddrc2_dev) {
        kfree(g_ddrc2_dev);
        g_ddrc2_dev = NULL;
    }

err_irq_mmap:
    if (g_ddrc_sec_intr_virq) {
        free_irq(g_ddrc_sec_intr_virq, NULL);
        g_ddrc_sec_intr_virq = 0;
    }
    if (g_ddr_subsys_reg) {
        iounmap(g_ddr_subsys_reg);
        g_ddr_subsys_reg = NULL;
    }

    return ret;
}

static int ddrc_remove(struct platform_device *pdev)
{
    free_irq(g_ddrc_sec_intr_virq, NULL);
    if (g_ddr_subsys_reg) {
        iounmap(g_ddr_subsys_reg);
        g_ddr_subsys_reg = NULL;
    }
    if (g_ddrc2_dev) {
        comm_cleanup_dev(g_ddrc2_dev);
        kfree(g_ddrc2_dev);
        g_ddrc2_dev = NULL;
    }

    return 0;
}

static const struct of_device_id g_ddrc2_of_match[] = {
    {
        .compatible = "hisilicon, hisi-ddrc",
    },
    {},
};

static struct platform_driver g_ddrc2_driver = {
    .probe = ddrc_probe,
    .remove = ddrc_remove,
    .driver = {
        .name = "hisi-ddrc",
        .bus = &platform_bus_type,
        .of_match_table = g_ddrc2_of_match,
    },
};

module_platform_driver(g_ddrc2_driver);

MODULE_DESCRIPTION("Hisilicon hisi ddrc driver");
MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");