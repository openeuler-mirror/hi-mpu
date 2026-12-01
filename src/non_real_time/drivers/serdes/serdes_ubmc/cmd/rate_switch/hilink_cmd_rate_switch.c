// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the rate_switch cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_log.h"
#include "hilink_cmd_common.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

typedef struct {
    unsigned int use_mode;
    unsigned int rate;
    unsigned int txrx; /* 0:txrx 1:tx 2:rx */
} hilink_rate_switch_param_s;

u32 cmd_rate_switch_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 start_lane_id = data_in->cmd_para.start_sds_id;
    u32 lane_num = data_in->cmd_para.sds_num;
    hilink_rate_switch_param_s *rate_para = (hilink_rate_switch_param_s*)(data_in->field);
    u32 dstx_mask = 0;
    u32 dsrx_mask = 0;
    u32 ds_mask = 0;
    u32 speed;
    u32 i;
    u32 ret;

    HILINK_CHECK_PARA(rate_para == NULL, HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(rate_para->txrx > 0x2, HILINK_ERR_CODE_02); /* 0x2: rx */

    HILINK_CHK_RET(hilink_input_para_check(data_in, data_out, NEED_LANE_ID), HILINK_ERR_CODE_03);
    for (i = start_lane_id; i < start_lane_id + lane_num; i++) {
        if (rate_para->txrx == 0) { /* 0:txrx */
            SET_BIT(dstx_mask, i);
            SET_BIT(dsrx_mask, i);
        } else if (rate_para->txrx == 1) { /* 1:tx */
            SET_BIT(dstx_mask, i);
        } else { /* 2:rx */
            SET_BIT(dsrx_mask, i);
        }
        SET_BIT(ds_mask, i);
    }

    /* 涉及上层控制器控制的切功耗或者切控制权前需要切换控制模式为寄存器控制 */
    ret = chip_serdes_ctrl_mode_switch(chip_id, macro_id, ds_mask, HILINK_CTRL_MODE_REG);
    speed = rate_para->rate;
    ret |= chip_serdes_datarate_switch(chip_id, macro_id, dstx_mask, dsrx_mask, speed);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, ret, (void *)&dstx_mask, sizeof(u32)),
        HILINK_ERR_CODE_04);
    HILINK_CHK_RET(log_append_data_to_out((hilink_out_s*)data_out, ret, (void *)&dsrx_mask, sizeof(u32)),
        HILINK_ERR_CODE_05);

    return ret;
}
