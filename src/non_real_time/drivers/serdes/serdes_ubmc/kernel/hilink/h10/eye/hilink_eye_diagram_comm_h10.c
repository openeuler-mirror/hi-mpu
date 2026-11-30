// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 eye diagram func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "serdesreg_handle.h"
#include "hilink_log.h"
#include "hilink_serdes.h"
#include "reg_common_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_eye_diagram_comm_h10.h"

u32 hisds_set_latch_wait_eyestart_done_h10(const chip_info_s *chip_info, s32 mon_latch_ib, s32 mon_latch_i)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIBf,
        hilink_signed2complement(mon_latch_ib, 8)); /* 8: width */
    ret |= hisds_write_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIf,
        hilink_signed2complement(mon_latch_i, 8)); /* 8: width */
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x1);
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf,
        0, 1000, 1), HILINK_ERR_CODE_01); /* wait 1000 * 1us : 1ms */

    return ret;
}

#define MAX_MON_LATCH 255

static u32 hisds_get_tap_eye_height_sub_h10(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res)
{
    s32 init_mon_latch_ib, mon_latch_ib, init_mon_latch_i, mon_latch_i, ber_val;
    u32 ret = 0, reg_val = 0;

    ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
    ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
    ret |= hisds_read_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIBf, &reg_val);
    init_mon_latch_ib = hilink_complement2signed(reg_val, 8); /* 8: width */
    ret |= hisds_read_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIf, &reg_val);
    init_mon_latch_i = hilink_complement2signed(reg_val, 8); /* 8: width */

    mon_latch_ib = init_mon_latch_ib;
    mon_latch_i = init_mon_latch_i;
    while ((mon_latch_ib < MAX_MON_LATCH) && (mon_latch_i < MAX_MON_LATCH) && (ber_val >= eye_scan_cfg->eye_thr)) {
        mon_latch_ib += 1;
        mon_latch_i += 1;
        HILINK_CHK_RET(hisds_set_latch_wait_eyestart_done_h10(chip_info, mon_latch_ib, mon_latch_i),
            HILINK_ERR_CODE_02);
        ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
        ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
    }
    if (ber_val < eye_scan_cfg->eye_thr) {
        eye_scan_res->top_right = mon_latch_i - init_mon_latch_i;
        while ((mon_latch_ib < MAX_MON_LATCH) && (mon_latch_i < MAX_MON_LATCH) &&
            (ber_val < eye_scan_cfg->eye_thr)) {
            mon_latch_ib += 1;
            mon_latch_i += 1;
            HILINK_CHK_RET(hisds_set_latch_wait_eyestart_done_h10(chip_info, mon_latch_ib, mon_latch_i),
                HILINK_ERR_CODE_03);
            ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
            ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
        }
        eye_scan_res->btm_left = init_mon_latch_i - mon_latch_i;
    } else {
        mon_latch_ib = init_mon_latch_ib;
        mon_latch_i = init_mon_latch_i;
        while ((mon_latch_ib > 0) && (mon_latch_i > 0) && (ber_val >= eye_scan_cfg->eye_thr)) {
            mon_latch_ib -= 1;
            mon_latch_i -= 1;
            HILINK_CHK_RET(hisds_set_latch_wait_eyestart_done_h10(chip_info, mon_latch_ib, mon_latch_i),
                HILINK_ERR_CODE_04);
            ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
            ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
        }
    }

    if ((mon_latch_i == 0) || (mon_latch_ib == 0)) {
        eye_scan_res->top_right = 0;
        eye_scan_res->btm_left = 0;
    } else {
        eye_scan_res->btm_left = init_mon_latch_i - mon_latch_i;
        while ((mon_latch_ib > 0) && (mon_latch_i > 0) && (ber_val < eye_scan_cfg->eye_thr)) {
            mon_latch_ib -= 1;
            mon_latch_i -= 1;
            HILINK_CHK_RET(hisds_set_latch_wait_eyestart_done_h10(chip_info, mon_latch_ib, mon_latch_i),
                HILINK_ERR_CODE_05);
            ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
            ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
        }
        eye_scan_res->top_right = init_mon_latch_i - mon_latch_i;
    }

    return ret;
}

static u32 hisds_get_eye_height_h10(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_eye_scan_s *eye_scan_res)
{
    u32 ret = 0;
    s32 tap1_d0, tap1_d1;
    u32 eye_scan_pattern;
    s32 up_eye_height_tmp1, up_eye_height_tmp2;
    s32 down_eye_height_tmp1, down_eye_height_tmp2;
    u32 reg_val = 0;

    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_WINf, eye_scan_cfg->eye_win);

    ret |= hisds_read_reg(chip_info, H10_RX_CSR68r, H10_RX_DFE_TAP1_D0f, &reg_val);
    tap1_d0 = hilink_complement2signed(reg_val, 8); /* 8: width */
    ret |= hisds_read_reg(chip_info, H10_RX_CSR68r, H10_RX_DFE_TAP1_D1f, &reg_val);
    tap1_d1 = hilink_complement2signed(reg_val, 8); /* 8: width */

    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_MODEf, 0x2);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_WIN_MODEf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR49r, H10_RX_EYE_SCAN_BER_THRf, eye_scan_cfg->eye_thr);

    if ((u8)eye_scan_cfg->pre_tap == 0x0) {
        return SERDES_ERROR;
    }
    eye_scan_pattern = ((u8)eye_scan_cfg->pre_tap == 0x1) ? 0x0 : 0x4;
    ret |= hisds_write_reg(chip_info, H10_RX_CSR54r, H10_RX_EYE_SCAN_PATTERN_0f, eye_scan_pattern);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR55r, H10_RX_EYE_SCAN_PATTERN_MASK_0f, 0x3);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR50r, H10_RX_MON_PHASE_OFFSET_0f,
        hilink_signed2complement(eye_scan_cfg->mphs_ofst, 6)); /* 6: width */
    if (((u8)eye_scan_cfg->eye_type ==  0x0) && ((u8)eye_scan_cfg->pre_tap == 0x3)) {
        ret |= hisds_write_reg(chip_info, H10_RX_CSR55r, H10_RX_EYE_SCAN_PATTERN_MASK_0f, 0x7);
    }
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x1);
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf,
        0, 700, 100), HILINK_ERR_CODE_01); /* wait 700 * 100us : 70ms */

    ret |= hisds_read_reg(chip_info, H10_RX_CSR56r, H10_RX_EYE_TOPf, &reg_val);
    up_eye_height_tmp1 = hilink_complement2signed(reg_val, 8); /* 8: width */
    ret |= hisds_read_reg(chip_info, H10_RX_CSR56r, H10_RX_EYE_DOWNf, &reg_val);
    down_eye_height_tmp1 = hilink_complement2signed(reg_val, 8); /* 8: width */

    if ((u8)eye_scan_cfg->eye_type ==  0) {
        eye_scan_res->top_right = up_eye_height_tmp1;
        eye_scan_res->btm_left = down_eye_height_tmp1;
    } else {
        if ((u8)eye_scan_cfg->pre_tap == 0x1) {
            eye_scan_res->top_right = up_eye_height_tmp1 + tap1_d0;
            eye_scan_res->btm_left = down_eye_height_tmp1 + tap1_d0;
        } else if ((u8)eye_scan_cfg->pre_tap == 0x2) {
            eye_scan_res->top_right = up_eye_height_tmp1 + tap1_d1;
            eye_scan_res->btm_left = down_eye_height_tmp1 + tap1_d1;
        } else if ((u8)eye_scan_cfg->pre_tap == 0x3) {
            up_eye_height_tmp1 += tap1_d1;
            down_eye_height_tmp1 += tap1_d1;
            ret |= hisds_write_reg(chip_info, H10_RX_CSR54r, H10_RX_EYE_SCAN_PATTERN_0f, 0x0);
            ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x1);
            HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf,
                0, 700, 100), HILINK_ERR_CODE_02); /* wait 700 * 100us : 70ms */
            ret |= hisds_read_reg(chip_info, H10_RX_CSR56r, H10_RX_EYE_TOPf, &reg_val);
            up_eye_height_tmp2 = hilink_complement2signed(reg_val, 8); /* 8: width */
            ret |= hisds_read_reg(chip_info, H10_RX_CSR56r, H10_RX_EYE_DOWNf, &reg_val);
            down_eye_height_tmp2 = hilink_complement2signed(reg_val, 8); /* 8: width */
            up_eye_height_tmp2 += tap1_d0;
            down_eye_height_tmp2 += tap1_d0;
            eye_scan_res->top_right = (up_eye_height_tmp1 < up_eye_height_tmp2) ?
                up_eye_height_tmp1 : up_eye_height_tmp2;
            eye_scan_res->btm_left = (down_eye_height_tmp1 > down_eye_height_tmp2) ?
                down_eye_height_tmp1 : down_eye_height_tmp2;
        }
    }

    return ret;
}

u32 hisds_get_tap_eye_height_h10(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res)
{
    s32 init_mon_latch_ib;
    s32 init_mon_latch_i;
    u32 eye_scan_pattern, eye_scan_pattern_mask_0;
    s32 ber_val = 0;
    u32 ret = 0, reg_val = 0;

    ret |= hisds_read_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIBf, &reg_val);
    init_mon_latch_ib = hilink_complement2signed(reg_val, 8); /* 8: width */
    ret |= hisds_read_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIf, &reg_val);
    init_mon_latch_i = hilink_complement2signed(reg_val, 8); /* 8: width */
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_WINf, eye_scan_cfg->eye_win);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_MODEf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_SCAN_WIN_MODEf, 0x0);

    if ((u8)eye_scan_cfg->pre_tap == 0x0) {
        return SERDES_ERROR;
    }
    eye_scan_pattern = ((u8)eye_scan_cfg->pre_tap == 0x1) ? 0x0 : 0x4;
    ret |= hisds_write_reg(chip_info, H10_RX_CSR54r, H10_RX_EYE_SCAN_PATTERN_0f, eye_scan_pattern);
    eye_scan_pattern_mask_0 = ((u8)eye_scan_cfg->pre_tap !=  0x3) ? 0x3 : 0x7;
    ret |= hisds_write_reg(chip_info, H10_RX_CSR55r, H10_RX_EYE_SCAN_PATTERN_MASK_0f, eye_scan_pattern_mask_0);

    ret |= hisds_write_reg(chip_info, H10_RX_CSR50r, H10_RX_MON_PHASE_OFFSET_0f,
        hilink_signed2complement(eye_scan_cfg->mphs_ofst, 6)); /* 6: width */
    ret |= hisds_write_reg(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf, 0x1);
    HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(chip_info, H10_RX_CSR48r, H10_RX_EYE_STARTf,
        0, 1000, 1), HILINK_ERR_CODE_01); /* wait 1000 * 1us : 10ms */
    ret |= hisds_read_reg(chip_info, H10_RX_CSR57r, H10_RX_EYESCAN_ERROR_RATEf, &reg_val);
    ber_val = hilink_complement2signed(reg_val, 22); /* 22: width */
    if (ber_val < eye_scan_cfg->eye_thr) {
        ret |= hisds_get_eye_height_h10(chip_info, eye_scan_cfg, eye_scan_res);
    } else {
        ret |= hisds_get_tap_eye_height_sub_h10(chip_info, eye_scan_cfg, eye_scan_res);
    }

    ret |= hisds_write_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIBf,
        hilink_signed2complement(init_mon_latch_ib, 8)); /* 8: width */
    ret |= hisds_write_reg(chip_info, H10_RX_CSR66r, H10_RX_MON_LATCHIf,
        hilink_signed2complement(init_mon_latch_i, 8)); /* 8: width */

    return ret;
}
