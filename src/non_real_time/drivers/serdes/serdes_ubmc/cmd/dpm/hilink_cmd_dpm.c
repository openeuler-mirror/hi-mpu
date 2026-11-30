// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the dpm cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

u32 cmd_dpm_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;

    ret = chip_serdes_get_dpm_info(chip_id, macro_id, data_out);
    if (ret != 0) {
        HILINK_ERROR("chip %u macro %u get dpm fail, ret= 0x%x\n", chip_id, macro_id, ret);
    }

    return ret;
}
