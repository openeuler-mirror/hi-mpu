// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver API
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _HI_MCI_H_
#define _HI_MCI_H_
#include <linux/types.h>
#include <linux/spinlock_types.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/mm.h>
#include <linux/interrupt.h>
#include <linux/dma-mapping.h>
#include <linux/scatterlist.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/sched.h>
#include <linux/cdev.h>
#include <linux/ioctl.h>
#include <linux/sched.h>
#include <linux/of.h>

#include <linux/mmc/host.h>
#include <linux/mmc/mmc.h>
#include <linux/mmc/card.h>

#include <linux/ioport.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/dma-mapping.h>
#include <linux/kthread.h>
#include <linux/workqueue.h>
#include <linux/freezer.h>
#include <asm/dma.h>
#include <asm/irq.h>
#include <linux/version.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

#include <linux/../../drivers/mmc/core/core.h>
#include <linux/../../drivers/mmc/core/mmc_ops.h>

#include "hi_mci_reg.h"
#include "comm_knl_api.h"

/* 设备名 */
#define DEV_SDIO_NAME             "sdio"

#define himci_readl(addr)           readl(addr)
#define himci_writel(v, addr)       writel((v), (addr))

#define MMC_RETRY_WAIT_CARD_IDLE        40000000

#define HI_MCI_DETECT_TIMEOUT  (HZ)
#define MAX_RETRY_COUNT        100000
#define MMC_BLK_SIZE           512
#define EMMC_FIFO_DEPTH        1024

#define FIFO_RX_MASK 0x1ff0000
#define FIFO_TX_MASK 0x1ff

#define MMC_MAX_PAGE_COUNT  16 /* 分配16个page用于BD */
#define MMC_MAX_BLOCK_COUNT 32768
#define MMC_MAX_BLOCK_SIZE  512
#define MMC_MAX_SEGMENTS    128

#define MMC_MAX_HW_SEGMENTS        1024
#define MMC_MAX_PHYS_SEGMENTS      1024

#define POWER_ON  1
#define POWER_OFF 0

#define CARD_UNPLUGED 1
#define CARD_PLUGED   0

#define ENABLE  1
#define DISABLE 0

#define HALF_BLOCK_SIZE 256
#define KEY_MAC_SIZE    32
#define RANDOM_SIZE     16
#define PACKET_SIZE     512
#define RELIABLE_WR     0
#define NORMAL_WR       1

/* 地址扩展 */
#define SDIO_ADDR_REMAP_MODE 0x1
#define SDIO_HADDR_OFFSET    0x8

/* 设置内部DMA支持总线地址34位 */
#define MMC_DMA_BIT_MAST	 34

#define DMA_DONE 0x80000000

#define SDIO_CLK_BASE 25000000

#define SDIO_CCLK_MAX 25000000
#define MMC_CCLK_MIN  60000

/* 海力士专有CMD */
#define HYNIX_CMD60_ARG1 0x534D4900
#define HYNIX_CMD60_ARG2 0x48525054
#define CMD60            60
#define MMC_CLEAR        1

#define MAX_CMD 63

/* Base address of SD card register */
#define HI_MCI_INTR (48 + 32)

#define MMC_HOST_BUS_WIDTH_1 1
#define MMC_HOST_BUS_WIDTH_4 4
#define MMC_HOST_BUS_WIDTH_8 8

#define MMC_COMPATIBILITY_MODE 0 /* 兼容模式 */
#define MMC_HS_SDR_MODE        1
#define MMC_HS_DDR_MODE        2
#define MMC_HS200_SDR_MODE     3
#define MMC_HS400_DDR_MODE     4

/* GPP分区的相关宏定义 */
#define GPP_MAX_SIZE       (1024 * 1024) /* 最大的GPP 大小限制1G */
#define GPP_MAX_NUM        4
#define GPP0_AREA_INDEX    4
#define GP_MULT_GP_NUM     3
#define GPP_COMPLETED      0x1
#define ERASE_GROUP_ENABLE 0x1
#define SYSTEM_CODE_ATTR   0x11

#define PARTITIONING_EN  BIT(0)
#define EXT_ATTRIBUTE_EN BIT(2)

/* 扩展寄存器配置分区属性 */
#define EXT_PARTITIONS_ATTRIBUTE0 52
#define EXT_PARTITIONS_ATTRIBUTE1 53

/* TUNING CONTROL bits */
#define HISI_MMC_FIND_EDGE         BIT(5)
#define HISI_MMC_TUNING_EDGE_CTR   BIT(1)
#define HISI_MMC_ENABLE_TUNING     BIT(0)

/* Command register defines */
#define HISI_MMC_CMD_START         BIT(31)
#define HISI_MMC_CMD_USE_HOLD_REG  BIT(29)
#define HISI_MMC_CMD_VOLT_SWITCH   BIT(28)
#define HISI_MMC_CMD_CCS_EXP       BIT(23)
#define HISI_MMC_CMD_CEATA_RD      BIT(22)
#define HISI_MMC_CMD_UPD_CLK       BIT(21)
#define HISI_MMC_CMD_INIT          BIT(15)
#define HISI_MMC_CMD_STOP          BIT(14)
#define HISI_MMC_CMD_PRV_DAT_WAIT  BIT(13)
#define HISI_MMC_CMD_SEND_STOP     BIT(12)
#define HISI_MMC_CMD_STRM_MODE     BIT(11)
#define HISI_MMC_CMD_DAT_WR        BIT(10)
#define HISI_MMC_CMD_DAT_EXP       BIT(9)
#define HISI_MMC_CMD_RESP_CRC      BIT(8)
#define HISI_MMC_CMD_RESP_LONG     BIT(7)
#define HISI_MMC_CMD_RESP_EXP      BIT(6)

#define SDIO_SRST_MASK          BIT(3)

#define SDIO_EXTEND_ADDR_BIT_MASK   0x3FC0000

#define MMC_CAPS_MASK (MMC_CAP_4_BIT_DATA | MMC_CAP_MMC_HIGHSPEED | MMC_CAP_SD_HIGHSPEED)

#define PROC_NAME_MMC_PROTECT_FLAG  "protect_flag"

#define PROC_FILE_MODE              0444

#define MMC_PROTECT_MASK            BIT(16)
#define HISI_MCI_INT_STATUS (HTO_INT_STATUS | DRTO_INT_STATUS | EBE_INT_STATUS | SBE_INT_STATUS | \
        FRUN_INT_STATUS | DCRC_INT_STATUS)
#define MMC_CCLK_SAMP_CTRL          BIT(5)
struct mmc_proc_file {
    struct proc_dir_entry *root_dir;
    struct proc_dir_entry *file;
    struct proc_ops ops;
};

struct himci_host {
    struct mmc_host *mmc;
    spinlock_t lock;
    struct mmc_request *mrq;
    struct mmc_command *cmd;
    struct mmc_data *data;
    void __iomem *base;
    u32 card_status;
    struct scatterlist *dma_sg;
    u32 dma_sg_num;
    u32 dma_alloc_size;
    u32 dma_dir;
    dma_addr_t dma_paddr;
    u32 *dma_vaddr;
    struct timer_list timer;
    s32 irq;
    wait_queue_head_t intr_wait;
    ulong pending_events;
    u32 block_count;
    u32 card_type;
    cdev_st *mmc_dev;
    spinlock_t card_lock;
#define HIMCI_PEND_DTO_B 0
#define HIMCI_PEND_DTO_M (1 << HIMCI_PEND_DTO_B)
};

void hi_mci_control_cclk(struct himci_host *host, u32 flag);
void hi_mci_init_card(struct himci_host *host);
s32 mmc_phase_config(const struct himci_host *host, u32 mode, u32 value);
s32 hi_mci_mmc_switch(u8 index, u8 value);
s32 mmc_ioctl_test(u32 cmd, unsigned long arg);

void hi_mci_wait_card_idle(struct himci_host *host);
s32 hi_mci_wait_cmd_tx_success(struct himci_host *host);
void hi_mci_ctrl_power(const struct himci_host *host, u32 flag);
long sdio_ioctl_test(struct file *pfile, u32 cmd, unsigned long arg);
#endif
