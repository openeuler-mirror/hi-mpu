// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sfc os diff
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "sfc_osadp.h"

static struct device_node *hisfc_drv_get_device_node(const hisfc_core_host *c_host)
{
    struct platform_device *pdev = NULL;
    pdev = hisfc_drv_get_platform_device(c_host);
    if (pdev == NULL) {
        LOG(LOG_ERROR, "hisfc_drv_get_device_node err");
        return NULL;
    }

    return pdev->dev.of_node;
}

s32 hisfc_drv_plat_get_cfg_cs(hisfc_core_host *c_host, u32 *cfg_cs)
{
    s32 ret;
    ret = of_property_read_u32_index(hisfc_drv_get_device_node(c_host), "sfccsid", 0, cfg_cs);
    if (ret) {
        LOG(LOG_ERROR, "of_property_read_u32_index id failed. ret %d", ret);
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

s8 *hisfc_drv_plat_mem_zalloc(hisfc_core_host *c_host, u32 mtype, u32 size)
{
    return (s8 *)kzalloc(size, GFP_KERNEL);
}

void hisfc_drv_plat_mem_free(hisfc_core_host *c_host, u32 mtype, const u8 *ptr)
{
    kfree(ptr);

    return;
}

dma_addr_t hisfc_drv_plat_dma_map(const hisfc_core_host *c_host, u8 *dma_buf,
                                  size_t size, enum sfc_dma_type type)
{
    struct platform_device *pdev = NULL;
    struct device *cdev = NULL;
    s32 dma_type;

    dma_type = (type == SFC_DMA_TO_DEVICE) ? DMA_TO_DEVICE : DMA_FROM_DEVICE;
    pdev = hisfc_drv_get_platform_device(c_host);
    if (pdev == NULL) {
        return 0;
    }
    cdev = &pdev->dev;

    return sfc_osadp_dma_map_single(cdev, dma_buf, size, dma_type);
}

void hisfc_drv_plat_dma_unmap(const hisfc_core_host *c_host, dma_addr_t addr,
                              size_t size, enum sfc_dma_type type)
{
    struct platform_device *pdev = NULL;
    struct device *cdev = NULL;
    s32 dma_type;

    dma_type = (type == SFC_DMA_TO_DEVICE) ? DMA_TO_DEVICE : DMA_FROM_DEVICE;
    pdev = hisfc_drv_get_platform_device(c_host);
    if (pdev == NULL) {
        return;
    }
    cdev = &pdev->dev;

    sfc_osadp_dma_unmap_single(cdev, addr, size, dma_type);

    return;
}

sfc_plat_operations g_sfc_platdrv_ops = {
    .plat_get_cfg_cs = hisfc_drv_plat_get_cfg_cs,
    .plat_get_irq_num = NULL,
    .plat_get_reg_base = hisfc_drv_plat_get_reg_base,
    .plat_get_io_base = hisfc_drv_plat_get_io_base,
    .plat_mem_zalloc = hisfc_drv_plat_mem_zalloc,
    .plat_mem_free = hisfc_drv_plat_mem_free,
    .plat_dma_map = hisfc_drv_plat_dma_map,
    .plat_dma_unmap = hisfc_drv_plat_dma_unmap,
    .plat_ioremap_wc = NULL,
    .plat_modify_mtd_cb = NULL,
};
