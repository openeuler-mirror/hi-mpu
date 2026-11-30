// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: mdio module pdata
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "mdio_hi309x.h"
#include "mdio_pdata.h"

struct mdio_pdata *g_mdio_pdatas[MDIO_MAX_NUM] = { NULL };

s32 mdio_set_pdata(struct mdio_pdata *pdata)
{
    if (pdata->mdio_id >= MDIO_MAX_DRV_NUM) {
        LOG(LOG_ERROR, "mdio id(%u) exceeds the maximum value(%u)",
            pdata->mdio_id, MDIO_MAX_DRV_NUM - 1);
        return -ENOSPC;
    }

    if (g_mdio_pdatas[pdata->mdio_id] != NULL) {
        LOG(LOG_ERROR, "mdio id(%u) already exists", pdata->mdio_id);
        return -EEXIST;
    }

    g_mdio_pdatas[pdata->mdio_id] = pdata;
    return 0;
}

void mdio_clear_pdata(u32 mdio_id)
{
    if (mdio_id >= MDIO_MAX_DRV_NUM) {
        return;
    }

    g_mdio_pdatas[mdio_id] = NULL;
}

struct mdio_pdata *mdio_get_pdata_by_id(u32 mdio_id)
{
    if (mdio_id >= MDIO_MAX_DRV_NUM) {
        LOG(LOG_ERROR, "mdio id(%u) exceeds the maximum value(%u)",
            mdio_id, MDIO_MAX_DRV_NUM - 1);
        return NULL;
    }

    return g_mdio_pdatas[mdio_id];
}