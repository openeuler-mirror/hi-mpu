// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sfc os diff header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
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
#include "sfc0_core.h"
extern struct platform_device *hisfc_drv_get_platform_device(const hisfc_core_host *c_host);

#define HISFC_MAX_CHIP_NUM 0x3

s32 hisfc_drv_plat_get_cfg_cs(hisfc_core_host *c_host, u32 *cfg_cs);
void __iomem *hisfc_drv_plat_get_reg_base(hisfc_core_host *c_host);
void __iomem *hisfc_drv_plat_get_io_base(hisfc_core_host *c_host);

#endif
