// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * gmac ethtool
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <asm/uaccess.h>
#include <linux/phy.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include "comm_knl_api.h"
#include "com_phy.h"
#include "gmac_csr_addr_define.h"
#include "pcu_csr_addr_define.h"
#include "gmac.h"
#include "gmac_hw.h"
#include "ethtool.h"

static const struct {
    const char string[ETH_GSTRING_LEN];
} ethtool_stats_keys[GMAC_NUM_STATS] = {
    {"rx_desc_l3_wrong_head_cnt"},
    {"rx_desc_l3_csum_err_cnt"},
    {"rx_desc_l3_len_err_cnt"},
    {"rx_desc_l3_zero_ttl_cnt"},
    {"rx_desc_l3_rsvd_cnt"},
    {"rx_desc_l4_wrong_head_cnt"},
    {"rx_desc_l4_len_err_cnt"},
    {"rx_desc_l4_csum_err_cnt"},
    {"rx_desc_l4_zero_port_num_cnt"},
    {"rx_desc_l4_rsvd_cnt"},
    {"rx_desc_frag_cnt"},
    {"rx_desc_ip_ver_err_cnt"},
    {"rx_desc_ipv4_pkt_cnt"},
    {"rx_desc_ipv6_pkt_cnt"},
    {"rx_desc_no_ip_pkt_cnt"},
    {"rx_desc_ip_pkt_cnt"},
    {"rx_desc_tcp_pkt_cnt"},
    {"rx_desc_udp_pkt_cnt"},
    {"rx_desc_vlan_pkt_cnt"},
    {"rx_desc_icmp_pkt_cnt"},
    {"rx_desc_arp_pkt_cnt"},
    {"rx_desc_rarp_pkt_cnt"},
    {"rx_desc_multicast_pkt_cnt"},
    {"rx_desc_broadcast_pkt_cnt"},
    {"rx_desc_ipsec_pkt_cnt"},
    {"rx_desc_ip_opt_pkt_cnt"},
    {"rx_desc_key_match_cnt"},
    {"rx_octets_total_ok_cnt"},
    {"rx_uc_pkts_cnt"},
    {"rx_mc_pkts_cnt"},
    {"rx_bc_pkts_cnt"},
    {"rx_vlan_pkt_cnt"},
    {"rx_fw_ctrl_frame_cnt"},
    {"rx_octets_bad_cnt"},
    {"rx_octets_total_filt_cnt"},
    {"rx_filt_pkt_cnt"},

    {"rx_framsize_64"},
    {"rx_framsize_65_127"},
    {"rx_framsize_128_255"},
    {"rx_framsize_256_511"},
    {"rx_framsize_512_1023"},
    {"rx_framsize_1024_1518"},
    {"rx_framsize_bt_1518"},

    {"rx_fcs_error_cnt"},
    {"rx_data_error_cnt"},
    {"rx_align_error_cnt"},
    {"rx_frame_long_err_cnt"},
    {"rx_frame_very_long_err_cnt"},
    {"rx_frame_runt_err_cnt"},
    {"rx_frame_short_err_cnt"},
    {"rx_overrun_cnt"},

    {"rx_rbuff_rq_err_cnt"},
    {"rx_we_err_cnt"},

    {"tx_octets_total_ok_cnt"},
    {"tx_uc_pkts_cnt"},
    {"tx_mc_pkts_cnt"},
    {"tx_bc_pkts_cnt"},
    {"tx_vlan_pkt_cnt"},
    {"tx_fw_ctrl_frame_cnt"},
    {"tx_octets_bad_cnt"},

    {"tx_framsize_64"},
    {"tx_framsize_65_127"},
    {"tx_framsize_128_255"},
    {"tx_framsize_256_511"},
    {"tx_framsize_512_1023"},
    {"tx_framsize_1024_1518"},
    {"tx_framsize_bt_1518"},

    {"tx_fcs_error_cnt"},
    {"tx_underrun_err_cnt"},
    {"tx_add_cs_fail_cnt"},
    {"tx_buffrl_err_cnt"},

    {"rx_overrun_drop_cnt"},

    {"tx_excessive_drop_cnt"},
    {"tx_overrun_drop_cnt"},
};

static int gmac_ethtool_get_speed(struct net_device *dev, u16 *speed)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    if ((gmac_priv->oldspeed == MAC_10M_MII) || (gmac_priv->oldspeed == MAC_10M_RGMII) ||
        (gmac_priv->oldspeed == MAC_10M_SGMII)) {
        *speed = SPEED_10;
    } else if ((gmac_priv->oldspeed == MAC_100M_MII) || (gmac_priv->oldspeed == MAC_100M_RGMII) ||
               (gmac_priv->oldspeed == MAC_100M_SGMII)) {
        *speed = SPEED_100;
    } else if ((gmac_priv->oldspeed == MAC_1000M_GMII) || (gmac_priv->oldspeed == MAC_1000M_RGMII) ||
               (gmac_priv->oldspeed == MAC_1000M_SGMII)) {
        *speed = SPEED_1000;
    } else {
        return -EINVAL;
    }

    return GMAC_OK;
}

static int gmac_ethtool_get_settings(struct net_device *dev, struct ethtool_link_ksettings *cmd)
{
    gmac_private_s *priv = netdev_priv(dev);
    u32 supported, advertising;
    u16 speed;
    s32 ret;

    supported = SUPPORTED_Autoneg;
    supported |= SUPPORTED_100baseT_Half |
                SUPPORTED_100baseT_Full |
                SUPPORTED_10baseT_Half |
                SUPPORTED_10baseT_Full |
                SUPPORTED_TP;

    if (gmac_is_sgmii_port(priv->id))
        supported |= SUPPORTED_1000baseT_Full;
    advertising = SUPPORTED_Autoneg;

    ethtool_convert_legacy_u32_to_link_mode(cmd->link_modes.supported, supported);
    ethtool_convert_legacy_u32_to_link_mode(cmd->link_modes.advertising, advertising);

    ret = gmac_ethtool_get_speed(dev, &speed);
    if (ret) {
        LOG(LOG_ERROR, "mac(%u) get speed failed", priv->id);
        return ret;
    }

    cmd->base.speed = speed;
    cmd->base.duplex = priv->oldduplex ? DUPLEX_FULL : DUPLEX_HALF;
    cmd->base.phy_address = (u8)(priv->mdio.phy_addr & 0xff);
    cmd->base.autoneg = priv->oldautoneg;

    return 0;
}

static int gmac_ethtool_phy_autoneg(struct net_device *dev)
{
    u32 ulValue;
    s32 ret;
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);

    if ((gmac_priv->phy_handle == NULL) || (gmac_priv->phy_handle->read == NULL)) {
        return -EIO;
    }

    ret = gmac_priv->phy_handle->read(&gmac_priv->mdio, REG_PHY_CTRL, REG_PHY_PAGE0, &ulValue);
    if (ret) {
        LOG(LOG_ERROR, "gmac%u read control reg error", gmac_priv->id);
        return ret;
    }
    if ((ulValue & 0xffff) == 0xffff) {
        LOG(LOG_ERROR, "gmac%u read control reg error", gmac_priv->id);
        return -EIO;
    }

    if ((gmac_priv->id == ETH0) || (gmac_priv->id == ETH1)) {
        ulValue |= (MASK_PHY_CTRL_ANENABLE | MASK_PHY_CTRL_ANRESTART);
        ulValue |= BIT(15); /* 15bit, soft-reset to take effect. */
        ulValue |= BIT(13); /* 13bit, config 100M. */
        ulValue |= BIT(8);  /* 8bit, config full duplex. */
    } else {
        ulValue |= (MASK_PHY_CTRL_ANENABLE | MASK_PHY_CTRL_ANRESTART);
    }

    if ((gmac_priv->phy_handle->write == NULL)) {
        return -EIO;
    }

    ret = gmac_priv->phy_handle->write(&gmac_priv->mdio, REG_PHY_CTRL, REG_PHY_PAGE0, ulValue);
    if (ret != 0) {
        LOG(LOG_ERROR, "gmac%u write control reg error", gmac_priv->id);
        return ret;
    }

    return ret;
}

static int gmac_ethtool_phy_setmode(struct net_device *dev, u32 speed, u32 duplex)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);
    u32 bmcr = 0;
    u32 value;
    s32 ret;

    if (speed == SPEED_1000) {
        bmcr |= MASK_PHY_CTRL_SPEED_6;
    } else if (speed == SPEED_100) {
        bmcr |= MASK_PHY_CTRL_SPEED_13;
    }

    if (duplex == DUPLEX_FULL) {
        bmcr |= MASK_PHY_CTRL_DUPLEX;
    }

    if ((gmac_priv->phy_handle == NULL) || (gmac_priv->phy_handle->read == NULL)) {
        return -EIO;
    }

    ret = gmac_priv->phy_handle->read(&gmac_priv->mdio, REG_PHY_CTRL, REG_PHY_PAGE0, &value);
    if (ret) {
        LOG(LOG_ERROR, "gmac%u read control reg error", gmac_priv->id);
        return ret;
    }

    if (value != bmcr) {
        if (gmac_priv->phy_handle->write == NULL) {
            return -EIO;
        }

        ret = gmac_priv->phy_handle->write(&gmac_priv->mdio, REG_PHY_CTRL, REG_PHY_PAGE0, bmcr);
        if (ret) {
            LOG(LOG_ERROR, "gmac%u phy write failed", gmac_priv->id);
            return ret;
        }
    }

    return 0;
}

static int gmac_ethtool_set_settings(struct net_device *dev,
                                     const struct ethtool_link_ksettings *cmd)
{
    gmac_private_s *priv = netdev_priv(dev);
    u8 autoneg = cmd->base.autoneg;
    u8 duplex = cmd->base.duplex;
    u32 speed = cmd->base.speed;

    if (autoneg != AUTONEG_ENABLE && autoneg != AUTONEG_DISABLE) {
        return -EINVAL;
    }

    if (autoneg == AUTONEG_DISABLE &&
        (((gmac_is_rmii_port(priv->id) || speed != SPEED_1000) &&
            speed != SPEED_100 && speed != SPEED_10) ||
            (duplex != DUPLEX_HALF && duplex != DUPLEX_FULL))) {
                return -EINVAL;
            }

    priv->oldautoneg = cmd->base.autoneg;

    if (!netif_running(dev)) {
        return 0;
    }

    if (autoneg == AUTONEG_ENABLE) {
        return gmac_ethtool_phy_autoneg(dev);
    }

    return gmac_ethtool_phy_setmode(dev, speed, duplex);
}

static void gmac_ethtool_get_drvinfo(struct net_device *dev, struct ethtool_drvinfo *info)
{
    (void)strncpy_s(info->driver, ETH_TOOL_VER_LEN, DRV_MODULE_NAME, sizeof(DRV_MODULE_NAME));
    (void)strncpy_s(info->version, ETH_TOOL_VER_LEN, DRV_MODULE_VERSION, sizeof(DRV_MODULE_VERSION));
    (void)strncpy_s(info->bus_info, ETH_TOOL_VER_LEN, "NA", sizeof("NA"));
    (void)strncpy_s(info->fw_version, ETH_TOOL_VER_LEN, "NA", sizeof("NA"));
}

static unsigned int gmac_ethtool_get_link(struct net_device *dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);
    return (gmac_priv->oldlink) ? 1U : 0U;
}

static int gmac_ethtool_get_regs_len(struct net_device *dev)
{
    return GMAC_REGDUMP_LEN;
}

static void gmac_ethtool_get_regs(struct net_device *dev, struct ethtool_regs *regs, void *_p)
{
    u32 *p = (u32 *)_p;
    unsigned long base_addr = dev->base_addr;
    u8 *orig_p = (u8 *)_p;
    int i;

    regs->version = 0;
    (void)memset_s(p, GMAC_REGDUMP_LEN, 0, GMAC_REGDUMP_LEN);

#define GET_REG32(reg) (*(p)++ = REG32(base_addr + (reg)))
#define GET_REG32_1(reg)            \
    do {                            \
        p = (u32 *)(uintptr_t)(orig_p + (reg)); \
        GET_REG32((reg));         \
    } while (0)
    for (i = 0; i < (0x0400); i += 4) { /* 遍历读取偏移地址在0-0x400的寄存器 */
        GET_REG32_1((unsigned int)i);
    }
    for (i = (0x0400); i < (0x0600); i += 4) { /* 遍历读取偏移地址在0x400-0x600的寄存器 */
        GET_REG32_1((unsigned int)i);
    }
#undef GET_REG32
#undef GET_REG32_1
}

static void gmac_ethtool_get_strings(struct net_device *dev, u32 stringset, u8 *buf)
{
    switch (stringset) {
        case ETH_SS_STATS:
            (void)memcpy_s(buf, sizeof(ethtool_stats_keys), ethtool_stats_keys, sizeof(ethtool_stats_keys));
            break;
        default:
            WARN_ON(1); /* we need a WARN() */
            break;
    }
}

static int gmac_ethtool_get_sset_count(struct net_device *dev, int sset)
{
    switch (sset) {
        case ETH_SS_STATS:
            return GMAC_NUM_STATS;
        default:
            return -EOPNOTSUPP;
    }
}

static void gmac_ethtool_get_stats(struct net_device *dev, struct ethtool_stats *estats, u64 *tmp_stats)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(dev);
    (void)memcpy_s(tmp_stats, sizeof(gmac_priv->ges), gmac_ethtool_get_estats(gmac_priv), sizeof(gmac_priv->ges));
}

static void gmac_ethtool_get_pauseparam(struct net_device *net_dev, struct ethtool_pauseparam *param)
{
    (void)gmac_hw_get_pause_en(net_dev, &param->tx_pause, &param->rx_pause);

    return;
}

static int gmac_ethtool_set_pauseparam(struct net_device *net_dev, struct ethtool_pauseparam *param)
{
    return gmac_hw_set_pause_en(net_dev, !!param->tx_pause, !!param->rx_pause);
}

static s32 gmac_ethtool_nway_reset(struct net_device *net_dev)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(net_dev);

    if (!netif_running(net_dev)) {
        return 0;
    }

    if (gmac_priv->oldautoneg != AUTONEG_ENABLE) {
        return -EINVAL;
    }

    if ((gmac_priv->phy_handle) && (gmac_priv->phy_handle->restart_autoneg)) {
        return gmac_priv->phy_handle->restart_autoneg(&gmac_priv->mdio);
    }

    return 0;
}

struct ethtool_ops g_gmac_ethtool_ops = {
    .get_link_ksettings = gmac_ethtool_get_settings,
    .set_link_ksettings = gmac_ethtool_set_settings,
    .get_pauseparam = gmac_ethtool_get_pauseparam,
    .set_pauseparam = gmac_ethtool_set_pauseparam,
    .get_drvinfo = gmac_ethtool_get_drvinfo,
    .get_link = gmac_ethtool_get_link,
    .get_regs_len = gmac_ethtool_get_regs_len,
    .get_regs = gmac_ethtool_get_regs,
    .get_strings = gmac_ethtool_get_strings,
    .get_sset_count = gmac_ethtool_get_sset_count,
    .get_ethtool_stats = gmac_ethtool_get_stats,
    .nway_reset = gmac_ethtool_nway_reset,
};

void gmac_set_ethtool_ops(struct net_device *net_dev)
{
    net_dev->ethtool_ops = &g_gmac_ethtool_ops;
}
