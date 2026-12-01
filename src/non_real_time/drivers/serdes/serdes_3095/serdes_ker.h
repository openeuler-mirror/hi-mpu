// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: serdes module sdk interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#ifndef _SERDES_KER__H_
#define _SERDES_KER__H_

#include "chip_data.h"

typedef struct {
    cdev_st serdes_dev; /* 设备结构体指针 */
    struct mutex lock;
} serdes_device_info_s;

#define DEV_SERDES_NAME "serdes"

extern void __iomem *g_chip_serdes_base_addr[CHIP_SERDES_ALL_MACRO_NUM];
extern void __iomem *g_host_subctrl_base;
extern void __iomem *g_hp_subctrl_base;
extern void __iomem *g_sysctrl_base;
extern void __iomem *g_hp_usb_pcs_base;
extern void __iomem *g_host_usb_pcs_base;
#ifdef CONFIG_SERDES_FPGA
extern void __iomem *g_fw_load_base;
#endif

#endif /* _SERDES_KER__H_ */