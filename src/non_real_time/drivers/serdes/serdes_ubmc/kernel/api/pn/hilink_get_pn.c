// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink pn get func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"

u32 chip_serdes_get_pn(u32 chip_id, u32 macro_id, u32 ds_id,
    serdes_direction_e direction, u32 *pn_en)
{
    phisds_get_pn hisds_get_pn;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)ds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(direction >= SERDES_DIRECTION_TX_RX, HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(pn_en == NULL, HILINK_ERR_CODE_03);

    hisds_get_pn = (phisds_get_pn)hilink_api_get_function(&chip_info, FUNC_ID_GET_PN);
    if (hisds_get_pn == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u get_pn fail: no hisds_get_pn operation\n",
            chip_id, macro_id, ds_id);
        return HILINK_ERR_CODE_04;
    }

    HILINK_CHK_RET(hisds_get_pn(&chip_info, direction, pn_en), HILINK_ERR_CODE_05);

    return SERDES_OK;
}

