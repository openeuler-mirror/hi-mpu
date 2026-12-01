// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the fw cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"
#include "hilink_log.h"

u32 cmd_fw_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;

    ret = chip_serdes_get_fw_verison(chip_id, macro_id, data_out);
    if (ret != 0) {
        HILINK_ERROR("chip %u macro %u get serdes fw version fail, ret= 0x%x\n", chip_id, macro_id, ret);
    }

    return ret;
}

