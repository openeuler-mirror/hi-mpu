// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 four point eye diagram func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"
#include "hilink_eye_diagram_comm_h25.h"

static u32 hisds_get_eye_width_h25(const chip_info_s *chip_info, hilink_eye_scan_cfg_s *eye_scan_cfg,
    hilink_eye_scan_s *eye_scan_res)
{
    HILINK_CHK_RET(hisds_get_eye_init_h25(chip_info), HILINK_ERR_CODE_01);

    eye_scan_cfg->scan_mode = EYE_SCAN_MODE_WIDTH; // 扫描眼宽
    return hisds_get_eye_diagram_once_h25(chip_info, eye_scan_cfg, eye_scan_res);
}

static u32 hisds_get_eye_height_h25(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_eye_scan_s *eye_scan_res)
{
    HILINK_CHK_RET(hisds_get_eye_init_h25(chip_info), HILINK_ERR_CODE_01);

    eye_scan_cfg->scan_mode = EYE_SCAN_MODE_HEIGHT; // 扫描眼高
    return hisds_get_eye_diagram_once_h25(chip_info, eye_scan_cfg, eye_scan_res);
}

u32 hisds_get_4p_eye_diagram_h25(const chip_info_s *chip_info,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_4p_eye_result_s *eye_diagram)
{
    u32 ret = 0;
    hilink_eye_scan_s eye_scan_res0 = {0};
    hilink_eye_scan_s eye_scan_res1 = {0};

    HILINK_CHK_RET(hisds_dfx_flow_in_h25(chip_info, BIT_(chip_info->csds_id)), HILINK_ERR_CODE_01);

    eye_scan_cfg->mphs_ofst = 0;
    ret |= hisds_get_eye_width_h25(chip_info, eye_scan_cfg, &eye_scan_res0);
    ret |= hisds_get_eye_height_h25(chip_info, eye_scan_cfg, &eye_scan_res1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);

    eye_diagram->top = eye_scan_res1.top_right;
    eye_diagram->bottom = eye_scan_res1.btm_left;
    eye_diagram->right = eye_scan_res0.top_right;
    eye_diagram->left = eye_scan_res0.btm_left;

    HILINK_CHK_RET(hisds_dfx_flow_out_h25(chip_info, BIT_(chip_info->csds_id)), HILINK_ERR_CODE_02);

    return SERDES_OK;
}
