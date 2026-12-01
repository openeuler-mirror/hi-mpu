// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is detail implementation of the reg api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdesreg_handle.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"

u32 chip_serdes_write_reg_by_name(u32 chip_id, u32 macro_id, u32 csds_id,
    const char *field_name, u32 reg_value)
{
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, (u8)csds_id, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(field_name == NULL, HILINK_ERR_CODE_02);

    return hisds_name_write(&chip_info, field_name, reg_value);
}
