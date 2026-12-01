// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "can_drv_mttcan.h"

#include <linux/securec.h>

#include "log_api.h"
#include "can_drv_fault_mgr.h"
#include "can_drv_core.h"
#include "can_drv_dfx.h"

struct reg_attr {
    const char *name;
    u32 offset;
};

static const struct reg_attr mttcan_ctrl_reg[] = {
    {"REG_DBTP  ", REG_DBTP},
    {"REG_CCCR  ", REG_CCCR},
    {"REG_NBTP  ", REG_NBTP},
    {"REG_TDCR  ", REG_TDCR},
    {"REG_IR    ", REG_IR},
    {"REG_IE    ", REG_IE},
    {"REG_ILS   ", REG_ILS},
    {"REG_ILE   ", REG_ILE},
    {"REG_GFC   ", REG_GFC},
    {"REG_SIDFC ", REG_SIDFC},
    {"REG_XIDFC ", REG_XIDFC},
    {"REG_XIDAM ", REG_XIDAM},
    {"REG_HPMS  ", REG_HPMS},
    {"REG_NDAT1 ", REG_NDAT1},
    {"REG_NDAT2 ", REG_NDAT2},
    {"REG_RXF0C ", REG_RXF0C},
    {"REG_RXF0S ", REG_RXF0S},
    {"REG_RXF0A ", REG_RXF0A},
    {"REG_RXBC  ", REG_RXBC},
    {"REG_RXF1C ", REG_RXF1C},
    {"REG_RXF1S ", REG_RXF1S},
    {"REG_RXF1A ", REG_RXF1A},
    {"REG_RXESC ", REG_RXESC},
    {"REG_TXBC  ", REG_TXBC},
    {"REG_TXFQS ", REG_TXFQS},
    {"REG_TXESC ", REG_TXESC},
    {"REG_TXBRP ", REG_TXBRP},
    {"REG_TXBAR ", REG_TXBAR},
    {"REG_TXBCR ", REG_TXBCR},
    {"REG_TXBTO ", REG_TXBTO},
    {"REG_TXBCF ", REG_TXBCF},
    {"REG_TXBTIE", REG_TXBTIE},
    {"REG_TXBCIE", REG_TXBCIE},
    {"REG_TXEFC ", REG_TXEFC},
    {"REG_TXEFS ", REG_TXEFS},
    {"REG_TXEFA ", REG_TXEFA}
};

void mttcan_dump_reg(const struct net_device *ndev)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 i;

    for (i = 0; i < ARRAY_SIZE(mttcan_ctrl_reg); i++) {
        LOG(LOG_PRINT, "%s:%-12s: [0x%08x]",
            ndev->name,
            mttcan_ctrl_reg[i].name,
            mttcan_read_reg(&priv->addr, (int)(mttcan_ctrl_reg[i].offset)));
    }

    LOG(LOG_PRINT, "%s:tx_obj = 0x%08llx,", ndev->name, priv->tx_obj);
}

void mttcan_print_revision(const struct net_device *ndev)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 release, step, substep, year, mon, day;
    u32 crel; /* Core Release Register */

    crel = mttcan_read_reg(&priv->addr, REG_CREL);
    release = (crel & CREL_REL_MASK) >> CREL_REL_SHIFT;
    step = (crel & CREL_STEP_MASK) >> CREL_STEP_SHIFT;
    substep = (crel & CREL_SUBSTEP_MASK) >> CREL_SUBSTEP_SHIFT;
    year = (crel & CREL_YEAR_MASK) >> CREL_YEAR_SHIFT;
    mon = (crel & CREL_MON_MASK) >> CREL_MON_SHIFT;
    day = (crel & CREL_DAY_MASK) >> CREL_DAY_SHIFT;

    LOG(LOG_PRINT, "%s: Revision %u.%u.%u, Date 201%1.1x/%2.2x/%2.2x", ndev->name, release,
        step, substep, year, mon, day);
}

void mttcan_dump_dts_info(const struct mttcan_config *cfg)
{
    LOG(LOG_PRINT, "mttcan-id = %u, can_name = %s", cfg->mttcan_id, cfg->can_name);

    return;
}
