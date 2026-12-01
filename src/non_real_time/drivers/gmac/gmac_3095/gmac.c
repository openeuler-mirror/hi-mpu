// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Gamc driver file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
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
#include "bdinfo.h"
#include "gmac_csr_addr_define.h"
#include "pcu_csr_addr_define.h"
#include "gmac_c_union_define.h"
#include "pcu_c_union_define.h"
#include "scene_mgmt_usr_api.h"
#include "comm_knl_api.h"
#include "com_phy.h"
#include "gmac_hw.h"
#include "eth_tx.h"
#include "eth_rx.h"
#include "ethtool.h"
#include "gmac_irq.h"
#include "gmac_timer.h"
#include "gmac.h"

/* ----------------------------------------------*
 * 全局变量                                     *
 *---------------------------------------------- */
static gmac_devs_s g_gmac_devices;
const gmac_devs_s *g_gmac_dev = NULL;
gmac_spec_s gmac_specs;

u32 g_rx_mode = 0;
module_param(g_rx_mode, uint, 0600);
MODULE_PARM_DESC(g_rx_mode, "g_rx_mode, 0:RX irq mode, 1:RX Timer mode");


bool gmac_is_sgmii_port(u32 id)
{
    return id >= ETH2 && id <= ETH5;
}

bool gmac_is_rmii_port(u32 id)
{
    return id <= ETH1;
}

bool gmac_is_host_port(u32 id)
{
    return id >= ETH4 && id <= ETH5;
}

u32 gmac_get_host_mac_id(u32 mac_id)
{
    return mac_id - HOST_GE_MAC_ID_OFFSET;
}

static s32 gmac_check_speed_available(u32 id, u32 speed)
{
    s32 ret = 0;

    if (gmac_is_rmii_port(id)) {
        if ((speed != MAC_100M_MII) && (speed != MAC_10M_MII)) {
            ret = -EINVAL;
        }
    } else if (gmac_is_sgmii_port(id)) {
        if ((speed != MAC_10M_SGMII) && (speed != MAC_100M_SGMII) && (speed != MAC_1000M_SGMII)) {
            ret = -EINVAL;
        }
    } else {
        ret = -EINVAL;
    }

    return ret;
}

s32 gmac_adjustlink(u32 id, u32 speed, u32 duplex, u32 link)
{
    struct net_device *net_dev = NULL;
    gmac_private_s *gmac_priv = NULL;
    unsigned long base_addr;
    s32 ret;

    if (duplex > GMAC_DUPLEX_FULL) {
        return -EINVAL;
    }

    if (gmac_check_speed_available(id, speed)) {
        LOG(LOG_ERROR, "speed(%u) is invalid!(eth%u)", speed, id);
        return -EINVAL;
    }

    net_dev = g_gmac_dev->mac_devs[id];
    base_addr = net_dev->base_addr;
    gmac_priv = (gmac_private_s *)netdev_priv(net_dev);

    ret = gmac_hw_set_port_mode(net_dev, speed, duplex);
    if (link && netif_running(net_dev)) {
        /* Configuring the enabled port */
        gmac_hw_rx_enable(base_addr, 1);
        gmac_hw_tx_enable(base_addr, 1);
    }

    return ret;
}

static s32 gmac_get_link(u32 gmac_id, u32 *link)
{
    gmac_private_s *gmac_priv = NULL;
    struct net_device *net_dev = NULL;

    net_dev = g_gmac_dev->mac_devs[gmac_id];
    gmac_priv = (gmac_private_s *)netdev_priv(net_dev);
    if ((gmac_priv->phy_handle == NULL) || (gmac_priv->phy_handle->link == NULL)) {
        return -EINVAL;
    }

    return gmac_priv->phy_handle->link(&gmac_priv->mdio, link);
}

static s32 gmac_get_phy_speed_duplex(u32 gmac_id, u32 *speed, u32 *duplex)
{
    gmac_private_s *gmac_priv = NULL;
    struct net_device *net_dev = NULL;

    net_dev = g_gmac_dev->mac_devs[gmac_id];
    gmac_priv = (gmac_private_s *)netdev_priv(net_dev);
    if ((gmac_priv->phy_handle == NULL) || (gmac_priv->phy_handle->get_speed_duplex == NULL)) {
        return -EINVAL;
    }

    return gmac_priv->phy_handle->get_speed_duplex(&gmac_priv->mdio, speed, duplex);
}

static s32 phy1512_detect_recover_fiber_link(struct net_device *net_dev, gmac_private_s *gmac_priv)
{
    u32 value;
    u32 fiber_Link;
    u32 count = 0;
    u_an_neg_state an_neg_state;

    while (count < FIBER_1512_REPAIR_MAX_TIMES) {
        if (gmac_priv->phy_handle->read(&gmac_priv->mdio, FIBER_1512_STATUS, FIBER_1512_PAGE, &fiber_Link) != 0) {
            return -EIO;
        }

        if ((fiber_Link & 0xffff) == 0xffff) {
            return -EIO;
        }

        GMAC_REG_READ((uintptr_t)(net_dev->base_addr + GMAC_CSR_AN_NEG_STATE_OFFSET_ADDR), an_neg_state.val);

        /* Determine if auto-recovery measures are enabled. */
        if ((an_neg_state.bits.an_done == 0) && ((fiber_Link & (1UL << BIT_SPECIFIC_FIBER_1512_LINK)) == 0)) {
            /* Power off the fiber module of the PHY. */
            gmac_priv->phy_handle->read(&gmac_priv->mdio, FIBER_1512_CONTROL, FIBER_1512_PAGE, &value);
            value |= (1UL << BIT_FIBER_1512_POWER_DOWN);
            gmac_priv->phy_handle->write(&gmac_priv->mdio, FIBER_1512_CONTROL, FIBER_1512_PAGE, value);

            udelay(100); /* delay 100us */

            /* Power on the fiber module of the PHY. */
            gmac_priv->phy_handle->read(&gmac_priv->mdio, FIBER_1512_CONTROL, FIBER_1512_PAGE, &value);
            value &= ~(1UL << BIT_FIBER_1512_POWER_DOWN);
            gmac_priv->phy_handle->write(&gmac_priv->mdio, FIBER_1512_CONTROL, FIBER_1512_PAGE, value);

            msleep(100); /* delay 100ms */

            count++;
        } else {
            break; /* Exit loop */
        }
    }

    if (count >= FIBER_1512_REPAIR_MAX_TIMES) {
        LOG(LOG_PRINT, "writing phy register to recovery failed, set bmc_reset flag!!");
    }

    return 0;
}


static s32 phy_detect_recovery_fiber_link(struct net_device *net_dev, gmac_private_s *gmac_priv)
{
    u32 phy_id;

    if ((gmac_priv->phy_handle == NULL) || (gmac_priv->phy_handle->read == NULL)
        || (gmac_priv->phy_handle->write == NULL)) {
        return -EINVAL;
    }

    gmac_priv->phy_handle->get_phy_id(&gmac_priv->mdio, &phy_id);
    if (phy_id != IDENTIFIER_MARVELL1512) {
        return 0;
    } else {
        return phy1512_detect_recover_fiber_link(net_dev, gmac_priv);
    }
}

static void gmac_restart_an_enable(struct net_device *net_dev)
{
    unsigned long base_addr = net_dev->base_addr;
    u_transmit_control tx_ctrl;

    /* Disable auto-negotiation. */
    GMAC_REG_READ(base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, tx_ctrl.val);
    tx_ctrl.bits.an_enable = 0;
    GMAC_REG_WRITE(base_addr + GMAC_CSR_TRANSMIT_CONTROL_OFFSET_ADDR, tx_ctrl.val);

    /* Enable auto-negotiation. */
    (void)gmac_hw_set_sgmii_an_enable(net_dev);
}

static void check_sgmii_neg_state(struct net_device *net_dev, u32 gmac_id, u32 phy_link)
{
    u_an_neg_state an_neg_state;

    if (gmac_is_sgmii_port(gmac_id)) {
        GMAC_REG_READ((uintptr_t)(net_dev->base_addr + GMAC_CSR_AN_NEG_STATE_OFFSET_ADDR), an_neg_state.val);
        if (an_neg_state.bits.an_done == 0) {
            LOG(LOG_INFO, "Warning: SGMII auto neg failed");
            gmac_restart_an_enable(net_dev);
        }

        if ((phy_link == PHY_LINK_UP) && (an_neg_state.bits.np_link_ok == 0)) {
            LOG(LOG_INFO, "PHY link failed");
        }
    }

    return;
}

s32 gmac_link_handle(u32 id)
{
    s32 ret;
    u32 link = 0;
    u32 speed = 0;
    u32 duplex = 0;
    gmac_private_s *gmac_priv = NULL;
    struct net_device *net_dev = NULL;

    if (g_gmac_dev->mac_devs[id] == NULL) {
        return 0;
    }
    net_dev = g_gmac_dev->mac_devs[id];
    gmac_priv = (gmac_private_s *)netdev_priv(net_dev);

    ret = gmac_get_link(id, &link);
    if (ret) {
        return ret;
    }

    ret = gmac_get_phy_speed_duplex(id, &speed, &duplex);
    if (ret) {
        return ret;
    }

    if (gmac_priv->oldlink != link) {
        if (link) {
            (void)gmac_adjustlink(id, speed, duplex, link);
            netif_carrier_on(net_dev);
            gmac_priv->update_jiffies = get_jiffies_64();
            LOG(LOG_PRINT, "%s link up! speed %u, duplex %u", net_dev->name, speed, duplex);
        } else {
            netif_carrier_off(net_dev);
            LOG(LOG_PRINT, "%s link down! speed %u, duplex %u", net_dev->name, speed, duplex);
        }
    }

    if (link) {
        if ((gmac_priv->oldspeed != speed) || (gmac_priv->oldduplex != duplex)) {
            (void)gmac_adjustlink(id, speed, duplex, link);
        }

        (void)phy_detect_recovery_fiber_link(net_dev, gmac_priv);
        check_sgmii_neg_state(net_dev, id, link);
    }

    gmac_priv->oldlink = link;
    gmac_priv->oldspeed = speed;
    gmac_priv->oldduplex = duplex;

    return 0;
}

void gmac_update_txrx_stats(u32 gmac_id)
{
    struct net_device *net_dev = NULL;
    gmac_private_s *gmac_priv = NULL;
    u64 cur_jiffies;

    net_dev = g_gmac_dev->mac_devs[gmac_id];
    if (net_dev == NULL) {
        return;
    }

    gmac_priv = (gmac_private_s *)netdev_priv(net_dev);

    cur_jiffies = get_jiffies_64();
    /* Hardware statistics frame information is read every 18 seconds. */
    if (gmac_priv->oldlink && time_after64(cur_jiffies, gmac_priv->update_jiffies + HZ * 18)) {
        gmac_ethtool_get_estats(gmac_priv);
        gmac_priv->update_jiffies = get_jiffies_64();
    }

    return;
}


static s32 gmac_reset_chip(struct net_device *net_dev, u32 mac_num)
{
    gmac_hw_clock_enable(mac_num);
    gmac_hw_rx_enable(net_dev->base_addr, DISABLE);
    gmac_hw_tx_enable(net_dev->base_addr, ENABLE);

    /* 关闭bmu */
    (void)gmac_hw_set_bmu_close(net_dev);

    mdelay(GMAC_WAIT_HW_TIME);

    /* gmac ptp解复位 */
    gmac_hw_ptp_reset(net_dev->base_addr);

    /* 硬件做复位操作 */
    (void)gmac_hw_reset(net_dev->base_addr, mac_num);

    return GMAC_OK;
}

static void gmac_chip_init_default_mac_set(const struct net_device *dev, s32 index)
{
    dev->dev_addr[0] = 0x08;        /* mac addr[0] is 0x08 */
    dev->dev_addr[1] = (u8)index;   /* mac addr[1] changes widh index */
    dev->dev_addr[2] = 0x08;        /* mac addr[2] is 0x08 */
    dev->dev_addr[3] = 0x08;        /* mac addr[3] is 0x08 */
    dev->dev_addr[4] = 0x08;        /* mac addr[4] is 0x08 */
    dev->dev_addr[5] = 0x08;        /* mac addr[5] is 0x08 */

    return;
}

static void gmac_chip_init_mac_config(const struct net_device *dev)
{
    u32 mac_addr_low;
    u32 mac_addr_high;
    unsigned long base_addr = dev->base_addr;

    mac_addr_high = (dev->dev_addr[0] << 8) | (dev->dev_addr[1]); /* dev_addr[0]: bit8~bit15 */
    mac_addr_low = ((u32)(dev->dev_addr[2]) << 24)   /* dev_addr[2]: bit24~bit31 */
                   | ((u32)(dev->dev_addr[3]) << 16) /* dev_addr[3]: bit16~bit23 */
                   | ((u32)(dev->dev_addr[4]) << 8)  /* dev_addr[4]: bit8~bit15 */
                   | ((u32)(dev->dev_addr[5]));      /* dev_addr[5]: bit0~bit7 */

    GMAC_REG_WRITE((uintptr_t)(base_addr + GMAC_CSR_STATION_ADDR_LOW_2_OFFSET_ADDR), mac_addr_low);
    GMAC_REG_WRITE((uintptr_t)(base_addr + GMAC_CSR_STATION_ADDR_HIGH_2_OFFSET_ADDR), mac_addr_high);
    GMAC_REG_WRITE((uintptr_t)(base_addr + GMAC_CSR_FD_FC_ADDR_LOW_OFFSET_ADDR), mac_addr_low);
    GMAC_REG_WRITE((uintptr_t)(base_addr + GMAC_CSR_FD_FC_ADDR_HIGH_OFFSET_ADDR), mac_addr_high);

    return;
}

static s32 gmac_chip_init_pkt_store_format(unsigned long base_addr, unsigned int id)
{
    GMAC_PKT_STORE_CTRL_CFG_S pkt_store_ctrl;

    /*
     * Initialize the packet storage format parameters and buffer obtaining mode in the buff
     * based on the port number.(PCU_CSR_RX_CTRL_OFFSET_ADDR)
     */
    pkt_store_ctrl.cf_buf_1st_skip1 = GMAC_RX_SKIP1;
    pkt_store_ctrl.cf_buf_n1st_skip = 0;
    pkt_store_ctrl.cf_cache_line = 0;
    pkt_store_ctrl.cf_rxbuf_1st_skip_size2 = GMAC_RX_SKIP2;
    pkt_store_ctrl.cf_rx_align_num = NET_IP_ALIGN;

    return gmac_hw_set_pkt_store_format(base_addr, &pkt_store_ctrl, id);
}

static s32 gmac_chip_init_input_parse_mode(unsigned long base_addr)
{
    GMAC_RX_PKT_MODE_CFG_S rx_pkt_mode;

    /* Set the packet input mode and parsing mode. */
    rx_pkt_mode.cf_instr_head_mode = 0;
    rx_pkt_mode.cf_skip_len = 0;
    rx_pkt_mode.cf_parse_mode = 1;
    rx_pkt_mode.mac_skip_len = 0;

    return gmac_hw_set_pkt_input_parse_mode(base_addr, &rx_pkt_mode);
}

static s32 gmac_chip_init1(const struct net_device *dev, s32 index)
{
    unsigned long base_addr = dev->base_addr;
    s32 ret;

    /* Set MAC addr */
    gmac_chip_init_default_mac_set(dev, index);

    gmac_chip_init_mac_config(dev);

    gmac_hw_txrx_fifo_thrsld_init(base_addr);
    gmac_hw_tx_flow_ctrl_config(base_addr);

    ret = gmac_chip_init_pkt_store_format(base_addr, index);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_pkt_store_format fail");
        return ret;
    }

    ret = gmac_chip_init_input_parse_mode(base_addr);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_pkt_input_parse_mode fail");
        return ret;
    }

    /* Set cf_endian to 3, control word to big endian, and data to big endian. */
    gmac_hw_set_bus_ctrl(base_addr, 3);

    ret = gmac_hw_set_rx_max_frame_len(base_addr, DEFUALT_MAX_FRAEM_LEN);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_rx_max_frame_len fail");
        return ret;
    }

    ret = gmac_hw_set_max_frame_len(base_addr, DEFUALT_MAX_FRAEM_LEN);
    if (ret) {
        LOG(LOG_ERROR, "GMAC MaxFrameLenSet fail");
        return ret;
    }

    /* Set the minimum frame length to 31. */
    ret = gmac_hw_set_short_frame_len(base_addr, 31);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_short_frame_len fail");
        return ret;
    }

    return 0;
}

static s32 gmac_chip_init2(const struct net_device *dev, gmac_private_s *gmac_priv, s32 index)
{
    unsigned long base_addr = dev->base_addr;
    s32 ret;

    ret = gmac_hw_set_tx_add_crc(base_addr, 1);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_tx_add_crc fail");
        return ret;
    }

    ret = gmac_hw_set_rx_strip_crc(base_addr, 1);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_rx_strip_crc fail");
        return ret;
    }

    ret = gmac_hw_set_rx_strip_pad(base_addr, 1);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_rx_strip_pad fail");
        return ret;
    }

    ret = gmac_hw_set_rx_short_frame_recv(base_addr, 1);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_rx_short_frame_recv fail");
        return ret;
    }

    ret = gmac_hw_set_port_mode_all(dev, gmac_priv, index);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hw_set_port_mode_all failed");
        return ret;
    }

    /* Configure the address extension function to map the 32-bit address to the 34-bit address. */
    ret = gmac_hw_haddr_extern_config(index);
    if (ret) {
        LOG(LOG_ERROR, "gmac%d addr extern config failed!", index);
        return ret;
    }

    return 0;
}

static s32 gmac_chip_init(const struct net_device *dev, gmac_private_s *gmac_priv, s32 index)
{
    s32 ret;

    ret = gmac_chip_init1(dev, index);
    if (ret) {
        LOG(LOG_ERROR, "gmac_chip_init1 fail");
        return ret;
    }

    ret = gmac_chip_init2(dev, gmac_priv, index);
    if (ret) {
        LOG(LOG_ERROR, "gmac_chip_init2 fail");
        return ret;
    }

    return 0;
}

static s32 gmac_device_init(struct platform_device *platform_dev, struct net_device **net_dev)
{
    struct net_device *net_dev_temp = NULL;

    net_dev_temp = alloc_netdev(sizeof(gmac_private_s), "eth%d", NET_NAME_UNKNOWN, ether_setup);
    if (net_dev_temp == NULL) {
        LOG(LOG_ERROR, "alloc_netdev failed");
        return -ENOMEM;
    }

    SET_NETDEV_DEV(net_dev_temp, &platform_dev->dev);

    /* The GMAC-specific entries in the device structure. */
    gmac_set_netdev_ops(net_dev_temp);

    gmac_set_ethtool_ops(net_dev_temp);

    net_dev_temp->watchdog_timeo = TX_TIMEOUT;

    net_dev_temp->max_mtu = MAX_MTU_SIZE;

    LOG(LOG_INFO, "Enable GMAC TX checksum offload");
    net_dev_temp->features |= (NETIF_F_IP_CSUM | NETIF_F_IPV6_CSUM | NETIF_F_RXCSUM);

    net_dev_temp->hw_features |= (NETIF_F_IP_CSUM | NETIF_F_IPV6_CSUM | NETIF_F_RXCSUM);

    *net_dev = net_dev_temp;

    return 0;
}

static s32 gmac_priv_init(struct net_device *net_dev, gmac_private_s **gmac_priv, u32 mac_num)
{
    gmac_private_s *gmac_priv_temp = NULL;

    gmac_priv_temp = (gmac_private_s *)netdev_priv(net_dev);
    (void)memset_s(gmac_priv_temp, sizeof(gmac_private_s), 0, sizeof(gmac_private_s));

    gmac_priv_temp->gmac_loop_cnt = 0;

    gmac_priv_temp->id = mac_num;
    gmac_priv_temp->opened = 0;

    spin_lock_init(&gmac_priv_temp->lock);

    /* Set to enable for the first time. */
    gmac_priv_temp->oldautoneg = AUTONEG_ENABLE;
    *gmac_priv = gmac_priv_temp;

    return 0;
}

static s32 gmac_baseaddr_init(struct platform_device *platform_dev, struct net_device *net_dev, u32 mac_num)
{
    struct device_node *node = platform_dev->dev.of_node;
    struct resource *regs;

    regs = platform_get_resource(platform_dev, IORESOURCE_MEM, mac_num);
    if (regs == NULL) {
        return -EINVAL;
    }
    net_dev->mem_start = regs->start;

    net_dev->base_addr = (unsigned long)(uintptr_t)of_iomap(node, mac_num);
    if (net_dev->base_addr == 0) {
        LOG(LOG_ERROR, "gmac(%u) ioremap failed", mac_num);
        return -EIO;
    }

    return 0;
}

static s32 gmac_txrx_init(struct net_device *net_dev, gmac_private_s *gmac_priv, u32 mac_num)
{
    s32 ret;

    ret = gmac_tx_init_ring(net_dev);
    if (ret) {
        LOG(LOG_ERROR, "gmac(%u) tx ring init failed(%d)!", mac_num, ret);
        return ret;
    }

    ret = gmac_rx_init_ring(net_dev);
    if (ret) {
        gmac_tx_free_ring(net_dev);
        LOG(LOG_ERROR, "gmac(%u) rx ring init failed(%d)!", mac_num, ret);
        return ret;
    }

    ret = gmac_rx_fill_all_buff(net_dev);
    if (ret) {
        gmac_rx_free_all_buff(net_dev);
        gmac_tx_free_ring(net_dev);
        return ret;
    }

    spin_lock_init(&gmac_priv->mac_lock);

    if (g_rx_mode && (gmac_is_sgmii_port(mac_num))) {
        netif_napi_add(net_dev, &gmac_priv->napi, gmac_eth_rx, 128); /* config budget 128 */
    } else {
        netif_napi_add(net_dev, &gmac_priv->napi, gmac_eth_rx, 64); /* config budget 64 */
    }

    tasklet_init(&gmac_priv->tx_free_tasklet, gmac_tx_free_bd, (unsigned long)(uintptr_t)net_dev);
    tasklet_disable(&gmac_priv->tx_free_tasklet);

    return 0;
}

static s32 gmac_hardware_init(struct platform_device *platform_dev, struct net_device *net_dev,
                              gmac_private_s *gmac_priv, u32 mac_num)
{
    s32 ret;

    ret = gmac_reset_chip(net_dev, mac_num);
    if (ret) {
        LOG(LOG_ERROR, "gmac_reset_chip failed");
        return ret;
    }

    ret = gmac_phy_init(platform_dev, gmac_priv, mac_num);
    if (ret) {
        LOG(LOG_INFO, "gmac_phy_init(%u) failed", mac_num);
        gmac_priv->phy_handle = NULL;
    }

    /* gmac初始化 */
    ret = gmac_chip_init(net_dev, gmac_priv, mac_num);
    if (ret) {
        LOG(LOG_ERROR, "gmac_chip_init failed");
        return ret;
    }

    ret = gmac_txrx_init(net_dev, gmac_priv, mac_num);
    if (ret) {
        LOG(LOG_ERROR, "gmac_txrx_init failed");
        return ret;
    }

    return GMAC_OK;
}

static s32 gmac_device_setup(struct platform_device *platform_dev, struct net_device **net_dev, \
    gmac_private_s **gmac_priv, u32 mac_num)
{
    s32 ret;

    ret = gmac_device_init(platform_dev, net_dev);
    if (ret) {
        LOG(LOG_ERROR, "gmac_device_init failed");
        return ret;
    }

    ret = gmac_priv_init(*net_dev, gmac_priv, mac_num);
    if (ret) {
        LOG(LOG_ERROR, "gmac_priv_init failed");
        return ret;
    }

    ret = gmac_baseaddr_init(platform_dev, *net_dev, mac_num);
    if (ret) {
        LOG(LOG_ERROR, "gmac_baseaddr_init failed");
        return ret;
    }

    ret = gmac_hardware_init(platform_dev, *net_dev, *gmac_priv, mac_num);
    if (ret) {
        LOG(LOG_ERROR, "gmac_hardware_init failed");
        return ret;
    }

    ret = gmac_irq_init(platform_dev, *net_dev, mac_num);
    if (!ret) {
        if (!gmac_is_rmii_port(mac_num)) {
            ret = gmac_irq_init1(platform_dev, *net_dev, mac_num);
        }
    } else {
        LOG(LOG_ERROR, "gmac_irq_init failed");
        return ret;
    }

    return 0;
}

static void gmac_cleanup(struct platform_device *platform_dev, struct net_device *net_dev, \
    gmac_private_s *gmac_priv, u32 mac_num)
{
    if (net_dev) {
        unregister_netdev(net_dev);
        gmac_free_irq(platform_dev, mac_num);
        netif_napi_del(&gmac_priv->napi);
        gmac_rx_free_dma_addr(net_dev);
        gmac_rx_free_all_buff(net_dev);
        gmac_tx_free_ring(net_dev);

        if (net_dev->base_addr != 0) {
            iounmap((void __iomem *)(uintptr_t)net_dev->base_addr);
        }

        free_netdev(net_dev);
    }
}

static s32 gmac_init(struct platform_device *platform_dev, gmac_devs_s *net_devs, u32 mac_num)
{
    s32 ret;
    struct net_device *net_dev = NULL;
    gmac_private_s *gmac_priv = NULL;

    ret = gmac_device_setup(platform_dev, &net_dev, &gmac_priv, mac_num);
    if (ret) {
        gmac_cleanup(platform_dev, net_dev, gmac_priv, mac_num);
        return ret;
    }

    net_devs->mac_devs[mac_num] = net_dev;

    ret = register_netdev(net_dev);
    if (ret) {
        LOG(LOG_ERROR, "register_netdev failed");
        gmac_cleanup(platform_dev, net_dev, gmac_priv, mac_num);
        net_devs->mac_devs[mac_num] = NULL;
        return ret;
    }

    return 0;
}

static void gmac_uninit(struct platform_device *platform_dev, gmac_devs_s *net_devs, u32 mac_num)
{
    u32 index;
    struct sk_buff *skb_buff = NULL;
    struct net_device *net_dev = NULL;
    gmac_private_s *gmac_priv = NULL;
    struct sk_buff **rx_bd_ring = NULL;

    net_dev = net_devs->mac_devs[mac_num];
    if (net_dev == NULL) {
        return;
    }

    unregister_netdev(net_dev);

    gmac_free_irq(platform_dev, mac_num);

    gmac_priv = (gmac_private_s *)netdev_priv(net_dev);
    netif_napi_del(&gmac_priv->napi);

    gmac_rx_free_dma_addr(net_dev);

    /* 释放rx ring申请的skb */
    rx_bd_ring = gmac_priv->rx_bd_ring;
    for (index = 0; index < GMAC_RX_BD_RING_SIZE; index++) {
        if (rx_bd_ring[index] != NULL) {
            skb_buff = rx_bd_ring[index];
            dev_kfree_skb_any(skb_buff);
            rx_bd_ring[index] = NULL;
        }
    }

    tasklet_kill(&gmac_priv->tx_free_tasklet);

    gmac_tx_free_all_bd_force(net_dev, gmac_priv);
    gmac_tx_free_ring(net_dev);

    iounmap((void __iomem *)(uintptr_t)net_dev->base_addr);

    free_netdev(net_dev);
}

s32 gmac_phy_reinit(struct net_device *dev, u32 addr)
{
    gmac_private_s *priv = (gmac_private_s *)netdev_priv(dev);
    gmac_phy_info_s *info = NULL;
    u32 orig_addr;
    s32 ret;

    orig_addr = priv->mdio.phy_addr;
    priv->mdio.phy_addr = addr;
    info = gmac_get_phy_info(&priv->mdio);
    if (!info) {
        LOG(LOG_ERROR, "mac(%u) get phy info failed", priv->id);
        priv->mdio.phy_addr = orig_addr;
        return -EIO;
    }

    priv->phy_handle = info->driver;
    if (priv->phy_handle->init) {
        ret = priv->phy_handle->init(&priv->mdio);
        if (ret) {
            LOG(LOG_ERROR, "mac(%u) reinit phy failed!", priv->id);
            priv->mdio.phy_addr = orig_addr;
            return ret;
        }
    }

    return 0;
}

static void gmac_init_specs(void)
{
    gmac_specs.min_rmii_mac_id = ETH0;
    gmac_specs.max_rmii_mac_id = ETH1;
    gmac_specs.min_sgmii_mac_id = ETH2;
    if (scene_mgmt_is_ic_scenario()) {
        gmac_specs.max_gmac_number = MAX_GMAC_NUM_IC;
        gmac_specs.max_sgmii_mac_id = ETH5;
    } else {
        gmac_specs.max_gmac_number = MAX_GMAC_NUM_GENERAL;
        gmac_specs.max_sgmii_mac_id = ETH3;
    }
    return;
}

static s32 gmac_probe(struct platform_device *platform_dev)
{
    s32 ret;
    u32 mac_id;
    gmac_devs_s *net_devs = NULL;

    phy_lock_init_mar1512();

    gmac_init_specs();

    (void)memset_s(&g_gmac_devices, sizeof(gmac_devs_s), 0, sizeof(gmac_devs_s));
    g_gmac_dev = &g_gmac_devices;
    net_devs = &g_gmac_devices;

    /* Allocate addresses below 32 bits for DMA. */
    if (bdinfo_get_ddr_size_index() == DDR_8G_SIZE) {
        ret = dma_set_mask_and_coherent(&(platform_dev->dev), DMA_BIT_MASK(GMAC_DMA_32BIT));
    } else {
        ret = dma_set_mask_and_coherent(&(platform_dev->dev), DMA_BIT_MASK(GMAC_DMA_33BIT));
    }

    if (ret) {
        LOG(LOG_ERROR, "dma_set_mask_and_coherent failed(%d)!", ret);
    }

    for (mac_id = 0; mac_id < gmac_specs.max_gmac_number; mac_id++) {
        ret = gmac_init(platform_dev, net_devs, mac_id);
        if (ret) {
            LOG(LOG_EMERG, "gmac%u init failed(%d)!", mac_id, ret);
            continue;
        }
    }

    platform_set_drvdata(platform_dev, net_devs);

    ret = gmac_delaywork_init();
    if (ret) {
        LOG(LOG_ERROR, "gmac delaywork init failed(%d)!", ret);
    }

    if (g_rx_mode) {
        gmac_rx_timer_init();
    }

    LOG(LOG_PRINT, "gmac init ok!");

    return 0;
}

static s32 gmac_remove(struct platform_device *platform_dev)
{
    u32 mac_num;
    gmac_devs_s *pst_devs = (gmac_devs_s *)platform_get_drvdata(platform_dev);

    gmac_delaywork_remove();

    if (g_rx_mode) {
        gmac_rx_timer_close();
    }

    for (mac_num = 0; mac_num < gmac_specs.max_gmac_number; mac_num++) {
        gmac_uninit(platform_dev, pst_devs, mac_num);
    }

    platform_set_drvdata(platform_dev, NULL);
    g_gmac_dev = NULL;

    return 0;
}

static const struct of_device_id g_gmac_of_match[] = {
    { .compatible = "hisilicon, hisi-gmac" },
    {},
};

struct platform_driver g_gmac_platform_driver = {
    .driver = {
        .name = GMAC_DEV_NAME,
        .of_match_table = g_gmac_of_match,
        .owner = THIS_MODULE,
    },

    .probe = gmac_probe,
    .remove = gmac_remove,
};

module_platform_driver(g_gmac_platform_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Hisi gmac driver");
