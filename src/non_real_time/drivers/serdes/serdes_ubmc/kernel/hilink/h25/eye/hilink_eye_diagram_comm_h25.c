// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 eye diagram func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdesreg_handle.h"
#include "hilink_log.h"
#include "hilink_serdes.h"
#include "reg_common_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_eye_diagram_comm_h25.h"

static u32 hisds_eye_pattern_conifg_h25(const chip_info_s *chip_info, u32 eye_mask, u32 iq_pattern,
    u32 ib_qb_pattern, u32 bit_masksel)
{
    u32 ret = 0;

    // RX_EYESCAN_MASK:
    // 000：pattern is ABC
    // 001：pattern is AB*
    // 010: pattern is A*C
    // 011：pattern is A**
    // 100：pattern is *BC
    // 101：pattern is *B*
    // 110: pattern is **C
    // 111：pattern is ***
    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_MASKf, eye_mask);
    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_PATTERN0f, iq_pattern);
    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_PATTERN1f, ib_qb_pattern);
    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_BITMASK_SELf, bit_masksel);

    return ret;
}

static u32 hisds_eye_type_config_h25(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg)
{
    u32 ret = 0;
    u32 pattern_mask;

    switch (eye_scan_cfg->eye_type) {
        case EYE_BASIC:
            ret |= hisds_eye_pattern_conifg_h25(chip_info, 0x7, 0x0, 0x0, 0x0); /* 0x7: pattern is *** */
            break;
        case EYE_TAP1:
            pattern_mask = ((u8)eye_scan_cfg->pattern_type == EYE_PATTERN_BIT0) ? 0x0 : 0x2; /* 0x2: pattern is A*C */
            ret |= hisds_eye_pattern_conifg_h25(chip_info, 0x5, pattern_mask, pattern_mask, 0x0);
            break;
        case EYE_TAP2:
        default:
            pattern_mask = ((u8)eye_scan_cfg->pattern_type == EYE_PATTERN_BIT0) ? 0x0 : 0x4; /* 0x4: pattern is *BC */
            ret |= hisds_eye_pattern_conifg_h25(chip_info, 0x3, pattern_mask, pattern_mask, eye_scan_cfg->eye_type);
            break;
    }

    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_PATTERN_UPDATE_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR47r, H25_RX_EYESCAN_PATTERN_UPDATE_MODEf, 0x0);

    return ret;
}

#define FSM_EXTERN_FUN_ADDR_START   95
#define RXMONPOWERUPSEQUENCE_ADDR   (FSM_EXTERN_FUN_ADDR_START + 6)
static u32 hisds_ex_em_power_up_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, RX_CSR3r, H25_RX_FSM_START_ADDRf, RXMONPOWERUPSEQUENCE_ADDR);
    ret |= hisds_write_reg(chip_info, RX_CSR3r, H25_RX_FSM_STARTf, 0x1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    /* 1000: wait 1000 * 10us = 10ms */
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, RX_CSR7r, H25_RX_FSM_DONEf, 1, 1000, 10), HILINK_ERR_CODE_02);

    return SERDES_OK;
}

#define RX_CEM_MON_COARSE_ALIGN_CNT 2000
u32 hisds_rx_cen_mon_coarse_align_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 reg_val = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR33r, H25_RX_CDR_CM_PHS_ADJUST_REQf, &reg_val);
    if (reg_val == 0x1) {
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, RX_CSR33r, H25_RX_CDR_CM_PHS_ADJUST_DONEf, 1,
            RX_CEM_MON_COARSE_ALIGN_CNT, 1), HILINK_ERR_CODE_01);
        ret |= hisds_write_reg(chip_info, RX_CSR33r, H25_RX_CDR_CM_PHS_ADJUST_REQf, 0x0);
    }
    ret |= hisds_write_reg(chip_info, RX_CSR33r, H25_RX_CDR_CM_PHS_OFSTf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR33r, H25_RX_CDR_CM_PHS_ADJUST_REQf, 0x1);
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, RX_CSR33r, H25_RX_CDR_CM_PHS_ADJUST_DONEf, 1,
        RX_CEM_MON_COARSE_ALIGN_CNT, 1), HILINK_ERR_CODE_02);

    ret |= hisds_write_reg(chip_info, RX_CSR33r, H25_RX_CDR_CM_PHS_ADJUST_REQf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_CM_COARSE_ALIGN_CLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR38r, H25_RX_CM_COARSE_ALIGN_ENf, 0x1);
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, RX_CSR38r, H25_RX_CM_COARSE_ALIGN_DONEf, 1,
        RX_CEM_MON_COARSE_ALIGN_CNT, 1), HILINK_ERR_CODE_03);

    ret |= hisds_write_reg(chip_info, RX_CSR38r, H25_RX_CM_COARSE_ALIGN_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_CM_COARSE_ALIGN_CLK_ENf, 0x0);

    return ret;
}

u32 hisds_get_eye_init_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret = hisds_ex_em_power_up_h25(chip_info);
    if (ret == SERDES_OK) {
        ret = hisds_rx_cen_mon_coarse_align_h25(chip_info);
    }

    return ret;
}

static u32 hisds_eye_path_type_config_h25(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_PATH_SELECTf, eye_scan_cfg->path_type);
    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_PATH_UPDATE_ENf,  eye_scan_cfg->path_update_en);

    return ret;
}

#define EYE_SCAN_HEIGHT_MAX 150
#define EYE_SCAN_HEIGHT_MIN (-150)
static u32 hisds_mphy_ds_eye_scan_init_h25(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_INIT_PHASE_OFFSETf,
        hilink_signed2complement(eye_scan_cfg->mphs_ofst - 16, 7)); /* 16, 7: offset, width */
    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_INIT_VOLTAGE_OFFSETf,
        hilink_signed2complement(eye_scan_cfg->mvol_ofst, 9)); /* 9: width */

    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_MODEf, eye_scan_cfg->scan_mode);
    ret |= hisds_write_reg(chip_info, RX_CSR45r, H25_RX_EYESCAN_THRf, eye_scan_cfg->eye_thr);
    ret |= hisds_write_reg(chip_info, RX_CSR45r, H25_RX_EYESCAN_WINf, eye_scan_cfg->eye_win);

    if ((u8)eye_scan_cfg->scan_mode == EYE_SCAN_MODE_WIDTH) {
        ret |= hisds_write_reg(chip_info, RX_CSR47r, H25_RX_EYESCAN_MAXf, 8); /* 8: eye_scan_max */
        /* -40, 9: eye_scan_min, width */
        ret |= hisds_write_reg(chip_info, RX_CSR47r, H25_RX_EYESCAN_MINf, hilink_signed2complement(-40, 9));
    } else {
        ret |= hisds_write_reg(chip_info, RX_CSR47r, H25_RX_EYESCAN_MAXf, EYE_SCAN_HEIGHT_MAX);
        ret |= hisds_write_reg(chip_info, RX_CSR47r, H25_RX_EYESCAN_MINf,
            hilink_signed2complement(EYE_SCAN_HEIGHT_MIN, 9)); /* 9: width */
    }

    return ret;
}

static u32 hisds_ds_rx_eye_scan_init_config_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, RX_CSR57r, H25_RX_EYESCAN_DFE_VTH_OFFSET_2f, 0);
    ret |= hisds_write_reg(chip_info, RX_CSR57r, H25_RX_EYESCAN_DFE_VTH_OFFSET_1f, 0);
    osal_us_delay(1);
    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_STARTf, 0);
    ret |= hisds_write_reg(chip_info, RX_CSR22r, H25_RX_EYEMONITOR_SOFT_RSTNf, 0);
    ret |= hisds_write_reg(chip_info, RX_CSR22r, H25_RX_EYEMONITOR_SOFT_RSTNf, 1);

    return ret;
}

static u32 hisds_get_eye_result_h25(const chip_info_s *chip_info, s32 *corner0_out, s32 *corner1_out)
{
    u32 ret = 0;
    s32 corner0, corner1;
    u32 reg_val0 = 0, reg_val1 = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR49r, H25_RX_EYESCAN_CORNER0f, &reg_val0);
    ret |= hisds_read_reg(chip_info, RX_CSR49r, H25_RX_EYESCAN_CORNER1f, &reg_val1);
    corner0 = (s32)hilink_complement2signed(reg_val0, 9); /* 9: width */
    corner1 = (s32)hilink_complement2signed(reg_val1, 9); /* 9: width */
    *corner0_out += corner0;
    *corner1_out += corner1;
    *corner0_out = (*corner0_out) / 2; /* 2: half */
    *corner1_out = (*corner1_out) / 2; /* 2: half */

    return ret;
}

#define EYE_SCAN_WAIT_CNT_MAX 10000
static u32 hisds_mphy_ds_eye_scan_h25(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res)
{
    u32 eye_scan_cnt;
    u32 avg_cnt = eye_scan_cfg->eye_avg_num << 2;
    s32 corner0_out = 0;
    s32 corner1_out = 0;
    u32 ret = 0;
    u32 corner0 = 0, corner1 = 0;

    ret |= hisds_ds_rx_eye_scan_init_config_h25(chip_info);
    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_PHASE_AUTO_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_CONTINE_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_RECOVER_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR44r, H25_RX_EYESCAN_STARTf, 0x1);
    for (eye_scan_cnt = 0; eye_scan_cnt < avg_cnt - 1; eye_scan_cnt++) {
        osal_us_delay(10UL);
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, RX_CSR48r, H25_RX_EYESCAN_DONEf, 1,
            EYE_SCAN_WAIT_CNT_MAX, 1000), HILINK_ERR_CODE_01); /* 1000: wait 1000us*EYE_SCAN_WAIT_CNT_MAX */

        ret |= hisds_write_reg(chip_info, RX_CSR43r, H25_RX_LMS_DONEf, 0x1);
        ret |= hisds_write_reg(chip_info, RX_CSR43r, H25_RX_LMS_DONEf, 0x0);
        if (eye_scan_cnt == 0) {
            ret |= hisds_read_reg(chip_info, RX_CSR49r, H25_RX_EYESCAN_CORNER0f, &corner0);
            ret |= hisds_read_reg(chip_info, RX_CSR49r, H25_RX_EYESCAN_CORNER1f, &corner1);
            corner0_out = (s32)hilink_complement2signed(corner0, 9); /* 9: width */
            corner1_out = (s32)hilink_complement2signed(corner1, 9); /* 9: width */
            continue;
        }
        ret |= hisds_get_eye_result_h25(chip_info, &corner0_out, &corner1_out);
    }
    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_CONTINE_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR43r, H25_RX_LMS_DONEf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR43r, H25_RX_LMS_DONEf, 0x0);
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, RX_CSR48r, H25_RX_EYESCAN_DONEf, 1,
        EYE_SCAN_WAIT_CNT_MAX, 1000), HILINK_ERR_CODE_02); /* 1000: wait 1000us*EYE_SCAN_WAIT_CNT_MAX */
    ret |= hisds_get_eye_result_h25(chip_info, &corner0_out, &corner1_out);
    ret |= hisds_write_reg(chip_info, RX_CSR46r, H25_RX_EYESCAN_RECOVER_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR43r, H25_RX_LMS_DONEf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR2r, H25_RX_FSM_SRAM_OFST_ADDRf, 0x0);
    eye_scan_res->top_right = corner0_out;
    eye_scan_res->btm_left = corner1_out;

    return ret;
}

static u32 hisds_mphy_ds_get_eye_h25(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res)
{
    HILINK_CHK_RET(hisds_mphy_ds_eye_scan_init_h25(chip_info, eye_scan_cfg), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_mphy_ds_eye_scan_h25(chip_info, eye_scan_cfg, eye_scan_res), HILINK_ERR_CODE_02);

    return SERDES_OK;
}

u32 hisds_get_eye_diagram_once_h25(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res)
{
    HILINK_CHK_RET(hisds_eye_type_config_h25(chip_info, eye_scan_cfg), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_eye_path_type_config_h25(chip_info, eye_scan_cfg), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_mphy_ds_get_eye_h25(chip_info, eye_scan_cfg, eye_scan_res), HILINK_ERR_CODE_03);

    return SERDES_OK;
}