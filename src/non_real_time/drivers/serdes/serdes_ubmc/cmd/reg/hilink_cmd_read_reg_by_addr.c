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

u32 cmd_read_reg_by_addr_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 reg_addr = data_in->addr;
    u32 reg_value = 0;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;

    ret = chip_serdes_read_reg_by_addr(chip_id, macro_id, reg_addr, &reg_value);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)(void *)data_out, ret, (void *)&reg_value, sizeof(u32)),
        HILINK_ERR_CODE_01);

    return ret;
}
