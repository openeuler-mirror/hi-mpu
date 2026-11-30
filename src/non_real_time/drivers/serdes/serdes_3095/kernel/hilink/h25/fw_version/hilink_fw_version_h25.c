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
#include "hilink_fw_data_h25.h"
#include "hilink_reg_data_comm_h25.h"
#include "serdes_ker.h"

#define HILINK_FW_VER_MAX_LEN      32
#define HILINK_CALIB_FW_VER_OFFSET  0x80
#define HILINK_ADAPT_FW_VER_OFFSET  0x8C10

static void get_version_str(u32 value)
{
    u32 offset;
    u32 char_tmp;

    for (offset = 0; offset < FW_REG_OFFSET; offset += FW_REG_BIT_OFFSET) {
        char_tmp = SERDES_GET_FIELD(value, offset, FW_REG_BIT_OFFSET);
        if (char_tmp == 0) {
            HILINK_INFO("\n");
            break;
        }
        HILINK_INFO("%c", (char)char_tmp);
    }
}

u32 hisds_get_fw_version_h25(const chip_info_s *chip_info, hilink_out_s *result)
{
    u32 fw_ver_ofst[] = {HILINK_CALIB_FW_VER_OFFSET, HILINK_ADAPT_FW_VER_OFFSET};
    u32 reg_value = 0;
    u32 reg_addr;
    u32 i, j;

    HILINK_INFO("FW_VER:");
    for (j = 0; j < 2; j++) { /* 2: 2 fw */
        for (i = 0; i < HILINK_FW_VER_MAX_LEN; i++) {
            reg_addr = (MCU_RAM_BASE_25BP + fw_ver_ofst[j]) + (i * FW_REG_LEN);
            HILINK_CHK_RET(hisds_read_reg_by_addr(chip_info, reg_addr, &reg_value), HILINK_ERR_CODE_02);
            get_version_str(reg_value);
        }
    }

    return SERDES_OK;
}
