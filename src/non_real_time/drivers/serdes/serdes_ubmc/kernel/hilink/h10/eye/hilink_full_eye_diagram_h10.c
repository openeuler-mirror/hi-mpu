// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 full eye diagram func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_reg_data_h10.h"
#include "hilink_eye_diagram_comm_h10.h"

#define PHASE_SIZE_H10 33

u32 hisds_get_full_eye_diagram_h10(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_out_s *eye_diagram)
{
    s32 phase_code;
    s32 full_eye_res[PHASE_SIZE_H10][2] = {0}; /* 2: x and y */
    hilink_eye_scan_s eye_scan_res = { 0 };

    for (phase_code = -16; phase_code <= 16; phase_code++) { /* 16: phase max value */
        eye_scan_cfg->mphs_ofst = phase_code;
        HILINK_CHK_RET(hisds_get_tap_eye_height_h10(chip_info, eye_scan_cfg, &eye_scan_res), HILINK_ERR_CODE_01);
        full_eye_res[phase_code + 16][0] = eye_scan_res.top_right; /* 16: phase max value */
        full_eye_res[phase_code + 16][1] = eye_scan_res.btm_left; /* 16: phase max value */
        HILINK_DEBUG("%d, %d, %d", phase_code, eye_scan_res.btm_left, eye_scan_res.top_right);
    }

    return SERDES_OK;
}
