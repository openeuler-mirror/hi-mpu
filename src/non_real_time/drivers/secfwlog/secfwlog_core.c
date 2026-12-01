// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * secfwlog core Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/err.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/module.h>
#include <linux/jiffies.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/time.h>
#include <linux/time64.h>
#include "comm_knl_api.h"

#include "secfwlog_scan.h"
#include "secfwlog_alarm.h"
#include "secfwlog_core.h"
/* 每个文件可扫描最大行数为5000行 */
static s32 check_read_buf(secfwlog_read_info_s *info)
{
    u32 region;

    for (region = 0; region < LOG_FILE_NUM; region++) {
        if ((info->log_buf_len[region] > SINGLE_REGION_LOG_SIZE) || info->log_buf_len[region] == 0) {
            LOG(LOG_ERROR, "region: %u, log buf len is invalid.", region);
            return -EINVAL;
        }
    }

    return 0;
}

static s32 parsed_log_mem_alloc(secfwlog_dev_s *dev)
{
    dev->log[LAST_LOG_FILE] = (char *)vzalloc(SINGLE_REGION_LOG_SIZE);
    if (!dev->log[LAST_LOG_FILE]) {
        LOG(LOG_ERROR, "vzalloc last log fail.");
        return -ENOMEM;
    }
    dev->offset[LAST_LOG_FILE] = 0;

    dev->log[CURRENT_LOG_FILE] = (char *)vzalloc(SINGLE_REGION_LOG_SIZE);
    if (!dev->log[CURRENT_LOG_FILE]) {
        LOG(LOG_ERROR, "vzalloc current log fail.");
        vfree(dev->log[LAST_LOG_FILE]);
        dev->log[LAST_LOG_FILE] = NULL;
        return -ENOMEM;
    }
    dev->offset[CURRENT_LOG_FILE] = 0;

    return 0;
}

static void parsed_log_mem_free(secfwlog_dev_s *dev)
{
    vfree(dev->log[LAST_LOG_FILE]);
    vfree(dev->log[CURRENT_LOG_FILE]);
    dev->log[LAST_LOG_FILE] = NULL;
    dev->log[CURRENT_LOG_FILE] = NULL;
}

static s32 write_log_back_to_user(secfwlog_dev_s *dev, secfwlog_read_info_s *info)
{
    u32 log_length[LOG_FILE_NUM];
    u32 region;

    for (region = 0; region < LOG_FILE_NUM; region++) {
        log_length[region] = strlen(dev->log[region]) + 1; /* 1M日志空间包含最后的\0 */
        if ((log_length[region] > info->log_buf_len[region]) || (log_length[region] == 1)) {
            LOG(LOG_ERROR, "real log len is invalid: %u.", log_length[region]);
            return -EINVAL;
        }

        info->log_len[region] = log_length[region];
        if (copy_to_user(info->log_buf[region], dev->log[region], log_length[region])) {
            LOG(LOG_ERROR, "copy log to user %u fail.", region);
            return -EFAULT;
        }
    }

    return 0;
}

static s32 secfwlog_read(secfwlog_dev_s *dev, unsigned long arg)
{
    secfwlog_read_info_s read_info = {0};
    s32 ret = 0;

    if (copy_from_user(&read_info, (void __user *)(uintptr_t)arg, sizeof(secfwlog_read_info_s))) {
        LOG(LOG_ERROR, "copy from user fail.");
        return -EFAULT;
    }

    if (check_read_buf(&read_info)) {
        LOG(LOG_ERROR, "read buf invalid.");
        return -EINVAL;
    }

    down(&dev->sem_state);
    ret = parsed_log_mem_alloc(dev);
    if (ret) {
        LOG(LOG_ERROR, "parsed log mem alloc fail.");
        up(&dev->sem_state);
        return ret;
    }

    ret = scan_log_info(dev);
    if (ret) {
        LOG(LOG_ERROR, "scan log information fail.");
        goto exit_free;
    }

    ret = write_log_back_to_user(dev, &read_info);
    if (ret) {
        LOG(LOG_ERROR, "write log back to user fail.");
        goto exit_free;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &read_info, sizeof(secfwlog_read_info_s))) {
        LOG(LOG_ERROR, "copy to user fail.");
        ret = -EFAULT;
    }

exit_free:
    parsed_log_mem_free(dev);
    up(&dev->sem_state);

    return ret;
}

static s32 secfwlog_open(struct inode *inode, struct file *filp)
{
    secfwlog_dev_s *secfwlog_dev = NULL;
    cdev_st *cdev_tmp = NULL;

    if (!(inode->i_cdev)) {
        LOG(LOG_ERROR, "can not find secfwlog cdev");
        return -ENODEV;
    }
    cdev_tmp = container_of(inode->i_cdev, cdev_st, cdev);
    secfwlog_dev = container_of(cdev_tmp, secfwlog_dev_s, secfwlog_cdev);
    filp->private_data = secfwlog_dev;

    return 0;
}

static s32 secfwlog_release(struct inode *inode, struct file *filp)
{
    filp->private_data = NULL;

    return 0;
}

static s32 secfwlog_alarm(secfwlog_dev_s *dev, unsigned long arg)
{
    secfwlog_alarm_info_s alarm_info = {0};
    s32 ret = 0;

    if (copy_from_user(&alarm_info, (void __user *)(uintptr_t)arg, sizeof(secfwlog_alarm_info_s))) {
        LOG(LOG_ERROR, "copy from user fail.");
        return -EFAULT;
    }

    down(&dev->alarm_lock);
    if (alarm_info.enable) {
        ret = secfwlog_alarm_enable(dev, alarm_info.efd);
    } else {
        ret = secfwlog_alarm_disable(dev);
    }
    up(&dev->alarm_lock);

    if (ret) {
        LOG(LOG_ERROR, "alarm %s failed.", alarm_info.enable ? "enable" : "disable");
    }

    return ret;
}

static long secfwlog_ioctl(struct file *filp, u32 command, unsigned long arg)
{
    secfwlog_dev_s *secfwlog_dev = filp->private_data;

    if (!secfwlog_dev) {
        LOG(LOG_ERROR, "can not find secfwlog_dev");
        return -ENODEV;
    }

    if (command == SECFWLOG_READ) {
        return secfwlog_read(secfwlog_dev, arg);
    } else if (command == SECFWLOG_ALARM) {
        return secfwlog_alarm(secfwlog_dev, arg);
    }
    
    LOG(LOG_ERROR, "secfwlog cmd(%u) isn't support.", _IOC_NR(command));
    return -EINVAL;
}

const struct file_operations g_secfwlog_ops = {
    .owner = THIS_MODULE,
    .open = secfwlog_open,
    .release = secfwlog_release,
    .unlocked_ioctl = secfwlog_ioctl,
};

static u32 secfwlog_parse_index(char __iomem *str, u32 *idx)
{
    u32 index = 0;

    while (str[*idx] >= '0' && str[*idx] <= '9') {
        index = index * 10 + (str[*idx] - '0');
        (*idx)++;
    }

    return index;
}

/* index format:  secfwlog:index:"str" */
static s32 generate_index_table(char __iomem *str, u32 len, index_info_s *index_table)
{
    u32 start_pos = 0;
    u32 index = 0;
    u32 i = 0;

    while (str[i] != '\0') {
        if (i + strlen(DEV_SECFWLOG_NAME) > len) {
            break;
        }

        if (memcmp(&str[i], DEV_SECFWLOG_NAME, strlen(DEV_SECFWLOG_NAME)) == 0) {
            i += strlen(DEV_SECFWLOG_NAME);
            while (str[i] == ' ' || str[i] == ':') {
                i++;
            }

            index = secfwlog_parse_index(str, &i);
            if (index >= INDEX_MAX) {
                LOG(LOG_ERROR, "index(%u) is over flow.", index);
                continue;
            }

            while (str[i] != '"' && str[i] != '\0') {
                i++;
            }

            if (str[i] != '"') {
                continue;
            }

            start_pos = i + 1;
            i++;
            while (str[i] != '"' && str[i] != '\0') {
                i++;
            }
            if (str[i] == '"') {
                index_table[index].valid = 1;
                index_table[index].offset = start_pos;
                index_table[index].size = i - start_pos;
            }
        } else {
            i++;
        }
    }

    return 0;
}

static s32 secfwlog_index_init(secfwlog_dev_s *dev)
{
    u32 i;

    dev->index = (char __iomem *)(dev->base + LOG_INDEX_OFFSET);
    for (i = 0; i < LOG_INDEX_SIZE; i++) {
        if (dev->index[i] == '\0') {
            dev->index_length = i;
            break;
        }
    }

    if (i == LOG_INDEX_SIZE) {
        LOG(LOG_ERROR, "invalid index.");
        return -EINVAL;
    }

    dev->index_table = (index_info_s *)vzalloc(INDEX_TABLE_SIZE);
    if (!dev->index_table) {
        LOG(LOG_ERROR, "vzalloc index table fail");
        return -ENOMEM;
    }

    return generate_index_table(dev->index, dev->index_length, dev->index_table);
}

static void secfwlog_log_init(secfwlog_dev_s *dev)
{
    dev->log_param[CURRENT_LOG_FILE] = (log_param_s __iomem *)(dev->base + LOG_ACTIVE_OFFSET);
    dev->log_param[LAST_LOG_FILE] = (log_param_s __iomem *)(dev->base + LOG_GOLD_OFFSET);
    
    if (dev->log_param[CURRENT_LOG_FILE]->region_valid == REGION_INVALID) {
        dev->log_item_base[CURRENT_LOG_FILE] = (log_item_s __iomem *)(dev->base + LOG_GOLD_OFFSET);
        dev->log_item_base[LAST_LOG_FILE] = (log_item_s __iomem *)(dev->base + LOG_ACTIVE_OFFSET);
        dev->log_param[CURRENT_LOG_FILE] = (log_param_s __iomem *)(dev->base + LOG_GOLD_OFFSET);
        dev->log_param[LAST_LOG_FILE] = (log_param_s __iomem *)(dev->base + LOG_ACTIVE_OFFSET);
    } else {
        dev->log_item_base[CURRENT_LOG_FILE] = (log_item_s __iomem *)(dev->base + LOG_ACTIVE_OFFSET);
        dev->log_item_base[LAST_LOG_FILE] = (log_item_s __iomem *)(dev->base + LOG_GOLD_OFFSET);
    }
}

static void secfwlog_index_release(secfwlog_dev_s *dev)
{
    vfree(dev->index_table);
    dev->index_table = NULL;
}

static s32 secfwlog_probe(struct platform_device *pdev)
{
    secfwlog_dev_s *secfwlog_dev = NULL;
    struct resource *res;

    secfwlog_dev = devm_kzalloc(&pdev->dev, sizeof(secfwlog_dev_s), GFP_KERNEL);
    if (!secfwlog_dev) {
        LOG(LOG_ERROR, "secfwlog kzalloc fail.");
        return -ENOMEM;
    }

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "secfwlog get resource fail.");
        return -ENODEV;
    }

    secfwlog_dev->base = devm_ioremap_resource(&pdev->dev, res);
    if (IS_ERR(secfwlog_dev->base)) {
        LOG(LOG_ERROR, "secfwlog map source failed");
        return PTR_ERR(secfwlog_dev->base);
    }

    if (secfwlog_index_init(secfwlog_dev)) {
        LOG(LOG_ERROR, "secfwlog index init fail.");
        return -EFAULT;
    }

    secfwlog_log_init(secfwlog_dev);
    platform_set_drvdata(pdev, secfwlog_dev);
    init_mutex(&secfwlog_dev->sem_state);
    init_mutex(&secfwlog_dev->alarm_lock);

    if (comm_init_dev(&secfwlog_dev->secfwlog_cdev, &g_secfwlog_ops, DEV_SECFWLOG_NAME)) {
        LOG(LOG_ERROR, "secfwlog create dev failed!");
        secfwlog_index_release(secfwlog_dev);
        return -EFAULT;
    }
    LOG(LOG_PRINT, "secfwlog init successful.");

    return 0;
}

static s32 secfwlog_remove(struct platform_device *pdev)
{
    secfwlog_dev_s *secfwlog_dev = platform_get_drvdata(pdev);

    if (secfwlog_dev) {
        comm_cleanup_dev(&secfwlog_dev->secfwlog_cdev);
        secfwlog_index_release(secfwlog_dev);
        secfwlog_alarm_disable(secfwlog_dev);
        LOG(LOG_PRINT, "secfwlog remove.");
    }

    platform_set_drvdata(pdev, NULL);

    return 0;
}

static const struct of_device_id g_secfwlog_match[] = {
    { .compatible = "hisilicon, secfwlog"}, {}
};

static struct platform_driver g_secfwlog_driver = {
    .driver = {
        .name = DEV_SECFWLOG_NAME,
        .of_match_table = g_secfwlog_match,
    },

    .probe = secfwlog_probe,
    .remove = secfwlog_remove,
};
module_platform_driver(g_secfwlog_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("HiSilicon secfwlog driver");