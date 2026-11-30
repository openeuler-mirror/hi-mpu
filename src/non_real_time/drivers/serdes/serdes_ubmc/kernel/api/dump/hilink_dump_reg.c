// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is the Implementation of the serdes reg dump api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"
#include "chip.h"

u32 chip_serdes_dump_reg(u32 chip_id, u32 macro_id, u32 csds_id,
    hilink_dump_type_e type, hilink_out_s *result)
{
    phisds_dump_reg hisds_dump_sds_reg;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)csds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(type >= HILINK_SUBCTRL_REG, HILINK_ERR_CODE_02);

    /* for serdes reg */
    hisds_dump_sds_reg = (phisds_dump_reg)hilink_api_get_function(&chip_info, FUNC_ID_DUMP_SDS_REG);
    if (hisds_dump_sds_reg == NULL) {
        HILINK_DEBUG("chip%u macro%u ds%u dump_reg fail: no hisds_dump_reg operation\n",
            chip_id, macro_id, csds_id);
        return HILINK_ERR_CODE_04;
    }
    HILINK_CHK_RET(hisds_dump_sds_reg(&chip_info, type, result), HILINK_ERR_CODE_05);

    return SERDES_OK;
}
