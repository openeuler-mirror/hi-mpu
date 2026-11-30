// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Gmac network subsystem
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/phy.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/timer.h>
#include <linux/kthread.h>
#include <linux/workqueue.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/io.h>
#include <linux/if_ether.h>
#include <linux/if_vlan.h>
#include <linux/jiffies.h>
#include "gmac_csr_addr_define.h"
#include "pcu_csr_addr_define.h"
#include "gmac_c_union_define.h"
#include "pcu_c_union_define.h"
#include "scene_mgmt_usr_api.h"
#include "comm_knl_api.h"
#include "com_phy.h"
#include "gmac.h"
#include "gmac_hw.h"
#include "eth_tx.h"
#include "eth_rx.h"
#include "ethtool.h"

static s32 gmac_change_mtu(struct net_device *net_dev, s32 new_mtu)
{
    u32 old_mtu;
    u32 frm_len;

    /* new_mtu represent the length of the IP data,and support double vlan (vlan * 2) \
       so need to add head len when config frame len. if increase head len \
       need to modify the MAX_FRAME_SIZE definition */
    frm_len = (u32)(new_mtu + ETH_HLEN + ETH_FCS_LEN + VLAN_HLEN * 2); /* GMAC最多支持2个vlan头 */

    if (new_mtu < NEW_MTU_MIN || new_mtu > NEW_MTU_MAX) {
        return -EINVAL;
    }

    if (new_mtu == (s32)net_dev->mtu) {
        return 0;
    }

    /* Need to consider when running data flow configuration mtu */
    old_mtu = gmac_hw_get_max_frame_len(net_dev->base_addr);

    /* Need stop tx&rx traffic when configure MTU */
    if (gmac_hw_set_max_frame_len(net_dev->base_addr, frm_len)) {
        return -EIO;
    }

    if (new_mtu < DEFAULT_MTU_SIZE) {
        frm_len = DEFAULT_MTU_SIZE + ETH_HLEN + ETH_FCS_LEN + VLAN_HLEN * 2; /* 2:double vlan */
    }

    if (gmac_hw_set_rx_max_frame_len(net_dev->base_addr, frm_len)) {
        /* Rollback TX MTU setting */
        (void)gmac_hw_set_max_frame_len(net_dev->base_addr, old_mtu);
        return -EIO;
    }

    net_dev->mtu = (u32)new_mtu;

    return 0;
}

static s32 gmac_set_features(struct net_device *net_dev,
                             netdev_features_t features)
{
    /* Need to consider the case that do not support the features */
    net_dev->features = features;
    return 0;
}

s32 gmac_open(struct net_device *net_dev)
{
    unsigned long base_addr = net_dev->base_addr;
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(net_dev);

    /* if phy link is not ready, wait for 1s.
     * fix bug: ifconfig up just after insmod .ko, the tx/rx may be not enabled.
     * to make sure link update done, the driver sleep longer than timer_func. */
    if (!gmac_priv->oldlink) {
        msleep(GMAC_DELAYED_WORK_TIMEOUT + 1);
    }

    napi_enable(&gmac_priv->napi);
    tasklet_enable(&gmac_priv->tx_free_tasklet);

    gmac_hw_enable_interrupt(gmac_priv->id, base_addr);
    gmac_hw_tx_enable(base_addr, 1);
    gmac_hw_rx_enable(base_addr, 1);

    netif_start_queue(net_dev);

    gmac_priv->opened = 1;

    return 0;
}

s32 gmac_stop(struct net_device *net_dev)
{
    unsigned long base_addr = net_dev->base_addr;
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(net_dev);
    u_cf_intrpt_msk unIntMsk;
    unsigned long flags;

    gmac_priv->opened = 0;

    netif_stop_queue(net_dev);
    gmac_hw_tx_enable(base_addr, 0);
    gmac_hw_rx_enable(base_addr, 0);

    /* 屏蔽中断 */
    spin_lock_irqsave(&gmac_priv->mac_lock, flags);
    GMAC_REG_READ((base_addr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), unIntMsk.val);
    unIntMsk.bits.cf_pkg_intrpt_msk = 0;
    GMAC_REG_WRITE((base_addr + PCU_CSR_CF_INTRPT_MSK_OFFSET_ADDR), unIntMsk.val);
    spin_unlock_irqrestore(&gmac_priv->mac_lock, flags);
    tasklet_disable(&gmac_priv->tx_free_tasklet);

    /* disable NAPI */
    napi_disable(&gmac_priv->napi);

    return 0;
}

void gmac_tx_timeout(struct net_device *net_dev, u32 txqueue)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(net_dev);

    gmac_priv->status.tx_errors++;
    netif_wake_queue(net_dev);

    return;
}

s32 gmac_set_mac_addr(struct net_device *net_dev, void *pstPtr)
{
    struct sockaddr *pstAddr = (struct sockaddr *)pstPtr;
    u32 ulMacAddrLow;
    u32 ulMacAddrHig;
    u8 MacClrFlag;

    /* 把MAC地址写入芯片内部 */
    ulMacAddrHig = ((u8)(pstAddr->sa_data[0]) << 8) | ((u8)(pstAddr->sa_data[1])); /* sa_data[0]: bit8~bit15 */
    ulMacAddrLow = ((u8)(pstAddr->sa_data[2]) << 24)   /* sa_data[2]: bit24~bit31 */
                   | ((u8)(pstAddr->sa_data[3]) << 16) /* sa_data[3]: bit16~bit23 */
                   | ((u8)(pstAddr->sa_data[4]) << 8)  /* sa_data[4]: bit8~bit15 */
                   | ((u8)(pstAddr->sa_data[5]));      /* sa_data[5]: bit0~bit7 */

    /* Get the MAC address clearance flag in the user-mode program. */
    MacClrFlag = (u8)pstAddr->sa_data[MAC_ADDR_SIZE];

    if ((!is_valid_ether_addr((u8 *)pstAddr->sa_data)) && (MacClrFlag != 0xcf)) {
        (void)dev_err(&(net_dev->dev), " Invalid ether addr\n");
        return -EADDRNOTAVAIL;
    }

    GMAC_REG_WRITE((net_dev->base_addr + GMAC_CSR_STATION_ADDR_LOW_2_OFFSET_ADDR), ulMacAddrLow);
    GMAC_REG_WRITE((net_dev->base_addr + GMAC_CSR_STATION_ADDR_HIGH_2_OFFSET_ADDR), ulMacAddrHig);
    GMAC_REG_WRITE((net_dev->base_addr + GMAC_CSR_FD_FC_ADDR_LOW_OFFSET_ADDR), ulMacAddrLow);
    GMAC_REG_WRITE((net_dev->base_addr + GMAC_CSR_FD_FC_ADDR_HIGH_OFFSET_ADDR), ulMacAddrHig);

    /* Write the MAC address into the net_device structure. */
    (void)memcpy_s(net_dev->dev_addr, net_dev->addr_len, pstAddr->sa_data, net_dev->addr_len);

    return GMAC_OK;
}

s32 gmac_ioctl_from_usr_space(struct net_device *net_dev, const struct ifreq *ifr)
{
    gmac_private_s *gmac_priv = (gmac_private_s *)netdev_priv(net_dev);
    ETH_DRV_LOOP_SET_S eth_loop_set;
    ETH_DRV_AUTO_NEGO_SET atuo_nego_set;
    ETH_DRV_SPEED_DUPLEX_SET speed_duplex_set;
    struct eth_drv_phy_info phy_info;
    struct eth_drv_rmii_config rmii_info;
    void __user *data;
    u32 eth_cmd = 0;

    data = ifr->ifr_data;
    if (copy_from_user(&eth_cmd, data, sizeof(eth_cmd))) {
        return -EFAULT;
    }

    switch (eth_cmd) {
        case ETH_DRV_LOOP_SET:
            if (copy_from_user(&eth_loop_set, data, sizeof(ETH_DRV_LOOP_SET_S))) {
                return -EFAULT;
            }

            return gmac_hw_debug_lb_test(net_dev, eth_loop_set.loop_mode);
        case ETH_DRV_PHY_REINIT:
            if (copy_from_user(&phy_info, data, sizeof(struct eth_drv_phy_info))) {
                return -EFAULT;
            }

            return gmac_phy_reinit(net_dev, phy_info.addr);
        case ETH_DRV_RMII_CLK_CONFIG:
            if (copy_from_user(&rmii_info, data, sizeof(struct eth_drv_rmii_config))) {
                return -EFAULT;
            }
            return gmac_hw_config_rmii_clk_info(net_dev, &rmii_info);
        case ETH_DRV_AUTONEGO_SET:
            if (copy_from_user(&atuo_nego_set, data, sizeof(atuo_nego_set))) {
                return -EFAULT;
            }
            return gmac_hw_set_autoneg(net_dev, &atuo_nego_set);

        case ETH_DRV_SPPED_DUPLEX_SET:
            if (copy_from_user(&speed_duplex_set, data, sizeof(speed_duplex_set))) {
                return -EFAULT;
            }
            return gmac_adjustlink(gmac_priv->id, speed_duplex_set.speed, speed_duplex_set.duplex, 1);
        default:
            return -EINVAL;
    }
}

s32 gmac_ioctl(struct net_device *net_dev, struct ifreq *ifr, s32 cmd)
{
    s32 ret = 0;

    switch (cmd) {
        case SIOCDEVDRVCMD:
            mdelay(1);
            ret = gmac_ioctl_from_usr_space(net_dev, ifr);
            break;

        default:
            return -EFAULT;
    }

    return ret;
}

const struct net_device_ops g_gmac_netdev_ops = {
    .ndo_open = gmac_open,
    .ndo_stop = gmac_stop,
    .ndo_start_xmit = gmac_eth_tx,
    .ndo_change_mtu = gmac_change_mtu,
    .ndo_validate_addr = eth_validate_addr,
    .ndo_tx_timeout = gmac_tx_timeout,
    .ndo_set_mac_address = gmac_set_mac_addr,
    .ndo_do_ioctl = gmac_ioctl,
    .ndo_set_features = gmac_set_features,
};

void gmac_set_netdev_ops(struct net_device *net_dev)
{
    net_dev->netdev_ops = &g_gmac_netdev_ops;
}
