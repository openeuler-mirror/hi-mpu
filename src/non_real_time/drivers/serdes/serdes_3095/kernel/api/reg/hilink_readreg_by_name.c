// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the reg api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_api_comm.h"
#include "hilink_log.h"
#include "serdesreg_handle.h"

u32 chip_serdes_read_reg_by_name(u32 chip_id, u32 macro_id, u32 csds_id,
    const char *field_name, u32 *reg_value)
{
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)csds_id, NULL};

    HILINK_CHECK_PARA(reg_value == NULL, HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(field_name == NULL, HILINK_ERR_CODE_03);

    return hisds_name_read(&chip_info, field_name, reg_value);
}
