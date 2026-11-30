// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of the init cmd.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "chip.h"
#include "chip_data.h"
#include "hilink_comm.h"
#include "hilink_cmd_type.h"
#include "hilink_cmd_parse.h"

typedef struct {
    unsigned int reuse_mode : 8; /* <hilink_use_mode_e */
    unsigned int ssc_type : 8;
    unsigned int pll0_rate : 8;
    unsigned int pll1_rate : 8;
    unsigned int pll_id : 8; /* <0,1 */
    unsigned int rate : 8;
    unsigned int app_mode : 8;
    unsigned int init_type : 8;
    unsigned int work_mode : 8;
    unsigned int clock_route_mode : 8;
    unsigned int rsvd : 16;
} hilink_reuse_param_s;

u32 cmd_hilink_init_process(const hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    u32 i;
    u32 chip_id = data_in->cmd_para.chip_id;
    u32 macro_id = data_in->cmd_para.macro_id;
    u32 init_info_len = 0;
    hilink_api_serdes_init_s *p_init_info;
    hilink_reuse_param_s *reuse_param = (hilink_reuse_param_s*)data_in->field;
    u32 clock_route_mode;
    u32 ret;

    HILINK_CHECK_PARA(chip_id >= chip_get_chip_num(), HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(macro_id >= CHIP_SERDES_ALL_MACRO_NUM, HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(reuse_param == NULL, HILINK_ERR_CODE_03);
    HILINK_CHECK_PARA(reuse_param->reuse_mode >= HILINK_USE_MODE_END, HILINK_ERR_CODE_04);
    HILINK_CHECK_PARA(reuse_param->app_mode >= H10_APP_MODE_END, HILINK_ERR_CODE_05);
    HILINK_CHECK_PARA(reuse_param->work_mode >= H25_PCIE_MODE_END, HILINK_ERR_CODE_06);

    clock_route_mode = (u32)reuse_param->clock_route_mode;
    if (clock_route_mode != 0xFF) { /* 0xFF: initial value of clock_route_mode */
        ret = chip_serdes_clock_route_init(chip_id, macro_id, clock_route_mode);
        HILINK_INFO("chip %u clock route init as mode %u %s\n",
            chip_id, clock_route_mode, ret == 0 ? "successful" : "failed");
        HILINK_CHK_RET(log_append_data_to_out((log_out_s*)(uintptr_t)data_out, ret, NULL, 0), HILINK_ERR_CODE_10);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_08);
    }

    p_init_info = chip_serdes_get_init_data_by_mode(chip_id, macro_id,
        (hilink_use_mode_e)reuse_param->reuse_mode, &init_info_len);
    HILINK_CHECK_PARA(p_init_info == NULL, HILINK_ERR_CODE_09);

    for (i = 0; i < init_info_len; i++) {
        p_init_info[i].init_type = (u8)reuse_param->init_type;
        p_init_info[i].rsv = (u16)reuse_param->work_mode;
        p_init_info[i].app_mode = (u8)reuse_param->app_mode;

        if (reuse_param->ssc_type != 0xFF) {
            p_init_info[i].ssc_type = (u8)reuse_param->ssc_type;
        }
        if (reuse_param->rate != 0) {
            p_init_info[i].cs_rate_type[0] = (u8)reuse_param->rate;
            p_init_info[i].cs_rate_type[1] = (u8)reuse_param->rate;
        } else if ((reuse_param->pll0_rate != 0) && (reuse_param->pll1_rate != 0)) {
            p_init_info[i].tx_use_cs_id = (u8)reuse_param->pll_id;
            p_init_info[i].rx_use_cs_id = (u8)reuse_param->pll_id;
            p_init_info[i].cs_rate_type[0] = (u8)reuse_param->pll0_rate;
            p_init_info[i].cs_rate_type[1] = (u8)reuse_param->pll1_rate;
        }
    }

    ret = chip_serdes_macro_init(chip_id, p_init_info, init_info_len);
    HILINK_CHK_RET(log_append_data_to_out((log_out_s*)(uintptr_t)data_out, ret, NULL, 0), HILINK_ERR_CODE_11);

    return ret;
}
