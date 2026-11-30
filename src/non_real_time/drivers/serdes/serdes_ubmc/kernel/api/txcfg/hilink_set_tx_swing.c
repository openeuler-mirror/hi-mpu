// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is detail implementation of the tx_swing api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"

u32 chip_serdes_set_tx_swing(u32 chip_id, u32 macro_id, u32 lane_id, u32 swing)
{
    phisds_set_tx_swing hisds_set_tx_swing;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);

    hisds_set_tx_swing = (phisds_set_tx_swing)hilink_api_get_function(&chip_info, FUNC_ID_SET_TX_SWING);
    if (hisds_set_tx_swing == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u set_tx_swing fail: no hisds_set_tx_swing operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_02;
    }

    HILINK_CHK_RET(hisds_set_tx_swing(&chip_info, swing), HILINK_ERR_CODE_03);

    return SERDES_OK;
}
