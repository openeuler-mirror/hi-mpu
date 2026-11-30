// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _ETH_RX_H_
#define _ETH_RX_H_

#include "gmac.h"

#define ETH_P_8021Q_V 0x0081
#define ETH_P_IPV6_V  0xdd86

#define NEXTHDR_ICMP                 58
#define NDISC_NEIGHBOUR_SOLICITATION 135
#define ETH_HEAD_OFFSET              34

#define GMAC_DESC_LEN (6 * 4)

#define GMAC_DESC_PORT_NUM      10
#define GMAC_DESC_PORT_NUM_MASK 0xf0

#define GMAC_DESC_IP_TCP_UDP        16
#define GMAC_DESC_IP_TCP_UDP_SHIFT  6
#define GMAC_DESC_IP_TCP_UDP_MASK   0xC0

#define GMAC_DESC_IPSEC         16
#define GMAC_DESC_IPSEC_SHIFT   5
#define GMAC_DESC_IPSEC_MASK    0x20

#define GMAC_DESC_IPVX          16
#define GMAC_DESC_IPVX_SHIFT    4
#define GMAC_DESC_IPVX_MASK     0x10

#define GMAC_DESC_L4_ERR_HIGH      16
#define GMAC_DESC_L4_ERR_HIGH_MASK 0x7

#define GMAC_DESC_L4_ERR_LOW      17
#define GMAC_DESC_L4_ERR_SHIFT    7
#define GMAC_DESC_L4_ERR_LOW_MASK 0x80

#define GMAC_DESC_FRAG_FLAG      17
#define GMAC_DESC_FRAG_FLAG_MASK 0x40

#define GMAC_DESC_OPT_FLAG      17
#define GMAC_DESC_OPT_SHIFT     5
#define GMAC_DESC_OPT_FLAG_MASK 0x20

#define GMAC_DESC_IP_VER_ERR        17
#define GMAC_DESC_IP_VER_ERR_SHIFT  4
#define GMAC_DESC_IP_VER_ERR_MASK   0x10

#define GMAC_DESC_BRD_CST           17
#define GMAC_DESC_BRD_CST_SHIFT     3
#define GMAC_DESC_BRD_CST_MASK      0x08

#define GMAC_DESC_MUL_CST           17
#define GMAC_DESC_MUL_CST_SHIFT     2
#define GMAC_DESC_MUL_CST_MASK      0x04

#define GMAC_DESC_ARP      17
#define GMAC_DESC_ARP_MASK 0x02

#define GMAC_DESC_RARP      17
#define GMAC_DESC_RARP_MASK 0x01

#define GMAC_DESC_ICMP          18
#define GMAC_DESC_ICMP_SHIFT    7
#define GMAC_DESC_ICMP_MASK     0x80

#define GMAC_DESC_VLAN_FLAG         18
#define GMAC_DESC_VLAN_FLAG_SHIFT   6
#define GMAC_DESC_VLAN_FLAG_MASK    0x40

#define GMAC_DESC_DROP      18
#define GMAC_DESC_DROP_MASK 0x20

#define GMAC_DESC_L3_ERR      18
#define GMAC_DESC_L3_ERR_MASK 0x1E

#define GMAC_DESC_L2_ERR      18
#define GMAC_DESC_L2_ERR_MASK 0x01

#define GMAC_DESC_KEY_MATCH      19
#define GMAC_DESC_KEY_SHFIT      7
#define GMAC_DESC_KEY_MATCH_MASK 0x80

struct vlan_hdr__ {
    u8 dest[MAC_ADDR_SIZE];
    u8 source[MAC_ADDR_SIZE];
    u16 vlan_proto;
    u16 vlan_TCI;
    u16 eth_proto;
};

typedef enum gmac_l3_err_code {
    GMAC_L3_OK,
    GMAC_L3_WRONG_HEAD,
    GMAC_L3_CSUM_ERR,
    GMAC_L3_LEN_ERR,
    GMAC_L3_ZERO_TTL,
    GMAC_L3_RSVD,
} GMAC_L3_ERR_CODE;

typedef enum gmac_l4_err_code {
    GMAC_L4_OK,
    GMAC_L4_WRONG_HEAD,
    GMAC_L4_LEN_ERR,
    GMAC_L4_CSUM_ERR,
    GMAC_L4_ZERO_PORT_NUM,
    GMAC_L4_RSVD,
} GMAC_L4_ERR_CODE;

typedef enum gmac_pkt_type_code {
    GMAC_NO_IP_PKT,
    GMAC_IP_PKT,
    GMAC_TCP_PKT,
    GMAC_UDP_PKT,
} GMAC_PKT_TYPE;

s32 gmac_eth_rx(struct napi_struct *recv_napi, s32 budget);
s32 gmac_rx_fill_all_buff(struct net_device *net_dev);
s32 gmac_rx_init_ring(const struct net_device *net_dev);
void gmac_rx_free_all_buff(const struct net_device *net_dev);
void gmac_rx_free_dma_addr(struct net_device *net_dev);

#endif  // _ETH_RX_H_

