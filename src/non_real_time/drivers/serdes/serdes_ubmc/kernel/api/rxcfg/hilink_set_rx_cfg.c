// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is detail implementation of the rx_cfg API.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"
#include "chip.h"

u32 chip_serdes_set_rx_ctle(u32 chip_id, u32 macro_id, u32 lane_id, hilink_rx_para_s *rx_cfg)
{
    phisds_rx_ctle_cfg hisds_set_rx_ctle;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(rx_cfg == NULL, HILINK_ERR_CODE_02);

    hisds_set_rx_ctle = (phisds_rx_ctle_cfg)hilink_api_get_function(&chip_info, FUNC_ID_SET_RX_CTLE);
    if (hisds_set_rx_ctle == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u set_rx_ctle fail: no hisds_set_rx_ctle operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_set_rx_ctle(&chip_info, rx_cfg), HILINK_ERR_CODE_04);

    return SERDES_OK;
}

u32 chip_serdes_set_rx_dfe(u32 chip_id, u32 macro_id, u32 lane_id, hilink_serdes_rx_tap_s *rx_cfg)
{
    phisds_rx_dfe_cfg hisds_set_rx_dfe;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(rx_cfg == NULL, HILINK_ERR_CODE_02);

    hisds_set_rx_dfe = (phisds_rx_dfe_cfg)hilink_api_get_function(&chip_info, FUNC_ID_SET_RX_DFE);
    if (hisds_set_rx_dfe == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u set_rx_dfe fail: no hisds_set_rx_dfe operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_set_rx_dfe(&chip_info, rx_cfg), HILINK_ERR_CODE_04);

    return SERDES_OK;
}
