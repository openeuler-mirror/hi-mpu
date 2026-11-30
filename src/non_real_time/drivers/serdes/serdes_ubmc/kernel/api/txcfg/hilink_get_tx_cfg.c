// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is detail implementation of the tx_cfg api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"
#include "hilink_comm.h"

/* used to get tx fir and swing */
u32 chip_serdes_get_tx_cfg(u32 chip_id, u32 macro_id, u32 lane_id, hilink_tx_para_s *tx_cfg)
{
    phisds_tx_cfg hisds_get_tx_fir;
    phisds_get_tx_swing hisds_get_tx_swing;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};
    u32 swing_value = 0;

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(tx_cfg == NULL, HILINK_ERR_CODE_02);

    hisds_get_tx_fir = (phisds_tx_cfg)hilink_api_get_function(&chip_info, FUNC_ID_GET_TX_FIR);
    hisds_get_tx_swing = (phisds_get_tx_swing)hilink_api_get_function(&chip_info, FUNC_ID_GET_TX_SWING);
    if (hisds_get_tx_fir == NULL || hisds_get_tx_swing == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get_tx_cfg fail: no hisds_get_tx_cfg operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_get_tx_fir(&chip_info, tx_cfg), HILINK_ERR_CODE_04);
    HILINK_CHK_RET(hisds_get_tx_swing(&chip_info, &swing_value), HILINK_ERR_CODE_05);
    tx_cfg->swing = (u8)swing_value;

    return SERDES_OK;
}
