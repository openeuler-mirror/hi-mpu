// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is detail implementation of the prbs api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"

/*
 * direction : only can be set as SERDES_DIRECTION_TX or SERDES_DIRECTION_RX, other values will return fail
 */
u32 chip_serdes_get_prbs(u32 chip_id, u32 macro_id, u32 lane_id,
    serdes_direction_e direction, serdes_prbs_type_e *prbs_type)
{
    phisds_get_prbs hisds_get_prbs;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(direction >= SERDES_DIRECTION_TX_RX, HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(prbs_type == NULL, HILINK_ERR_CODE_03);

    hisds_get_prbs = (phisds_get_prbs)hilink_api_get_function(&chip_info, FUNC_ID_GET_PRBS);
    if (hisds_get_prbs == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get_prbs fail: no hisds_get_prbs operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_04;
    }

    HILINK_CHK_RET(hisds_get_prbs(&chip_info, direction, prbs_type), HILINK_ERR_CODE_05);

    return SERDES_OK;
}

/*
 * prbs_set_info->direction : can be set as SERDES_DIRECTION_TX/SERDES_DIRECTION_RX/SERDES_DIRECTION_TX_RX
 * prbs_set_info->self_define_data : only used when set TX_PRBS as SELF_DEFINE, otherwise should be set as NULL
 */
u32 chip_serdes_set_prbs(u32 chip_id, u32 macro_id, u32 lane_id, serdes_prbs_set_s *prbs_set_info)
{
    phisds_set_prbs hisds_set_prbs;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(prbs_set_info == NULL, HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(prbs_set_info->direction > SERDES_DIRECTION_TX_RX, HILINK_ERR_CODE_03);
    HILINK_CHECK_PARA(prbs_set_info->prbs_type >= SERDES_PRBS_END, HILINK_ERR_CODE_04);
    /* when set tx_prbs as self_define, self_define_data mustn't be NULL */
    HILINK_CHECK_PARA((prbs_set_info->prbs_type == SERDES_PRBS_SELF_DEFINE) &&
        (prbs_set_info->direction != SERDES_DIRECTION_RX) &&
        (prbs_set_info->self_define_data == NULL), HILINK_ERR_CODE_05);

    hisds_set_prbs = (phisds_set_prbs)hilink_api_get_function(&chip_info, FUNC_ID_SET_PRBS);
    if (hisds_set_prbs == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u set_prbs fail: no hisds_set_prbs operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_06;
    }

    HILINK_CHK_RET(hisds_set_prbs(&chip_info, prbs_set_info), HILINK_ERR_CODE_07);

    return SERDES_OK;
}

/*
 * prbs_status : PAM4 mode need to get both error_cnt and error_rate to judge the prbs status,
 *               otherwise error_rate is unused and will be returned as 0
 */
u32 chip_serdes_get_prbs_status(u32 chip_id, u32 macro_id, u32 lane_id, serdes_prbs_status_s *prbs_status)
{
    phisds_get_prbs_status hisds_get_prbs_status;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)lane_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(prbs_status == NULL, HILINK_ERR_CODE_02);

    hisds_get_prbs_status = (phisds_get_prbs_status)hilink_api_get_function(&chip_info, FUNC_ID_GET_PRBS_STATUS);
    if (hisds_get_prbs_status == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get_prbs_status fail: no hisds_get_prbs_status operation\n",
            chip_id, macro_id, lane_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_get_prbs_status(&chip_info, prbs_status), HILINK_ERR_CODE_04);

    return SERDES_OK;
}
