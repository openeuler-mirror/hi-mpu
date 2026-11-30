// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * i2s driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/miscdevice.h>
#include "lp_subsys.h"
#include "lp_subsys_csr_addr_define.h"
#include "comm_knl_api.h"
#include "i2s_usr_api.h"
#include "i2s_core.h"
#include "i2s.h"

static irqreturn_t i2s_irq_handler(s32 irq, void *dev_id)
{
    i2s_dev_s *i2s_dev = (i2s_dev_s *)dev_id;
    u32 val;

    val = readl(i2s_dev->i2s_base + I2S_INI_STATUS_OFFSET);
    writel(val, i2s_dev->i2s_base + I2S_INT_CLR_OFFSET);

    return IRQ_HANDLED;
}

static s32 i2s_write(unsigned long arg, i2s_dev_s *i2s_dev)
{
    mmz_s mmz = {0};
    u32 write_bytes;
    s32 ret;
    u32 tmp;

    tmp = copy_from_user(&mmz, (void __user *)(uintptr_t)arg, sizeof(mmz_s));
    if (tmp) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    /* 使用已知的缓冲区大小进行检查 */
    if (mmz.size == 0 || mmz.size > I2S_DDR_SIZE) {
        LOG(LOG_ERROR, "invalid size: %u, max allowed: %u",
            mmz.size, I2S_DDR_SIZE);
        return -EINVAL;
    }

    if (mmz.size % I2S_FILE_SIZE_MIN_UNIT != 0) {
        LOG(LOG_ERROR, "audio file is invalid!");
        return -EINVAL;
    }

    /* 验证用户缓冲区指针 */
    if (!access_ok(mmz.buff, mmz.size)) {
        LOG(LOG_ERROR, "user buffer access failed!");
        return -EFAULT;
    }

    tmp = copy_from_user(i2s_dev->mmz_tmp, mmz.buff, mmz.size);
    if (tmp) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    write_bytes = i2s_write_data(i2s_dev, i2s_dev->mmz_tmp, mmz.size);

    up(&i2s_dev->sem);

    if (write_bytes != mmz.size) {
        LOG(LOG_ERROR, "i2s write data failed! mmz size: %u, write bytes: %u",
            mmz.size, write_bytes);
        ret = -EFAULT;
    }

    return ret;
}

static s32 i2s_get_size(unsigned long arg, i2s_dev_s *i2s_dev)
{
    u32 size;
    s32 ret;
    u32 tmp;

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    size = i2s_query_buf_info(i2s_dev, FREE_SIZE);

    up(&i2s_dev->sem);

    /* Ensure that the available space is an integer multiple of 128 bytes and the redundant space exceeds 32 bytes. */
    size = (size - I2S_MIN_RSV_SIZE) / I2S_FILE_SIZE_MIN_UNIT * I2S_FILE_SIZE_MIN_UNIT;

    tmp = copy_to_user((void __user *)(uintptr_t)arg, &size, sizeof(u32));
    if (tmp) {
        LOG(LOG_ERROR, "copy to user failed, ret: %d!", tmp);
        ret = -EFAULT;
    }

    return ret;
}

static s32 i2s_cmd_cfg(unsigned long arg, i2s_dev_s *i2s_dev)
{
    i2s_cfg_s cfg = {0};
    s32 ret;
    u32 tmp;

    tmp = copy_from_user(&cfg, (void __user *)(uintptr_t)arg, sizeof(i2s_cfg_s));
    if (tmp) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    ret = i2s_cfg(&cfg, i2s_dev);
    if (ret) {
        LOG(LOG_ERROR, "i2s cfg failed!");
    }

    return ret;
}

static s32 i2s_cmd_mute(unsigned long arg, i2s_dev_s *i2s_dev)
{
    bool enable;
    s32 ret;

    if (copy_from_user(&enable, (void __user *)(uintptr_t)arg, sizeof(bool))) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    ret = i2s_mute(enable, i2s_dev);
    if (ret) {
        LOG(LOG_ERROR, "i2s mute failed!");
        return ret;
    }

    return 0;
}

static s32 i2s_cmd_set_volume(unsigned long arg, i2s_dev_s *i2s_dev)
{
    u32 volume;
    s32 ret;

    if (copy_from_user(&volume, (void __user *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    if (volume > VOLUME_MAX) {
        LOG(LOG_ERROR, "i2s set volume(%u) failed!", volume);
        return -EINVAL;
    }

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    i2s_dev->dsp_ctrl.bits.volume = volume;

    writel(i2s_dev->dsp_ctrl.val, i2s_dev->i2s_base + I2S_DSP_CTRL_OFFSET);

    up(&i2s_dev->sem);

    return 0;
}

static s32 i2s_cmd_get_volume(unsigned long arg, i2s_dev_s *i2s_dev)
{
    u32 volume;
    s32 ret;
    u32 tem;

    ret = down_interruptible(&i2s_dev->sem);
    if (ret) {
        LOG(LOG_ERROR, "down_interruptible err(%d)!", ret);
        return ret;
    }

    i2s_dev->dsp_ctrl.val = readl(i2s_dev->i2s_base + I2S_DSP_CTRL_OFFSET);

    volume = i2s_dev->dsp_ctrl.bits.volume;

    up(&i2s_dev->sem);

    if (volume > VOLUME_MAX) {
        LOG(LOG_ERROR, "i2s cmd get volume failed, volume: %u!", volume);
        return -EFAULT;
    }

    tem = copy_to_user((void __user *)(uintptr_t)arg, &volume, sizeof(u32));
    if (tem) {
        LOG(LOG_ERROR, "copy to user failed, tem: %d!", tem);
        return -EFAULT;
    }

    return ret;
}

static s32 i2s_cmd_tx_enable(unsigned long arg, i2s_dev_s *i2s_dev)
{
    bool enable;

    if (copy_from_user(&enable, (void __user *)(uintptr_t)arg, sizeof(bool))) {
        LOG(LOG_ERROR, "copy from user failed!");
        return -EFAULT;
    }

    return i2s_tx_enable(enable, i2s_dev);
}

static long i2s_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    i2s_dev_s *i2s_dev = container_of(pfile->private_data, i2s_dev_s, miscdev);
    s32 ret;

    /* Command word validity check */
    ret = comm_ioc_parm_check(cmd, (void __user *)(uintptr_t)arg, I2S_CMD_MAGIC, I2S_CMD_MAX_NR);
    if (ret) {
        LOG(LOG_ERROR, "i2s cmd(%u) comm_ioc_parm_check err(%d)!", _IOC_NR(cmd), ret);
        return ret;
    }

    switch (cmd) {
        case I2S_CMD_ENABLE:
            ret = i2s_cmd_tx_enable(arg, i2s_dev);  /* start/end trans */
            break;

        case I2S_CMD_WRITE:  /* Transmit audio data */
            ret = i2s_write(arg, i2s_dev);
            break;

        case I2S_CMD_SIZE:  /* Obtains the size of the available space. */
            ret = i2s_get_size(arg, i2s_dev);
            break;

        case I2S_CMD_CFG:  /* configure the number of channels, quantization precision, and sampling rate. */
            ret = i2s_cmd_cfg(arg, i2s_dev);
            break;

        case I2S_CMD_MUTE:
            ret = i2s_cmd_mute(arg, i2s_dev);
            break;

        case I2S_CMD_GET_VOLUME:
            ret = i2s_cmd_get_volume(arg, i2s_dev);
            break;

        case I2S_CMD_SET_VOLUME:
            ret = i2s_cmd_set_volume(arg, i2s_dev);
            break;

        default:
            LOG(LOG_ERROR, "i2s cmd(%u) isn't support!", _IOC_NR(cmd));
            ret = -EINVAL;
            break;
    }

    return ret;
}

static s32 i2s_init(i2s_dev_s *i2s_dev)
{
    i2s_cfg_s cfg = {0};
    s32 ret;

    ret = i2s_info_parse(i2s_dev);
    if (ret) {
        LOG(LOG_ERROR, "i2s info parse failed!");
        return ret;
    }

    /* i2s clock enable */
    i2s_dev->crg_cfg.bits.clk_en = 1;
    i2s_dev->crg_cfg.bits.ws_en = 1;
    i2s_dev->crg_cfg.bits.bclk_en = 1;

    cfg.channel = CHANNEL_2;
    cfg.fs = FS_48;
    cfg.precision = PRECIS_16BIT;

    ret = i2s_cfg(&cfg, i2s_dev);
    if (ret) {
        LOG(LOG_ERROR, "i2s cfg failed!");
        return ret;
    }

    ret = aiao_init(i2s_dev);
    if (ret) {
        LOG(LOG_ERROR, "i2s aiao init failed!");
    }

    return ret;
}

static void i2s_free(i2s_dev_s *i2s_dev, struct platform_device *pdev)
{
    dma_free_coherent(&pdev->dev, I2S_DDR_SIZE, i2s_dev->mmz, i2s_dev->phys_mmz_addr);
}

static s32 i2s_mmz_alloc(i2s_dev_s *i2s_dev, struct platform_device *pdev)
{
    i2s_dev->mmz = dma_alloc_coherent(&pdev->dev, I2S_DDR_SIZE, &i2s_dev->phys_mmz_addr, GFP_KERNEL);
    if (!i2s_dev->mmz) {
        LOG(LOG_ERROR, "i2s mmz alloc phy addr failed!");
        return -ENOMEM;
    }

    i2s_dev->capability = I2S_DDR_SIZE;

    i2s_dev->mmz_tmp = devm_kzalloc(&pdev->dev, I2S_DDR_SIZE, GFP_KERNEL);
    if (!i2s_dev->mmz_tmp) {
        i2s_free(i2s_dev, pdev);
        LOG(LOG_ERROR, "i2s mmz alloc vir addr failed!");
        return -ENOMEM;
    }

    return 0;
}

static s32 i2s_init_irq(struct platform_device *pdev, i2s_dev_s *i2s_dev)
{
    s32 irq;
    s32 ret;

    irq = platform_get_irq(pdev, 0);
    if (irq < 0) {
        LOG(LOG_ERROR, "no IRQ defined in i2s!");
        return -EFAULT;
    }

    ret = devm_request_irq(&pdev->dev, irq, i2s_irq_handler, 0, pdev->name, (void *)i2s_dev);
    if (ret) {
        LOG(LOG_ERROR, "i2s request irq failed, ret(%d)!", ret);
        return -EFAULT;
    }

    return 0;
}

static const struct file_operations hisi_i2s_ops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = i2s_ioctl,
};

static s32 register_i2s(struct platform_device *pdev, i2s_dev_s *i2s_dev)
{
    s32 ret;

    i2s_dev->miscdev.minor = MISC_DYNAMIC_MINOR;
    i2s_dev->miscdev.fops = &hisi_i2s_ops;
    i2s_dev->miscdev.name = DEV_I2S_NAME;
    i2s_dev->miscdev.parent = &pdev->dev;

    ret = misc_register(&i2s_dev->miscdev);
    if (ret) {
        LOG(LOG_ERROR, "misc register i2s failed, ret(%d)!", ret);
        return -EFAULT;
    }

    return 0;
}

static s32 i2s_probe(struct platform_device *pdev)
{
    i2s_dev_s *i2s_dev = NULL;
    s32 ret;

    i2s_dev = devm_kzalloc(&pdev->dev, sizeof(i2s_dev_s), GFP_KERNEL);
    if (!i2s_dev) {
        LOG(LOG_ERROR, "devm kzalloc failed!");
        return -ENOMEM;
    }

    dev_set_drvdata(&pdev->dev, i2s_dev);

    ret = i2s_mmz_alloc(i2s_dev, pdev);
    if (ret) {
        LOG(LOG_ERROR, "i2s alloc failed, ret(%d)!", ret);
        return ret;
    }

    ret = i2s_init_irq(pdev, i2s_dev);
    if (ret) {
        goto err_alloc;
    }

    i2s_dev->i2s_base = of_iomap(pdev->dev.of_node, 0);
    if (IS_ERR(i2s_dev->i2s_base)) {
        LOG(LOG_ERROR, "i2s ioremap failed!");
        ret = PTR_ERR(i2s_dev->i2s_base);
        goto err_alloc;
    }

    init_mutex(&i2s_dev->sem);

    ret = i2s_init(i2s_dev);
    if (ret) {
        LOG(LOG_ERROR, "i2s init failed!");
        goto err_map;
    }

    ret = register_i2s(pdev, i2s_dev);
    if (ret) {
        goto err_init;
    }

    (void)lp_subsys_reg_write(LP_SUBSYS_CSR_LPSC_CRG_DIV_CTRL0_ADDR, I2S_122_DIV);

    return 0;

err_init:
    i2s_soft_reset();

err_map:
    iounmap(i2s_dev->i2s_base);

err_alloc:
    i2s_free(i2s_dev, pdev);

    return ret;
}

static s32 i2s_remove(struct platform_device *pdev)
{
    i2s_dev_s *i2s_dev = NULL;

    i2s_dev = dev_get_drvdata(&pdev->dev);

    misc_deregister(&i2s_dev->miscdev);

    i2s_soft_reset();

    iounmap(i2s_dev->i2s_base);

    i2s_free(i2s_dev, pdev);

    return 0;
}

static const struct of_device_id g_i2s_match[] = {
    { .compatible = "hisilicon, hisi-i2s" }, {}
};

static struct platform_driver g_i2s_driver = {
    .driver = {
        .name = DEV_I2S_NAME,
        .of_match_table = g_i2s_match,
    },

    .probe = i2s_probe,
    .remove = i2s_remove,
};

module_platform_driver(g_i2s_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hisilicon I2S controller driver code");