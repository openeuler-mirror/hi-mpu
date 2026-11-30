// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sfc os diff
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include "sfc_osadp.h"

static struct device_node *hisfc_drv_get_device_node(const hisfc_core_host *c_host)
{
    struct platform_device *pdev = NULL;

    pdev = hisfc_drv_get_platform_device(c_host);
    if (pdev == NULL) {
        LOG(LOG_ERROR, "hisfc_drv_get_device_node error");
        return NULL;
    }

    return pdev->dev.of_node;
}

s32 hisfc_drv_plat_get_cfg_cs(hisfc_core_host *c_host, u32 *cfg_cs)
{
    s32 ret;
    ret = of_property_read_u32_index(hisfc_drv_get_device_node(c_host), "sfccsid", 0, cfg_cs);
    if (ret || *cfg_cs > HISFC_MAX_CHIP_NUM) {
        LOG(LOG_ERROR, "of_property_read_u32_index id failed. ret %d, cfg_cs(%u)", ret, *cfg_cs);
        return ret;
    }

    return ret;
}

void __iomem *hisfc_drv_plat_get_reg_base(hisfc_core_host *c_host)
{
    return of_iomap(hisfc_drv_get_device_node(c_host), 0);
}

void __iomem *hisfc_drv_plat_get_io_base(hisfc_core_host *c_host)
{
    return of_iomap(hisfc_drv_get_device_node(c_host), 1);
}

sfc_plat_operations g_sfc_platdrv_ops = {
    .plat_get_cfg_cs = hisfc_drv_plat_get_cfg_cs,
    .plat_get_irq_num = NULL,
    .plat_get_reg_base = hisfc_drv_plat_get_reg_base,
    .plat_get_io_base = hisfc_drv_plat_get_io_base,
    .plat_ioremap_wc = NULL,
    .plat_modify_mtd_cb = NULL,
};