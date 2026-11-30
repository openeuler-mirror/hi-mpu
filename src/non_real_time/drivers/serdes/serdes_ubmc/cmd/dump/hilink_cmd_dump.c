// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the dump cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

u32 cmd_dumpreg_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    const char *reg_type_str[HILINK_DUMP_TYPE_END] = {"cs", "ds", "csds", "ram", "subctrl"};
    hilink_dump_type_e type = (hilink_dump_type_e)data_in->sub_cmd;
    u32 ds_id = data_in->cmd_para.start_sds_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 ret;

    HILINK_CHECK_PARA(type >= HILINK_DUMP_TYPE_END, HILINK_ERR_CODE_01);

    ret = chip_serdes_dump_reg(chip_id, macro_id, ds_id, type, (hilink_out_s*)data_out);
    if (ret != 0) {
        HILINK_ERROR("chip %u macro %u dump reg type %s failed\n", chip_id, macro_id, reg_type_str[type]);
    }

    return ret;
}
