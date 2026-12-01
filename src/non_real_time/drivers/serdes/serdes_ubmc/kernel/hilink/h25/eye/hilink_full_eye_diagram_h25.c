// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 full eye diagram func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_eye_diagram_comm_h25.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"
#include "hilink_comm.h"

#define PHASE_SIZE_H25    64

typedef enum {
    RATE_MODE_FULL = 0,
    RATE_MODE_HALF,
    RATE_MODE_QUART,
    RATE_MODE_OCTAL
} rate_mode_e;

#define CE_PHAS_OFST_DEFAULT_FULL_RATE 16
#define CE_PHAS_OFST_DEFAULT_HALF_RATE 32
#define CE_PHAS_OFST_DEFAULT_QUARTER_RATE (-64)

#define CE_PHAS_OFST_Y_CRAFT_DEFAULT_FULL_RATE (-16)
#define CE_PHAS_OFST_Y_CRAFT_DEFAULT_HALF_RATE (-32)
#define CE_PHAS_OFST_Y_CRAFT_DEFAULT_QUARTER_RATE (-64)

static u32 hisds_get_cphs_ofst_defualt_val_h25(const chip_info_s *chip_info, s32 *cphsofst)
{
    u32 rate_mode = 0;
    u32 ret = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR86r, H25_RX_MODEf, &rate_mode);
    // Only full-speed, half-speed and quater rate adaptation is supported.
    if (rate_mode == RATE_MODE_FULL) {
        *cphsofst = (s32)CE_PHAS_OFST_Y_CRAFT_DEFAULT_FULL_RATE;
    } else if (rate_mode == RATE_MODE_HALF) {
        *cphsofst = (s32)CE_PHAS_OFST_Y_CRAFT_DEFAULT_HALF_RATE;
    } else {
        *cphsofst = (s32)CE_PHAS_OFST_Y_CRAFT_DEFAULT_QUARTER_RATE;
    }

    return ret;
}

static u32 hisds_get_mphsofst_by_cphsofst_h25(const chip_info_s *chip_info, s32 *mphs_ofst_val)
{
    s32 cphsofst = 0;
    u32 reg_val = 0;
    u32 ret = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR28r, H25_RX_CDR_CE_PHS_OFSTf, &reg_val);
    ret |= hisds_get_cphs_ofst_defualt_val_h25(chip_info, &cphsofst);
    *mphs_ofst_val = hisds_comple_get_filed_signed(chip_info, reg_val, H25_RX_CDR_CE_PHS_OFSTf);
    *mphs_ofst_val = *mphs_ofst_val - cphsofst;

    return ret;
}

u32 hisds_get_full_eye_diagram_h25(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_out_s *eye_diagram)
{
    s32 phase;
    u32 ret = 0;
    s32 start_phase = -24; /* start phase -24 */
    s32 end_phase = 24; /* end phase 24 */
    hilink_eye_scan_s eye_scan_res = { 0 };
    u32 rx_mode = 0;
    u32 reg_val = 0;
    s32 full_eye_res[PHASE_SIZE_H25][2] = {0}; /* 2: x and y */
    s32 mphs_ofst_val = 0;

    HILINK_CHK_RET(hisds_dfx_flow_in_h25(chip_info, BIT_(chip_info->csds_id)), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_get_eye_init_h25(chip_info), HILINK_ERR_CODE_02);

    eye_scan_cfg->scan_mode = EYE_SCAN_MODE_HEIGHT; // 扫描眼高
    ret |= hisds_read_reg(chip_info, RX_CSR86r, H25_RX_MODEf, &rx_mode);
    if (rx_mode == 0x2) {  // mode = 2
        start_phase = -16;  // start = -16
        end_phase = 16;  // end = 16
    }
    for (phase = start_phase + 1; phase < end_phase; phase++) {
        ret |= hisds_read_reg(chip_info, RX_CSR38r, H25_RX_WCLK_C2M_EARLYf, &reg_val);
        if (reg_val == 0x1) {
            ret |= hisds_rx_cen_mon_coarse_align_h25(chip_info);
        }
        ret |= hisds_get_mphsofst_by_cphsofst_h25(chip_info, &mphs_ofst_val);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_05);
        eye_scan_cfg->mphs_ofst = phase + mphs_ofst_val;
        HILINK_CHK_RET(hisds_get_eye_diagram_once_h25(chip_info, eye_scan_cfg, &eye_scan_res), HILINK_ERR_CODE_03);

        full_eye_res[phase + PHASE_SIZE_H25 / 2 - 1][0] = eye_scan_res.top_right; // divided by 2,in the middle
        full_eye_res[phase + PHASE_SIZE_H25 / 2 - 1][1] = eye_scan_res.btm_left;  // divided by 2,in the middle
        HILINK_DEBUG("%d, %d, %d", phase, eye_scan_res.btm_left, eye_scan_res.top_right);
    }

    HILINK_CHK_RET(hisds_dfx_flow_out_h25(chip_info, BIT_(chip_info->csds_id)), HILINK_ERR_CODE_04);

    return ret;
}
