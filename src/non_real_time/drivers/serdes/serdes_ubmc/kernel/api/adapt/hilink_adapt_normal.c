// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink adapt func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "hilink_comm.h"

u32 chip_serdes_adapt_normal(u32 chip_id, u32 macro_id, u32 ds_mask)
{
    phisds_common_adapt hisds_adapt_normal;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};
    u32 ds_num;

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    ds_num = chip_info.serdes_info->macro_info[chip_info.macro_id].ds_num;
    HILINK_CHECK_PARA(ds_mask >= BIT_(ds_num), HILINK_ERR_CODE_02);
    hisds_adapt_normal = (phisds_common_adapt)hilink_api_get_function(&chip_info, FUNC_ID_ADAPT_NORMAL);
    if (hisds_adapt_normal == NULL) {
        HILINK_DEBUG("chip%u macro%u don't supported normal adapt\n", chip_id, macro_id);
        return HILINK_ERR_CODE_03;
    }

    HILINK_CHK_RET(hisds_adapt_normal(&chip_info, ds_mask), HILINK_ERR_CODE_04);

    return SERDES_OK;
}
