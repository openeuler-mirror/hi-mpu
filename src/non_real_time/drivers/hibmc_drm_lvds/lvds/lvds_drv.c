// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include "lvds_hal.h"
#include "hibmc_lvds.h"

#define HISI_LVDS_BASE_ADDR    0x22050000
#define HISI_LVDS_REG_SIZE     0x10000

void *g_lvds_addr = NULL;
static void *drv_lvds_addr_map(void)
{
    void *ret;

    ret = ioremap(HISI_LVDS_BASE_ADDR, HISI_LVDS_REG_SIZE);
    if (!ret) {
        printk("lvds base addr iore map failed");
    }

    return ret;
}

static void drv_lvds_addr_unmap(void)
{
    iounmap(g_lvds_addr);
    g_lvds_addr = NULL;
}

int drv_lvds_init_addr()
{
    g_lvds_addr = drv_lvds_addr_map();
    if (!g_lvds_addr) {
        printk("lvds base addr iore map failed");
        return -ENOMEM;
    }

    return 0;
}

void drv_lvds_module_init(void)
{
    hal_lvds_init(g_lvds_addr);
    hal_lvds_enable(g_lvds_addr);
}

void drv_lvds_module_exit(void)
{
    hal_lvds_disable(g_lvds_addr);
    drv_lvds_addr_unmap();
}
