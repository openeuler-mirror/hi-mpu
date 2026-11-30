// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Gamc driver header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _GMAC_H_
#define _GMAC_H_

#include <linux/list.h>
#include <linux/version.h>
#include "com_phy.h"

extern u32 g_rx_mode;

#define GMAC_OK    0

#define BITS_PERLONG        (sizeof(long) * 8)
#define GEN_MASK(h, l) \
    ((((~0UL) - (1UL << (l))) + 1) & ((~0UL) >> ((BITS_PERLONG - 1) - (h))))

#define ETH0 0
#define ETH1 1
#define ETH2 2
#define ETH3 3
#define ETH4 4
#define ETH5 5

#define ETH2_TX_INTER_ID 6
#define ETH2_RX_INTER_ID 7
#define ETH3_TX_INTER_ID 8
#define ETH3_RX_INTER_ID 9
#define ETH4_TX_INTER_ID 10
#define ETH4_RX_INTER_ID 11
#define ETH5_TX_INTER_ID 12
#define ETH5_RX_INTER_ID 13

#define MAX_GMAC_NUM_GENERAL    4 /* general scenario, use 4 gmac port */
#define MAX_GMAC_NUM_IC         6 /* industry control scenario, use 6 gmac port */
#define MAX_GMAC_IRQ_NUM        14

#define MASK_PHY_CTRL_SPEED_6  0x0040
#define MASK_PHY_CTRL_SPEED_13 0x2000
#define MASK_PHY_CTRL_DUPLEX   0x0100

#define CHIP_RX_FIFO_NUM (127)
#define CHIP_TX_FIFO_NUM (64)

#define GMAC_RX_BD_RING_SIZE (CHIP_RX_FIFO_NUM)
#define GMAC_TX_BD_RING_SIZE (CHIP_TX_FIFO_NUM)

#define MAX_MAC_PORT_NUM 6

#define GMAC_DEV_NAME "hisi_gmac_net"

#ifndef REG32
#define REG32(Addr) (*(volatile u32 *const)(uintptr_t)(Addr))
#endif

#ifndef GMAC_REG_WRITE
#define GMAC_REG_WRITE(addr, value) \
    writel(value, (void *)(uintptr_t)(addr))
#endif

#ifndef GMAC_REG_READ
#define GMAC_REG_READ(addr, value) \
    ((value) = readl((void *)(uintptr_t)(addr)))
#endif

#define SIOCDEVDRVCMD 0x89F4

#define ETH_DRV_LOOP_SET          0x00000001
#define ETH_DRV_PHY_REINIT        0x00000002
#define ETH_DRV_RMII_CLK_CONFIG   0x00000003
#define ETH_DRV_AUTONEGO_SET      0x00000009
#define ETH_DRV_SPPED_DUPLEX_SET  0x0000000a

#define ETH_TEST_DRV_LOOP      0x00000011
#define ETH_TEST_DRV_SHORT_PKT 0x00000012

#define CPU_CACHE_LINE_SIZE  64
#define PCU_CACHE_LINE_SIZE  32

#define GMAC_REGDUMP_LEN  0x600

#define RX_TIMER_BLANK    20 /* 单位: ms */
#define GMAC_WAIT_HW_TIME   20 /* 单位：ms */

/* 以CACHE LINE SIZE 为单位 */
#define GMAC_RX_SKIP1  0x00
#define GMAC_RX_SKIP2  0x01 /* 当设置为0时候，必须保证 PCU_RX_CTRL_REG 的bit23位为0 */
#define GMAC_RX_DESCR  0x01 /* 硬件解析信息占用,固定为1 */

#define DEFAULT_MTU_SIZE  1500
#define MAX_MTU_SIZE      7168
/* 增加以太头、FCS,双VLAN头(14+4+4*2 = 28)不是Cacheline对齐，因此增加32字节保证Cacheline对齐
   另外由于帧内容的最前面可能存在0-3字节的对齐字段，所以需要保证配置硬件的最大帧长度不能大于
   MAX_FRAME_SIZE - 4 */
#define MAX_FRAME_SIZE (MAX_MTU_SIZE + PCU_CACHE_LINE_SIZE)

#define PACKET_HEAD_SIZE ((GMAC_RX_SKIP1 + GMAC_RX_SKIP2 + GMAC_RX_DESCR) * PCU_CACHE_LINE_SIZE)
#define PACKET_DATA_SIZE MAX_FRAME_SIZE
#define RX_BUFFER_SIZE   (PACKET_HEAD_SIZE + PACKET_DATA_SIZE)

#define GMAC_MAX_PKT_LEN MAX_FRAME_SIZE /* keep same with PACKET_DATA_SIZE */

/* 默认系统配置MTU 为1500，GMAC 配置最大可TX/RX的帧长为1500+14+4+4*2+2 = 1528 (4字节对齐) */
#define DEFUALT_MAX_FRAEM_LEN 1528

#define GMAC_DESC_PKT_LEN_HIGH 8
#define GMAC_DESC_PKT_LEN_LOW  9

#define TX_TIMEOUT (2 * HZ) /* Transmitter timeout */

#define ENABLE  (0x1)
#define DISABLE (0x0)

#define GMAC_DELAYED_WORK_TIMEOUT 1000 /* 单位:ms */

/* 与环回测试相关的宏定义 */
#define GMAC_LOOP_DATA_SIZE 0x100
#define GMAC_LOOP_NUM       0x03
#define GMAC_LOOP_WAIT      (GMAC_LOOP_NUM * 50)

#define DRV_MODULE_NAME    "hisi_eth"
#define DRV_MODULE_VERSION "2.00"

#define ETH_TOOL_VER_LEN 32

#define GMAC_NUM_STATS (sizeof(struct gmac_ethtool_stats) / sizeof(u64))

#define MAC_ADDR_SIZE                6

#define GMAC_NUM_BIT_MASK      4
#define GMAC_DMA_MASK          (~0ULL)
#define GMAC_DMA_33BIT         33
#define GMAC_DMA_32BIT         32

#define GMAC_PKT_LEN_H_OFFSET 8

#define NEW_MTU_MIN 256
#define NEW_MTU_MAX 7168

typedef struct gmac_spec {
    u32 max_gmac_number;
    u8 min_rmii_mac_id;
    u8 max_rmii_mac_id;
    u8 min_sgmii_mac_id;
    u8 max_sgmii_mac_id;
} gmac_spec_s;

typedef struct gmac_devs {
    struct net_device *mac_devs[MAX_MAC_PORT_NUM];
} gmac_devs_s;

typedef struct gmac_phy_info {
    const char *name;
    u32 phy_id;
    phy_ops_s *driver;
} gmac_phy_info_s;

typedef enum loop_mode {
    ETH_NO_LOOP = 0,
    ETH_MAC_SYS_LOOP,
    ETH_MAC_LINE_LOOP,
    ETH_SERDES_SYS_LOOP,
    ETH_SERDES_LINE_LOOP,
    ETH_UNKNOWN_LOOP_MODE
} LOOP_MODE_E;

typedef struct gmac_irq_map {
    u32 irq_num;
    struct net_device *net_dev;
} gmac_irq_map_s;

typedef struct {
    u32 tx_state;
    dma_addr_t tx_state_dma_addr;

    struct sk_buff *tx_skb_buff;
    dma_addr_t skb_data_dma_addr;
} gmac_tx_buffer_s;

struct gmac_ethtool_stats {
    u64 rx_desc_l3_wrong_head_cnt;
    u64 rx_desc_l3_csum_err_cnt;
    u64 rx_desc_l3_len_err_cnt;
    u64 rx_desc_l3_zero_ttl_cnt;
    u64 rx_desc_l3_rsvd_cnt;
    u64 rx_desc_l4_wrong_head_cnt;
    u64 rx_desc_l4_len_err_cnt;
    u64 rx_desc_l4_csum_err_cnt;
    u64 rx_desc_l4_zero_port_num_cnt;
    u64 rx_desc_l4_rsvd_cnt;
    u64 rx_desc_frag_cnt;
    u64 rx_desc_ip_ver_err_cnt;
    u64 rx_desc_ipv4_pkt_cnt;
    u64 rx_desc_ipv6_pkt_cnt;
    u64 rx_desc_no_ip_pkt_cnt;
    u64 rx_desc_ip_pkt_cnt;
    u64 rx_desc_tcp_pkt_cnt;
    u64 rx_desc_udp_pkt_cnt;
    u64 rx_desc_vlan_pkt_cnt;
    u64 rx_desc_icmp_pkt_cnt;
    u64 rx_desc_arp_pkt_cnt;
    u64 rx_desc_rarp_pkt_cnt;
    u64 rx_desc_multicast_pkt_cnt;
    u64 rx_desc_broadcast_pkt_cnt;
    u64 rx_desc_ipsec_pkt_cnt;
    u64 rx_desc_ip_opt_pkt_cnt;
    u64 rx_desc_key_match_cnt;
    /* Rx统计信息 */
    u64 rx_octets_total_ok_cnt;
    u64 rx_uc_pkts_cnt;
    u64 rx_mc_pkts_cnt;
    u64 rx_bc_pkts_cnt;
    u64 rx_vlan_pkt_cnt;
    u64 rx_fw_ctrl_frame_cnt;
    u64 rx_octets_bad_cnt;
    u64 rx_octets_total_filt_cnt;
    u64 rx_filt_pkt_cnt;

    u64 rx_framsize_64;
    u64 rx_framsize_65_127;
    u64 rx_framsize_128_255;
    u64 rx_framsize_256_511;
    u64 rx_framsize_512_1023;
    u64 rx_framsize_1024_1518;
    u64 rx_framsize_bt_1518;

    u64 rx_fcs_error_cnt;
    u64 rx_data_error_cnt;
    u64 rx_align_error_cnt;
    u64 rx_frame_long_err_cnt;
    u64 rx_frame_very_long_err_cnt;
    u64 rx_frame_runt_err_cnt;
    u64 rx_frame_short_err_cnt;
    u64 rx_overrun_cnt;
    u64 rx_rbuff_rq_err_cnt;
    u64 rx_we_err_cnt;

    u64 tx_octets_total_ok_cnt;
    u64 tx_uc_pkts_cnt;
    u64 tx_mc_pkts_cnt;
    u64 tx_bc_pkts_cnt;
    u64 tx_vlan_pkt_cnt;
    u64 tx_fw_ctrl_frame_cnt;
    u64 tx_octets_bad_cnt;

    u64 tx_framsize_64;
    u64 tx_framsize_65_127;
    u64 tx_framsize_128_255;
    u64 tx_framsize_256_511;
    u64 tx_framsize_512_1023;
    u64 tx_framsize_1024_1518;
    u64 tx_framsize_bt_1518;

    u64 tx_fcs_error_cnt;
    u64 tx_underrun_err_cnt;
    u64 tx_add_cs_fail_cnt;
    u64 tx_buffrl_err_cnt;

    u64 rx_overrun_drop_cnt;

    u64 tx_excessive_drop_cnt;
    u64 tx_overrun_drop_cnt;
};

typedef struct {
    gmac_tx_buffer_s tx_buf; /* 必须做为结构体第一个字段 */
    struct list_head entry;
} gmac_queue_node_t;

typedef struct {
    spinlock_t lock;
    u32 list_count;
    struct list_head head;
} gmac_queue_t;

/* struct gmac_private */
typedef struct GMAC_HISI_PRIVATE_T {
    u32 id;
    struct napi_struct napi;
    struct sk_buff *rx_bd_ring[GMAC_RX_BD_RING_SIZE];
    dma_addr_t rx_dma_addr[GMAC_RX_BD_RING_SIZE];
    u32 rx_skb_curr; /* 收包rx skb的索引 */
    u32 rx_skb_remain; /* 软件上次NAPI调度后未处理的包个数 */
    gmac_tx_buffer_s *tx_bd_ring[GMAC_TX_BD_RING_SIZE]; /* tx buffer及回写地址 */
    u32 virq; /* 虚拟中断号 */
    spinlock_t lock;
    struct net_device_stats status;

    struct phy_device *phy;
    u8 is_nophy_scene;

    u32 oldduplex, oldspeed, oldlink;
    u8 oldautoneg;

    struct gmac_ethtool_stats ges;

    volatile u32 quota;
    spinlock_t mac_lock;
    s32 opened;
    u32 drop_count;

    u32 gmac_loop_cnt;
    u64 update_jiffies;  /* 记录之前jiffies时间，用于和当前jiffies比较确认是否读取硬件统计的tx/rx数据信息 */

    phy_ops_s *phy_handle;
    gmac_mdio mdio;

    u8 *tx_bd_start_vaddr;
    dma_addr_t tx_bd_start_dma_addr;
    gmac_queue_t gmac_txbd_unused;
    gmac_queue_t gmac_txbd_inused;
    struct tasklet_struct tx_free_tasklet;
} gmac_private_s;

typedef struct GMAC_PKT_STORE_CTRL_CFG_T {
    u32 cf_buf_1st_skip1;
    u32 cf_buf_n1st_skip;
    u32 cf_rx_align_num;
    u32 cf_cache_line;
    u32 cf_rxbuf_1st_skip_size2;
} GMAC_PKT_STORE_CTRL_CFG_S;

typedef struct GMAC_RX_PKT_MODE_CFG_T {
    u32 cf_instr_head_mode;
    u32 cf_skip_len;
    u32 cf_parse_mode;
    u32 mac_skip_len;
} GMAC_RX_PKT_MODE_CFG_S;

typedef struct FE_PCU_CMD_T {
    union {
        struct {
            u32 l4_cs : 1;
            u32 wb : 1;    /* Wb为1时，当报文发送完成，向WORD3地址写0 */
            u32 l3_cs : 1; /* 需要做Checksum */
            u32 reserved2 : 16;
            u32 ds : 6; /* 数据段个数，当Sd==1时有效 */
            u32 sd : 1; /* 为0时，帧只包含一个数据段，指向数据段；为1时，帧包含多个数据段 */
            u32 ipoff : 5; /* 用来指明IP报文头在数据报中的起始偏移 */
            u32 reserved1 : 1;
        } bits;
        u32 u_32;
    } word0;

    union {
        struct {
            u32 pool : 4;
            u32 len : 16;
            u32 back : 6;
            u32 fm : 1;
            u32 l2cache : 1;
            u32 reserve : 4;
        } bits;
        u32 u_32;
    } word1;

    u32 pkt_addr;
    u32 clear_addr;
} FE_PCU_CMD_S;

typedef struct {
    u32 loop_cmd;
    LOOP_MODE_E loop_mode;
} ETH_DRV_LOOP_SET_S;

typedef struct {
    u32 cmd; /* 是否使能GMAC自适应，一般在连接SWITCH的情况下需要关闭，默认enable */
    u32 gmac_auto_nego_enable; /* 是否使能PHY自适应 */
    u32 phy_auto_nego_enable;
} ETH_DRV_AUTO_NEGO_SET;

typedef struct {
    u32 cmd;
    u32 speed;
    u32 duplex;
} ETH_DRV_SPEED_DUPLEX_SET;

typedef struct ETH_DRV_LINE_LOOP_T {
    u32 cmd;
    u32 loop_en;
    LOOP_MODE_E loop_mode;
} ETH_DRV_LINE_LOOP_S;

typedef struct ETH_DRV_PHY_MODE_SET_T {
    u32 cmd;
    u32 auto_neg;
    u32 speed;
    u32 duplex;
} ETH_DRV_PHY_MODE_SET_S;

typedef struct ETH_DRV_PHY_LINK_STATUS_T {
    u32 cmd;
    u32 link_status;
} ETH_DRV_PHY_LINK_STATUS_S;

typedef struct ETH_TEST_LOOP_T {
    u32 cmd;
    u32 enable;
} ETH_TEST_LOOP_S;

struct eth_drv_phy_info {
    u32 cmd;
    u32 addr; /* 对接PHY 的地址 */
};

struct eth_drv_rmii_config {
    u32 cmd;
    u32 clk_sel; /* 0: 外部时钟 1: 内部时钟 */
    u32 clk_edge_sel; /* 0：上升沿发送 1：下降沿发送 */
    u32 dri_power; /* 驱动能力配置 */
    u32 reserved;
};

/* 中断处理基本信息 */
typedef struct {
    u32 intr_mask;                                  /* intr_data中的位掩码，表示某个具体中断源, 只有1个bit置位 */
    u32 intr_rsv1;                                  /* 保留 */
    irqreturn_t intr_ret;                           /* 中断返回 */
    void (*intr_proc)(struct net_device *dev); /* 每个对应后处理函数 */
} intr_disp_info_s;

extern const gmac_devs_s *g_gmac_dev;
extern gmac_spec_s gmac_specs;

static inline void gmac_queue_init(gmac_queue_t *q)
{
    q->list_count = 0;
    spin_lock_init(&q->lock);
    INIT_LIST_HEAD(&q->head);
}

static inline s32 gmac_queue_is_empty(gmac_queue_t *q)
{
    return list_empty(&q->head);
}

static inline gmac_queue_node_t *gmac_queue_head(gmac_queue_t *q)
{
    if (gmac_queue_is_empty(q)) {
        return NULL;
    }

    return list_first_entry(&q->head, gmac_queue_node_t, entry);
}

static inline void gmac_queue_handle_enque(gmac_queue_t *q, gmac_queue_node_t *node)
{
    q->list_count++;
    list_add_tail(&node->entry, &q->head);
}

static inline gmac_queue_node_t *gmac_queue_handle_deque(gmac_queue_t *q)
{
    gmac_queue_node_t *n = NULL;

    if (gmac_queue_is_empty(q)) {
        return NULL;
    }

    q->list_count--;
    n = list_first_entry(&q->head, gmac_queue_node_t, entry);
    list_del(&n->entry);
    return n;
}

static inline s32 gmac_queue_check_empty(gmac_queue_t *q)
{
    s32 ret;

    spin_lock_bh(&q->lock);
    ret = gmac_queue_is_empty(q);
    spin_unlock_bh(&q->lock);

    return ret;
}

static inline u32 gmac_queue_get_count(gmac_queue_t *q)
{
    u32 count;

    spin_lock_bh(&q->lock);
    count = q->list_count;
    spin_unlock_bh(&q->lock);

    return count;
}

static inline s32 gmac_queue_enque(gmac_queue_t *q, gmac_queue_node_t *node,
                                   s32(*cb)(gmac_queue_node_t *, void *, void *), void *arg1, void *arg2)
{
    s32 ret = 0;

    spin_lock_bh(&q->lock);
    ret = cb ? cb(node, arg1, arg2) : ret;
    if (!ret) {
        gmac_queue_handle_enque(q, node);
    }
    spin_unlock_bh(&q->lock);

    return ret;
}

static inline gmac_queue_node_t *gmac_queue_deque(gmac_queue_t *q)
{
    gmac_queue_node_t *n = NULL;

    spin_lock_bh(&q->lock);
    n = gmac_queue_handle_deque(q);
    spin_unlock_bh(&q->lock);

    return n;
}

/* ----------------------------------------------*
 * 内部函数原型说明                             *
 *---------------------------------------------- */
s32 gmac_open(struct net_device *net_dev);
s32 gmac_stop(struct net_device *net_dev);
void gmac_tx_timeout(struct net_device *net_dev, u32 txqueue);
s32 gmac_set_mac_addr(struct net_device *net_dev, void *pstPtr);
s32 gmac_ioctl(struct net_device *net_dev, struct ifreq *pstIfr, s32 lCmd);
s32 gmac_ioctl_from_usr_space(struct net_device *net_dev, const struct ifreq *pstIfr);
s32 gmac_hw_set_port_mode(const struct net_device *dev, u32 speed, u32 duplex);
s32 gmac_hw_set_sgmii_an_enable(const struct net_device *dev);
s32 gmac_cr_write(u32 id, u32 addr, u32 data);
u32 gmac_cr_read(u32 id, u32 addr);
bool gmac_is_sgmii_port(u32 id);
bool gmac_is_rmii_port(u32 id);
bool gmac_is_host_port(u32 id);
u32 gmac_get_host_mac_id(u32 mac_id);
void gmac_set_netdev_ops(struct net_device *net_dev);
struct gmac_phy_info *gmac_get_phy_info(gmac_mdio *mdio);
s32 gmac_phy_init(struct platform_device *pdev, gmac_private_s *gmac_priv, u32 mac_num);
s32 gmac_link_handle(u32 id);
void gmac_update_txrx_stats(u32 gmac_id);
s32 gmac_phy_reinit(struct net_device *dev, u32 addr);
s32 gmac_adjustlink(u32 id, u32 speed, u32 duplex, u32 link);

#endif  // _GMAC_H_
