// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HI_EMMC_OPS_H_
#define HI_EMMC_OPS_H_

#include <linux/miscdevice.h>
#include <linux/mmc/host.h>
#include <linux/../../drivers/mmc/core/core.h>

#define ADMA_DES_ACT(x)  (((x) & 0x3) << 4)
#define ADMA_DES_INT     BIT(2)
#define ADMA_DES_END     BIT(1)
#define ADMA_DES_VALID   BIT(0)
#define ADMA_ADDR_LO(x)  ((x) & 0xffffffff)
#define ADMA_ADDR_HI(x)  ((x) >> 32)

struct sdhci_adma2_32_desc {
    u16 cmd;
    u16 len;
    u32 addr_lo;
    u32 addr_hi;
    u32 resv[1]; /* 预留4个字节，满足16字节对齐 */
};

const struct mmc_host_ops *hisi_emmc_get_ops(void);
#endif
