// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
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

#include "comm_knl_api.h"
#include "log_api.h"
#include "hisport_hw.h"
#include "hisport_stream.h"
#include "hisport_sample.h"
#include "hisport_int.h"
#include "hisport_connect.h"
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "hisport_debugfs.h"
#include "../uart/uart_3095/hisi_uart_ker.h"
#include "hisport_core.h"

static void hisport_int_disable(hisport_dev_s *hisport_dev)
{
    u32 i;

    for (i = 0; i < HIS_FIFO_MAX_NUM; i++) {
        writel(HIS_FIFO_INT_MSK_ALL, hisport_dev->base + HIS_FIFO_OF_INT_MSK(i));
    }

    writel(HIS_COMMON_INT_MSK_ALL, hisport_dev->base + HIS_COMMON_INT_MSK);
}
/* for stream and sample */
static void hisport_irq_disable(hisport_dev_s *hisport_dev)
{
    u32 comm_int = 0;

    comm_int |= INT_STREAM_RX_MASK;
    comm_int |= INT_SAMPLE_WR_DONE;

    writel(comm_int, hisport_dev->base + HIS_COMMON_INT_MSK);
}

static irqreturn_t hisport_irq_handler(s32 irq, void *data)
{
    hisport_dev_s *hisport_dev = data;
    u32 i, comm_int, comm_int_st;

    /* read raw interrupt */
    comm_int = readl(hisport_dev->base + HIS_COMMON_INT_MSK);
    /* disable interrupt */
    hisport_irq_disable(hisport_dev);
    /* read interrput */
    comm_int_st = readl(hisport_dev->base + HIS_COMMON_INT);
    /* stream interrupt process */
    for (i = 0; i < STREAM_CHANNEL_NUM; i++) {
        if (comm_int_st & BIT(i)) {
            his_stream_interrupt_handler(hisport_dev, i);
        }
    }
    /* enable interrupt */
    writel(comm_int, hisport_dev->base + HIS_COMMON_INT_MSK);

    return IRQ_HANDLED;
}

static irqreturn_t hisport_extern_int_irq_handler(s32 irq, void *data)
{
    hisport_dev_s *hisport_dev = data;

    if (readl(hisport_dev->base + HIS_COMMON_INT) & INT_CPLD_INT) {
        his_extern_int_interrupt_handler(hisport_dev);
    }

    return IRQ_HANDLED;
}

static s32 hisport_open(struct inode *inode, struct file *filp)
{
    hisport_dev_s *hisport_dev = NULL;
    cdev_st *cdev_tmp = NULL;

    if (!(inode->i_cdev)) {
        LOG(LOG_ERROR, "can not find hisport cdev");
        return -ENODEV;
    }
    cdev_tmp = container_of(inode->i_cdev, cdev_st, cdev);
    hisport_dev = container_of(cdev_tmp, hisport_dev_s, hisport_cdev);
    filp->private_data = hisport_dev;

    return 0;
}

static s32 hisport_release(struct inode *inode, struct file *filp)
{
    filp->private_data = NULL;

    return 0;
}

static s32 hisport_uart_connect(hisport_dev_s *hisport_dev)
{
    s32 ret;

    ret = uart_unregister_by_port(hisport_dev->id);
    if (ret) {
        LOG(LOG_ERROR, "uart unregister failed, ret=%d.", ret);
        return ret;
    }

    writel(HIS_UART_SEL_CONNECT, hisport_dev->base + HIS_UART_SEL);
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_SUPERIO_CTRL_OFFSET_ADDR, HIS_ESPI_SEL_MASK, HIS_ESPI_SEL_HIS);

    ret = hisport_uart_init_by_port(hisport_dev->id);
    if (ret) {
        LOG(LOG_ERROR, "uart init failed, ret=%d.", ret);
        return ret;
    }

    return 0;
}

static s32 hisport_uart_disconnect(hisport_dev_s *hisport_dev)
{
    s32 ret;

    ret = uart_register_by_port(hisport_dev->id);
    if (ret) {
        LOG(LOG_ERROR, "uart register failed, ret=%d", ret);
        return ret;
    }

    ret = hisport_uart_deinit_by_port(hisport_dev->id);
    if (ret) {
        LOG(LOG_ERROR, "uart deinit failed, ret=%d.", ret);
        return ret;
    }

    writel(HIS_UART_SEL_BMC_UART, hisport_dev->base + HIS_UART_SEL);
    lp_subsys_reg_read_write(LP_SUBSYS_CSR_LPSC_SUPERIO_CTRL_OFFSET_ADDR, HIS_ESPI_SEL_MASK, HIS_ESPI_SEL_ESPI);

    return 0;
}

static s32 hisport_hw_init_connect(void *dev, unsigned long arg)
{
    hisport_dev_s *hisport_dev = dev;
    s32 ret;
    u32 val;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return -EINVAL;
    }

    if (copy_from_user(&val, (void __user *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "copy_from_user failed");
        return -EFAULT;
    }

    if (val) {
        ret = hisport_uart_connect(hisport_dev);
    } else {
        ret = hisport_uart_disconnect(hisport_dev);
    }

    if (ret) {
        LOG(LOG_ERROR, "hisport hw %s connect failed, ret=%d.", val ? "init" : "deinit", ret);
    }

    return ret;
}

static hisport_multifunc_s g_func_map[] = {
    {HIS_CMD_I2C_STREAM_READ,   hisport_i2c_stream_read},
    {HIS_CMD_I2C_STREAM_WRITE,  hisport_i2c_stream_write},
    {HIS_CMD_SPI_STREAM_READ,   hisport_spi_stream_read},
    {HIS_CMD_SPI_STREAM_WRITE,  hisport_spi_stream_write},
    {HIS_CMD_OEM_STREAM_READ,   hisport_oem_stream_read},
    {HIS_CMD_OEM_STREAM_WRITE,  hisport_oem_stream_write},
    {HIS_CMD_JTAG_SAMPLE_READ,  hisport_jtag_sample_read},
    {HIS_CMD_JTAG_SAMPLE_WRITE, hisport_jtag_sample_write},
    {HIS_CMD_GPIO_SAMPLE_READ,  hisport_gpio_sample_read},
    {HIS_CMD_GPIO_SAMPLE_WRITE, hisport_gpio_sample_write},
    {HIS_CMD_INT_READ,          hisport_extern_int_read},
    {HIS_CMD_INIT_CONNECT,      hisport_hw_init_connect},
    {HIS_CMD_MCTP_STREAM_READ,  hisport_mctp_stream_read},
    {HIS_CMD_MCTP_STREAM_WRITE, hisport_mctp_stream_write},
};

static long hisport_ioctl(struct file *filp, u32 command, unsigned long arg)
{
    hisport_dev_s *hisport_dev = filp->private_data;
    u32 i;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return -ENODEV;
    }

    if (command == HIS_CMD_INIT) {
        return hisport_hw_init(hisport_dev, arg);
    }

    if (!hisport_hw_connected(hisport_dev)) {
        return -EAGAIN;
    }

    for (i = 0; i < ARRAY_SIZE(g_func_map); i++) {
        if (command == g_func_map[i].cmd) {
            return g_func_map[i].func(hisport_dev, arg);
        }
    }

    LOG(LOG_ERROR, "hisport cmd(0x%x) isn't support.", _IOC_NR(command));
    return -EINVAL;
}

static const struct file_operations g_hisport_fops = {
    .owner = THIS_MODULE,
    .open = hisport_open,
    .release = hisport_release,
    .unlocked_ioctl = hisport_ioctl,
};

static s32 hisport_sub_module_init(hisport_dev_s *hisport_dev)
{
    if (stream_resource_init(hisport_dev)) {
        LOG(LOG_ERROR, "hisport:%u stream init failed", hisport_dev->id);
        return -ENOMEM;
    }

    if (sample_resource_init(hisport_dev)) {
        LOG(LOG_ERROR, "hisport:%u sample init failed", hisport_dev->id);
        return -ENOMEM;
    }

    if (extern_int_resource_init(hisport_dev)) {
        LOG(LOG_ERROR, "hisport:%u extern intr init failed", hisport_dev->id);
        return -ENOMEM;
    }

    if (hisport_conn_init(hisport_dev)) {
        LOG(LOG_ERROR, "hisport:%u conn init failed", hisport_dev->id);
        return -ENOMEM;
    }

    return 0;
}

static s32 hisport_intr_init(struct platform_device *pdev, hisport_dev_s *hisport_dev)
{
    s32 irq0, irq1, ret = 0;

    irq0 = platform_get_irq(pdev, 0);
    irq1 = platform_get_irq(pdev, 1);
    if (irq0 < 0 || irq1 < 0) {
        LOG(LOG_ERROR, "get irq failed:%d %d", irq0, irq1);
        return -EINVAL;
    }

    ret = devm_request_irq(hisport_dev->dev, irq0, hisport_irq_handler, 0, dev_name(hisport_dev->dev), hisport_dev);
    if (ret) {
        LOG(LOG_ERROR, "irq0 request failed");
        return ret;
    }

    ret = devm_request_irq(hisport_dev->dev, irq1, hisport_extern_int_irq_handler, 0,
                           dev_name(hisport_dev->dev), hisport_dev);
    if (ret) {
        LOG(LOG_ERROR, "irq1 request failed");
    }

    return ret;
}

static s32 hisport_probe(struct platform_device *pdev)
{
    hisport_dev_s *hisport_dev = NULL;
    struct resource *res;
    s32 ret;

    hisport_dev = devm_kzalloc(&pdev->dev, sizeof(hisport_dev_s), GFP_KERNEL);
    if (!hisport_dev) {
        LOG(LOG_ERROR, "alloc hisport_dev failed");
        return -ENOMEM;
    }
    ret = of_property_read_u32(pdev->dev.of_node, "hisport_id", &(hisport_dev->id));
    if (ret || hisport_dev->id >= HISPORT_MAX_NUM) {
        LOG(LOG_ERROR, "get hisport id failed, hisport_id=%u, ret=%d", hisport_dev->id, ret);
        return -EINVAL;
    }
    hisport_dev->dev = &pdev->dev;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "get hisport resource failed");
        return -ENODEV;
    }

    hisport_dev->base = devm_ioremap_resource(hisport_dev->dev, res);
    if (IS_ERR(hisport_dev->base)) {
        LOG(LOG_ERROR, "hisport map source failed");
        return PTR_ERR(hisport_dev->base);
    }

    if (hisport_sub_module_init(hisport_dev)) {
        return -EFAULT;
    }

    if (hisport_intr_init(pdev, hisport_dev)) {
        return -EFAULT;
    }

    platform_set_drvdata(pdev, hisport_dev);
    hisport_debugfs_init(hisport_dev);
    ret = comm_init_dev(&hisport_dev->hisport_cdev, &g_hisport_fops, hisport_dev->id ? HISPORT1_NAME : HISPORT0_NAME);
    if (ret) {
        hisport_debugfs_exit(hisport_dev);
        LOG(LOG_ERROR, "cdev init failed");
    }

    return ret;
}

static s32 hisport_remove(struct platform_device *pdev)
{
    hisport_dev_s *hisport_dev = platform_get_drvdata(pdev);

    if (hisport_dev) {
        comm_cleanup_dev(&hisport_dev->hisport_cdev);
        hisport_debugfs_exit(hisport_dev);
        hisport_int_disable(hisport_dev);
    }

    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id g_hisport_match[] = {
    { .compatible = "hisilicon, hisport" }, {}
};

static struct platform_driver g_hisport_driver = {
    .driver = {
        .name = DEV_HISPORT_NAME,
        .of_match_table = g_hisport_match,
    },

    .probe = hisport_probe,
    .remove = hisport_remove,
};
module_platform_driver(g_hisport_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("hisport driver");