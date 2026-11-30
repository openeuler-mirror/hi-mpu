// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is the implementation of the lane reset api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_log.h"
#include "hilink_api_comm.h"
#include "chip_data.h"

u32 chip_serdes_lane_reset(u32 chip_id, u32 macro_id, u32 lane_mask)
{
    phisds_lane_reset hisds_lane_reset;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(lane_mask > BIT(chip_info.serdes_info->macro_info[macro_id].ds_num) - 1, HILINK_ERR_CODE_02);

    hisds_lane_reset = (phisds_lane_reset)hilink_api_get_function(&chip_info, FUNC_ID_LANE_RESET);
    if (hisds_lane_reset == NULL) {
        HILINK_DEBUG("chip%u macro%u lane_reset fail: no hisds_lane_reset operation\n", chip_id, macro_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_lane_reset(&chip_info, lane_mask), HILINK_ERR_CODE_04);
    return SERDES_OK;
}
