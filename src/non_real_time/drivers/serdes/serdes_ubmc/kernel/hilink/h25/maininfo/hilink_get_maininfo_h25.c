// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 maininfo func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"

u32 hisds_get_maininfo_h25(const chip_info_s *chip_info, hilink_brief_info_s *brief_info)
{
    u32 ret = 0;
    u32 reg_val = 0, pll_sel = 0;

    ret |= hisds_read_reg(chip_info, TX_CSR21r, H25_TX_CURR_POWER_STATUSf, &reg_val);
    brief_info->power = reg_val;

    ret |= hisds_read_reg(chip_info, TX_CSR21r, H25_TX_CURR_RATE_STATUSf, &reg_val);
    brief_info->rate = reg_val;

    ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_MODE_STATUSf, &reg_val);
    brief_info->usemode = reg_val;

    ret |= hisds_read_reg(chip_info, CS_CSR3r, H25_LCPLL_ADPLL_LOCK_FLAGf, &reg_val);
    brief_info->pll_lock = reg_val;

    ret |= hisds_read_reg(chip_info, TX_CSR51r, H25_DSCP_SPINECLK_SELf, &pll_sel);
    if (pll_sel == 0) {
        ret |= hisds_read_reg(chip_info, CSAPI_CSR1r, H25_CS0_SSC_TYPE_APIf, &reg_val);
    } else {
        ret |= hisds_read_reg(chip_info, CSAPI_CSR3r, H25_CS1_SSC_TYPE_APIf, &reg_val);
    }
    brief_info->ssc_type = reg_val;
    brief_info->cs_sel = pll_sel;

    ret |= hisds_read_reg(chip_info, DSAPI_CSR11r, H25_DS_LOS_DET_STATUS_APIf, &reg_val);
    brief_info->los = reg_val;

    return ret;
}
