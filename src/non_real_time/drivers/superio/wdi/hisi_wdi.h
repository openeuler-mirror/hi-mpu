// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: WDI driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef WDI_DRV_H
#define WDI_DRV_H

#define WDI_STA_REG 0x0
#define WDI_IRM_REG 0x4
#define WDI_SP1_REG 0x8
#define WDI_SP2_REG 0xC

#define DEV_WDI_KER_NAME        "wdi"
#define DEV_ESPI1_WDI_KER_NAME  "espi1_wdi"

#define WDI_REG_WRITE(data, addr) (*((volatile u32 *)(addr)) = (data))
#define WDI_REG_READ(addr)        (*((volatile u32 *)(addr)))

#define WDI_LPC_NODE_OFFSET 0x0
#define WDI_ESPI_NODE_OFFSET 0x1

typedef enum {
    WDI_GROUP_0,
    WDI_GROUP_1,
    WDI_GROUP_MAX,
} wdi_group_e;

typedef struct {
    struct device *dev;
    void __iomem *base_addr;
    cdev_st wdi_cdev;
    u32 wdi_group;
    struct semaphore wdi_access_sem;
} wdi_private_s;

#endif  // WDI_DRV_H

