// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/mutex.h>
#include <linux/io.h>
#include "lvds_reg.h"
#include "lvds_hal.h"

#define LVDS_CTRL_OFFSET            0x000
#define LVDS_SWAP0_OFFSET           0x004
#define CBAR_CTRL_OFFSET            0x100

static inline uint32_t hisi_lvds_reg_read(volatile uint32_t *addr)
{
    return readl(addr);
}

static inline void hisi_lvds_reg_write(volatile uint32_t *addr, uint32_t val)
{
    writel(val, addr);

    return;
}

static void hal_lvds_sync_out_enable(void *addr, bool sync_out)
{
    hisi_lvds_ctrl lvds_ctrl;

    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    lvds_ctrl.bits.sync_out = sync_out;
    hisi_lvds_reg_write(addr + LVDS_CTRL_OFFSET, lvds_ctrl.u32);

    return;
}

static void hal_lvds_set_invert(void *addr, hisi_lvds_inv inv, bool invert)
{
    hisi_lvds_ctrl lvds_ctrl;

    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    switch (inv) {
        case HISI_LVDS_INV_DATA:
            lvds_ctrl.bits.data_inv = invert;
            break;
        case HISI_LVDS_INV_HSYNC:
            lvds_ctrl.bits.hsync_inv = invert;
            break;
        case HISI_LVDS_INV_VSYNC:
            lvds_ctrl.bits.vsync_inv = invert;
            break;
        case HISI_LVDS_INV_DE:
            lvds_ctrl.bits.de_inv = invert;
            break;
        case HISI_LVDS_INV_RESV:
            lvds_ctrl.bits.resv_inv = invert;
            break;
        default:
            return;
    }

    hisi_lvds_reg_write(addr + LVDS_CTRL_OFFSET, lvds_ctrl.u32);

    return;
}

static void hal_lvds_set_bit_mode(void *addr, ext_hisi_bit_depth bit_width_en)
{
    uint32_t bit_width = 0;
    hisi_lvds_ctrl lvds_ctrl;

    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    if (bit_width_en == EXT_HISI_BIT_DEPTH_8BIT) {
        bit_width = 1;
    } else if (bit_width_en == EXT_HISI_BIT_DEPTH_10BIT) {
        bit_width = 0;
    } else {
        bit_width = 2; /* 2 is bit mode width */
    }
    lvds_ctrl.bits.bit_sel = bit_width;
    hisi_lvds_reg_write(addr + LVDS_CTRL_OFFSET, lvds_ctrl.u32);

    return;
}

static void hal_lvds_set_format(void *addr, ext_hisi_lvds_format format)
{
    hisi_lvds_ctrl lvds_ctrl;

    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    lvds_ctrl.bits.lvds_map = format;
    hisi_lvds_reg_write(addr + LVDS_CTRL_OFFSET, lvds_ctrl.u32);

    return;
}

static void hal_lvds_set_mode(void *addr, hal_hisi_lvds_linkmode lvds_mode)
{
    hisi_lvds_ctrl lvds_ctrl;

    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    lvds_ctrl.bits.mode = lvds_mode;
    hisi_lvds_reg_write(addr + LVDS_CTRL_OFFSET, lvds_ctrl.u32);

    return;
}

static void hal_lvds_set_link_swap(void *addr, ext_hisi_lvds_link *lvds_link)
{
    hisi_lvds_swap0 lvds_swap0;
    hisi_lvds_ctrl lvds_ctrl;
    bool even_odd_swap = false;

    lvds_swap0.u32 = hisi_lvds_reg_read(addr + LVDS_SWAP0_OFFSET);
    lvds_swap0.bits.linka_swap = lvds_link->link_map0;
    lvds_swap0.bits.linkb_swap = lvds_link->link_map1;
    lvds_swap0.bits.linkc_swap = lvds_link->link_map0;
    lvds_swap0.bits.linkd_swap = lvds_link->link_map1;

    /* Logical Constraint: Use Pixel EvenOdd Swap instead of Link Swap */
    if ((lvds_link->link_map0 == EXT_HISI_LVDS_LINK_MAP_PIXEL1) &&
        (lvds_link->link_map1 == EXT_HISI_LVDS_LINK_MAP_PIXEL0)) {
        lvds_swap0.bits.linka_swap = EXT_HISI_LVDS_LINK_MAP_PIXEL0;
        lvds_swap0.bits.linkb_swap = EXT_HISI_LVDS_LINK_MAP_PIXEL1;
        even_odd_swap = true;
    } else {
        even_odd_swap = false;
    }
    hisi_lvds_reg_write(addr + LVDS_SWAP0_OFFSET, lvds_swap0.u32);
    /* set oddeven sel */
    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    lvds_ctrl.bits.eve_odd_sel = even_odd_swap;
    hisi_lvds_reg_write(addr + LVDS_CTRL_OFFSET, lvds_ctrl.u32);

    return;
}

static void hal_lvds_set_enable(void *addr, bool enable)
{
    hisi_lvds_ctrl lvds_ctrl;

    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    lvds_ctrl.bits.lvds_en = enable;
    hisi_lvds_reg_write(addr + LVDS_CTRL_OFFSET, lvds_ctrl.u32);

    return;
}

static void hal_lvds_set_color_bar(void *addr, bool enable)
{
    hisi_lvds_cbar_ctrl lvds_cbar_ctrl;

    lvds_cbar_ctrl.u32 = hisi_lvds_reg_read(addr + CBAR_CTRL_OFFSET);
    lvds_cbar_ctrl.bits.cbar_data_en = enable;
    lvds_cbar_ctrl.bits.cbar_timing_en = enable;
    lvds_cbar_ctrl.bits.cbar_sel = HISI_COLOR_BAR_SEL_RGB;
    lvds_cbar_ctrl.bits.cbar_mode = HISI_COLOR_BAR_MODE_V;
    lvds_cbar_ctrl.bits.multichn_en = HISI_COLOR_BAR_MULTICHN_EN_2PPC;
    hisi_lvds_reg_write(addr + CBAR_CTRL_OFFSET, lvds_cbar_ctrl.u32);

    return;
}

void hal_lvds_get_status(void *addr, bool *status)
{
    hisi_lvds_ctrl lvds_ctrl;

    if (status == NULL) {
        return;
    }

    lvds_ctrl.u32 = hisi_lvds_reg_read(addr + LVDS_CTRL_OFFSET);
    *status = lvds_ctrl.bits.lvds_en;

    return;
}

void hal_lvds_init(void *addr)
{
    ext_hisi_lvds_link lvds_attr = {
        EXT_HISI_LVDS_LINK_MAP_PIXEL0,
        EXT_HISI_LVDS_LINK_MAP_PIXEL0,
    };

    hal_lvds_set_color_bar(addr, true);

    hal_lvds_set_link_swap(addr, &lvds_attr);

    hal_lvds_set_mode(addr, HAL_HISI_LVDS_LINKMODE_PHYOUT_1080_60_HZ);
    hal_lvds_set_format(addr, EXT_HISI_LVDS_FORMAT_VESA);
    hal_lvds_set_bit_mode(addr, EXT_HISI_BIT_DEPTH_8BIT);
    hal_lvds_set_invert(addr, HISI_LVDS_INV_DATA, false);
    hal_lvds_set_invert(addr, HISI_LVDS_INV_RESV, false);

    return;
}

void hal_lvds_enable(void *addr)
{
    hal_lvds_set_enable(addr, true);
    hal_lvds_sync_out_enable(addr, true);

    return;
}

void hal_lvds_disable(void *addr)
{
    hal_lvds_sync_out_enable(addr, false);
    hal_lvds_set_enable(addr, false);

    return;
}
