// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of four point eye diagram func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"

u32 chip_serdes_eye_scan_four_point(u32 chip_id, u32 macro_id, u32 lane_id,
    hilink_eye_scan_cfg_s *eye_scan_cfg, hilink_4p_eye_result_s *eye_diagram)
{
    u32 ret;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};
    phisds_4p_eye_scan hisds_4p_eye_scan;

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hilink_eye_scan_check_para(eye_scan_cfg), HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(eye_diagram == NULL, HILINK_ERR_CODE_03);
    hisds_4p_eye_scan = (phisds_4p_eye_scan)hilink_api_get_function(&chip_info, FUNC_ID_4P_EYE_SCAN);
    if (hisds_4p_eye_scan == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get_4p_eye fail: no 4p_eye_scan operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_05;
    }

    ret = hisds_4p_eye_scan(&chip_info, eye_scan_cfg, eye_diagram);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_06);

    return SERDES_OK;
}
