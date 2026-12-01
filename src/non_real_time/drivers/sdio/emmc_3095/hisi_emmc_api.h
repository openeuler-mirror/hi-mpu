// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
 
#ifndef HI_EMMC_API_H_
#define HI_EMMC_API_H_

#include <linux/miscdevice.h>
#include <linux/mmc/host.h>
#include <linux/../../drivers/mmc/core/core.h>
#include "hw_lock_memmap.h"
#include "mmc_usr_api.h"
 
#define GPP0_AREA_INDEX  4
#define MMC_AREA_MAX_NUM 7
#define GPP_BASE_OFFSET 3

#define SHIFT_8BIT  8
#define SHIFT_16BIT 16
#define SHIFT_24BIT 24
#define SEC_CNT_OFFSET_1  1
#define SEC_CNT_OFFSET_2  2
#define SEC_CNT_OFFSET_3  3

#define MMC_EXT_CSD_MODE_OPERATION_CODES 29
#define MMC_EXT_CSD_MODE_CONFIG          30
#define MMC_EXT_CSD_FFU_FEATURES         492
#define MMC_EXT_CSD_FFU_SUPPORTED_MODES  493
#define MMC_EXT_CSD_FFU_FW_CONFIG        169

#define EMMC_ERASE_GROUP_MODE   0
#define EMMC_ERASE_TRIM_MODE    1
#define EMMC_ERASE_DISCARD_MODE 3

/* 江波龙专有CMD */
#define JBL_CMD56_ARG 0x110005f1
#define CMD56         56

long hisi_mmc_ioctl(struct file *pfile, u32 cmd, unsigned long arg);

#endif