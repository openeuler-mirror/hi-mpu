// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */
#ifdef CONFIG_POWER_FAIL_PROTECTION
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/bio.h>
#include <linux/blkdev.h>

#include "pfp_data.h"

/* Note: need adaptation start */
#define PFP_EMMC_PARTITION "/dev/mmcblk0p2"  // read write paritition
/* Note: need adaptation end */

static struct file *g_emmc_file, *g_emmc_w_file;
static unsigned long g_emmc_size;

static int get_partition_size(const char *partition_name, unsigned int *out_size)
{
    struct block_device *bdev;
    struct gendisk *gd;
    unsigned long size;

    if (partition_name == NULL || out_size == NULL) {
        pr_err("parameters is null\n");
        return -EINVAL;
    }

    bdev = lookup_bdev(partition_name);
    if (!bdev) {
        pr_err("Could not find block device: %s\n", partition_name);
        return -1;
    }

    gd = bdev->bd_disk;
    if (!gd) {
        pr_err("Could not find gendisk for device: %s\n", partition_name);
        bdput(bdev);
        return -1;
    }

    size = get_capacity(gd);
    size = size << SECTOR_SHIFT;

    bdput(bdev);
    *out_size = size;

    pr_info("Size of partition %s: %lu bytes\n", partition_name, size);

    return 0;
}

static int pfp_emmc_params_check(phys_addr_t ram_start, phys_addr_t ram_end)
{
    if (ram_start == 0 || ram_end == 0) {
        pr_err("parameters is null\n");
        return -EINVAL;
    }

    if (ram_end <= ram_start || g_emmc_size == 0) {
        pr_err("parameters is invalid\n");
        return -EINVAL;
    }
    return 0;
}

static int pfp_emmc_get_device_size(unsigned int *device_size)
{
    struct file *temp_file;
    if (device_size == NULL) {
        pr_err("parameters is null\n");
        return -EINVAL;
    }

    temp_file = filp_open(PFP_EMMC_PARTITION, O_RDWR, 0);
    if (IS_ERR(temp_file)) {
        pr_err("failed to open device: %ld\n", PTR_ERR(temp_file));
        return -1;
    }

    filp_close(temp_file, NULL);

    if (get_partition_size(PFP_EMMC_PARTITION, device_size)) {
        pr_err("get partition size failed\n");
        return -EINVAL;
    }

    g_emmc_size = *device_size;
    
    // 验证分区足够大以容纳PFP存储区域
    if (*device_size < PFP_STORAGE_END) {
        pr_err("Partition size must be at least 2293760 bytes, current size is %lu bytes\n",
               g_emmc_size);
        return -EINVAL;
    }

    return 0;
}

static int pfp_emmc_device_init(void)
{
    g_emmc_file = filp_open(PFP_EMMC_PARTITION, O_RDWR | O_SYNC, 0);
    if (IS_ERR(g_emmc_file)) {
        pr_err("failed to open emmc_r device: %ld\n", PTR_ERR(g_emmc_file));
        return -1;
    }

    g_emmc_w_file = filp_open(PFP_EMMC_PARTITION, O_WRONLY | O_SYNC, 0644); // permission: 0644
    if (IS_ERR(g_emmc_w_file)) {
        filp_close(g_emmc_file, NULL);
        g_emmc_file = NULL;
        pr_err("failed to open emmc_w device: %ld\n", PTR_ERR(g_emmc_w_file));
        return -1;
    }

    return 0;
}

static void pfp_emmc_device_deinit(void)
{
    filp_close(g_emmc_file, NULL);
    g_emmc_file = NULL;
    filp_close(g_emmc_w_file, NULL);
    g_emmc_w_file = NULL;
}

static int pfp_emmc_device_erase(unsigned int size, unsigned int offset)
{
    (void)size;
    (void)offset;
    return 0;
}

static int pfp_emmc_device_write(uintptr_t vir_addr, unsigned int size, unsigned int offset)
{
    ssize_t bytes_written;
    loff_t temp_pos = PFP_STORAGE_START + offset;  // 在安全偏移后的192KB区域内

    // 基础参数检查
    if (vir_addr == 0 || size == 0) {
        pr_err("Invalid parameters: null address or zero size\n");
        return -EINVAL;
    }

    bytes_written = kernel_write(g_emmc_w_file, (char *)vir_addr, size, &temp_pos);
    if (bytes_written < 0) {
        pr_err("failed to write data bytes_written: %ld, size: %u, offset: %llu\n", bytes_written, size, temp_pos);
        return -1;
    }

    return 0;
}

static int pfp_emmc_device_read(uintptr_t vir_addr, unsigned int size, unsigned int offset)
{
    ssize_t bytes_read;
    loff_t temp_pos = PFP_STORAGE_START + offset;

    // 基础参数检查
    if (vir_addr == 0 || size == 0) {
        pr_err("Invalid parameters: null address or zero size\n");
        return -EINVAL;
    }

    bytes_read = kernel_read(g_emmc_file, (void *)vir_addr, size, &temp_pos);
    if (bytes_read < 0) {
        pr_err("failed to read data bytes_written: %ld, size: %u, offset: %llu\n", bytes_read, size, temp_pos);
        return -1;
    }

    return 0;
}

static pfp_data_device_t g_pfp_emmc_device = {
    .params_check = pfp_emmc_params_check,
    .get_device_size = pfp_emmc_get_device_size,
    .device_init = pfp_emmc_device_init,
    .device_deinit = pfp_emmc_device_deinit,
    .device_erase = pfp_emmc_device_erase,
    .device_write = pfp_emmc_device_write,
    .device_read = pfp_emmc_device_read,
};

pfp_data_device_t *pfp_data_get_ops(void)
{
    return &g_pfp_emmc_device;
}

#endif