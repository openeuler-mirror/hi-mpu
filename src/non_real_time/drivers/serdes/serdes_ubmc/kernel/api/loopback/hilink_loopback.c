// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink loopback func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "serdes_ker.h"

static u32 hilink_set_loopback(chip_info_s *chip_info, serdes_loopback_type_e loopback_type)
{
    phisds_set_loopback hisds_set_loopback;
    hisds_set_loopback = (phisds_set_loopback)hilink_api_get_function(chip_info, FUNC_ID_SET_LOOPBACK);
    if (hisds_set_loopback == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u set_lpbk fail: no hisds_set_loopback operation\n",
            chip_info->chip_id, chip_info->macro_id, chip_info->csds_id);
        return HILINK_ERR_CODE_01;
    }

    HILINK_CHK_RET(hisds_set_loopback(chip_info, loopback_type), HILINK_ERR_CODE_02);

    return SERDES_OK;
}

u32 chip_serdes_set_loopback(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_loopback_type_e loopback_type)
{
    u32 ret;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)ds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(loopback_type >= SERDES_LOOPBACK_END, HILINK_ERR_CODE_02);

    ret = hilink_set_loopback(&chip_info, loopback_type);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);

    return SERDES_OK;
}

u32 chip_serdes_get_loopback(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_loopback_type_e *loopback_type)
{
    phisds_get_loopback hisds_get_loopback;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)ds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(loopback_type == NULL, HILINK_ERR_CODE_02);

    hisds_get_loopback = (phisds_get_loopback)hilink_api_get_function(&chip_info, FUNC_ID_GET_LOOPBACK);
    if (hisds_get_loopback == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get_lpbk fail: no hisds_get_loopback operation\n",
            chip_id, macro_id, ds_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_get_loopback(&chip_info, loopback_type), HILINK_ERR_CODE_04);

    return SERDES_OK;
}
