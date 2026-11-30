// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h32 get_fw_version func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_comm.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_fw_data_h10.h"
#include "hilink_reg_data_comm_h10.h"
#include "serdes_ker.h"

#define HILINK_FW_VER_MAX_LEN      32
#define HILINK_FW_VER_OFFSET  0x3FD0

u32 hisds_get_fw_version_h10(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 reg_value = 0;
    u32 reg_addr;
    u32 char_tmp;
    u32 offset;
    u32 i;

    HILINK_CHK_RET(log_append_str_to_out((hilink_out_s *)result, 0, "FW_VER:"), HILINK_ERR_CODE_01);
    for (i = 0; i < HILINK_FW_VER_MAX_LEN; i++) {
        reg_addr = (MCU_RAM_BASE_10BP + HILINK_FW_VER_OFFSET) + (i * H10_FW_REG_LEN);
        HILINK_CHK_RET(hisds_read_reg_by_addr(chip_info, reg_addr, &reg_value), HILINK_ERR_CODE_02);
        for (offset = 0; offset < H10_FW_REG_OFFSET; offset += H10_FW_REG_BIT_OFFSET) {
            char_tmp = SERDES_GET_FIELD(reg_value, offset, H10_FW_REG_BIT_OFFSET);
            if (char_tmp == 0) {
                return SERDES_OK;
            }
            HILINK_CHK_RET(log_append_str_to_out((hilink_out_s *)result, 0, "%c", (char)char_tmp), HILINK_ERR_CODE_03);
        }
    }

    return SERDES_OK;
}
