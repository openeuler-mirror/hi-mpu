// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the maininfo cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "serdes_usr_api.h"
#include "hilink_log.h"
#include "hilink_cmd_common.h"
#include "hilink_comm.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

static u32 cmd_query_brief_info(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = SERDES_OK;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 sds_num = data_in->cmd_para.sds_num;
    u32 ds_id;
    hilink_brief_info_s brief_info = {0};

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);
    for (ds_id = start_sds_id; ds_id < start_sds_id + sds_num; ds_id++) {
        HILINK_CHK_RET(memset_s(&brief_info, sizeof(hilink_brief_info_s), 0, sizeof(hilink_brief_info_s)),
            HILINK_ERR_CODE_02);
        brief_info.usemode = 0xF;
        brief_info.rate = 0x3F;
        brief_info.power = 0xF;
        brief_info.los = 0x1;
        ret = chip_serdes_get_maininfo(chip_id, macro_id, ds_id, &brief_info);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);
        HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, (ret == 0 ? 0 : 1) << ds_id, (void *)&brief_info,
            sizeof(hilink_brief_info_s)), HILINK_ERR_CODE_04);
    }

    return ret;
}

static u32 cmd_query_key_info(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id = data_in->cmd_para.start_sds_id;

    ret = chip_serdes_get_maininfo_ultra(chip_id, macro_id, ds_id, (hilink_out_s*)data_out);

    return ret;
}

static u32 cmd_health_detect(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 ds_id = data_in->cmd_para.start_sds_id;

    ret = chip_serdes_health_detect(chip_id, macro_id, ds_id, (hilink_out_s*)data_out);

    return ret;
}
static u32 cmd_get_adapt_log(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 ret = SERDES_OK;
    u32 start_sds_id = data_in->cmd_para.start_sds_id;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 grab_time = data_in->val;
    u32 sds_num = data_in->cmd_para.sds_num;

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_CHIP_ID | NEED_MACRO_ID | NEED_LANE_ID),
        HILINK_ERR_CODE_01);
    ret |= chip_serdes_get_maininfo_adapt_log(chip_id, macro_id, start_sds_id, sds_num, grab_time);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);

    return ret;
}


u32 cmd_main_info_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    switch (data_in->sub_cmd) {
        case 0: /* 0: brief_info */
            return cmd_query_brief_info(data_in, data_out);
        case 1: /* 1: key_info */
            return cmd_query_key_info(data_in, data_out);
        case 2: /* 2: health detect */
            return cmd_health_detect(data_in, data_out);
        case 3: /* 3: get adtp log */
            return cmd_get_adapt_log(data_in, data_out);
        default:
            return HILINK_ERR_CODE_01;
    }
}
