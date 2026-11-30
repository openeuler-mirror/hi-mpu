// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * PHY module of the motor series
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/errno.h>
#include "comm_knl_api.h"
#include "com_phy.h"

#define EXT_ADDR_OFFSET_REG     0x1E
#define EXT_DATA_REG            0x1F

#define PHY_SPEC_STATUS         0x11
#define MASK_yt85xx_SPEED       0xc000

/* yt8521 common register */
#define SMI_SDS_PHY_ADDR        0xa000
#define BROAD_CFG_ADDR          0xa005
#define LED0_CFG_ADDR           0xa00c
#define LED1_CFG_ADDR           0xa00d
#define LED2_CFG_ADDR           0xa00e
#define SDS_LINK_TIMER_ADDR     0xa5

/* yt8521 sds mii registers */
#define SDS_RESET_ADDR          0x0
#define SDS_STATUS_ADDR         0x11
#define SDS_RESET_BIT           BIT(15)
#define SDS_RX_LPI_ACTIVE_BIT   BIT(9)

#define SDS_ACCESS_MODE         0x2
#define PHY_ACCESS_MODE         0x0

#define PHY_DAC_AMP_100M_MASK   0x80ff
#define PHY_DAC_AMP_100M_VAL    0x2800
#define PHY_DAC_CTL_10M_100M    0x2057

static s32 phy_yt85xx_get_id(gmac_mdio *mdio, u32 *identifier);

static s32 phy_yt85xx_write(gmac_mdio *mdio, u32 reg_num, u32 page, u32 value)
{
    s32 ret;

    if (mdio->phy_addr > GMAC_PHY_MAX_ADDR) {
        LOG(LOG_ERROR, "phy_addr(0x%x) is error!", mdio->phy_addr);
        return -EINVAL;
    }

    ret = com_phy_write(mdio, reg_num, value);
    if (ret) {
        LOG(LOG_ERROR, "phy_write(addr 0x%x reg 0x%x) failed", mdio->phy_addr, reg_num);
    }

    return ret;
}

static s32 phy_yt85xx_read(gmac_mdio *mdio, u32 reg_num, u32 page, u32 *pvalue)
{
    s32 ret;

    if (mdio->phy_addr > GMAC_PHY_MAX_ADDR) {
        LOG(LOG_ERROR, "phy_addr(0x%x) is error!", mdio->phy_addr);
        return -EINVAL;
    }

    ret = com_phy_read(mdio, reg_num, pvalue);
    if (ret) {
        LOG(LOG_ERROR, "phy_read(addr 0x%x reg 0x%x) failed", mdio->phy_addr, reg_num);
    }

    return ret;
}

static s32 phy_yt85xx_read_ext_reg(gmac_mdio *mdio, u32 reg_num, u32 *pvalue)
{
    s32 ret;

    ret = com_phy_yt_read_ext_reg(mdio, EXT_ADDR_OFFSET_REG, reg_num, EXT_DATA_REG, pvalue);
    if (ret) {
        LOG(LOG_ERROR, "phy_yt_read_ext_reg failed (phy_addr: 0x%x, reg: 0x%x)",
            mdio->phy_addr, reg_num);
    }

    return ret;
}

static s32 phy_yt85xx_write_ext_reg(gmac_mdio *mdio, u32 reg_num, u32 value)
{
    s32 ret;

    ret = com_phy_yt_write_ext_reg(mdio, EXT_ADDR_OFFSET_REG, reg_num, EXT_DATA_REG, value);
    if (ret) {
        LOG(LOG_ERROR, "phy_yt_write_ext_reg failed (phy_addr: 0x%x, reg: 0x%x, value: 0x%x)",
            mdio->phy_addr, reg_num, value);
    }

    return ret;
}

static s32 phy_yt8512_fix_old_version(gmac_mdio *mdio)
{
    s32 ret;
    u32 value;

    ret = phy_yt85xx_read_ext_reg(mdio, 0xf, &value);
    if (ret) {
        return ret;
    }

    if ((value == 0x10) || (value == 0x12) || (value == 0x14)) {
        ret = phy_yt85xx_write_ext_reg(mdio, SMI_SDS_PHY_ADDR, SDS_ACCESS_MODE);
        if (ret) {
            return ret;
        }

        ret = phy_yt85xx_write_ext_reg(mdio, 0x3, 0x400);
        if (ret) {
            return ret;
        }
    }

    return 0;
}

static s32 phy_yt8521_recover_ext_reg0_val(gmac_mdio *mdio)
{
    u32 value;
    s32 ret;

    ret = phy_yt85xx_read_ext_reg(mdio, 0, &value);
    if (ret) {
        return ret;
    }

    /* 0x1c8d is the default value of ext reg0 and cannot be modified. If it is modified, restore it. */
    if (value == 0x1c8d) {
        return 0;
    }

    ret = phy_yt85xx_write_ext_reg(mdio, 0, 0x1c8d);
    if (ret) {
        return ret;
    }

    ret = phy_yt85xx_read(mdio, 0, 0, &value);
    if (ret) {
        return ret;
    }
    value |= PHY_RESET;

    return phy_yt85xx_write(mdio, 0, 0, value);
}

static s32 phy_yt8521_init(gmac_mdio *mdio)
{
    s32 ret;
    u32 value = 0;

    ret = phy_yt8512_fix_old_version(mdio);
    if (ret) {
        return ret;
    }

    ret = phy_yt85xx_write_ext_reg(mdio, SMI_SDS_PHY_ADDR, SDS_ACCESS_MODE);
    if (ret) {
        return ret;
    }
    /* It is recommended that the negotiated timer be set to the maximum value 0x1f. */
    ret = phy_yt85xx_write_ext_reg(mdio, SDS_LINK_TIMER_ADDR, 0x1f);
    if (ret) {
        return ret;
    }

    ret = phy_yt85xx_write_ext_reg(mdio, SMI_SDS_PHY_ADDR, PHY_ACCESS_MODE);
    if (ret) {
        return ret;
    }

    ret = phy_yt85xx_read_ext_reg(mdio, BROAD_CFG_ADDR, &value);
    if (ret) {
        return ret;
    }

    value &= ~(BIT(6)); /* If bit 6 is set to 0, the broadcast function is disabled. */
    ret = phy_yt85xx_write_ext_reg(mdio, BROAD_CFG_ADDR, value);
    if (ret) {
        return ret;
    }

    ret = phy_yt85xx_write_ext_reg(mdio, LED0_CFG_ADDR, 0x1870);
    if (ret) {
        return ret;
    }

    ret = phy_yt85xx_write_ext_reg(mdio, LED2_CFG_ADDR, 0x2600);
    if (ret) {
        return ret;
    }

    return phy_yt8521_recover_ext_reg0_val(mdio);
}

static bool check_yt8521_phy_id(gmac_mdio *mdio)
{
    u32 id;
    s32 ret;

    ret = phy_yt85xx_get_id(mdio, &id);
    if (ret) {
        return false;
    }

    if (id == IDENTIFIER_YT8521) {
        return true;
    }

    return false;
}

static void phy_yt8521_fix_chip_buf(gmac_mdio *mdio)
{
    u32 value;
    s32 ret;

    ret = phy_yt85xx_write_ext_reg(mdio, SMI_SDS_PHY_ADDR, SDS_ACCESS_MODE);
    if (ret) {
        return;
    }

    ret = phy_yt85xx_read(mdio, SDS_STATUS_ADDR, 0, &value);
    if (ret) {
        goto exit;
    }

    /* Determine whether to enter the RX LPI mode. */
    if ((value & SDS_RX_LPI_ACTIVE_BIT) == 0) {
        goto exit;
    }

    LOG(LOG_PRINT, "YT8521 SDS enter rx LPI mode");
    /* SDS RESET */
    ret = phy_yt85xx_read(mdio, SDS_RESET_ADDR, 0, &value);
    if (ret) {
        goto exit;
    }
    value |= SDS_RESET_BIT;
    (void)phy_yt85xx_write(mdio, SDS_RESET_ADDR, 0, value);

    msleep(100); /* sleep 100ms，wait reset complete */

exit:
    (void)phy_yt85xx_write_ext_reg(mdio, SMI_SDS_PHY_ADDR, PHY_ACCESS_MODE);
    return;
}

static s32 phy_yt85xx_link(gmac_mdio *mdio, u32 *status)
{
    u32 reg_value = 0;
    s32 ret;

    if (!status) {
        return -EINVAL;
    }

    ret = phy_yt85xx_read(mdio, PHY_SPEC_STATUS, 0x0, &reg_value);
    if (ret) {
        return ret;
    }

    if ((reg_value & 0xffff) == 0xffff) {
        return -EIO;
    }

    *status = (reg_value & BIT(10)) ? PHY_LINK_UP : PHY_LINK_DOWN; // bit 10

    if (*status == PHY_LINK_UP && check_yt8521_phy_id(mdio)) {
        phy_yt8521_fix_chip_buf(mdio);
    }

    return 0;
}

static s32 phy_yt8521_get_speed_duplex(gmac_mdio *mdio, u32 *speed, u32 *duplex)
{
    s32 ret;
    u32 value = 0;

    ret = phy_yt85xx_read(mdio, PHY_SPEC_STATUS, 0x0, &value);
    if (ret) {
        return ret;
    }

    if ((value & 0xffff) == 0xffff) {
        return -EIO;
    }

    if ((value & MASK_yt85xx_SPEED) == PHY_SPEED_1000M_MODE) {
        *speed = MAC_1000M_SGMII;
    } else if ((value & MASK_yt85xx_SPEED) == PHY_SPEED_100M_MODE) {
        *speed = MAC_100M_SGMII;
    } else if ((value & MASK_yt85xx_SPEED) == PHY_SPEED_10M_MODE) {
        *speed = MAC_10M_SGMII;
    } else {
        *speed = MAC_1000M_SGMII;
    }

    /* BIT(13) 1: full-duplex mode; 0: half-duplex mode. */
    *duplex = (value & BIT(13)) ? GMAC_DUPLEX_FULL : GMAC_DUPLEX_HALF;

    return 0;
}

static s32 phy_yt8512_get_speed_duplex(gmac_mdio *mdio, u32 *speed, u32 *duplex)
{
    u32 value = 0;
    s32 ret;

    ret = phy_yt85xx_read(mdio, PHY_SPEC_STATUS, 0x0, &value);
    if (ret) {
        return ret;
    }

    if ((value & MASK_yt85xx_SPEED) == PHY_SPEED_1000M_MODE) {
        *speed = MAC_1000M_GMII;
    } else if ((value & MASK_yt85xx_SPEED) == PHY_SPEED_100M_MODE) {
        *speed = MAC_100M_MII;
    } else if ((value & MASK_yt85xx_SPEED) == PHY_SPEED_10M_MODE) {
        *speed = MAC_10M_MII;
    } else {
        *speed = MAC_100M_MII;
    }

    /* BIT(13) 1: full-duplex mode; 0: half-duplex mode. */
    *duplex = (value & BIT(13)) ? GMAC_DUPLEX_FULL : GMAC_DUPLEX_HALF;

    return 0;
}

static s32 phy_yt85xx_restart_autoneg(gmac_mdio *mdio)
{
    s32 ret;
    u32 value = 0;

    ret = phy_yt85xx_read(mdio, REG_PHY_CTRL, 0, &value);
    if (ret) {
        LOG(LOG_ERROR, "read control reg error %u", mdio->phy_addr);
        return -EIO;
    }

    value |= MASK_PHY_CTRL_RESTART_AUTONEG;
    ret = phy_yt85xx_write(mdio, REG_PHY_CTRL, 0, value);
    if (ret) {
        LOG(LOG_ERROR, "write control reg error %u", mdio->phy_addr);
        return -EIO;
    }

    mdelay(10); /* delay 10ms */

    return 0;
}

static s32 phy_yt85xx_get_id(gmac_mdio *mdio, u32 *identifier)
{
    s32 ret;
    u32 identifier_l32 = 0;
    u32 identifier_h32 = 0;

    ret = phy_yt85xx_read(mdio, MII_PHY_ID0_REG, 0, &identifier_h32);
    if (ret) {
        LOG(LOG_ERROR, "yt8521(0x%x) read reg[0x%x] error!", mdio->phy_addr, MII_PHY_ID0_REG);
        return ret;
    }

    ret = phy_yt85xx_read(mdio, MII_PHY_ID1_REG, 0, &identifier_l32);
    if (ret) {
        LOG(LOG_ERROR, "yt8521(0x%x) read reg[0x%x] error!", mdio->phy_addr, MII_PHY_ID1_REG);
        return ret;
    }

    *identifier = ((identifier_h32 << 16) | (identifier_l32 & IDENTIFIER_LOW_MASK)); // << 16

    return ret;
}

static s32 phy_yt8512_init(gmac_mdio *mdio)
{
    u32 val = 0;
    s32 ret;

    ret = phy_yt85xx_restart_autoneg(mdio);
    if (ret) {
        return ret;
    }

    ret = phy_yt85xx_read_ext_reg(mdio, 0, &val);
    if (ret) {
        return ret;
    }
    val &= ~BIT(6); /* BIT6: 0 Disable Broadcast addr  */
    
    ret = phy_yt85xx_write_ext_reg(mdio, 0, val);
    if (ret) {
        return ret;
    }

    if (mdio->mdio_id == 0) { /* Configure only the status of the MDIO with ID 0 */
        ret = phy_yt85xx_read_ext_reg(mdio, PHY_DAC_CTL_10M_100M, &val); /* Set bits 8–13 of register 0x2057 */
        if (ret) {
            return ret;
        }
        val = (val & PHY_DAC_AMP_100M_MASK) | PHY_DAC_AMP_100M_VAL;
        return phy_yt85xx_write_ext_reg(mdio, PHY_DAC_CTL_10M_100M, val);
    }

    return ret;
}

phy_ops_s g_phy_yt8521_ops = {
    .init = phy_yt8521_init,
    .read = phy_yt85xx_read,
    .write = phy_yt85xx_write,
    .link = phy_yt85xx_link,
    .get_speed_duplex = phy_yt8521_get_speed_duplex,
    .restart_autoneg = phy_yt85xx_restart_autoneg,
    .get_phy_id = phy_yt85xx_get_id,
};

phy_ops_s g_phy_yt8512_ops = {
    .init = phy_yt8512_init,
    .read = phy_yt85xx_read,
    .write = phy_yt85xx_write,
    .link = phy_yt85xx_link,
    .get_speed_duplex = phy_yt8512_get_speed_duplex,
    .restart_autoneg = phy_yt85xx_restart_autoneg,
    .get_phy_id = phy_yt85xx_get_id,
};

