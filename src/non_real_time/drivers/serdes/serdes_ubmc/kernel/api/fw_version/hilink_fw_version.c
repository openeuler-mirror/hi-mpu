// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink fw version get func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"

u32 chip_serdes_get_fw_version(u32 chip_id, u32 macro_id, hilink_out_s *result)
{
    phisds_get_fw_version hisds_get_fw_version;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(result == NULL, HILINK_ERR_CODE_02);
    hisds_get_fw_version = (phisds_get_fw_version)hilink_api_get_function(&chip_info, FUNC_ID_GET_FW_VERSION);
    if (hisds_get_fw_version == NULL) {
        HILINK_DEBUG("chip%u macro%u get fw version fail: no such function\n",
            chip_id, macro_id);
        return HILINK_ERR_CODE_03;
    }
    HILINK_CHK_RET(hisds_get_fw_version(&chip_info, result), HILINK_ERR_CODE_04);
    return SERDES_OK;
}
