// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_debug.c -- Driver for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/delay.h>
#include <linux/securec.h>
#include "hiusbc_core.h"
#include "hiusbc_gadget.h"
#include "hiusbc_debug.h"

void hiusbc_clear_xfer_event_counter(struct hiusbc_ep *hep)
{
    hep->succ_num = 0;
    hep->short_num = 0;
    hep->nrdy_num = 0;
    hep->babble_num = 0;
    hep->fifo_err_num = 0;
    hep->isoc_overrun_num = 0;
    hep->trans_err_num = 0;
    hep->miss_service_num = 0;
    hep->ctrl_short_num = 0;
}

void hiusbc_clear_dev_event_counter(struct hiusbc *hiusbc)
{
    if (memset_s(&hiusbc->stat, sizeof(hiusbc->stat), 0, sizeof(hiusbc->stat)) != EOK) {
        pr_err("%s memset err!\n", __func__);
    }
}
