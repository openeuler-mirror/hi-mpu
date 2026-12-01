// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * PHY module of the marvel series
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/semaphore.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include "comm_knl_api.h"
#include "com_phy.h"
#include "bdinfo.h"
#include "board_info.h"

struct semaphore g_sem_page;
u32 g_init_flag = 0;

void phy_lock_init_mar1512(void)
{
    if (g_init_flag == 0) {
        sema_init(&g_sem_page, 1);
        g_init_flag = 1;
    }

    return;
}

static s32 phy_1512_write(gmac_mdio *mdio, u32 reg_num, u32 page, u32 value)
{
    s32 ret;

    if (mdio->phy_addr > GMAC_PHY_MAX_ADDR) {
        LOG(LOG_ERROR, "the phy_addr(0x%x) to write is error!\n", mdio->phy_addr);
        return -EINVAL;
    }

    /* 先切页，再向 reg_num 写入 */
    ret = com_phy_marvel_write_page(mdio, MII_PAGE_ADDR_REG, page & 0xFF, reg_num & 0x1F, value);
    if (ret) {
        LOG(LOG_ERROR, "phy_marvel_write_page failed (phy_addr: 0x%x, page: 0x%x, reg: 0x%x, value: 0x%x)",
            mdio->phy_addr, page, reg_num, value);
    }

    return ret;
}

static s32 phy_1512_read(gmac_mdio *mdio, u32 reg_num, u32 page, u32 *pvalue)
{
    s32 ret;

    if (mdio->phy_addr > GMAC_PHY_MAX_ADDR) {
        LOG(LOG_ERROR, "the phy_addr(0x%x) to read is error!\n", mdio->phy_addr);
        return -EINVAL;
    }

    /* 先切页，再从 reg_num 读取 */
    ret = com_phy_marvel_read_page(mdio, MII_PAGE_ADDR_REG, page & 0xFF, reg_num & 0x1F, pvalue);
    if (ret) {
        LOG(LOG_ERROR, "phy_marvel_read_page failed (phy_addr: 0x%x, page: 0x%x, reg: 0x%x)",
            mdio->phy_addr, page, reg_num);
    }

    return ret;
}

static s32 phy_reset_mar1512(gmac_mdio *mdio)
{
    u32 value = 0;
    s32 ret;

    /* Read reg num 20 on page 18 of the PHY register. */
    ret = phy_1512_read(mdio, PHY_REG_NUM(20), PHY_REG_PAGE(18), &value);
    if (ret) {
        LOG(LOG_ERROR, "MAR1512(%u) read reg error(%d)!", mdio->phy_addr, ret);
        return ret;
    }
    value |= 0x8000;
    /* Write reg num 20 on page 18 of the PHY register. */
    ret = phy_1512_write(mdio, PHY_REG_NUM(20), PHY_REG_PAGE(18), value);
    if (ret) {
        LOG(LOG_ERROR, "MAR1512(%u) write reg error(%d)!", mdio->phy_addr, ret);
        return ret;
    }

    /* The delay is at least 1 ms. Wait until the MII Control Register reset bit becomes 0. The delay is 2 ms. */
    mdelay(2);

    return ret;
}

static s32 phy_1512_copper_set(gmac_mdio *mdio)
{
    s32 ret;
    u32 ulRegValue = 0;

    ret = phy_1512_read(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), &ulRegValue);
    if (ret) {
        return ret;
    }

    /* Set PHY copper to auto-negotiation. */
    ulRegValue |= AUTO_NEGOTIATION_ENABLE;
    return phy_1512_write(mdio, MII_CTRL_REG, PHY_REG_PAGE(0x0), ulRegValue);
}

static s32 phy_1512_fiber_set(gmac_mdio *mdio)
{
    s32 ret;
    u32 ulRegValue = 0;

    ret = phy_1512_read(mdio, MII_CTRL_REG, FIBER_1512_PAGE, &ulRegValue);
    if (ret) {
        return ret;
    }

    /* Set PHY fiber to auto-negotiation. */
    ulRegValue |= AUTO_NEGOTIATION_ENABLE;
    return phy_1512_write(mdio, MII_CTRL_REG, FIBER_1512_PAGE, ulRegValue);
}

static s32 phy_1512_sgmii_mode_set(gmac_mdio *mdio)
{
    s32 ret;
    u32 ulRegValue = 0;

    ret = phy_1512_read(mdio, PHY_REG_NUM(20), PHY_REG_PAGE(18), &ulRegValue); /* reg 20, page 18 */
    if (ret) {
        return ret;
    }

    ulRegValue &= 0xFFF8;
    ulRegValue |= 1;
    return phy_1512_write(mdio, PHY_REG_NUM(20), PHY_REG_PAGE(18), ulRegValue); /* reg 20, page 18 */
}

static s32 phy_1512_ledctrl_set(gmac_mdio *mdio)
{
    s32 ret;
    u32 ulRegValue = 0;

    ret = phy_1512_read(mdio, PHY_REG_NUM(16), PHY_REG_PAGE(3), &ulRegValue); /* reg 16, page 3 */
    if (ret) {
        return ret;
    }

    ulRegValue &= 0xff00;
    ulRegValue |= 0x0040;
    return phy_1512_write(mdio, PHY_REG_NUM(16), PHY_REG_PAGE(3), ulRegValue); /* reg 16, page 3 */
}

static s32 phy_1512_init(gmac_mdio *mdio)
{
    s32 ret;

    ret = phy_reset_mar1512(mdio);
    if (ret) {
        LOG(LOG_ERROR, "phy_init_mar1512:Error reset Phy! phy = %u", mdio->phy_addr);
        return ret;
    }

    ret = phy_1512_copper_set(mdio);
    if (ret) {
        LOG(LOG_ERROR, "phy_init_mar1512:Error set copper! phy = %u", mdio->phy_addr);
        return ret;
    }

    ret = phy_1512_fiber_set(mdio);
    if (ret) {
        LOG(LOG_ERROR, "phy_init_mar1512:Error set fiber! phy = %u", mdio->phy_addr);
        return ret;
    }

    ret = phy_1512_sgmii_mode_set(mdio);
    if (ret) {
        LOG(LOG_ERROR, "phy_init_mar1512:Error set sgmii! phy = %u", mdio->phy_addr);
        return ret;
    }

    ret = phy_reset_mar1512(mdio);
    if (ret) {
        LOG(LOG_ERROR, "phy_init_mar1512:Error reset Phy! phy = %u", mdio->phy_addr);
        return ret;
    }

    ret = phy_1512_ledctrl_set(mdio);
    if (ret) {
        LOG(LOG_ERROR, "phy_init_mar1512:Error ledctrl Phy! phy = %u", mdio->phy_addr);
        return ret;
    }

    return 0;
}

static s32 phy_1512_link(gmac_mdio *mdio, u32 *status)
{
    u32 reg_value = 0;
    s32 ret;

    ret = phy_1512_read(mdio, REG_1512_STATUS, REG_PHY_PAGE0, &reg_value);
    if (ret) {
        return ret;
    }

    if ((reg_value & 0xffff) == 0xffff) {
        return -EIO;
    }

    *status = (reg_value & MASK_STATUS_LINK) == MASK_STATUS_LINK ? PHY_LINK_UP : PHY_LINK_DOWN;

    return 0;
}

static s32 phy_1512_get_speed_duplex(gmac_mdio *mdio, u32 *speed, u32 *duplex)
{
    s32 ret;
    u32 value = 0;

    ret = phy_1512_read(mdio, REG_1512_SPEED_DUPLEX, REG_PHY_PAGE0, &value);
    if (ret) {
        return -EIO;
    }

    if ((value & 0xffff) == 0xffff) {
        return -EIO;
    }

    if ((value & MASK_1512_SPEED) == PHY_SPEED_1000M_MODE) {
        *speed = MAC_1000M_SGMII;
    } else if ((value & MASK_1512_SPEED) == PHY_SPEED_100M_MODE) {
        *speed = MAC_100M_SGMII;
    } else if ((value & MASK_1512_SPEED) == PHY_SPEED_10M_MODE) {
        *speed = MAC_10M_SGMII;
    } else {
        *speed = MAC_1000M_SGMII;
    }

    *duplex = (value & MASK_1512_DUPLEX) ? GMAC_DUPLEX_FULL : GMAC_DUPLEX_HALF;

    return 0;
}

static s32 phy_1512_restart_autoneg(gmac_mdio *mdio)
{
    s32 ret;
    u32 value = 0;

    ret = phy_1512_read(mdio, REG_PHY_CTRL, REG_PHY_PAGE0, &value);
    if (ret) {
        LOG(LOG_ERROR, "read control reg error %u", mdio->phy_addr);
        return -EIO;
    }

    value |= MASK_PHY_CTRL_RESTART_AUTONEG; /* Restart autoneg */
    ret = phy_1512_write(mdio, REG_PHY_CTRL, REG_PHY_PAGE0, value);
    if (ret) {
        LOG(LOG_ERROR, "write control reg error %u", mdio->phy_addr);
        return -EIO;
    }

    return 0;
}

static s32 phy_1512_get_id(gmac_mdio *mdio, u32 *identifier)
{
    s32 ret;
    u32 identifier_l32 = 0;
    u32 identifier_h32 = 0;
    u32 plat_id, board_id;

    plat_id = bdinfo_get_platform_id();
    board_id = bdinfo_get_board_id();
    if (plat_id == BOARD_PLATM_BUCKLE && board_id == EVB_BOARD_ID) {
        /* The address of the PHY connected to the SGMII1 of the 3093 board is always 0x7. */
        phy_8211_disable_broadcast(mdio);
    }

    ret = phy_1512_read(mdio, MII_PHY_ID0_REG, 0, &identifier_h32);
    if (ret) {
        LOG(LOG_ERROR, "mar1512(0x%x) read reg[0x%x:0x%x] error!", mdio->phy_addr, 0, MII_PHY_ID0_REG);
        return ret;
    }

    ret = phy_1512_read(mdio, MII_PHY_ID1_REG, 0, &identifier_l32);
    if (ret) {
        LOG(LOG_ERROR, "mar1512(0x%x) read reg[0x%x:0x%x] error!", mdio->phy_addr, 0, MII_PHY_ID1_REG);
        return ret;
    }

    *identifier = ((identifier_h32 << 16) | (identifier_l32 & IDENTIFIER_LOW_MASK)); // << 16

    return ret;
}

phy_ops_s g_phy_1512_ops = {
    .init = phy_1512_init,
    .read = phy_1512_read,
    .write = phy_1512_write,
    .link = phy_1512_link,
    .get_speed_duplex = phy_1512_get_speed_duplex,
    .restart_autoneg = phy_1512_restart_autoneg,
    .get_phy_id = phy_1512_get_id,
};
