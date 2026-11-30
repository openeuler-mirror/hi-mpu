// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the eye_four subcmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

u32 cmd_eye_scan_four_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id = data_in->cmd_para.start_sds_id;
    hilink_eye_scan_cfg_s *eye_scan_cfg = NULL;
    hilink_4p_eye_result_s eye_diagram = {0};

    HILINK_CHECK_PARA(sizeof(hilink_eye_scan_cfg_s) > CMD_ARRAY_BUF_SIZE, HILINK_ERR_CODE_01);

    eye_scan_cfg = (hilink_eye_scan_cfg_s *)(&data_in->ex_param);
    ret = chip_serdes_eye_scan_four_point(chip_id, macro_id, ds_id, eye_scan_cfg, &eye_diagram);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s *)data_out, ret, (void *)&eye_diagram,
        sizeof(hilink_4p_eye_result_s)), HILINK_ERR_CODE_01);

    return ret;
}
