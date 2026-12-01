// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 maininfo func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_fw_com_cfg_h10.h"

u32 hisds_get_maininfo_h10(const chip_info_s *chip_info, hilink_brief_info_s *brief_info)
{
    u32 ret = 0;
    u32 reg_val = 0;
    u32 pin_status = 0, cur_lane_pin_status;
    u32 ds_id = chip_info->csds_id;
    u32 powerdown_reg_id[] = {H10_CP_CSR16r, H10_CP_CSR17r};
    u32 powerdown_field_id[][2] = {
        {H10_ITFMG_LANE0_POWERDOWN_STATUSf, H10_ITFMG_LANE1_POWERDOWN_STATUSf},
        {H10_ITFMG_LANE0_POWERDOWN_PIN_STATUSf, H10_ITFMG_LANE1_POWERDOWN_PIN_STATUSf},
    };
    u32 rate_reg_id[] = {H10_CP_CSR19r, H10_CP_CSR20r};
    u32 rate_field_id[][2] = {
        {H10_ITFMG_LANE0_RATE_STATUSf, H10_ITFMG_LANE1_RATE_STATUSf},
        {H10_ITFMG_LANE0_RATE_PIN_STATUSf, H10_ITFMG_LANE1_RATE_PIN_STATUSf},
    };
    u32 phymode_reg_id[] = {H10_CP_CSR25r, H10_CP_CSR24r};
    u32 phymode_field_id[][2] = {
        {H10_ITFMG_LANE0_PHY_MODE_STATUSf, H10_ITFMG_LANE1_PHY_MODE_STATUSf},
        {H10_ITFMG_LANE0_PHY_MODE_PIN_STATUSf, H10_ITFMG_LANE1_PHY_MODE_PIN_STATUSf},
    };

    ret |= hisds_read_reg(chip_info, H10_CP_CSR13r, H10_ITFMG_LANEX_POWERDOWN_PIN_ENf, &pin_status);
    cur_lane_pin_status = GET_BIT(pin_status, ds_id);
    ret |= hisds_read_reg(chip_info, powerdown_reg_id[cur_lane_pin_status],
        powerdown_field_id[cur_lane_pin_status][ds_id], &reg_val);
    brief_info->power = reg_val;

    ret |= hisds_read_reg(chip_info, H10_CP_CSR13r, H10_ITFMG_LANEX_RATE_PIN_ENf, &pin_status);
    cur_lane_pin_status = GET_BIT(pin_status, ds_id);
    ret |= hisds_read_reg(chip_info, rate_reg_id[cur_lane_pin_status],
        rate_field_id[cur_lane_pin_status][ds_id], &reg_val);
    brief_info->rate = reg_val;

    ret |= hisds_read_reg(chip_info, H10_CP_CSR14r, H10_ITFMG_LANEX_PHY_MODE_PIN_ENf, &pin_status);
    cur_lane_pin_status = GET_BIT(pin_status, ds_id);
    ret |= hisds_read_reg(chip_info, phymode_reg_id[cur_lane_pin_status],
        phymode_field_id[cur_lane_pin_status][ds_id], &reg_val);
    brief_info->usemode = reg_val;

    ret |= hisds_read_reg(chip_info, H10_CS_CSR92r, H10_PLLB_ADPLL_LOCKf, &reg_val);
    brief_info->pll_lock = reg_val;

    ret |= hisds_read_reg(chip_info, H10_MACROAPI_CSR1r, H10_API_PLLB_SSC_ENf, &reg_val);
    brief_info->ssc_type = reg_val;
    brief_info->cs_sel = 0;

    ret |= hisds_read_reg(chip_info, H10_DSAPI_CSR5r, H10_DS_LFLOS_STATUS_APIf, &reg_val);
    brief_info->los = reg_val;

    return ret;
}

#define H10_HEALTH_DETECT_INFO_MAX_MEN 1024
u32 hisds_get_health_detect_info_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 ret = 0, offset = 0;
    u32 reg_val, i;
    char health_detect_info[H10_HEALTH_DETECT_INFO_MAX_MEN] = {0};
    serdes_reg_field_s reg_lists[] = {
        {H10_CSAPI_CSR2r, H10_CS_ERR_MSG_APIf},
        {H10_CSAPI_CSR2r, H10_CS_WARNING_MSG_APIf},
        {H10_CSAPI_CSR2r, H10_CS_DEAD_LOOP_COUNTER_APIf},
        {H10_DSAPI_CSR6r, H10_DS_ERR_MSG_APIf},
        {H10_DSAPI_CSR6r, H10_DS_WARNING_MSG_APIf},
        {H10_DSAPI_CSR5r, H10_DS_LFLOS_STATUS_APIf},
        {H10_DSAPI_CSR5r, H10_DS_LOS_DET_STATUS_APIf},
        {H10_MACROAPI_CSR6r, H10_API_CAL_STf},
        {H10_CS_CSR122r, H10_PLLA_LLD_HISTORY_STATUSf},
        {H10_CS_CSR26r, H10_PLLA_UNLOCK_FLAGf},
        {H10_CS_CSR126r, H10_PLLB_LLD_HISTORY_STATUSf},
        {H10_CS_CSR61r, H10_PLLB_UNLOCK_FLAGf},
        {H10_CS_CSR92r, H10_PLLB_ADPLL_LOCKf},
        {H10_RX_CSR15r, H10_RXCTLE_OFFSET_DAC_PWRDNBf},
        {H10_RX_CSR18r, H10_RXCTLE_OFFSET_DACMf},
        {H10_RX_CSR18r, H10_RXCTLE_OFFSET_DACPf},
    };

    offset += (u32)sprintf_s(health_detect_info + offset, H10_HEALTH_DETECT_INFO_MAX_MEN - offset,
        "H10CC_Macro%uLane%u = ", chip_info->macro_id, chip_info->csds_id);
    for (i = 0; i < HILINK_ARRAY_CNT(reg_lists); i++) {
        ret |= hisds_read_reg(chip_info, reg_lists[i].reg_id, reg_lists[i].field_id, &reg_val);
        if (i == HILINK_ARRAY_CNT(reg_lists) - 1) {
            offset += (u32)sprintf_s(health_detect_info + offset, H10_HEALTH_DETECT_INFO_MAX_MEN - offset,
                "0x%x", reg_val);
        } else {
            offset += (u32)sprintf_s(health_detect_info + offset, H10_HEALTH_DETECT_INFO_MAX_MEN - offset,
                "0x%x, ", reg_val);
        }
    }

    HILINK_ERROR("%s", health_detect_info);

    return ret;
}
