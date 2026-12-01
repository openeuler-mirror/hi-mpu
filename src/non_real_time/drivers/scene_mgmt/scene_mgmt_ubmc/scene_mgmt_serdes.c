// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: init serdes
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "hilink_ubmc_api.h"
#include "scene_mgmt_ubmc_usr_api.h"
#include "scene_mgmt_serdes.h"

#define HILINK10_ECC_INTR_MASK_BIT_MAP  0xFFFFFF
static u64 g_hilink10_ecc_err_count = 0;

void serdes_hilink10_ecc_irq_enable(bool enabled)
{
    u32 enabled_bit = enabled ? 0 : HILINK10_ECC_INTR_MASK_BIT_MAP;
    sysctrl_reg_write(SYSCTRL_CSR_ECC_INT_MASK_REG, enabled_bit);
}

irqreturn_t serdes_hilink10_ecc_irq_handle(s32 irq, void *data)
{
    u32 ecc_state = 0;

    sysctrl_reg_read(SYSCTRL_CSR_ECC_INT_STAUTS_REG, &ecc_state);
    serdes_hilink10_ecc_irq_enable(false);

    g_hilink10_ecc_err_count++;

    /* 写1表示清空ecc错误, 否则会持续报中断 */
    sysctrl_reg_write(SYSCTRL_CSR_ECC_INT_STAUTS_REG, ecc_state);
    serdes_hilink10_ecc_irq_enable(true);

    return IRQ_HANDLED;
}

void serdes_dump(struct scene_mgmt_priv *priv)
{
    hilink_brief_info_s brief_info = {0};
    u32 ret = 0;
    u32 i;

    for (i = 0; i < 0x6; i++) { /* 0x6: h10 macro num */
        ret = chip_serdes_get_maininfo(0, i, 0, &brief_info);
        if (ret) {
            LOG(LOG_ERROR, "failed to get m%u dump info, ret = %u", i, ret);
        }
        KBOX_LOG(KBOX_DUMP, "macro %u lock status: %#x", i, brief_info.pll_lock);
    }

    KBOX_LOG(KBOX_DUMP, "hilink10_ecc_err_count: %lu", g_hilink10_ecc_err_count);
}
