// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * PHY module of the Reltek series
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */


#include <linux/semaphore.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include "comm_knl_api.h"
#include "com_phy.h"

static s32 phy_rtl82xx_write(gmac_mdio *mdio, u32 reg_num, u32 page, u32 value)
{
    s32 ret;

    if (mdio->phy_addr > GMAC_PHY_MAX_ADDR) {
        LOG(LOG_ERROR, "phy_addr(0x%x) is error!", mdio->phy_addr);
        return -EINVAL;
    }

    /* 先切页，再向 reg_num 写入 */
    ret = com_phy_realtek_write_page(mdio, SGMII_RTL_PAGE_REG, page & 0xFFFF, reg_num & 0x1F, value);
    if (ret) {
        LOG(LOG_ERROR, "phy_realtek_write_page failed (phy_addr: 0x%x, page: 0x%x, reg: 0x%x, value: 0x%x)",
            mdio->phy_addr, page, reg_num, value);
    }

    return ret;
}

static s32 phy_rtl82xx_read(gmac_mdio *mdio, u32 reg_num, u32 page, u32 *reg_value)
{
    s32 ret = 0;

    if (mdio->phy_addr > GMAC_PHY_MAX_ADDR) {
        LOG(LOG_ERROR, "phy_addr(0x%x) is error!", mdio->phy_addr);
        return -EINVAL;
    }

    /* 先切页，再从 reg_num 读取 */
    ret = com_phy_realtek_read_page(mdio, SGMII_RTL_PAGE_REG, page & 0xFFFF, reg_num & 0x1F, reg_value);
    if (ret) {
        LOG(LOG_ERROR, "phy_realtek_read_page failed (phy_addr: 0x%x, page: 0x%x, reg: 0x%x)",
            mdio->phy_addr, page, reg_num);
    }

    return ret;
}

void phy_8211_disable_broadcast(gmac_mdio *mdio)
{
    u32 value = 0;
    s32 ret;

    ret = phy_rtl82xx_read(mdio, 0x18, PHY_REG_PAGE(0xa43), &value);
    if (ret) {
        return;
    }
    value &= (~ENABLE_BROADCAST_FUN);
    ret = phy_rtl82xx_write(mdio, 0x18, PHY_REG_PAGE(0xa43), value);
    if (ret) {
        return;
    }

    return;
}

static s32 phy_rtl8211_bypass_mode(gmac_mdio *mdio)
{
    u32 reg_value = 0;
    s32 ret;

    /* write phy reg: page 0xa43, offset 0x1b */
    ret = phy_rtl82xx_write(mdio, PHY_REG_NUM(0x1b), PHY_REG_PAGE(0xa43), BYPASS_MODE_STEP_VALUE);
    if (ret) {
        return ret;
    }

    /* read phy reg: page 0xa43, offset 0x1c */
    ret = phy_rtl82xx_read(mdio, PHY_REG_NUM(0x1c), PHY_REG_PAGE(0xa43), &reg_value);
    if (ret) {
        return ret;
    }

    reg_value |= BIT(1); /* need left shift 1 bit */

    /* write phy reg: page 0xa43, offset 0x1b */
    ret = phy_rtl82xx_write(mdio, PHY_REG_NUM(0x1b), PHY_REG_PAGE(0xa43), BYPASS_MODE_STEP_VALUE);
    if (ret) {
        return ret;
    }

    /* write phy reg: page 0xa43, offset 0x1c */
    ret = phy_rtl82xx_write(mdio, PHY_REG_NUM(0x1c), PHY_REG_PAGE(0xa43), reg_value);
    if (ret) {
        return ret;
    }

    return 0;
}

static s32 phy_rtl8211_led_on(gmac_mdio *mdio)
{
    s32 ret;
    u32 reg_value = 0;

    ret = phy_rtl82xx_write(mdio, PHY_REG_NUM(0x11), PHY_REG_PAGE(0xd04), 0x0);
    if (ret) {
        return ret;
    }

    ret = phy_rtl82xx_write(mdio, PHY_REG_NUM(0x10), PHY_REG_PAGE(0xd04), RTL8211_LEDON_VALUE);
    if (ret) {
        LOG(LOG_ERROR, "RTL8211 write reg error!\n");
        return ret;
    }

    ret = phy_rtl82xx_read(mdio, PHY_REG_NUM(0x10), PHY_REG_PAGE(0xd04), &reg_value);
    if (ret) {
        LOG(LOG_ERROR, "RTL8211 read reg error!\n");
        return ret;
    }

    LOG(LOG_ERROR, "RTL8211 read phy led value = 0x%x!\n", reg_value);

    return 0;
}

static s32 phy_8211_init(gmac_mdio *mdio)
{
    u32 value = 0;
    s32 ret;

    ret = phy_rtl8211_bypass_mode(mdio);
    if (ret) {
        return ret;
    }

    ret = phy_rtl82xx_write(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), PHY_RESET);
    if (ret) {
        return ret;
    }
    mdelay(2); /* Wait 2 ms after the PHY is reset. */

    phy_8211_disable_broadcast(mdio);

    ret = phy_rtl82xx_read(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), &value);
    if (ret) {
        return ret;
    }
    value |= AUTO_NEGOTIATION_ENABLE;
    ret = phy_rtl82xx_write(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), value);
    if (ret) {
        return ret;
    }

    ret = phy_rtl8211_led_on(mdio);
    if (ret) {
        return ret;
    }

    return 0;
}

static s32 phy_8211_link(gmac_mdio *mdio, u32 *status)
{
    s32 ret;
    u32 value = 0;

    ret = phy_rtl82xx_read(mdio, 0x1A, PHY_REG_PAGE(0xa43), &value);
    if (ret) {
        return -EIO;
    }

    if ((value & 0xffff) == 0xffff) {
        return -EIO;
    }

    *status = (value & MASK_STATUS_LINK) == MASK_STATUS_LINK ? PHY_LINK_UP : PHY_LINK_DOWN;

    return 0;
}

static s32 phy_8211_get_speed_duplex(gmac_mdio *mdio, u32 *speed, u32 *duplex)
{
    s32 ret;
    u32 value = 0;

    ret = phy_rtl82xx_read(mdio, 0x1a, PHY_REG_PAGE(0xa43), &value);
    if (ret) {
        return -EIO;
    }

    if ((value & 0xffff) == 0xffff) {
        return -EIO;
    }

    *duplex = (value & MASK_8211_DUPLEX) ? GMAC_DUPLEX_FULL : GMAC_DUPLEX_HALF;

    /* bit5~bit4 indicate the speed */
    value = (value >> 4) & 0x3;

    /* translate the speed to enum value */
    switch (value) {
        case 0: /* 0 means 10M, ref nManager */
            *speed = MAC_10M_SGMII;
            break;
        case 1: /* 1 means 100M, ref nManager */
            *speed = MAC_100M_SGMII;
            break;
        case 2: /* 2 means 1000M, ref nManager */
            *speed = MAC_1000M_SGMII;
            break;
        default:
            *speed = MAC_1000M_SGMII;
            break;
    }

    return 0;
}

static s32 phy_rtl82xx_restart_autoneg(gmac_mdio *mdio)
{
    s32 ret;
    u32 value = 0;

    ret = phy_rtl82xx_read(mdio, REG_PHY_CTRL, REG_PHY_PAGE0, &value);
    if (ret) {
        LOG(LOG_ERROR, "read control reg error %u", mdio->phy_addr);
        return -EIO;
    }

    value |= MASK_PHY_CTRL_RESTART_AUTONEG; /* Restart autoneg */
    ret = phy_rtl82xx_write(mdio, REG_PHY_CTRL, REG_PHY_PAGE0, value);
    if (ret) {
        LOG(LOG_ERROR, "write control reg error %u", mdio->phy_addr);
        return -EIO;
    }

    return 0;
}

static s32 phy_rtl82xx_get_id(gmac_mdio *mdio, u32 *identifier)
{
    s32 ret;
    u32 identifier_l32 = 0;
    u32 identifier_h32 = 0;

    ret = phy_rtl82xx_read(mdio, MII_PHY_ID0_REG, 0, &identifier_h32);
    if (ret) {
        LOG(LOG_ERROR, "rtl8211(0x%x) read reg[0x%x:0x%x] error!", mdio->phy_addr, 0, MII_PHY_ID0_REG);
        return ret;
    }

    ret = phy_rtl82xx_read(mdio, MII_PHY_ID1_REG, 0, &identifier_l32);
    if (ret) {
        LOG(LOG_ERROR, "rtl8211(0x%x) read reg[0x%x:0x%x] error!", mdio->phy_addr, 0, MII_PHY_ID1_REG);
        return ret;
    }

    *identifier = ((identifier_h32 << 16) | (identifier_l32 & IDENTIFIER_LOW_MASK)); // << 16

    return ret;
}

phy_ops_s g_phy_8211_ops = {
    .init = phy_8211_init,
    .read = phy_rtl82xx_read,
    .write = phy_rtl82xx_write,
    .link = phy_8211_link,
    .get_speed_duplex = phy_8211_get_speed_duplex,
    .restart_autoneg = phy_rtl82xx_restart_autoneg,
    .get_phy_id = phy_rtl82xx_get_id,
};

static s32 phy_8201_init(gmac_mdio *mdio)
{
    u32 value = 0;
    s32 ret;

    ret = phy_rtl82xx_write(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), PHY_RESET);
    if (ret) {
        return ret;
    }
    mdelay(2); /* Wait 2 ms after the PHY is reset. */

    /* choise RMII mode */
    ret = phy_rtl82xx_read(mdio, PHY_REG_NUM(16), PHY_REG_PAGE(0x7), &value); /* reg 16, page 7 */
    if (ret) {
        return ret;
    }
    value |= SELECT_8201_RMII_MODE;
    ret = phy_rtl82xx_write(mdio, PHY_REG_NUM(16), PHY_REG_PAGE(0x7), value); /* reg 16, page 3 */
    if (ret) {
        return ret;
    }

    ret = phy_rtl82xx_read(mdio, PHY_REG_NUM(20), PHY_REG_PAGE(0x7), &value); /* reg 20, page 7 */
    if (ret) {
        return ret;
    }
    value &= (~ENABLE_BROADCAST_FUN);
    ret = phy_rtl82xx_write(mdio, PHY_REG_NUM(20), PHY_REG_PAGE(0x7), value); /* reg 20, page 7 */
    if (ret) {
        return ret;
    }

    ret = phy_rtl82xx_read(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), &value);
    if (ret) {
        return ret;
    }
    value |= AUTO_NEGOTIATION_ENABLE;
    ret = phy_rtl82xx_write(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), value);
    if (ret) {
        return ret;
    }

    return 0;
}

static s32 phy_8201_link(gmac_mdio *mdio, u32 *status)
{
    u32 value = 0;
    s32 ret;

    ret = phy_rtl82xx_read(mdio, REG_8201_STATUS, PHY_REG_PAGE(0x0), &value);
    if (ret) {
        return ret;
    }

    if ((value & 0xffff) == 0xffff) {
        return -EIO;
    }

    *status = (value & MASK_STATUS_LINK) == MASK_STATUS_LINK ? PHY_LINK_UP : PHY_LINK_DOWN;

    return 0;
}

static s32 phy_8201_get_speed_duplex(gmac_mdio *mdio, u32 *speed, u32 *duplex)
{
    s32 ret;
    u32 value = 0;

    ret = phy_rtl82xx_read(mdio, 0, 0, &value);
    if (ret) {
        return -EIO;
    }

    if ((value & 0xffff) == 0xffff) {
        return -EIO;
    }

    *speed = (value & BIT(13)) ? MAC_100M_MII : MAC_10M_MII; /* 13 bit: 100 Mbit/s or 10 Mbit/s. */

    *duplex = (value & BIT(8)) ? GMAC_DUPLEX_FULL : GMAC_DUPLEX_HALF; /* 8 bit: duplex mode */

    return 0;
}

phy_ops_s g_phy_8201_ops = {
    .init = phy_8201_init,
    .read = phy_rtl82xx_read,
    .write = phy_rtl82xx_write,
    .link = phy_8201_link,
    .get_speed_duplex = phy_8201_get_speed_duplex,
    .restart_autoneg = phy_rtl82xx_restart_autoneg,
    .get_phy_id = phy_rtl82xx_get_id,
};
