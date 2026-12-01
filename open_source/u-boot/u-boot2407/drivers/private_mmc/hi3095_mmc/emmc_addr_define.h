// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __EMMC_ADDR_DEFINE_H__
#define __EMMC_ADDR_DEFINE_H__

#define EMMC_BASE_ADDR                       0x18680000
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
#define HISI_MCI_CTRL                        (EMMC_BASE_ADDR + 0x2c)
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
#define MMC_SDCLK_FREQ_LOWER(x)     (((x) & 0xFF) << 8)
#define MMC_DATA_TIMEOUT_CNT(x)     (((x) & 0xF) << 16)
#define MMC_SW_RESET_All            BIT(24)
#define MMC_SW_RESET_CMD            BIT(25)
#define MMC_SW_RESET_DAT            BIT(26)
#define MMC_SW_RESET_CQE            BIT(27)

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

/* mmc control2 auto cmd error status reg offset 0x3c */
#define MMC_UHS_MODE_SEL(x)      (((x) & 0x7) << 16)

/* mmc crg control0 reg offset 0x80 */
#define MMC_CLK_DIV(x)         (((x) & 0xF) << 24)
#define MMC_CLK_DLY_DRV(x)     (((x) & 0x1f) << 16)
#define MMC_CLK_DLY_SAMPLE(x)  (((x) & 0x1f) << 8)

#define MMC_MAX_WAIT_CLK_CNT     100000

/* phy */
#define EMMC_PHY_BASE_ADDR                   0x18681000
#define EMMC_PHY_IOCTL_PUPD                  (EMMC_PHY_BASE_ADDR + 0x260)
#define EMMC_PHY_IOCTL_OD_RONSEL_2           (EMMC_PHY_BASE_ADDR + 0x268)
#define EMMC_PHY_IOCTL_RONSEL_1_0            (EMMC_PHY_BASE_ADDR + 0x264)
#define EMMC_PHY_IOCTL_IOE                   (EMMC_PHY_BASE_ADDR + 0x26C)
#define EMMC_PHY_IOCTL_INMODE                (EMMC_PHY_BASE_ADDR + 0x28c)
#define EMMC_PHY_IMPSTATUS                   (EMMC_PHY_BASE_ADDR + 0x28)
#define EMMC_PHY_PHYINITCTRL                 (EMMC_PHY_BASE_ADDR + 0x4)
#define EMMC_PHY_DLY_CTL1                    (EMMC_PHY_BASE_ADDR + 0x254)
#define EMMC_PHY_DLY_CTL2                    (EMMC_PHY_BASE_ADDR + 0x258)
#define EMMC_PHY_IMPCTRL                     (EMMC_PHY_BASE_ADDR + 0x24)
#define EMMC_PHY_PHYINITSTAT                 (EMMC_PHY_BASE_ADDR + 0x8)
#define EMMC_PHY_PHYCTRL2                    (EMMC_PHY_BASE_ADDR + 0x248)
#define EMMC_PHY_DLY_CTL                     (EMMC_PHY_BASE_ADDR + 0x250)
#define EMMC_PHY_DATENA_DLY                  (EMMC_PHY_BASE_ADDR + 0x23C)

#define PUPD_EN_DATA                         0xFF
#define PUPD_EN_STROBE                       0x100
#define PUPD_EN_CMD                          0x200
#define PULLUP_DATA                          (0xFF << 16)
#define PULLUP_CMD                           (0x200 << 16)
#define EMMC_RONSEL_2                        0x7FF
#define DA_EMMC_IE                           (0x3FF << 16)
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

// LP_SUBSYS ADDR
#define LPSC_SRST_REQ3                                   0x218
#define LPSC_RESET_DREQ3                                 0x21C
#define LPSC_RESET_ST3                                   0x220
#define EMMC_SRST_REQ_HF               BIT(31)
#define EMMC_SRST_REQ_BUS              BIT(30)
#define EMMC_SRST_DREQ_HF              BIT(31)
#define EMMC_SRST_DREQ_BUS             BIT(30)
#define EMMC_SRST_ST3_HF               BIT(31)
#define EMMC_SRST_ST3_BUS              BIT(30)
// $Log$
#endif  // __EMMC_ADDR_DEFINE_H__
