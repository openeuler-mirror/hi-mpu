// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 four point eye diagram func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_reg_data_h10.h"
#include "hilink_eye_diagram_comm_h10.h"

static u32 hisds_get_eye_width_boundary_h10(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    s32 *left, s32 *right)
{
    s32 phase_offset = 0;
    s32 ber_val = 0;
    u32 ret = 0, reg_val = 0;

    while ((phase_offset <= 16) && (ber_val <= eye_scan_cfg->eye_thr)) { /* 16: phase_offset */
        ret |= hisds_write_reg(chip_info, H10_RX_CSR50r, H10_RX_MON_PHASE_OFFSET_0f,
            hilink_signed2complement(phase_offset, 6)); /* 6: width */
        ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x1);
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf,
            0, 10000, 1), HILINK_ERR_CODE_01); /* wait 10000 * 1us : 10ms */
        ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
        ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
        phase_offset++;
    }
    *right = phase_offset - 1;
    ber_val = 0;
    phase_offset = 0;
    while ((phase_offset >= -16) && (ber_val <= eye_scan_cfg->eye_thr)) { /* -16: phase_offset */
        ret |= hisds_write_reg(chip_info, H10_RX_CSR50r, H10_RX_MON_PHASE_OFFSET_0f,
            hilink_signed2complement(phase_offset, 6)); /* 6: width */
        ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x1);
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf,
            0, 10000, 1), HILINK_ERR_CODE_01); /* wait 10000 * 1us : 10ms */
        ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
        ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
        phase_offset--;
    }
    *left = phase_offset + 1;

    return ret;
}

static u32 hisds_get_eye_width_h10(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res)
{
    u32 ret = 0;
    s32 tap1_d0, tap1_d1;
    u32 eye_scan_pattern, reg_val = 0;
    s32 cfg_val;
    s32 right_eye_width_tmp1, right_eye_width_tmp2;
    s32 left_eye_width_tmp1, left_eye_width_tmp2;

    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_WINf, eye_scan_cfg->eye_win);

    ret |= hisds_read_reg(chip_info, H10_RX_CSR68r, H10_RX_DFE_TAP1_D0f, &reg_val);
    tap1_d0 = hilink_complement2signed(reg_val, 8); /* 8: width */
    ret |= hisds_read_reg(chip_info, H10_RX_CSR68r, H10_RX_DFE_TAP1_D1f, &reg_val);
    tap1_d1 = hilink_complement2signed(reg_val, 8); /* 8: width */

    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_MODEf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_WIN_MODEf, 0x0);

    if ((u8)eye_scan_cfg->pre_tap == 0x0) {
        return SERDES_ERROR;
    }
    eye_scan_pattern = ((u8)eye_scan_cfg->pre_tap == 0x1) ? 0x0 : 0x4;
    ret |= hisds_write_reg(chip_info, H10_RX_CSR54r, H10_RX_EYE_SCAN_PATTERN_0f, eye_scan_pattern);

    ret |= hisds_write_reg(chip_info, H10_RX_CSR55r, H10_RX_EYE_SCAN_PATTERN_MASK_0f, 0x3);
    if ((u8)eye_scan_cfg->eye_type ==  0x0) {
        if ((u8)eye_scan_cfg->pre_tap == 0x3) {
            ret |= hisds_write_reg(chip_info, H10_RX_CSR55r, H10_RX_EYE_SCAN_PATTERN_MASK_0f, 0x7);
        }
        ret |= hisds_write_reg(chip_info, H10_RX_CSR52r, H10_RX_MON_VOLTAGE_OFFSET_0f,
            hilink_signed2complement(eye_scan_cfg->mvol_ofst, 8)); /* 8: width */
    } else {
        cfg_val = ((u8)eye_scan_cfg->pre_tap == 0x1) ? (eye_scan_cfg->mvol_ofst + tap1_d0) :
            (eye_scan_cfg->mvol_ofst + tap1_d1);
        ret |= hisds_write_reg(chip_info, H10_RX_CSR52r, H10_RX_MON_VOLTAGE_OFFSET_0f,
            hilink_signed2complement(cfg_val, 8)); /* 8: width */
    }

    ret |= hisds_get_eye_width_boundary_h10(chip_info, eye_scan_cfg, &left_eye_width_tmp1, &right_eye_width_tmp1);

    if (((u8)eye_scan_cfg->pre_tap !=  0x3) || ((u8)eye_scan_cfg->eye_type ==  0x0)) {
        eye_scan_res->top_right = right_eye_width_tmp1;
        eye_scan_res->btm_left = left_eye_width_tmp1;
    } else {
        ret |= hisds_write_reg(chip_info, H10_RX_CSR54r, H10_RX_EYE_SCAN_PATTERN_0f, 0x0);
        if ((u8)eye_scan_cfg->eye_type ==  0x0) {
            ret |= hisds_write_reg(chip_info, H10_RX_CSR52r, H10_RX_MON_VOLTAGE_OFFSET_0f,
                hilink_signed2complement(eye_scan_cfg->mvol_ofst, 8)); /* 8: width */
        } else {
            ret |= hisds_write_reg(chip_info, H10_RX_CSR52r, H10_RX_MON_VOLTAGE_OFFSET_0f,
                hilink_signed2complement(eye_scan_cfg->mvol_ofst + tap1_d0, 8)); /* 8: width */
        }

        ret |= hisds_get_eye_width_boundary_h10(chip_info, eye_scan_cfg, &left_eye_width_tmp2, &right_eye_width_tmp2);

        eye_scan_res->btm_left = (left_eye_width_tmp1 > left_eye_width_tmp2) ?
            left_eye_width_tmp1 : left_eye_width_tmp2;
        eye_scan_res->top_right = (right_eye_width_tmp1 < right_eye_width_tmp2) ?
            right_eye_width_tmp1 : right_eye_width_tmp2;
    }

    return ret;
}

u32 hisds_get_4p_eye_diagram_h10(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_4p_eye_result_s *eye_diagram)
{
    u32 ret = 0;
    hilink_eye_scan_s eye_scan_res0 = {0};
    hilink_eye_scan_s eye_scan_res1 = {0};

    ret |= hisds_get_eye_width_h10(chip_info, eye_scan_cfg, &eye_scan_res0);
    ret |= hisds_get_tap_eye_height_h10(chip_info, eye_scan_cfg, &eye_scan_res1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);

    eye_diagram->top = eye_scan_res1.top_right;
    eye_diagram->bottom = eye_scan_res1.btm_left;
    eye_diagram->right = eye_scan_res0.top_right;
    eye_diagram->left = eye_scan_res0.btm_left;

    return SERDES_OK;
}
