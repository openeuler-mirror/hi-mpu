// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is detail implementation of the tx_cfg API.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"
#include "chip.h"

/*
 * This interface only provides the function of setting tx fir,
 * to set tx swing, please use the chip_serdes_set_tx_swing API.
 */
u32 chip_serdes_set_tx_cfg(u32 chip_id, u32 macro_id, u32 lane_id, hilink_tx_para_s *tx_cfg)
{
    phisds_tx_cfg hisds_set_tx_fir;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(tx_cfg == NULL, HILINK_ERR_CODE_02);

    hisds_set_tx_fir = (phisds_tx_cfg)hilink_api_get_function(&chip_info, FUNC_ID_SET_TX_FIR);
    if (hisds_set_tx_fir == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u set_tx_cfg fail: no hisds_set_tx_cfg operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_set_tx_fir(&chip_info, tx_cfg), HILINK_ERR_CODE_04);

    return SERDES_OK;
}
