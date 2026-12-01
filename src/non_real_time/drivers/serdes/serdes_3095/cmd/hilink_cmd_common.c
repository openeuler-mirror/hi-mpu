// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define hilink common handle functions.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_comm.h"
#include "chip_data.h"
#include "chip.h"
#include "hilink_cmd_common.h"

u32 hilink_input_para_check(const hilink_cmd_in_s *data_in, hilink_out_s *data_out, unsigned int param_mask)
{
    u32 ret = 0;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 sds_num = data_in->cmd_para.sds_num;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    chip_serdes_info_s *serdes_info = (chip_serdes_info_s *)chip_get_serdes_info(data_in->cmd_para.chip_id);

    HILINK_CHECK_ADD_BOUNDARY(start_sds_id, sds_num, end_sds_id, HILINK_ERR_CODE_01);

    if (((param_mask & NEED_CHIP_ID) != 0) && (data_in->cmd_para.chip_id >= chip_get_chip_num())) {
        HILINK_INFO("Chip id [-i] %u out of bound.\n", data_in->cmd_para.chip_id);
        goto error_ret;
    }

    if (((param_mask & NEED_MACRO_ID) != 0) && (data_in->cmd_para.macro_id >= CHIP_SERDES_ALL_MACRO_NUM)) {
        HILINK_INFO("Macro id [-s] %u out of bound.\n", data_in->cmd_para.macro_id);
        goto error_ret;
    }

    if (((param_mask & NEED_LANE_ID) != 0) && (data_in->cmd_para.macro_id < CHIP_SERDES_ALL_MACRO_NUM) &&
        (end_sds_id > serdes_info->macro_info[data_in->cmd_para.macro_id].ds_num)) {
        HILINK_INFO("Lane num [-n] %u out of bound.\n", data_in->cmd_para.sds_num);
        goto error_ret;
    }

    /* 0x3: Check whether the address is 4-byte aligned */
    if (((param_mask & NEED_ADDR) != 0) && (data_in->val & 0x3)) {
        HILINK_INFO("Wrong address [-v] %u.\n", data_in->val);
        goto error_ret;
    }
    return SERDES_OK;

error_ret:
    SERDES_SET_FIELD(ret, start_sds_id, sds_num, BIT_(sds_num) - 1);
    HILINK_CHK_RET(log_append_data_to_out((log_out_s*)(uintptr_t)data_out, ret, NULL, 0), HILINK_ERR_CODE_02);
    return SERDES_ERROR;
}