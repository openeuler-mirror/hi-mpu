// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */
#ifdef CONFIG_POWER_FAIL_PROTECTION
#include <linux/mtd/mtd.h>
#include "pfp_data.h"
#include "pfp_usr_api.h"

/* Note: need adaptation start */
#define MTD_DEVICE_NAME "sfc0cs1"
#define MTD_BLOCK_SIZE 0x10000

#define MTD_DATA_SIZE 0x30000
#define MTD_DATA_START 0x0
#define MTD_DATA_END (MTD_DATA_START + MTD_DATA_SIZE)
/* Note: need adaptation end */

static struct mtd_info *g_mtd_device;

static int pfp_sfc_params_check(phys_addr_t ram_start, phys_addr_t ram_end)
{
    if (ram_start == 0 || ram_end == 0) {
        pr_err("sfc parameters is null\n");
        return -EINVAL;
    }

    if (ram_end <= ram_start) {
        pr_err("parameters is invalid\n");
        return -EINVAL;
    }

    return 0;
}

static int pfp_sfc_get_device_size(unsigned int *device_size)
{
    if (device_size == NULL) {
        pr_err("device_size is null\n");
        return -EINVAL;
    }

    *device_size = MTD_DATA_SIZE;
    return 0;
}

static int pfp_sfc_device_init(void)
{
    g_mtd_device = get_mtd_device_nm(MTD_DEVICE_NAME);
    if ((g_mtd_device == NULL) || IS_ERR(g_mtd_device)) {
        pr_err("Error:mtd device:%s error,not found\n", MTD_DEVICE_NAME);
        return -EINVAL;
    }
    return 0;
}

static void pfp_sfc_device_deinit(void)
{
    put_mtd_device(g_mtd_device);
}

static int pfp_sfc_device_erase(unsigned int size, unsigned int offset)
{
    int ret;
    struct erase_info instr = {0};

    if (size == 0 || offset + size > MTD_DATA_SIZE) {
        pr_err("erase parameters is invalid, offset = %d, size = %d\n", offset, size);
        return -EINVAL;
    }

    instr.addr = MTD_DATA_START + offset;
    instr.len = size;
    ret = mtd_erase(g_mtd_device, &instr);
    if (ret != 0) {
        pr_err("Error:mtd device:%s erase error, ret = %d\n", MTD_DEVICE_NAME, ret);
        return ret;
    }
    pr_info("mtd erase success\n");
    return 0;
}

static int pfp_sfc_device_write(uintptr_t vir_addr, unsigned int size, unsigned int offset)
{
    size_t len;
    int ret;

    if (vir_addr == 0 || size == 0 || offset + size > MTD_DATA_SIZE) {
        pr_err("parameters is invalid\n");
        return -EINVAL;
    }

    ret = mtd_write(g_mtd_device, MTD_DATA_START + offset, size, &len, (const u_char *)vir_addr);
    if (ret != 0 || len != size) {
        pr_err("write error, ret = %d, len = %ld, size = %d\n", ret, len, size);
        return ret;
    }
    pr_info("data write success\n");
    return 0;
}

static int pfp_sfc_device_read(uintptr_t vir_addr, unsigned int size, unsigned int offset)
{
    size_t len;
    int ret;

    if (vir_addr == 0 || size == 0 || offset + size > MTD_DATA_SIZE) {
        pr_err("parameters is invalid\n");
        return -EINVAL;
    }

    ret = mtd_read(g_mtd_device, MTD_DATA_START + offset, size, &len, (u_char *)vir_addr);
    if (ret != 0) {
        printk("Failed to read data from MTD device\n");
        return ret;
    }
    pr_info("data restore success\n");
    return 0;
}

static pfp_data_device_t g_pfp_sfc_device = {
    .params_check = pfp_sfc_params_check,
    .get_device_size = pfp_sfc_get_device_size,
    .device_init = pfp_sfc_device_init,
    .device_deinit = pfp_sfc_device_deinit,
    .device_erase = pfp_sfc_device_erase,
    .device_write = pfp_sfc_device_write,
    .device_read = pfp_sfc_device_read,
};

pfp_data_device_t *pfp_data_get_ops(void)
{
    return &g_pfp_sfc_device;
}

#endif