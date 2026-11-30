// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __HI309x_FEC_H_
#define __HI309x_FEC_H_

#include "hi309x_mdio.h"
#include "pcu_u_union_define.h"

#define CHIP_RX_FIFO_NUM 2
#define CHIP_TX_FIFO_NUM 2

#define MAC_ADDR_LEN    6
#define RX_DESC_LEN     64

#define GMAC_DESC_PKT_LEN_HIGH 8
#define GMAC_DESC_PKT_LEN_LOW 9

#define GMAC_SRST_BIT 0x7
#define GMAC_MAC_CORE_SRST_BIT 0x2
#define GMAC_REG_CFG_SRST_BIT 0x3
#define GMAC_BUS_SYS_SRST_BIT 0x4
#define GMAC_RX_SERDES_SRST_BIT 0x5
#define GMAC_TX_SERDES_SRST_BIT 0x6

#define MPLL_LOCK_TIMES         25   /* 25us */
#define TX_CM_TIMES             230  /* 230us */
#define TX_RX_ENABLE_TIMES      4    /* 4us */

typedef struct {
    char *name;
    u32 phy_id;
    s32 (*init)(u32 phy_addr);
    s32 (*get_speed)(u32 phy_addr, u32 *speed);
} gmac_phy_info_s;


struct hi309x_gmac_platdata {
    u8 rsvd[4];
};

struct hi309x_gmac_priv {
    u32 mac_num;
    u32 phy_addr;
    u8 *rx_data_ring[CHIP_RX_FIFO_NUM];
    u8 *tx_data_ring[CHIP_TX_FIFO_NUM];
    u8 rx_data_num;
    u8 tx_data_num;
    gmac_phy_info_s *gmac_phy_info;
};

/* 接收报文存储格式控制参数 */
typedef struct tagFemacPktStoreCtrlCfg {
    u32 cf_buf_1st_skip1;        /* 第一个接收缓存首部报文描述符之前保留的cache line个数 */
    u32 cf_buf_n1st_skip;        /* 非第一个接收缓存首部保留的cache line个数 */
    u32 cf_rx_align_num;         /* 接收缓存中数据报文头部对齐的空白字节     */
    u32 cf_cache_line;           /* 数据包首部可cache的cache line个数        */
    u32 cf_rxbuf_1st_skip_size2; /* 第一个接收缓存首部报文描述符之后保留的cache line个数 */
} FEMAC_PKT_STORE_CTRL_CFG_S;

/* 输入报文格式参数 */
typedef struct tagFemacRxPktModeCfg {
    u32 cf_instr_head_mode; /* 接收报文为指令头模式         */
    u32 cf_skip_len;        /* 输入报文前skip区域的长度     */
    u32 cf_parse_mode;      /* 非指令头模式下的解析模式,指令头模式下无效 */
    u32 mac_skip_len;       /* 报文头不进行解析字段长度     */
} FEMAC_RX_PKT_MODE_CFG_S;

typedef enum tagFemacPortMode {
    MAC_10M_RMII = 0,
    MAC_100M_RMII,
    MAC_RESERVED_MODE,
    MAC_10M_SGMII = 6,
    MAC_100M_SGMII,
    MAC_1000M_SGMII,
    MAC_UNKNOW_MODE,
} FEMAC_PORT_MODE_E;

/* Duplex, half or full. */
#define GMAC_DUPLEX_HALF 0x00
#define GMAC_DUPLEX_FULL 0x01

#define REG_1512_SPEED_DUPLEX 17
#define MASK_1512_SPEED 0xc000
#define MASK_1512_DUPLEX 0x2000

#define MASK_YT85XX_SPEED 0xc000

typedef struct tagFemacPortModeCfg {
    FEMAC_PORT_MODE_E port_mode; /* 端口模式              */
    u32 port_num;                /* 端口号                */
    u32 max_frm_size;            /* 接收报文的最大帧长    */
    u32 short_runts_thr;         /* 接收报文的最小帧长    */
    u32 pad_enable;              /* 发送报文小于最小帧长时自动添加pad使能 */
    u32 crc_add;                 /* 自动添加CRC使能       */
    u32 an_enable;               /* 自协商使能            */
    u32 runt_pkt_en;             /* 接收超短帧透传使能    */
    u32 strip_pad_en;            /* 接收帧自动剥离pad使能 */
} FEMAC_PORT_MODE_CFG_S;


/* MAC过滤设置结构体 */
typedef struct tagFemacMacFilterCfg {
    u32 crc_err_pass : 1;   /* CRC 错误报文接收使能 */
    u32 pause_frm_pass : 1; /* 控制帧接收使能 */
    u32 bc_drop_en : 1;     /* 广播帧丢弃使能 */
    u32 mc_match_en : 1;    /* 非本地组播帧丢弃使能 */
    u32 uc_match_en : 1;    /* 非本地单播帧丢弃使能 */
} FEMAC_MAC_FILTER_CFG_S;

#define ETH0 0
#define ETH1 1
#define ETH2 2
#define ETH3 3
#define ETH4 4
#define ETH5 5

#define ETH0_INITIALIZED (0x1U << ETH0)
#define ETH1_INITIALIZED (0x1U << ETH1)
#define ETH2_INITIALIZED (0x1U << ETH2)
#define ETH3_INITIALIZED (0x1U << ETH3)

#define HI309x_ASIC

#define PHY_RESET (1 << 15)
#define SELECT_8201_RMII_MODE (1 << 3)
#define ENABLE_BROADCAST_FUN (1 << 13)
#define MASK_PHY_CTRL_RESTART_AUTONEG (1 << 9)

#define MII_PHY_ID0_REG 0x02 /* MII PHY ID register: r/w */
#define MII_PHY_ID1_REG 0x03 /* MII PHY ID register: r/w */
#define IDENTIFIER_MARVELL1512 0x01410dd1
#define IDENTIFIER_RELTEK8211  0x001cc916
#define IDENTIFIER_RELTEK8201  0x001cc816
#define IDENTIFIER_YT8512      0x00000128

#define FE_RX_FIFO_FULL_THRSHLD (100)
#define FE_RX_FIFO_EMPTY_THRSHLD (80)
#define ENABLE (0x1)
#define DISABLE (0x0)

#define CPU_CACHE_LINE_SIZE (64)
#define PCU_CACHE_LINE_SIZE (32)

/* 以CACHE LINE SIZE 为单位 */
#define FE_RX_SKIP1 (0x00)
#define FE_RX_SKIP2 (0x01)

#define CACHE_LINE_SIZE (32)
#define WORD_ALIGN_SIZE (4)
#define RX_BUFFER_DEFAULT_SIZE 0x640 /* >MTU 1518, cacheline align */
#define FE_MAX_PKT_LEN 1536

#define MAC_ADDR_LEN 6
#define FE_MAX_DEVS 4

#define MAC_BASE_ADDR (0x1d200000)
#define MAC_REG_ADDR_LEN 0x10000

#define MAC_REG_ADDR(port, offset) (MAC_BASE_ADDR + (port) * MAC_REG_ADDR_LEN + (offset))

/* general register access macros */
#define REG_WRITE(addr, data) (*(volatile unsigned int *)((unsigned long)(addr)) = (data))
#define REG_READ(addr, data) ((data) = *(volatile unsigned int *)((unsigned long)(addr)))

#define MAC_REG_WRITE(port, offset, data) (REG_WRITE(MAC_REG_ADDR((port), (offset)), (BYTE_SWAP32(data))))
#define MAC_REG_READ(port, offset, data)                    \
    do {                                                    \
        (REG_READ(MAC_REG_ADDR((port), (offset)), (data))); \
        (data) = (BYTE_SWAP32(data));                       \
    } while (0)

#define SYS_CTRL_REG_WRITE(offset, data) (REG_WRITE((offset), (BYTE_SWAP32(data))))

#define SYS_CTRL_REG_READ(offset, data) \
    do {                                \
        (REG_READ((offset), (data)));   \
        (data) = (BYTE_SWAP32(data));   \
    } while (0)

/* hp_subsys寄存器地址 */
#define HP_SUB_CSR_BASE_ADDR 0x1C030000
#define HP_SUB_CSR_HP_SRST_REQ1_ADDR (HP_SUB_CSR_BASE_ADDR + 0x08)
#define HP_SUB_CSR_HP_SRST_REQ2_ADDR (HP_SUB_CSR_BASE_ADDR + 0x0c)
#define HP_SUB_CSR_HP_SRST_DIS1_ADDR (HP_SUB_CSR_BASE_ADDR + 0x10)
#define HP_SUB_CSR_HP_SRST_DIS2_ADDR (HP_SUB_CSR_BASE_ADDR + 0x14)
#define HP_SUB_CSR_HP_CLK_CFG_ADDR (HP_SUB_CSR_BASE_ADDR + 0x18)
#define HP_SUB_CSR_HP_CLK_ENB_ADDR (HP_SUB_CSR_BASE_ADDR + 0x20)
#define HP_SUB_CSR_HP_MAC_HADDR_EXTEND_0_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x90)
#define HP_SUB_CSR_GMAC_PHY0_LOS_CFG_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x158)
#define HP_SUB_CSR_GMAC_PHY1_LOS_CFG_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x15c)
#define HP_SUB_CSR_GMAC_PHY0_CFG_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x160)
#define HP_SUB_CSR_GMAC_PHY1_CFG_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x164)
#define HP_SUB_CSR_GMAC_PHY0_CFG2_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x168)
#define HP_SUB_CSR_GMAC_PHY1_CFG2_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x16c)
#define HP_SUB_CSR_GMAC_PHY0_STS_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x170)
#define HP_SUB_CSR_GMAC_PHY1_STS_OFFSET_ADDR (HP_SUB_CSR_BASE_ADDR + 0x174)

#define IO_CONFIG_BASE_ADDR 0x18960000
/* MDIO IO复用 */
#define IO_CONFIG_IOMG014_ADDR (IO_CONFIG_BASE_ADDR + 0x038)
#define IO_CONFIG_IOMG015_ADDR (IO_CONFIG_BASE_ADDR + 0x03C)
/* RMII IO复用 */
#define IO_CONFIG_IOMG14C_ADDR (IO_CONFIG_BASE_ADDR + 0x14C)
#define IO_CONFIG_IOMG150_ADDR (IO_CONFIG_BASE_ADDR + 0x150)
#define IO_CONFIG_IOMG154_ADDR (IO_CONFIG_BASE_ADDR + 0x154)
#define IO_CONFIG_IOMG158_ADDR (IO_CONFIG_BASE_ADDR + 0x158)
#define IO_CONFIG_IOMG15C_ADDR (IO_CONFIG_BASE_ADDR + 0x15C)
#define IO_CONFIG_IOMG160_ADDR (IO_CONFIG_BASE_ADDR + 0x160)
#define IO_CONFIG_IOMG164_ADDR (IO_CONFIG_BASE_ADDR + 0x164)
#define IO_CONFIG_IOMG168_ADDR (IO_CONFIG_BASE_ADDR + 0x168)
#define IO_CONFIG_IOMG16C_ADDR (IO_CONFIG_BASE_ADDR + 0x16C)
#define IO_CONFIG_IOMG170_ADDR (IO_CONFIG_BASE_ADDR + 0x170)
#define IO_CONFIG_IOMG174_ADDR (IO_CONFIG_BASE_ADDR + 0x174)
#define IO_CONFIG_IOMG178_ADDR (IO_CONFIG_BASE_ADDR + 0x178)
#define IO_CONFIG_IOMG17C_ADDR (IO_CONFIG_BASE_ADDR + 0x17C)
#define IO_CONFIG_IOMG180_ADDR (IO_CONFIG_BASE_ADDR + 0x180)

s32 gmac_8201phy_init(u32 phy_addr);
s32 gmac_8211phy_init(u32 phy_addr);
s32 gmac_1512phy_init(u32 phy_addr);
s32 gmac_yt8512phy_init(u32 phy_addr);
s32 phy_8201_get_speed(u32 phy_addr, u32 *speed);
s32 phy_8211_get_speed(u32 phy_addr, u32 *speed);
s32 phy_1512_get_speed(u32 phy_addr, u32 *speed);
s32 phy_yt8512_get_speed(u32 phy_addr, u32 *speed);

#endif
