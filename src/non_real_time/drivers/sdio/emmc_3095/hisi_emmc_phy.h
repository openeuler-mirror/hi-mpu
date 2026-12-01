// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HI_EMMC_PHY_H_
#define HI_EMMC_PHY_H_

#include <linux/miscdevice.h>
#include <linux/mmc/host.h>
#include <linux/../../drivers/mmc/core/core.h>
#include "hisi_emmc_init.h"

#define phy_readl(dev, off) readl((dev)->phy_base + (off))
#define phy_writel(dev, val, off) writel((val), (dev)->phy_base + (off))

#define EMMC_CTRL_EXEC_TUNING               BIT(22)
#define EMMC_CTRL_TUNED_CLK                 BIT(23)
#define EMMC_INT_STATUS_READ_READY          BIT(5)
#define EMMC_INT_SIGNAL_READ_READY          BIT(5)
#define MAX_TUNING_LOOP                     40
#define MMC_TUNING_BIT                      1
#define TUNING_BLOCK_SIZE_128              128
#define TUNING_BLOCK_SIZE_64               64

/* phy */
#define EMMC_PHY_BASE_ADDR                   0
#define HISI_PHY_IOCTL_PUPD                  (EMMC_PHY_BASE_ADDR + 0x260)
#define HISI_PHY_IOCTL_OD_RONSEL_2           (EMMC_PHY_BASE_ADDR + 0x268)
#define HISI_PHY_IOCTL_RONSEL_1_0            (EMMC_PHY_BASE_ADDR + 0x264)
#define HISI_PHY_IOCTL_IOE                   (EMMC_PHY_BASE_ADDR + 0x26C)
#define HISI_PHY_IOCTL_INMODE                (EMMC_PHY_BASE_ADDR + 0x28c)
#define HISI_PHY_IMPSTATUS                   (EMMC_PHY_BASE_ADDR + 0x28)
#define HISI_PHY_PHYINITCTRL                 (EMMC_PHY_BASE_ADDR + 0x4)
#define HISI_PHY_DLY_CTL1                    (EMMC_PHY_BASE_ADDR + 0x254)
#define HISI_PHY_DLY_CTL2                    (EMMC_PHY_BASE_ADDR + 0x258)
#define HISI_PHY_IMPCTRL                     (EMMC_PHY_BASE_ADDR + 0x24)
#define HISI_PHY_PHYINITSTAT                 (EMMC_PHY_BASE_ADDR + 0x8)
#define HISI_PHY_PHYCTRL2                    (EMMC_PHY_BASE_ADDR + 0x248)
#define HISI_PHY_DLY_CTL                     (EMMC_PHY_BASE_ADDR + 0x250)
#define HISI_PHY_DATENA_DLY                  (EMMC_PHY_BASE_ADDR + 0x23C)

#define PUPD_EN_DATA                         0xFF
#define PUPD_EN_STROBE                       0x100
#define PUPD_EN_CMD                          0x200
#define PULLUP_DATA                          (0xFF << 16)
#define PULLUP_CMD                           (0x200 << 16)
#define EMMC_RONSEL_2                        0x7FF
#define DA_EMMC_IE                           (0x3FF << 16)
#define DA_EMMC_E                            0x6FF
#define RG_EMMC_INMODE                       0x7FF
#define BIST_CLK                             (0x1 << 17)
#define INV_TX_CLK                           (1UL << 31)
#define IMPCTRL_ZCOM_RSP_DLY_MASK            0x3F
#define ZCAL_EN                              (0x1 << 3)
#define DLYMEAS_EN                           (0x1 << 2)
#define INIT_EN                              0x1
#define WAIT_DONE_MAX_TIMES                  30
#define PHY_DLYMEAS_UPDATE                   (0x1 << 14)
#define PHY_DLYMEAS_1T_SEL                   (0x1 << 21)
#define DLY_CODE_1T_MASK                     0x7FF
#define ZCOMP_RSP_DLY                        0x3c
#define DLY_1_CODE_SHIFT                     21
#define DLY_2_CODE_SHIFT                     8
#define DLY_3_CODE_SHIFT                     8
#define DLY_1_CODE_MASK                      0x3FF
#define DLY_2_CODE_MASK                      0x7FF
#define DLY_3_CODE_MASK                      0x3FF
#define DLY_2_SWCTL_EN                       (1UL << 24)
#define DLY_2_SWCLK_EN                       (1UL << 23)

#define MMC_PHY_ASYNC           (BIT(31) | BIT(20))
#define LPSC_EMMC_CTRL          0xf8
#define MMC_SAMPLE_CCLK_SEL     BIT(2)
#define MMC_CFG_RESP_CNT        (0xff << 8)
#define MMC_CFG_RESP_SYNC       (0x3e << 8)
#define SDMMC_CLK_DIV           (0xf << 24)
#define MMC_SET_WIDTH_CLK       400000
#define MMC_TUNING_ONE_BLOCK    (1 << 16)
#define HS400_DELAY_CODE3_T     4

#define MMC_TUNING_HS200_DONE      (1U << 14)
#define MMC_HS200_DLY1_BIT_OFFSET  23
#define MMC_HS200_DLY1_BIT_MASK    (0x3f << MMC_HS200_DLY1_BIT_OFFSET)
#define DELAY_LOOP_NUM             32

#define MMC_TUNING_HS400_DONE      (1U << 0)
#define MMC_TUNING_HS400_MASK      (MMC_TUNING_HS400_DONE)
#define MMC_SAVE_DLY_DONE          (1U << 30)
#define MMC_SAVE_DLY_MASK          (MMC_SAVE_DLY_DONE)

#define MMC_HS400_DLY3_BIT_OFFSET  1
#define MMC_HS400_DLY3_BIT_MASK    (0x3ff << MMC_HS400_DLY3_BIT_OFFSET)
#define MMC_HS400_DLY1_BIT_OFFSET  11
#define MMC_HS400_DLY1_BIT_MASK    (0x3ff << MMC_HS400_DLY1_BIT_OFFSET)

#define MMC_DLY2_BIT_OFFSET        21
#define MMC_DLY2_BIT_MASK          (0x7ffU << MMC_DLY2_BIT_OFFSET)

#define MAX_WAIT_TUNING_TRANSFER_COM_CNT  10000

s32 hisi_mmc_phy_init(struct mmc_host_priv_info *host);
s32 hisi_mmc_phy_delay_measure(struct mmc_host_priv_info *host, u32 timing);
s32 hisi_mmc_hs200_tuning(struct mmc_host *mmc, u32 opcode);
bool hisi_mmc_get_hw_lock(void);

#endif
