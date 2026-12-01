// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */


#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include "comm_knl_api.h"
#include "usr_data.h"
#include "gmac.h"
#include "com_phy.h"

struct gmac_phy_info g_hi_gmac_phy_info_table[] = {
    /*
     * The YT PHY must be placed in the front，which can prevent the YT ext0 register
     * being incorrectly modified due to page 0 switching during PHY ID detection.
     */
    {
        "YT8521",
        IDENTIFIER_YT8521,
        &g_phy_yt8521_ops,
    },

    {
        "YT8512",
        IDENTIFIER_YT8512,
        &g_phy_yt8512_ops,
    },

    {
        "RTL8201",
        IDENTIFIER_RELTEK8201,
        &g_phy_8201_ops,
    },

    {
        "MAR1512",
        IDENTIFIER_MARVELL1512,
        &g_phy_1512_ops,
    },

    {
        "RTL8211",
        IDENTIFIER_RELTEK8211,
        &g_phy_8211_ops,
    },

};

struct gmac_phy_info *gmac_get_phy_info(gmac_mdio *mdio)
{
    u32 i = 0;
    struct gmac_phy_info *info = NULL;
    u32 count = sizeof(g_hi_gmac_phy_info_table) / sizeof(gmac_phy_info_s);
    u32 phy_id = 0;

    while (count--) {
        info = &g_hi_gmac_phy_info_table[i];
        if ((info->driver != NULL) && (info->driver->get_phy_id != NULL)) {
            info->driver->get_phy_id(mdio, &phy_id);
            if (phy_id == info->phy_id) {
                return info;
            }
        }
        i++;
    }

    LOG(LOG_ERROR, "failed to get phy_info");

    return NULL;
}

#define GMAC_DTS_PHY_ADDR   0xFE
#define GMAC_UNUSE_PHY_ADDR 0xFF
#define DTS_VALUE_BITS_LEN  8

static u8 gmac_get_phy_addr(u32 mac_num)
{
    u32 phys_addr = 0xFE;
    u8 phy_addr = 0;
    int ret;

    if (gmac_is_host_port(mac_num)) {
        return GMAC_DTS_PHY_ADDR;
    }

    ret = usr_data_read(GMAC_PHYS_ADDR, &phys_addr);
    if (ret) {
        LOG(LOG_ERROR, "failed to read env param phys_addr");
        return GMAC_DTS_PHY_ADDR;
    }

    phy_addr = (phys_addr >> (mac_num * DTS_VALUE_BITS_LEN)) & 0xff;
    if (phy_addr != GMAC_UNUSE_PHY_ADDR && phy_addr > GMAC_PHY_MAX_ADDR) {
        return GMAC_DTS_PHY_ADDR;
    }

    return phy_addr;
}

static s32 gmac_get_dts_phy_addr(struct platform_device *pdev, u32 mac_num, u32 *phy_addr)
{
    const char *phy_addr_prop_name = "phy_addr";
    struct device_node *np = pdev->dev.of_node;

    if (gmac_is_host_port(mac_num)) {
        phy_addr_prop_name = "host_phy_addr";
    }

    if (of_property_read_u32(np, phy_addr_prop_name, phy_addr)) {
        LOG(LOG_ERROR, "cannot get phy_addr from dts");
        return -ENODEV;
    }

    if (gmac_is_host_port(mac_num)) {
        *phy_addr = (*phy_addr >> (gmac_get_host_mac_id(mac_num) * DTS_VALUE_BITS_LEN));
    } else {
        *phy_addr = (*phy_addr >> (mac_num * DTS_VALUE_BITS_LEN));
    }

    return 0;
}

static s32 gmac_get_phy_spec(struct platform_device *pdev, gmac_private_s *gmac_priv, u32 mac_num)
{
    struct device_node *np = pdev->dev.of_node;
    u32 phy_addr = 0;
    u32 mdio_id = 0;
    u32 addr = 0;
    s32 ret = 0;

    if (gmac_is_host_port(mac_num)) {
        if (of_property_read_u32(np, "host_mdio_id", &mdio_id)) {
            LOG(LOG_ERROR, "cannot get mdio_id of host ge from dts");
            return -ENODEV;
        }
        mdio_id = (mdio_id >> (gmac_get_host_mac_id(mac_num) * DTS_VALUE_BITS_LEN)) & 0xff;
    }

    phy_addr = gmac_get_phy_addr(mac_num);
    if (phy_addr == GMAC_DTS_PHY_ADDR) {
        ret = gmac_get_dts_phy_addr(pdev, mac_num, &phy_addr);
        if (ret) {
            return ret;
        }
    }

    /* 对应的mac判断是否有使用phy */
    if ((phy_addr & 0xff) != GMAC_UNUSE_PHY_ADDR) {
        addr = (phy_addr & GMAC_PHY_MAX_ADDR);
        gmac_priv->is_nophy_scene = 0;
    } else {
        LOG(LOG_PRINT, "mac(%u) not used phy.", mac_num);
        gmac_priv->is_nophy_scene = 1;
        return -EINVAL;
    }

    gmac_priv->mdio.phy_addr = addr;
    gmac_priv->mdio.mdio_id = mdio_id;

    LOG(LOG_PRINT, "mac(%u)'s mdio id: %u, phy_addr is %u.", mac_num, mdio_id, addr);
    return 0;
}

s32 gmac_phy_init(struct platform_device *pdev, gmac_private_s *gmac_priv, u32 mac_num)
{
    s32 ret = 0;
    gmac_phy_info_s *info = NULL;

    if (gmac_priv == NULL) {
        return -EINVAL;
    }

    ret = gmac_get_phy_spec(pdev, gmac_priv, mac_num);
    if (ret) {
        return ret;
    }

    info = gmac_get_phy_info(&gmac_priv->mdio);
    if (info) {
        gmac_priv->phy_handle = info->driver;
    } else {
        return -EINVAL;
    }

    if (gmac_priv->phy_handle->init) {
        ret = gmac_priv->phy_handle->init(&gmac_priv->mdio);
        if (ret) {
            LOG(LOG_ERROR, "mac(%u) init phy failed(%d)!", mac_num, ret);
        }
    }

    return ret;
}
