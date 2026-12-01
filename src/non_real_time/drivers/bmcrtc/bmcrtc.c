// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * BMCRTC acquire clock interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "bmcrtc_usr_api.h"
#include "bmcrtc.h"

static s32 bmcrtc_open(struct inode *inodes, struct file *filp)
{
    bmcrtc_info_s *bmcrtc_info = NULL;
    cdev_st *cst_dev = NULL;

    if (!(inodes->i_cdev)) {
        LOG(LOG_ERROR, "can not find bmcrtc cdev");
        return -ENODEV;
    }

    cst_dev = container_of(inodes->i_cdev, cdev_st, cdev);
    bmcrtc_info = container_of(cst_dev, bmcrtc_info_s, chrdev);
    filp->private_data = bmcrtc_info;

    return 0;
}

static s32 bmcrtc_release(struct inode *inodes, struct file *filp)
{
    filp->private_data = NULL;
    return 0;
}

/*****************************************************************************
 函 数 名  : bmcrtc_read
 功能描述  : RTC 读操作，获取时间
 输入参数  : unsigned long arg: 命令字参数
 输出参数  : 无
 返 回 值  : s32, 0:成功, 其他:失败
*****************************************************************************/
static s32 bmcrtc_read(unsigned long arg, bmcrtc_info_s *bmcrtc_info)
{
    bmcrtc_time_s cur_time;

    spin_lock(&bmcrtc_info->lock);
    cur_time.nanoseconds = readl(bmcrtc_info->virt_base + RTC_NANO_SECOND_CFG);
    cur_time.seconds = readl(bmcrtc_info->virt_base + RTC_SECOND_CFG);
    spin_unlock(&bmcrtc_info->lock);

    if (copy_to_user((void __user *)(uintptr_t)arg, &cur_time, sizeof(bmcrtc_time_s))) {
        LOG(LOG_ERROR, "copy to user fail");
        return -EFAULT;
    }

    return 0;
}
/* ****************************************************************************
 函 数 名  : bmcrtc_write
 功能描述  : RTC 写操作，修改时间
 输入参数  : unsigned long arg: 命令字参数
 输出参数  : s32, 0:成功, 其他:失败
 返 回 值  : s32
**************************************************************************** */
static s32 bmcrtc_write(unsigned long arg, bmcrtc_info_s *bmcrtc_info)
{
    bmcrtc_time_s cur_time = { 0 };

    if (copy_from_user(&cur_time, (void __user *)(uintptr_t)arg, sizeof(bmcrtc_time_s))) {
        LOG(LOG_ERROR, "copy from user fail");
        return -EFAULT;
    }
    
    /* 增加纳秒级数据的限制 */
    if (cur_time.nanoseconds >= TOP_LIMIT) {
        LOG(LOG_ERROR, "cur_time.nanoseconds must lower than %u", TOP_LIMIT);
        return -EINVAL;
    }

    spin_lock(&bmcrtc_info->lock);
    writel(cur_time.seconds, bmcrtc_info->virt_base + RTC_SECOND_CFG);
    writel(cur_time.nanoseconds, bmcrtc_info->virt_base + RTC_NANO_SECOND_CFG);
    spin_unlock(&bmcrtc_info->lock);

    return 0;
}

/*****************************************************************************
 函 数 名  : bmcrtc_enable
 功能描述  : RTC 使能或不使能
 输入参数  : u32 flag: 0: disable; 非0: enable
 输出参数  : 无
 返 回 值  : 无
*****************************************************************************/
static void bmcrtc_enable(u32 flag, bmcrtc_info_s *bmcrtc_info)
{
    writel(flag, bmcrtc_info->virt_base + RTC_SWITCH);

    return;
}

static long bmcrtc_ioctl(struct file *files, u32 cmd, unsigned long arg)
{
    bmcrtc_info_s *bmcrtc_info = NULL;
    s32 ret = 0;

    bmcrtc_info = files->private_data;
    if (!bmcrtc_info) {
        LOG(LOG_ERROR, "can not find bmcrtc_info");
        return -ENODEV;
    }

    switch (cmd) {
        case RTC_IOCIG_ENABLE:
            bmcrtc_enable(RTC_ENABLE, bmcrtc_info);
            break;
        case RTC_IOCIG_DISABLE:
            bmcrtc_enable(RTC_DISABLE, bmcrtc_info);
            break;
        case RTC_GET_TIME:
            ret = bmcrtc_read(arg, bmcrtc_info);
            break;
        case RTC_MOD_TIME:
            ret = bmcrtc_write(arg, bmcrtc_info);
            break;
        default:
            LOG(LOG_ERROR, "cmd=%u error ", _IOC_NR(cmd));
            return -ENOTTY;
    }

    return ret;
}

static const struct file_operations g_bmcrtc_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = bmcrtc_ioctl,
    .open = bmcrtc_open,
    .release = bmcrtc_release,
};

static s32 bmcrtc_of_probe(struct platform_device *pdev)
{
    struct resource *reg_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    bmcrtc_info_s *bmcrtc_info = NULL;
    s32 ret;

    if (reg_res == NULL) {
        LOG(LOG_ERROR, "reg_res is null");
        return -EINVAL;
    }

    bmcrtc_info = devm_kzalloc(&pdev->dev, sizeof(bmcrtc_info_s), GFP_KERNEL);
    if (bmcrtc_info == NULL) {
        LOG(LOG_ERROR, "failed to allocate bmcrtc_info structure");
        return -ENOMEM;
    }

    bmcrtc_info->virt_base = devm_ioremap(&pdev->dev, reg_res->start, resource_size(reg_res));
    if (bmcrtc_info->virt_base == NULL) {
        LOG(LOG_ERROR, "failed to remap virtual address for bmcrtc");
        return -EFAULT;
    }

    ret = comm_init_dev(&bmcrtc_info->chrdev, &g_bmcrtc_fops, BMCRTC_DEV_NAME_KER);
    if (ret) {
        LOG(LOG_ERROR, "init miscdev for bmcrtc failed(%d)", ret);
        return -ENODEV;
    }

    spin_lock_init(&bmcrtc_info->lock);
    platform_set_drvdata(pdev, bmcrtc_info);

    LOG(LOG_PRINT, "BMCRTC Device Registered.");

    return 0;
}

static s32 bmcrtc_of_remove(struct platform_device *pdev)
{
    bmcrtc_info_s *bmcrtc_info = platform_get_drvdata(pdev);

    if (bmcrtc_info) {
        comm_cleanup_dev(&bmcrtc_info->chrdev);
        platform_set_drvdata(pdev, NULL);
    }

    return 0;
}

static const struct of_device_id g_bmcrtc_of_match[] = {
    { .compatible = "hisilicon,bmcrtc" }, {}
};

static struct platform_driver g_bmcrtc_driver = {
    .driver = {
        .name = BMCRTC_DEV_NAME_KER,
        .of_match_table = g_bmcrtc_of_match,
    },
    .probe = bmcrtc_of_probe,
    .remove = bmcrtc_of_remove,
};

module_platform_driver(g_bmcrtc_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hisilicon bmcrtc controller driver code");