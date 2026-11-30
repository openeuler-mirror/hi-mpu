// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sfc os diff header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _SFC_OSADP_H_
#define _SFC_OSADP_H_

#include <linux/delay.h>
#include <linux/device.h>
#include <linux/dma-mapping.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mtd/mtd.h>
#include <linux/mtd/partitions.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/platform_device.h>
#include <linux/sched.h>
#include <linux/semaphore.h>
#include <linux/slab.h>
#include <linux/string_helpers.h>

#include <asm/io.h>
#include <asm/setup.h>
#include <asm/uaccess.h>
#include "comm_knl_api.h"
#include "sfc_diff.h"

#define SFC_API_C               0x2f
#define SFC_OSADP_C             0x30
#define SFC_SYS_FUNC_C          0x31
#define SFC_CORE_C              0x32
#define SFC_PLAT_C              0x33
#define SFC_GODBOX_C            0x34
#define SFC_SPI_IDS_C           0x35
#define SFC_FLASH_DEVICES_OPS_C 0x36
#define SFC_IDS_C               0x37

#define sfc_osadp_dma_map_single(d, a, s, r)      dma_map_single(d, a, s, r)
#define sfc_osadp_dma_unmap_single(d, a, s, r)    dma_unmap_single(d, a, s, r)
#define sfc_osadp_mb()                            mb()
#include "sfc0_core.h"
extern struct platform_device *hisfc_drv_get_platform_device(const hisfc_core_host *c_host);

s32 hisfc_drv_plat_get_cfg_cs(hisfc_core_host *c_host, u32 *cfg_cs);
void __iomem *hisfc_drv_plat_get_reg_base(hisfc_core_host *c_host);
void __iomem *hisfc_drv_plat_get_io_base(hisfc_core_host *c_host);

s8 *hisfc_drv_plat_mem_zalloc(hisfc_core_host *c_host, u32 mtype, u32 size);
void hisfc_drv_plat_mem_free(hisfc_core_host *c_host, u32 mtype, const u8 *ptr);
dma_addr_t hisfc_drv_plat_dma_map(const hisfc_core_host *c_host, u8 *dma_buf, size_t size, enum sfc_dma_type type);
void hisfc_drv_plat_dma_unmap(const hisfc_core_host *c_host, dma_addr_t addr, size_t size, enum sfc_dma_type type);

#endif
