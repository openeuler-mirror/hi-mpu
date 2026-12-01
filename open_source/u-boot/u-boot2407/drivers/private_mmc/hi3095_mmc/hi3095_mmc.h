// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef HI3095_MMC_H_
#define HI3095_MMC_H_
#include <asm/io.h>
#include <string.h>
#include <linux/types.h>
#include "emmc_addr_define.h"

#define F_MAX             200000000
#define MMC_CLK           100000000

#define MMC_ASIC_CLK_BASE          200000000
#define MMC_SDCLK_FREQ_MAX         0x3FF
#define MMC_GET_SDCLK_FREQ         ((0xFF << 8) | (0x3 << 6))
#define MMC_GET_VALUE_UPEER(x)     ((x) >> 8)

#define MAX_WAIT_BUS_IDLE_CNT      50000
#define MAX_WAIT_TRANSFER_COM_CNT  10000000

#define MAX_ONE_DES_SIZE           0x10000

#define F_MIN             400000

#define MAX_CLK_COUNT     4
#define WAIT_DMA          0
#define WAIT_SLAVE        1
#define R1_READY_FOR_DATA (1 << 8)
#define CARD_RETRY_COUNT  100
#define MMC_DATA_WRITE    (1 << 8)
#define MMC_DATA_READ     (1 << 9)
#define USE_INNER_SLAVE   0xFDFFFFFF
#define EMMC_RCA          0x01 /* emmc Relative addr  same as a55 */

#define SYNC_DMA_RW_RETRY_COUNT          30000000
#define WAIT_FIFO_RESET_RETRY_COUNT      20000
#define WAIT_START_BIT_CLEAR_RETRY_COUNT 50000
#define WAIT_CMD_COMPLETE_RETRY_COUNT    500000
#define WAIT_FIFO_EMPTY_RETRY_COUNT      10000
#define WAIT_IRQ_COMPLETE_RETRY_COUNT    500000
#define WAIT_DATA_COMPLETE_RETRY_COUNT   1000000
#define WAIT_CONTROLLER_RST_COUNT        200

/* EXT_CSD field definitions */
#define EXT_CSD_CMD_SET_NORMAL   (1 << 0)
#define EXT_CSD_CMD_SET_SECURE   (1 << 1)
#define EXT_CSD_CMD_SET_CPSECURE (1 << 2)
#define PART_ACCESS_MASK         0x7
#define PARTITIONING_EN          (1 << 0)
#define ENH_ATTRIBUTE_EN         (1 << 1)
#define EXT_ATTRIBUTE_EN         (1 << 2)

/* EXT_CSD fields */
#define GP0_SIZE_MULT_0              143
#define GP0_SIZE_MULT_1              144
#define GP0_SIZE_MULT_2              145
#define GP1_SIZE_MULT_0              146
#define GP1_SIZE_MULT_1              147
#define GP1_SIZE_MULT_2              148
#define GP2_SIZE_MULT_0              149
#define GP2_SIZE_MULT_1              150
#define GP2_SIZE_MULT_2              151
#define GP3_SIZE_MULT_0              152
#define GP3_SIZE_MULT_1              153
#define GP3_SIZE_MULT_2              154
#define EXT_CSD_PARTITIONING_SUPPORT 160
#define EXT_CSD_RST_N_FUNCTION       162
#define EXT_CSD_RPMB_MULT            168
#define EXT_CSD_ERASE_GROUP_DEF      175
#define EXT_CSD_BOOT_BUS_WIDTH       177
#define EXT_CSD_PART_CONF            179
#define EXT_CSD_BUS_WIDTH            183
#define EXT_CSD_HS_TIMING            185
#define EXT_CSD_REV                  192
#define EXT_CSD_CARD_TYPE            196
#define EXT_CSD_SEC_CNT              212
#define EXT_CSD_HC_WP_GRP_SIZE       221
#define EXT_CSD_HC_ERASE_GRP_SIZE    224
#define EXT_CSD_BOOT_MULT            226
#define EXT_CSD_BOOT_WP              173
#define EXT_CSD_USER_WP              171
#define PARTITIONS_ATTRIBUTE         156
#define EXT_CSD_GP_SIZE_BASE         143
#define EXT_CSD_ENH_SIZE_BASE        140
#define PARTITION_SETTING_COMPLETED  155
#define EXT_PARTITIONS_ATTRIBUTE0    52
#define EXT_PARTITIONS_ATTRIBUTE1    53

/* MMC status */
#define MMC_MODE_SPI            0x400
#define mmc_host_is_spi(mmc)    ((mmc)->host_caps & MMC_MODE_SPI)
#define MMC_STATUS_MASK         (~0x0206BF7F)
#define MMC_STATUS_RDY_FOR_DATA (1 << 8)
#define MMC_STATUS_CURR_STATE   (0xf << 9)
#define MMC_STATE_PRG           (7 << 9)

/* cmd */
#define MMC_GO_IDLE_STATE        0  /* bc */
#define MMC_SEND_OP_COND         1  /* bcr  [31:0] OCR         R3 */
#define MMC_ALL_SEND_CID         2  /* bcr                     R2 */
#define MMC_SET_RELATIVE_ADDR    3  /* ac   [31:16] RCA        R1 */
#define MMC_SWITCH               6  /* ac   [31:0] See below   R1b */
#define MMC_SELECT_CARD          7  /* ac   [31:16] RCA        R1 */
#define MMC_SEND_EXT_CSD         8  /* adtc                    R1 */
#define MMC_SEND_CSD             9  /* ac   [31:16] RCA        R2 */
#define MMC_SEND_CID             10 /* ac   [31:16] RCA        R2 */
#define MMC_SEND_STATUS          13 /* ac   [31:16] RCA        R1 */
#define MMC_SET_BLOCKLEN         16 /* adtc [31:0] block len   R1 */
#define MMC_READ_SINGLE_BLOCK    17 /* adtc [31:0] data addr   R1 */
#define MMC_READ_MULTIPLE_BLOCK  18 /* adtc [31:0] data addr   R1 */
#define MMC_SEND_TUNING_HS200    21 /* adtc R1 */
#define MMC_WRITE_BLOCK          24 /* adtc [31:0] data addr   R1 */
#define MMC_SET_BLOCK_COUNT      23 /* adtc [31:0] data addr   R1 */
#define MMC_WRITE_MULTIPLE_BLOCK 25 /* adtc                    R1 */
#define MMC_ERASE_GROUP_START    35 /* ac   [31:0] data addr   R1 */
#define MMC_ERASE_GROUP_END      36 /* ac   [31:0] data addr   R1 */
#define MMC_ERASE                38 /* ac                      R1b */
#define MMC_SET_WRITE_PROT       28 /* ac   [31:0] data addr   R1b */
#define MMC_CLR_WRITE_PROT       29 /* ac   [31:0] data addr   R1b */
#define MMC_SEND_WRITE_PROT      30 /* adtc [31:0] wpdata addr R1 */

/* resopnse */
#define MMC_RSP_PRESENT (1 << 0)
#define MMC_RSP_136     (1 << 1) /* 136 bit response */
#define MMC_RSP_CRC     (1 << 2) /* expect valid crc */
#define MMC_RSP_BUSY    (1 << 3) /* card may send busy */
#define MMC_RSP_OPCODE  (1 << 4) /* response contains opcode */
#define MMC_CMD_ADTC    (1 << 5)

#define EMMC_RSP_NONE      0
#define EMMC_RSP_R1        (MMC_RSP_PRESENT | MMC_RSP_CRC | MMC_RSP_OPCODE)
#define EMMC_RSP_R1B       (MMC_RSP_PRESENT | MMC_RSP_CRC | MMC_RSP_OPCODE | MMC_RSP_BUSY)
#define EMMC_RSP_R2        (MMC_RSP_PRESENT | MMC_RSP_136 | MMC_RSP_CRC)
#define EMMC_RSP_R3        (MMC_RSP_PRESENT)
#define EMMC_RSP_R4        (MMC_RSP_PRESENT)
#define EMMC_RSP_R5        (MMC_RSP_PRESENT | MMC_RSP_CRC | MMC_RSP_OPCODE)
#define EMMC_RSP_R6        (MMC_RSP_PRESENT | MMC_RSP_CRC | MMC_RSP_OPCODE)
#define EMMC_RSP_R7        (MMC_RSP_PRESENT | MMC_RSP_CRC | MMC_RSP_OPCODE)
#define EMMC_RSP_R1_NO_CRC (EMMC_RSP_R1 & (~MMC_RSP_CRC))

#define mmc_resp_type(flags) ((flags) & (MMC_RSP_PRESENT | MMC_RSP_136 | MMC_RSP_CRC | MMC_RSP_BUSY | MMC_RSP_OPCODE))
#define MMC_SWITCH_MODE_WRITE_BYTE 0x03 /* Set target byte to value */

#define OCR_BUSY 0x80000000
#define OCR_HCS  0x40000000

#define MMC_VDD_32_33 0x00100000 /* VDD voltage 3.2 ~ 3.3 */
#define MMC_VDD_33_34 0x00200000 /* VDD voltage 3.3 ~ 3.4 */

#define OCR_VOLTAGE_MASK 0x00FFFF80
#define OCR_ACCESS_MODE  0x60000000

/* 控制器DDR 模式 */
#define DDR_MODE_ENABLE (0x1 << 16)

/* HS400 配置专用 */
#define CARD_WR_EHR_EN (1UL << 2)
#define HS400_MODE_EN  (1UL << 31)

#define MMC_COMPATIBILITY_MODE 0 /* 兼容模式 */
#define MMC_HS_SDR_MODE        1
#define MMC_HS_DDR_MODE        2
#define MMC_HS200_SDR_MODE     3
#define MMC_HS400_DDR_MODE     4

#define MAX_PHASE_NUM            8 /* 相位最大值 */
#define DEFAULT_PHASE_VALUE      2
#define SELECT_PHYASE_VALUE(val) ((((val) + 4) > 7) ? (((val) + 4) - MAX_PHASE_NUM) : ((val) + 4))

#define MMC_GET_HW_LOCK_RETRY_NUM 1000000
#define MMC_RETRY_WAIT_CARD_IDLE  100000

/* 一个保护组最小blocks 单元数 */
#define PROTECT_GROUP_COUNT_UNIT 1024

/* EMMC 控制器软复位请求 */
#define EMMC_SRST_REQ     (1 << 1)
#define EMMC_DLL_SRST_REQ (1 << 0)

#define CALC_GROUP_COUNT(x, y, z) (((x) << 16) | ((y) << 8) | (z))

#define MMC_MAX_GROUP_CNT 65536 /* max total size is 32GB, min group size is 512KB */

/* set card's bit */
#define MMC_BUS_WIDTH_8 8
#define MMC_BUS_WIDTH_4 4
#define MMC_BUS_WIDTH_1 1

#define EXT_CSD_BUS_WIDTH_1     0 /* Card is in 1 bit mode */
#define EXT_CSD_BUS_WIDTH_4     1 /* Card is in 4 bit mode */
#define EXT_CSD_BUS_WIDTH_8     2 /* Card is in 8 bit mode */
#define EXT_CSD_DDR_BUS_WIDTH_4 5 /* Card is in 4 bit DDR mode */
#define EXT_CSD_DDR_BUS_WIDTH_8 6 /* Card is in 8 bit DDR mode */

/* eMMC写保护定义 */
#define MMC_TEMP_PROTECT          0
#define MMC_POWER_ON_PROTECT      1
#define EMMC_SEND_CMD_RETRY_COUNT 10000

/* RPMB */
#define REQUEST_KEY_PRG         0x0001
#define REQUEST_READ_WRITECOUNT 0x0002
#define REQUEST_WRITE_DATA      0x0003
#define REQUEST_READ_DATA       0x0004
#define REQUEST_READ_RESULT     0x0005
#define REQUEST_WRITE_CONFIG    0x0006
#define REQUEST_READ_CONFIG     0x0007

#define RESP_KEY_PRG          0x0100
#define RESP_READ_WRITE_COUNT 0x0200
#define RESP_WRITE_DATA       0x0300
#define RESP_READ_DATA        0x0400
#define RESP_RESERVED         0x0500
#define RESP_WRITE_CONFIG     0x0600
#define RESP_READ_CONFIG      0x0700

#define RESULT_OK              0x0000
#define RESULT_GENERAL_FAILURE 0x0001
#define RESULT_AUTH_FAILURE    0x0002
#define RESULT_COUNTER_FAILURE 0x0003
#define RESULT_ADDRESS_FAILURE 0x0004
#define RESULT_WRITE_FALIURE   0x0005
#define RESULT_READ_FALTURE    0x0006
#define RESYLT_KEY_NOT_PRG     0x0007

#define PACKET_RESULT 0x7f

#define RPMB_HALF_BLOCK_SIZE 256
#define RPMB_KEY_MAC_SIZE    32
#define RPMB_RANDOM_SIZE     16
#define RPMB_PACKET_SIZE     512
#define RELIABLE_WR          0
#define NORMAL_WR            1

#define MMC_GPP_NUM            4
#define GPP0_AREA_INDEX        4
#define EMMC_AREA_MAX_INDEX    7
#define EMMC_CMD_RESPONSE_SIZE 4
#define PACKET_MAC_DATA_LEN    284 /* 数据256 + 随机数16 + 写计数器4 + 地址2 + 块计数2 +结果2 + 请求应答2 */

#define CONFIG_EXT_CSD_TIMING_HS_SPEED 0x1
#define CONFIG_EXT_CSD_TIMING_HS200    0x2
#define CONFIG_EXT_CSD_TIMING_HS400    0x3
#define MMC_SDR_MODE         1
#define MMC_SDR50_MODE       2
#define MMC_DDR_MODE         4
#define MMC_HS200_MODE       3
#define MMC_HS400_MODE       5
#define UHS_MODE_MASK        0x7

#define EMMC_SRST_REQ_HF               BIT(31)
#define EMMC_SRST_REQ_BUS              BIT(30)
#define EMMC_SRST_DREQ_HF              BIT(31)
#define EMMC_SRST_DREQ_BUS             BIT(30)
#define EMMC_SRST_ST3_HF               BIT(31)
#define EMMC_SRST_ST3_BUS              BIT(30)

#define NON_DMA_MODE                   0
#define ADMA_MODE                      1
#define SDMA_MODE                      2

#define GPP_DEFAULT_SIZE_0             (384)
#define GPP_DEFAULT_SIZE_1             (128)
#define GPP_SET_SIZE(x)                ((x) * 1024)

#define EMMC_ADDR_REMAP_MODE           (1 << 16)
#define EMMC_HADDR_OFFSET              (8 << 12)
#define MMC_DATA_TIMEOUT_COUNTER       8

#define MMC_CMD_TIMEOUT_CNT            0x44
#define MMC_CMD_RESP_CNT               (0x42 << 8)
#define MMC_WRITE_AUTO_CMD12_START     (0x11 << 16)
#define MMC_READ_WAIT_START            (1 << 21)
#define MMC_READ_AUTO_CMD12_START      (0x4 << 24)
#define MMC_INTERRUPT_STATUS_ENABLE    0x3fff703f
#define MMC_INTERRUPT_TRANSFER_COM     BIT(1)
#define MMC_INTERRUPT_CLEAR            0xffffffff
#define MMC_UHS_MODE_SDR_104           (0x3 << 16)
#define GPP_BASE_OFFSET                3
#define ONE_DES_SIZE_SHIFT             12
#define MMC_SWITCH_TRIES               5000
#define MMC_SWITCH_ACCESS              24
#define MMC_SWITCH_INDEX               16
#define MMC_SWITCH_VALUE               8
#define MMC_CFG_CTRL_1                 (0xff << 0x8)
#define MMC_DDR_DLY1(x)                (((x) * 88) / 100)  /* DDR50 采用1/2T测量 dly1填delaymeas_code *0.88 */

#define EMMC_GET_CMD(x)                     (((x) & 0x3f) >> 24)
#define MMC_CTRL_EXEC_TUNING               BIT(22)
#define MMC_CTRL_TUNED_CLK                 BIT(23)
#define MMC_INT_STATUS_READ_READY          BIT(5)
#define MMC_INT_SIGNAL_READ_READY          BIT(5)
#define MAX_TUNING_LOOP                     40
#define MMC_TUNING_BIT                      1
#define TUNING_BLOCK_SIZE_128              128
#define TUNING_BLOCK_SIZE_64               64

#define MMC_TIMING_CTRL_0  (MMC_CMD_TIMEOUT_CNT | MMC_CMD_RESP_CNT | MMC_WRITE_AUTO_CMD12_START | \
        MMC_READ_WAIT_START | MMC_READ_AUTO_CMD12_START)

#define MMC_DELAY_100US  100
#define MMC_DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))
#define MMC_SDCLK_FREQ_COEFFI 2

#define MMC_PHY_ASYNC           (BIT(31) | BIT(20))
#define LPSC_EMMC_CTRL          0xf8
#define MMC_SAMPLE_CCLK_SEL     BIT(2)
#define MMC_CFG_RESP_CNT        (0xff << 8)
#define MMC_CFG_RESP_SYNC       (0x3e << 8)
#define SDMMC_CLK_DIV           (0xf << 24)
#define MMC_SET_WIDTH_CLK       400000
#define MMC_TUNING_ONE_BLOCK    (1 << 16)
#define HS400_DELAY_CODE3_T     4

#define LPSC_CRG_EMMC_DIV_CTRL1_MASK    0x7FE0
#define LPSC_CRG_EMMC_CLK_DIV_CMT       (0x2 << 5)

typedef enum {
    MMC_REQUEST_FINISH = 0,
    MMC_REQUEST_BUSY = 1,
    MMC_REQUEST_NONE = 2,
} mmc_request_state;

typedef enum {
    MMC_IRQ_IDLE = 0,
    MMC_IRQ_COMPLETE = 1,
} mmc_irq_state;

typedef enum {
    MMC_DMA_NONE = 0,
    MMC_DMA_WRITE = 1,
    MMC_DMA_READ = 2,
} mmc_dma_dir;

typedef struct {
    u32 gpp_num;
    u32 *gpp_size;
} gpp_size_s;

/* Structure of RPMB data frame. */
typedef struct {
    u8 stuff[196]; /* stuff occupy 196 bytes */
    u8 mac[32];    /* mac occupy 32 bytes */
    u8 data[256];  /* data occupy 256 bytes */
    u8 nonce[16];  /* nonce occupy 16 bytes */
    u32 write_counter;
    u16 address;
    u16 block_count;
    u16 result;
    u16 request;
} rpmb_packet_s;

struct emmc_host {
    u8 *dma_addr;     /* DMA的描述符地址 */
    u32 dma_size;      /* DMA的描述符地址空间大小 */
    u32 global_clk;    /* emmc工作时钟 */
    u32 global_type;   /* emmc工作位宽 */
    u32 global_timing; /* emmc工作模式 */
};

struct emmc_dma_rw_infos {
    u32 start_addr;        /* 颗粒读写的起始地址-BLOCK为单位 */
    u32 total_size;        /* 颗粒读写的数据大小-BLOCK为单位 */
    u32 cur_rw_times;      /* 当前读写的次数 */
    u32 dma_dir;           /* 读写操作 */
    dma_addr_t data_buf;  /* 数据读写存取的DDR地址 */
    s32 dma_request_state; /* DMA传输的完成状态 */
};

struct mmc_div_gp_size {
    u8 gp_mult_0;
    u8 gp_mult_1;
    u8 gp_mult_2;
};

#define RPMB_ENABLE 1
typedef struct {
    u32 data_flag;                   /* 读/写 */
    u32 cmd_flag;                    /* response type */
    u32 n_block;                     /* block number */
    u32 arg;                         /* command arg */
    u32 opcode;                      /* command id */
    u32 rsp[EMMC_CMD_RESPONSE_SIZE]; /* response */
    u32 rpmb_flag;
    bool dma_en;                 /* DMA功能是否开启：false-DMA关闭，true-DMA开启 */
} mmc_cmd;

struct __attribute((packed, aligned(4))) sdhci_adma2_32_desc {
    u16 cmd;
    u16 len;
    u32 addr;
    u32 resv[2];
};

struct __attribute((packed, aligned(4))) sdhci_adma2_64_desc {
    u16 cmd;
    u16 len;
    u32 addr_lo;
    u32 addr_hi;
    u32 resv;
};

#define ADMA_DES_ACT(x)  (((x) & 0x3) << 4)
#define ADMA_DES_INT     BIT(2)
#define ADMA_DES_END     BIT(1)
#define ADMA_DES_VALID   BIT(0)

extern struct emmc_host g_host;
extern struct emmc_dma_rw_infos g_dma_info;
extern s32 g_irq_complete_state;

#ifndef dma_haddr_t
typedef unsigned long long dma_haddr_t;
#endif

#define MAX_DMA_DESC_NUM 16000

/* 一次DMA传输的最大的BLOCKS数目 */
#define MAX_ONE_TIME_TRANSMIT_BLK 65535

/* 对外提供SIZE大小 与hisi_mmc.h相同 注意同步修改 */
#define MMC_BLK_SIZE    512

void mmc_enable_int(void);
void mmc_disable_int(void);
int mmc_switch(u8 index, u8 value);
int mmc_rw_blcoks(u32 start_addr, u32 type, u32 num, dma_addr_t buf);
int dma_init(void);
int mmc_card_ready(void);
int mmc_non_dma_rw_blcoks(u32 start_addr, u32 type, u32 num, u8 *buf);
int mmc_request(mmc_cmd *cmd, dma_addr_t buf);
int mmc_config_clock(u32 cclk);
int mmc_non_dma_get_ext_csd(u8 *buf);
int mmc_clr_protect(u32 addr);
int mmc_non_dma_request(mmc_cmd *cmd, u8 *buf);
int mmc_enable_reset(void);
int mmc_irq_rw_blcoks(u32 start_addr, u32 type, u32 num, dma_addr_t buf);
s32 mmc_wait_data_complete(u8 dma_flag, u32 rw_type);
void mmc_idma_stop(void);
s32 mmc_gpp_divide(gpp_size_s *gpp_size);
static s32 mmc_exec_divide(struct mmc_div_gp_size *gp_mult, u32 len);

s32 mmc_non_dma_change_area(u8 index, u32 retry);
s32 mmc_get_cur_area(u32 index, u8 *value);
s32 mmc_hs200_tuning(void);
s32 mmc_phy_delay_measurement(u32 timing);
s32 mmc_control_cclk_enable(void);
s32 mmc_control_cclk_disable(void);
#endif
