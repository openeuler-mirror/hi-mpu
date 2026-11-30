// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is the implementation of the reg read by address.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdesreg_handle.h"
#include "hilink_api_comm.h"
#include "hilink_log.h"

/* reg_addr means reg address offset in macro */
u32 chip_serdes_read_reg_by_addr(u32 chip_id, u32 macro_id, u32 reg_addr, u32 *reg_value)
{
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};

    HILINK_CHECK_PARA(reg_value == NULL, HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA((reg_addr & 0x3) != 0, HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_03);
    return hisds_read_reg_by_addr(&chip_info, reg_addr, reg_value);
}
