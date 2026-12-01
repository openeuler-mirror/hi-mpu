// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 dpm func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_ubmc_api.h"
#include "hilink_reg_data_h10.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_com_cfg_h10.h"

#define TSENSOR_CON_FACTOR1 4299500
#define TSENSOR_CON_FACTOR2 6014
#define TSENSOR_CON_FACTOR3 10000

typedef enum {
    ADC_RETURN_VOLTAGE = 0,
    ADC_RETURN_CODE,
    ADC_RETURN_END
} adc_return_type_e;

static u32 hisds_correct_hvcc12_h10(const chip_info_s *chip_info, u32 *hvcc_volt)
{
    hilink_adc_para_s pst_adc_para1 = {(u8)SERDES_ADC_CS, 0x0, 0x1, 0x2,
        0x4B0, 0x1, (u8)ADC_RETURN_CODE};
    u32 temp_code = 0;
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_CS_CSR8r, H10_BIASMST_BUFCAL_ENBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR8r, H10_ATB_ADC_SELf, 0x7);
    ret |= hisds_get_adc_result_h10(chip_info, &pst_adc_para1, &temp_code);

    HILINK_CHECK_PARA(temp_code == 0, HILINK_ERR_CODE_01);
    *hvcc_volt = 700 * 1024 / temp_code; /* 700, 1024: formula coefficient */

    return ret;
}

u32 hisds_get_dpm_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    hilink_adc_para_s tsensor_adc_pars = {(u8)SERDES_ADC_CS, 0x0, 0x1, 0x2,
        0, 0x1, (u8)ADC_RETURN_VOLTAGE};
    u32 temperature_val = 0;
    u32 temp_code = 0;
    u32 hvcc_volt = 0;
    u32 ret = 0;

    HILINK_CHK_RET(hisds_correct_hvcc12_h10(chip_info, &hvcc_volt), HILINK_ERR_CODE_01);
    ret |= hisds_write_reg(chip_info, H10_CS_CSR6r, H10_SSADC_TSENSOR_TST_ENBf, 0x0);

    tsensor_adc_pars.ref_vol = hvcc_volt;
    ret |= hisds_get_adc_result_h10(chip_info, &tsensor_adc_pars, &temp_code);
    temperature_val = (TSENSOR_CON_FACTOR1 - TSENSOR_CON_FACTOR2 * temp_code) / TSENSOR_CON_FACTOR3;

    ret |= hisds_write_reg(chip_info, H10_CS_CSR6r, H10_SSADC_TSENSOR_TST_ENBf, 0x1);
    HILINK_INFO("macro%u cs_temp: %u", chip_info->macro_id, temperature_val);

    return ret;
}
