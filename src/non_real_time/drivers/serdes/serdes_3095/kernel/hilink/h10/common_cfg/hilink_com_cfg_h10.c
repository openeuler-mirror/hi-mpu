// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of common func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "reg_common_handle.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_fw_com_cfg_h10.h"
#include "hilink_log.h"
#include "hilink_comm.h"
#include "chip.h"
#include "hilink_com_cfg_h10.h"

u32 hisds_get_ds_num_h10(const chip_info_s *chip_info, u32 *ds_num)
{
    u32 reg_val = 0;

    HILINK_CHK_RET(hisds_read_reg(chip_info, H10_MACROAPI_CSR1r, H10_API_LANE_NUMf, &reg_val), HILINK_ERR_CODE_01);
    *ds_num = reg_val;
    HILINK_CHECK_PARA(*ds_num > 2, HILINK_ERR_CODE_02); /* 2: 2lane */

    return SERDES_OK;
}

u32 hisds_set_mcu_reset_h10(const chip_info_s *chip_info, serdes_reset_type_e reset_type)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_CP_CSR28r, H10_MCU_SOFT_RSTNf, (u32)reset_type);
    ret |= hisds_write_reg(chip_info, H10_CP_CSR28r, H10_MCU_CLK_ENf, (u32)reset_type);

    return ret;
}

u32 hisds_get_rx_ctle_h10(const chip_info_s *chip_info, h10_serdes_ctle_s *ctle_cfg)
{
    u32 reg_val = 0;

    HILINK_CHK_RET(hisds_read_reg(chip_info, H10_RX_CSR19r, H10_RX_CSR19_ALLf, &reg_val), HILINK_ERR_CODE_01);
    ctle_cfg->boost1 = (u8)hisds_get_field(chip_info, reg_val, H10_RXCTLE_BOOST_CTLRf);
    ctle_cfg->boost2 = (u8)hisds_get_field(chip_info, reg_val, H10_RXCTLE_BOOST_CTLCf);
    ctle_cfg->gain1 = (u8)hisds_get_field(chip_info, reg_val, H10_RXCTLE_GAIN_CTLRf);

    return SERDES_OK;
}

u32 hisds_set_rx_ctle_h10(const chip_info_s *chip_info, const h10_serdes_ctle_s *ctle_cfg)
{
    u32 ret = 0;
    u32 ctle_index;
    u8 *ctle_params = (u8 *)ctle_cfg;
    serdes_reg_field_s cfg_reg[] = {
        {H10_RX_CSR19r, H10_RXCTLE_BOOST_CTLRf}, {H10_RX_CSR19r, H10_RXCTLE_BOOST_CTLCf},
        {H10_RX_CSR19r, H10_RXCTLE_GAIN_CTLRf},
    };

    for (ctle_index = 0; ctle_index < HILINK_ARRAY_CNT(cfg_reg); ctle_index++) {
        if (*(ctle_params + ctle_index) != 0xFF) { /* 0xFF: invalid flag */
            ret |= hisds_init_reg_write_ensure(chip_info, cfg_reg[ctle_index].reg_id, cfg_reg[ctle_index].field_id,
                *(ctle_params + ctle_index));
        }
    }

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}

static serdes_reg_field_s g_dfe_cfg_reg_h10[] = {
    {H10_RX_CSR68r, H10_RX_DFE_TAP1_D0f},
    {H10_RX_CSR68r, H10_RX_DFE_TAP1_D1f},
};

u32 hisds_get_rx_dfe_h10(const chip_info_s *chip_info, hilink_serdes_rx_tap_s *dfe_cfg)
{
    u32 ret = 0;
    u32 i;
    u32 reg_val = 0;

    for (i = 0; i < HILINK_ARRAY_CNT(g_dfe_cfg_reg_h10); i++) {
        ret |= hisds_read_reg(chip_info, g_dfe_cfg_reg_h10[i].reg_id, g_dfe_cfg_reg_h10[i].field_id, &reg_val);
        dfe_cfg->tap_value[i] = (s16)hilink_complement2signed(reg_val, 8); /* 8: width */
    }
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}

u32 hisds_set_rx_dfe_h10(const chip_info_s *chip_info, const hilink_serdes_rx_tap_s *dfe_cfg)
{
    u32 ret = 0;
    u32 i;

    for (i = 0; i < HILINK_ARRAY_CNT(g_dfe_cfg_reg_h10); i++) {
        ret |= hisds_write_reg(chip_info, g_dfe_cfg_reg_h10[i].reg_id, g_dfe_cfg_reg_h10[i].field_id,
            hilink_signed2complement(dfe_cfg->tap_value[i], 8)); /* 8: width */
    }
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}

#define WAIT_TIMES 1000
u32 hisds_power_mode_switch_h10(const chip_info_s *chip_info, u32 target_power_mode, u32 ds_mask)
{
    u32 ret = 0;
    u32 reg_value = 0;
    u32 phy_mode = 0, cur_power_state = 0;
    u32 ds_index;
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 phy_mode_field_id[] = {H10_ITFMG_LANE0_PHY_MODE_STATUSf, H10_ITFMG_LANE1_PHY_MODE_STATUSf};
    u32 power_state_field_id[] = {H10_ITFMG_LANE0_POWERDOWN_STATUSf, H10_ITFMG_LANE1_POWERDOWN_STATUSf};
    u32 power_set_field_id[] = {H10_ITFMG_LANE0_POWERDOWNf, H10_ITFMG_LANE1_POWERDOWNf};
    u32 use_mode = chip_serdes_get_cur_mode(chip_info->macro_id);

    ret |= hisds_read_reg(chip_info, H10_CP_CSR13r, H10_ITFMG_LANEX_POWERDOWN_PIN_ENf, &reg_value);
    HILINK_CHK_RET(reg_value != 0, HILINK_ERR_CODE_01);

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }

        chip_info_tmp.csds_id = (u8)ds_index;

        ret |= hisds_write_reg(&chip_info_tmp, H10_CP_CSR13r, H10_ITFMG_LANEX_POWERDOWN_PIN_ENf, 0x0);
        ret |= hisds_read_reg(&chip_info_tmp, H10_CP_CSR25r, phy_mode_field_id[ds_index], &phy_mode);
        ret |= hisds_read_reg(&chip_info_tmp, H10_CP_CSR16r, power_state_field_id[ds_index], &cur_power_state);
        if ((cur_power_state == PCIE_L0) && (phy_mode == 0x3 || phy_mode == 0x8)) { /* 3-dp, 8-gmac */
            ret |= hisds_read_reg(&chip_info_tmp, H10_TX_CSR35r, H10_ITFMG_TX_ELECIDLE_PIN_ENf, &reg_value);
            HILINK_CHK_RET(reg_value != 0, HILINK_ERR_CODE_02);
            ret |= hisds_write_reg(&chip_info_tmp, H10_TX_CSR36r, H10_ITFMG_TX_ELECIDLEf, 0x1);
        }
        ret |= hisds_write_reg(&chip_info_tmp, H10_CP_CSR15r, power_set_field_id[ds_index], target_power_mode);
        if (!hilink_usb_mode_verify(use_mode)) { /* 待模拟部确认流程，USB暂时规避，不再等done */
            HILINK_CHK_RET(hisds_check_ds_fsm_done_h10(&chip_info_tmp), HILINK_ERR_CODE_03);
        }

        if ((phy_mode == 0x0)) {
            ret |= hisds_read_reg(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBY_STATUSf, &reg_value);
            if ((cur_power_state == PCIE_L0) && (target_power_mode == PCIE_L0S)) {
                HILINK_CHK_RET(reg_value == 0x1, HILINK_ERR_CODE_04);
                ret |= hisds_write_reg(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBYf, 0x1);
                HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBY_STATUSf,
                    0x1, WAIT_TIMES, 1), HILINK_ERR_CODE_05);
            }

            if ((cur_power_state == PCIE_L0S) && (target_power_mode == PCIE_L0)) {
                HILINK_CHK_RET(reg_value == 0x0, HILINK_ERR_CODE_06);
                ret |= hisds_write_reg(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBYf, 0x0);
                HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, H10_RX_CSR42r, H10_ITFMG_RX_STANDBY_STATUSf,
                    0x0, WAIT_TIMES, 1), HILINK_ERR_CODE_07);
            }
        }
    }

    return ret;
}

static u32 hisds_get_adc_cfg_h10(const chip_info_s *chip_info, hilink_adc_para_s *pst_adc_para)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_CS_CSR7r, H10_SSADC_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR6r, H10_SSADC_TST_ENBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR7r, H10_VBG_BUFDRV_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR6r, H10_SSADC_VCM_CTRLf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR106r, H10_DECIMATION_FACTOR_SELf, (u32)pst_adc_para->decm_factor);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR106r, H10_ADC_FILTER_ORDERf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR106r, H10_ADC_CONVERSION_MODEf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR6r, H10_SSADC_ABS_MEAS_ENBf, (u32)pst_adc_para->use_vbg_as_ref);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR14r, H10_CALIB_CLK_ENf, 0x1);

    return ret;
}

static u32 hisds_adc_power_down_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_CS_CSR14r, H10_CALIB_CLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR7r, H10_SSADC_PWRDNBf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR7r, H10_VBG_BUFDRV_PWRDNBf, 0x0);

    return ret;
}

#define ADC_STEP_COM 200
static u32 hisds_adc_read_core_freq_h10(const chip_info_s *chip_info, hilink_adc_para_s *adc_params)
{
    u32 core_feq_gear_list[] = {0x1F4, 0x3E8, 0x5DC, 0x7D0, 0x9C4, 0xBB8, 0xDAC, 0x180};
    u32 core_feq_gear_index = 0;
    u32 core_div_base = 127; /* 127: core_div_base */
    u32 core_div_res;
    u32 ret = 0;

    ret |= hisds_read_reg(chip_info, H10_CP_CSR12r, H10_CORE_FREQf, &core_feq_gear_index);
    if (core_feq_gear_index >= HILINK_ARRAY_CNT(core_feq_gear_list)) {
        return SERDES_ERROR;
    }
    core_div_res = core_feq_gear_list[core_feq_gear_index] * (1 << (adc_params->adc_freq + 1)) / ADC_STEP_COM - 1;
    if (core_div_res > core_div_base) {
        ret |= hisds_write_reg(chip_info, H10_CS_CSR14r, H10_ADC_CLK_DIV_RATIOf, core_div_base);
        return SERDES_ERROR;
    } else {
        ret |= hisds_write_reg(chip_info, H10_CS_CSR14r, H10_ADC_CLK_DIV_RATIOf, core_div_res);
    }

    return ret;
}

u32 hisds_get_adc_result_h10(const chip_info_s *chip_info, hilink_adc_para_s *pst_adc_para, u32 *adc_value)
{
    u32 full_steps, reg_val = 0, voltage_val, i;
    u64 df_data = 0;
    u32 ret = 0;

    ret |= hisds_get_adc_cfg_h10(chip_info, pst_adc_para);
    ret |= hisds_adc_read_core_freq_h10(chip_info, pst_adc_para);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);

    full_steps = (0x1 << pst_adc_para->decm_factor) * 256; /* 256 : get full scale of a CBB ADC */

    for (i = 0; i < pst_adc_para->avg_time; i++) {
        ret |= hisds_write_reg(chip_info, H10_CS_CSR106r, H10_ADC_START_MEASUREMENTf, 0x0);
        ret |= hisds_write_reg(chip_info, H10_CS_CSR106r, H10_ADC_START_MEASUREMENTf, 0x1);
        /* 2000, 100: wait 2000 * 100us */
        ret |= hisds_wait_reg_value(chip_info,  H10_CS_CSR107r, H10_DECIMATION_READYf, 1, 2000, 100);
        ret |= hisds_write_reg(chip_info, H10_CS_CSR106r, H10_ADC_START_MEASUREMENTf, 0x0);
        ret |= hisds_read_reg(chip_info, H10_CS_CSR107r, H10_DECIMATION_DATAf, &reg_val);
        df_data += (u64)reg_val;
        osal_us_delay(1UL);
    }

    ret |= hisds_adc_power_down_h10(chip_info);

    HILINK_CHECK_PARA(pst_adc_para->avg_time == 0, HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(full_steps == 0, HILINK_ERR_CODE_03);
    df_data /= pst_adc_para->avg_time;
    voltage_val = df_data * pst_adc_para->ref_vol / full_steps;

    *adc_value = (pst_adc_para->return_type == 0) ? voltage_val : df_data;

    return ret;
}