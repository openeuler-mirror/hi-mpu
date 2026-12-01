// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init host device
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_uhub.h"
#include "comm_knl_api.h"
#include "scene_mgmt_uhub.h"

#define  BIT_MSK(x) (0xFFFFFFFFU >> (32 - (x)))
#define  BIT_RANGE(s, e)  (BIT_MSK((e) - (s) + 1) << (s))
#define  GET_BITS(data, low, hight) (((data) & (BIT_RANGE((low), (hight)))) >> (low))

struct uhub_dfx_unit {
    char *reg;
    char *bits;
    u32 reg_offset;
    u32 low;
    u32 hight;
};

#define uhub_dfx_unit_register(a, b, c, d, e)   \
{                                               \
    .reg = #a,                                   \
    .bits = (b),                                  \
    .reg_offset = (c),                            \
    .low = (d),                                   \
    .hight = (e),                                 \
}

struct uhub_dfx_unit g_uhub_dump_info[] = {
    uhub_dfx_unit_register(UHUB_LP1X3_CTRL, "lp1x3_dbg_aw_err", UHUB_LP1X3_CTRL, 14, 17),
    uhub_dfx_unit_register(UHUB_LP1X3_CTRL, "lp1x3_dlock_mst", UHUB_LP1X3_CTRL, 12, 13),
    uhub_dfx_unit_register(UHUB_LP1X3_CTRL, "lp1x3_dlock_slv", UHUB_LP1X3_CTRL, 6, 11),
    uhub_dfx_unit_register(UHUB_HOST32_2X1_CTRL, "host32_2x1_dbg_ar_err", UHUB_HOST32_2X1_CTRL, 15, 18),
    uhub_dfx_unit_register(UHUB_HOST32_2X1_CTRL, "host32_2x1_dbg_aw_err", UHUB_HOST32_2X1_CTRL, 11, 14),
    uhub_dfx_unit_register(UHUB_HOST32_2X1_CTRL, "host32_2x1_dlock_mst", UHUB_HOST32_2X1_CTRL, 7, 10),
    uhub_dfx_unit_register(UHUB_HOST32_2X1_CTRL, "host32_2x1_dlock_slv", UHUB_HOST32_2X1_CTRL, 5, 6),
    uhub_dfx_unit_register(UHUB_HOST22_2X1_CTRL, "host22_2x1_dbg_ar_err", UHUB_HOST22_2X1_CTRL, 15, 18),
    uhub_dfx_unit_register(UHUB_HOST22_2X1_CTRL, "host22_2x1_dbg_aw_err", UHUB_HOST22_2X1_CTRL, 11, 14),
    uhub_dfx_unit_register(UHUB_HOST22_2X1_CTRL, "host22_2x1_dlock_mst", UHUB_HOST22_2X1_CTRL, 7, 10),
    uhub_dfx_unit_register(UHUB_HOST22_2X1_CTRL, "host22_2x1_dlock_slv", UHUB_HOST22_2X1_CTRL, 5, 6),
    uhub_dfx_unit_register(UHUB_DEVICE32_2X1_CTRL, "device32_2x1_dbg_ar_err", UHUB_DEVICE32_2X1_CTRL, 15, 18),
    uhub_dfx_unit_register(UHUB_DEVICE32_2X1_CTRL, "device32_2x1_dbg_aw_err", UHUB_DEVICE32_2X1_CTRL, 11, 14),
    uhub_dfx_unit_register(UHUB_DEVICE32_2X1_CTRL, "device32_2x1_dlock_mst", UHUB_DEVICE32_2X1_CTRL, 7, 10),
    uhub_dfx_unit_register(UHUB_DEVICE32_2X1_CTRL, "device32_2x1_dlock_slv", UHUB_DEVICE32_2X1_CTRL, 5, 6),
    uhub_dfx_unit_register(UHUB_DEVICE22_2X1_CTRL, "device22_2x1_dbg_ar_err", UHUB_DEVICE22_2X1_CTRL, 15, 18),
    uhub_dfx_unit_register(UHUB_DEVICE22_2X1_CTRL, "device22_2x1_dbg_aw_err", UHUB_DEVICE22_2X1_CTRL, 11, 14),
    uhub_dfx_unit_register(UHUB_DEVICE22_2X1_CTRL, "device22_2x1_dlock_mst", UHUB_DEVICE22_2X1_CTRL, 7, 10),
    uhub_dfx_unit_register(UHUB_DEVICE22_2X1_CTRL, "device22_2x1_dlock_slv", UHUB_DEVICE22_2X1_CTRL, 5, 6),
    uhub_dfx_unit_register(UHUB_TODDR_2X1_CTRL, "toddr_2x1_dbg_ar_err", UHUB_TODDR_2X1_CTRL, 15, 18),
    uhub_dfx_unit_register(UHUB_TODDR_2X1_CTRL, "toddr_2x1_dbg_aw_err", UHUB_TODDR_2X1_CTRL, 11, 14),
    uhub_dfx_unit_register(UHUB_TODDR_2X1_CTRL, "toddr_2x1_dlock_mst", UHUB_TODDR_2X1_CTRL, 7, 10),
    uhub_dfx_unit_register(UHUB_TODDR_2X1_CTRL, "toddr_2x1_dlock_slv", UHUB_TODDR_2X1_CTRL, 5, 6),
};

s32 host_uhub_init(struct scene_mgmt_priv *priv)
{
    LOG(LOG_INFO, "host usb init start!");

    LOG(LOG_INFO, "host usb init complete!");
    return 0;
}

void host_uhub_exit(struct scene_mgmt_priv *priv)
{
    return;
}

void host_uhub_dump(struct scene_mgmt_priv *priv)
{
    void __iomem *reg_base = ioremap(UHUB_REG_BASE, UHUB_REG_SIZE);
    u32 val;
    u32 i;

    if (!reg_base) {
        return;
    }

    for (i = 0; i < ARRAY_SIZE(g_uhub_dump_info); i++) {
        val = readl(reg_base + g_uhub_dump_info[i].reg_offset);
        val = GET_BITS(val, g_uhub_dump_info[i].low, g_uhub_dump_info[i].hight);
        KBOX_LOG(KBOX_EMERG, "%s.%s 0x%x", g_uhub_dump_info[i].reg, g_uhub_dump_info[i].bits, val);
    }

    if (reg_base) {
        iounmap(reg_base);
    }
}