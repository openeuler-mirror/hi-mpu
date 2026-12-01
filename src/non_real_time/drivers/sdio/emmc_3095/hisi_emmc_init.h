// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef HI_EMMC_INIT_H_
#define HI_EMMC_INIT_H_

#include <linux/miscdevice.h>
#include <linux/mmc/host.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/../../drivers/mmc/core/core.h>
#include "hisi_emmc_api.h"

#define himci_readl(dev, off) readl((dev)->base + (off))
#define himci_writel(dev, val, off) writel((val), (dev)->base + (off))

#define DEV_MMC_NAME "mmc"

/****************************** REG START ****************************/
#define EMMC_BASE_ADDR                       0
#define HISI_MCI_SDMA_ADDR_LOW               (EMMC_BASE_ADDR + 0x0)
#define HISI_MCI_SDMA_BLK_SIZE               (EMMC_BASE_ADDR + 0x04)
#define HISI_MCI_CMD_ARG                     (EMMC_BASE_ADDR + 0x08)
#define HISI_MCI_CMD_TX_MODE                 (EMMC_BASE_ADDR + 0x0c)
#define HISI_MCI_RSP_0                       (EMMC_BASE_ADDR + 0x10)
#define HISI_MCI_RSP_32                      (EMMC_BASE_ADDR + 0x14)
#define HISI_MCI_RSP_64                      (EMMC_BASE_ADDR + 0x18)
#define HISI_MCI_RSP_96                      (EMMC_BASE_ADDR + 0x1c)
#define HISI_MCI_DATA_BUF_PORT               (EMMC_BASE_ADDR + 0x20)
#define HISI_MCI_PRESENT_STATE               (EMMC_BASE_ADDR + 0x24)
#define HISI_MCI_CTR_BLK_GAP                 (EMMC_BASE_ADDR + 0x28)
#define HISI_MCI_CLK_CTRL                    (EMMC_BASE_ADDR + 0x2c)
#define HISI_MCI_INT_ERR_STATUS              (EMMC_BASE_ADDR + 0x30)
#define HISI_MCI_INT_STATUS_EN               (EMMC_BASE_ADDR + 0x34)
#define HISI_MCI_INT_SIGNAL_EN               (EMMC_BASE_ADDR + 0x38)
#define HISI_MCI_AUTO_CMD_ERR_STS            (EMMC_BASE_ADDR + 0x3c)
#define HISI_MCI_CAP0_STS                    (EMMC_BASE_ADDR + 0x40)
#define HISI_MCI_CAP1_STS                    (EMMC_BASE_ADDR + 0x44)
#define HISI_MCI_ADMA_ERR_STS                (EMMC_BASE_ADDR + 0x54)
#define HISI_MCI_ADMA_ADDR_LOWER             (EMMC_BASE_ADDR + 0x58)
#define HISI_MCI_ADMA_ADDR_UPPER             (EMMC_BASE_ADDR + 0x5c)
#define HISI_MCI_CRG_CTRL_0                  (EMMC_BASE_ADDR + 0x80)
#define HISI_MCI_CRG_CTRL_1                  (EMMC_BASE_ADDR + 0x84)
#define HISI_MCI_TUNING_RESULT               (EMMC_BASE_ADDR + 0x88)
#define HISI_MCI_TIMING_CTRL_0               (EMMC_BASE_ADDR + 0x90)

#define HISI_MCI_SDMA_EXT_CTRL               (EMMC_BASE_ADDR + 0xB0)
#define HISI_MCI_SDMA_ADDR_UPPER             (EMMC_BASE_ADDR + 0xB4)
#define HISI_MCI_TIMING_CTRL_3               (EMMC_BASE_ADDR + 0xB8)

/* mmc block size reg offset 0x04 */
#define MMC_TRANSFER_BLK_SIZE(x)     (((x) & 0xfff))
#define MMC_SDMA_BUF_BOUNDARY(x)     (((x) & 0x7) << 12)
#define MMC_BLK_CNT(x)               (((x) & 0xffff) << 16)
#define MMC_SDMA_BOUNDARY_OFFSET     12
#define MMC_SDMA_BOUNDARY_MASK       0x7
#define MMC_SDMA_BOUNDARY_BASE_SIZE  0x1000

/* mmc command transfer mode reg offset 0x0c */
#define MMC_MAN_BOOT_EN             BIT(31)
#define MMC_BOOT_ACK_EN             BIT(30)
#define MMC_CMD_INDEX(x)            (((x) & 0x3f) << 24)
#define MMC_CMD_TYPE(x)             (((x) & 0x3) << 22)
#define MMC_DATA_PRESENT_SEL        BIT(21)
#define MMC_CMD_INDEX_CHECK_EN      BIT(20)
#define MMC_CMD_CRC_CHECK_EN        BIT(19)
#define MMC_RSP_TYPE(x)             (((x) & 0x3) << 16)
#define MMC_RSP_INTR_DISABLE        BIT(8)
#define MMC_RSP_ERR_CHECK_EN        BIT(7)
#define MMC_RSP_ERR_CHECK_TYPE      BIT(6)
#define MMC_MULTI_BLK_SEL           BIT(5)
#define MMC_TRANSFER_DIRECTION      BIT(4)
#define MMC_AUTO_CMD_EN(x)          (((x) & 0x3) << 2)
#define MMC_AUTO_CMD_DIS            (~(0x3 << 2))
#define MMC_BLK_CNT_EN              BIT(1)
#define MMC_DMA_EN                  BIT(0)

#define RSP_LEN_136                 1
#define RSP_LEN_48                  2
#define RSP_LEN_48_WITH_BUSY        3

/* mmc present state reg offset 0x24 */
#define MMC_CMD_INHIBIT_CMD         BIT(0)
#define MMC_CMD_INHIBIT_DAT         BIT(1)
#define MMC_DAT_LINE_ACTIVE         BIT(2)
#define MMC_WR_TRANSFER_ACTIVE      BIT(8)
#define MMC_RD_TRANSFER_ACTIVE      BIT(9)
#define MMC_BUF_WRTITE_EN           BIT(10)
#define MMC_BUF_READ_EN             BIT(11)
#define MMC_CMD_SIGNAL_LEVEL        BIT(24)
#define MMC_CMD_NO_ISSUED           BIT(27)

#define MMC_TRANSFER_CHECK_BIT  (MMC_CMD_INHIBIT_CMD | MMC_CMD_INHIBIT_DAT | MMC_DAT_LINE_ACTIVE)

/* Host control blokc gap control reg offset 0x28 */
#define MMC_DATA_TRANSFER_WIDTH_4    BIT(1) /* 0: 1-bit mode, 1:4-bit mode */
#define MMC_HIGH_SPEED_ENABLE        BIT(2)
#define MMC_DMA_SELECT(x)            (((x) & 0x3) << 3)
#define MMC_DATA_TRANSFER_WIDTH_8    BIT(5)
#define MMC_SD_BUS_POWER             BIT(8)
#define MMC_SD_BUS_VOLTAGE(x)        (((x) & 0x7) << 9)
#define MMC_DATA_TIMEOUT_COUNTER     8

#define DMA_SELECT_OFFSET   3
#define DMA_SELECT_MASK     (0x3 << 3)
#define SDMA_SUPPORT        0
#define ADMA2_32_SUPPORT    2
#define ADMA2_64_SUPPORT    3

/* mmc clock cfg reg offset 0x2c */
#define MMC_INTER_CLK_EN            BIT(0)
#define MMC_INTER_CLK_STABLE        BIT(1)
#define MMC_SD_CLK_EN               BIT(2)
#define MMC_CLK_GEN_SELECT          BIT(5)
#define MMC_SDCLK_FREQ_UPEER(x)     (((x) & 0x3) << 6)
#define MMC_GET_SDCLK_FREQ_UPEER(x) ((x) >> 8)
#define MMC_GET_SDCLK_FREQ          ((0xFF << 8) | (0x3 << 6))
#define MMC_SDCLK_FREQ_LOWER(x)     (((x) & 0xFF) << 8)
#define MMC_DATA_TIMEOUT_CNT(x)     (((x) & 0xF) << 16)
#define MMC_SW_RESET_All            BIT(24)
#define MMC_SW_RESET_CMD            BIT(25)
#define MMC_SW_RESET_DAT            BIT(26)
#define MMC_SW_RESET_CQE            BIT(27)
#define MMC_SDCLK_FREQ_MAX          0x3FF

/* mmc interrut error status offset 0x30 */
#define MMC_ALL_INT              0xffffffff

#define MMC_INT_AES_ERR          BIT(31)
#define MMC_INT_BOOT_ACK_ERR     BIT(30)
#define MMC_INT_AXI_BRESP_ERR    BIT(29)
#define MMC_INT_AXI_RRESP_ERR    BIT(28)
#define MMC_INT_CMD_RESP_ERR     BIT(27)
#define MMC_INT_TUNING_ERR       BIT(26)
#define MMC_INT_ADMA_ERR         BIT(25)
#define MMC_INT_AUTO_CMD12_ERR   BIT(24)
#define MMC_INT_DATA_END_BIT_ERR BIT(22)
#define MMC_INT_DATA_CRC_ERR     BIT(21)
#define MMC_INT_DATA_TIMEOUT_ERR BIT(20)
#define MMC_INT_CMD_INDEX_ERR    BIT(19)
#define MMC_INT_CMD_END_BIT_ERR  BIT(18)
#define MMC_INT_CMD_CRC_ERR      BIT(17)
#define MMC_INT_CMD_TIMEOUT_ERR  BIT(16)
#define MMC_INT_ERR              BIT(15)
#define MMC_INT_CMD_QUEUE        BIT(14)
#define MMC_INT_DMA_LINK         BIT(13)
#define MMC_INT_CARD_INTERRUPT   BIT(8)
#define MMC_INT_CARD_REMOVAL     BIT(7)
#define MMC_INT_CARD_INSERTION   BIT(6)
#define MMC_INT_BUF_RD_READY     BIT(5)
#define MMC_INT_BUF_WR_READY     BIT(4)
#define MMC_INT_DMA_INTERRUPT    BIT(3)
#define MMC_INT_BLK_GAP_EVENT    BIT(2)
#define MMC_INT_TRANSFER_COM     BIT(1)
#define MMC_INT_CMD_COM          BIT(0)
#define MMC_INT_CMD_MASK  (MMC_INT_CMD_TIMEOUT_ERR | MMC_INT_CMD_CRC_ERR | \
        MMC_INT_CMD_END_BIT_ERR | MMC_INT_CMD_INDEX_ERR | MMC_INT_AUTO_CMD12_ERR)

#define MMC_INT_DATA_MASK (MMC_INT_DATA_TIMEOUT_ERR | MMC_INT_DATA_CRC_ERR | \
        MMC_INT_DATA_END_BIT_ERR | MMC_INT_ADMA_ERR)

#define MMC_INT_ALL 0x3fff703f
#define MMC_WAIT_EVENT_TIMEOUT   msecs_to_jiffies(5000)

/* mmc control2 auto cmd error status reg offset 0x3c */
#define MMC_UHS_MODE_SEL(x)      (((x) & 0x7) << 16)
#define MMC_UHS_MDOE_MASK        (0x7 << 16)
#define MMC_HS50_MODE             1
#define MMC_HS50_DDR_MODE         4
#define MMC_HS200_MODE            3
#define MMC_HS400_MODE            5

/* mmc crg control0 reg offset 0x80 */
#define MMC_CLK_DIV(x)         (((x) & 0xF) << 24)
#define MMC_CLK_DLY_DRV(x)     (((x) & 0x1f) << 16)
#define MMC_CLK_DLY_SAMPLE(x)  (((x) & 0x1f) << 8)
/******************************Hi1712 END ****************************/

#define MMC_GET_HW_LOCK_RETRY_COUNT 10000

#define MMC_DATA_STREAM BIT(10)
#define MMC_MAX_PAGE_COUNT 16
#define MMC_MAX_BLOCK_COUNT 32768
#define MMC_MAX_BLOCK_SIZE 512
#define MMC_MAX_SEGMENTS 512

#define EXT_CSD_COUNT 512
#define CSD_COUNT 16
#define CSD_OFFSET 0
#define CID_COUNT 16
#define CID_OFFSET 0

#define MMC_CLK_BASE 25000000
#define MMC_CLK_MAX 200000000

#define MMC_CLK_MIN 60000
#define MMC_ASIC_CLK_BASE 200000000

#define MMC_COMPATIBILITY_MODE 0
#define MMC_HS_SDR_MODE 1
#define MMC_HS_DDR_MODE 2
#define MMC_HS200_SDR_MODE 3
#define MMC_HS400_DDR_MODE 4
#define HISI_EMMC_TIMING                0x84314244
#define HISI_EMMC_DMA_SG_LEN            0x10000
#define HISI_EMMC_TRAN                  2
#define LPSC_CRG_EMMC_DIV_CTRL1_MASK    0x7FE0
#define LPSC_CRG_EMMC_CLK_DIV_CMT       (0x2 << 5)
#define HISI_EMMC_ERASE_GPP_SIZE        1572864

#define EMMC_GET_CMD(x)                     (((x) & 0x3f) >> 24)
#define MMC_SDCLK_FREQ_COEFFI              2

#define MMC_SRST_REQ_HF               BIT(31)
#define MMC_SRST_REQ_BUS              BIT(30)
#define MMC_SRST_DREQ_HF              BIT(31)
#define MMC_SRST_DREQ_BUS             BIT(30)

#define MMC_DELAY_100US         100

#define hisi_mmc_pr_info(fmt, ...) LOG(LOG_PRINT, "[EMMC]"fmt, ##__VA_ARGS__)
#define hisi_mmc_pr_warning(fmt, ...) LOG(LOG_WARN, "[EMMC]"fmt, ##__VA_ARGS__)
#define hisi_mmc_pr_err(fmt, ...) LOG(LOG_ERROR, "[EMMC]"fmt, ##__VA_ARGS__)

#define UPDATE_EMMC_ERR_STAT(host, filed) \
do { \
    mutex_lock(&(host)->mmc_stat_lock); \
    (host)->stat.filed++; \
    mutex_unlock(&(host)->mmc_stat_lock); \
} while (0)

#define PROC_NAME_MMC_NAME_KER      "mmc"
#define PROC_NAME_MMC_PROTECT_FLAG  "protect_flag"
#define PROC_FILE_MODE              0444
#define MMC_PROTECT_MASK            BIT(16)

struct mmc_proc_file {
    struct proc_dir_entry *root_dir;
    struct proc_dir_entry *file;
    struct proc_ops ops;
};

struct mmc_host_priv_info {
    struct mmc_host *mmc;
    struct miscdevice miscdev;
    spinlock_t lock;
    struct mmc_request *mrq;
    void __iomem *base;
    void __iomem *phy_base;
    u32 dma_dir;
    dma_addr_t dma_paddr;
    u32 *dma_vaddr;
    s32 irq;
    wait_queue_head_t dto_wait;
    ulong flag;
    u64 write_total_time;
    u64 write_total_bytes;
    u32 timing;
    struct mmc_error_statistics stat;
    struct mutex mmc_stat_lock;
    struct mmc_proc_file mmc_proc;
#define MMC_DTO_BIT 0
};

void hisi_mmc_power_on(struct mmc_host_priv_info *host, bool power_on);
void hisi_mmc_disable_clk(struct mmc_host_priv_info *host);
void hisi_mmc_enable_clk(struct mmc_host_priv_info *host);
void hisi_mmc_init_controller(struct mmc_host_priv_info *host);
void hisi_mmc_wait_card_idle(struct mmc_host_priv_info *host);
void hisi_mmc_reset_whole_hw(struct mmc_host_priv_info *host);

#endif