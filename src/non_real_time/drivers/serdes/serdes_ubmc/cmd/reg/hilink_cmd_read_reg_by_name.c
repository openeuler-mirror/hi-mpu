// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the reg cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"
#include "hilink_cmd_common.h"

u32 cmd_read_reg_by_name_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = 0;
    u32 reg_value = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    const char *field_name = data_in->field;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 end_sds_id = data_in->cmd_para.start_sds_id + data_in->cmd_para.sds_num;
    u32 i;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_03);

    for (i = start_sds_id; i < end_sds_id; i++) {
        ret |= chip_serdes_read_reg_by_name(chip_id, macro_id, i, field_name, &reg_value);
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, ret, (void *)&reg_value, sizeof(u32)),
            HILINK_ERR_CODE_02);
    }

    return ret;
}
