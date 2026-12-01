// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: This file is the Implementation of the initialization api.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "chip.h"
#include "hilink_serdes.h"
#include "hilink_log.h"
#include "hilink_api_comm.h"

static u32 serdes_macro_init_process(chip_info_s *chip_info, hilink_macro_init_s *macro_init_info)
{
    u32 ret = 0;
    phisds_macro_step_init hisds_macro_step_init;
    u8 init_type = macro_init_info->cs_info[0].init_type;

    HILINK_CHK_RET(chip_serdes_mux_mode_check(chip_info->macro_id, macro_init_info->cs_info[0].use_mode),
        HILINK_ERR_CODE_01);
    if ((init_type & HILINK_INIT_MUX_STATIC_CFG) != 0) {
        HILINK_CHK_RET(chip_serdes_macro_init_pre_cfg(chip_info, macro_init_info), HILINK_ERR_CODE_02);
    }

    if ((init_type & HILINK_INIT_POWER_PIN_CFG) != 0) {
        HILINK_CHK_RET(chip_pma_power_up(chip_info, macro_init_info), HILINK_ERR_CODE_03);
    }

    if ((init_type & HILINK_INIT_CLOCK_ROUTE_CFG) != 0) {
        HILINK_CHK_RET(chip_serdes_clock_route_init(chip_info->chip_id, chip_info->macro_id,
            macro_init_info->rsv[1]), HILINK_ERR_CODE_04);
    }

    if ((init_type & HILINK_INIT_WITHOUT_POWER) != 0) {
        hisds_macro_step_init = (phisds_macro_step_init)hilink_api_get_function(chip_info, FUNC_ID_MACRO_STEP_INIT);
        if (hisds_macro_step_init == NULL) {
            HILINK_DEBUG("chip%u macro%u init fail because of no init function\n",
                chip_info->chip_id, chip_info->macro_id);
            return HILINK_ERR_CODE_05;
        }
        ret |= hisds_macro_step_init(chip_info, macro_init_info);
        if (ret != SERDES_OK) {
            HILINK_ERROR("macro %u init fail, ret=0x%x!\n", chip_info->macro_id, ret);
            return ret;
        }
    }

    HILINK_INFO("macro %u init success! init_type: 0x%x\n", chip_info->macro_id, init_type);
    return SERDES_OK;
}

/*
 * Initialize hilink macro by macro. [init_info_len] can be specified as one or more macro.
 * Clock routing must be configred before calling this initialization function.
 */
u32 chip_serdes_macro_init(u32 chip_id, const hilink_api_serdes_init_s *init_info, u32 init_info_len)
{
    u32 ret = 0;
    u32 i;
    u32 macro_id;
    u32 ds_num;
    chip_info_s chip_info = {(u8)chip_id, 0, 0, NULL};
    hilink_macro_init_s macro_init_info = {0};  /* 424byte,  if system support malloc, use it  */

    if ((chip_id >= chip_get_chip_num()) || (init_info == NULL) || (init_info_len == 0)) { /* input param check   */
        return HILINK_ERR_CODE_01;
    }
    chip_info.serdes_info = (chip_serdes_info_s*)chip_get_serdes_info(chip_id);
    macro_id = init_info[0].macro_id;
    for (i = 0; i < init_info_len; i++) {
        if (macro_id != init_info[i].macro_id) {
            ret |= serdes_macro_init_process(&chip_info, &macro_init_info);
            macro_id = init_info[i].macro_id;
            HILINK_CHK_RET(memset_s((void *)&macro_init_info, sizeof(hilink_macro_init_s), 0,
                sizeof(hilink_macro_init_s)), HILINK_ERR_CODE_02);
        }
        if (macro_id >= chip_info.serdes_info->macro_num) {
            return HILINK_ERR_CODE_03;
        }
        chip_info.macro_id = (u8)macro_id;
        ds_num = chip_info.serdes_info->macro_info[macro_id].ds_num;
        assemble_macro_init_data(init_info + i, ds_num, &macro_init_info);
    }

    ret |= serdes_macro_init_process(&chip_info, &macro_init_info);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_04);
    return ret;
}

/*
 * @brief      : Initialize hilink by mode. Only supports the initialization of one macro.
 *                step1: Get default initialization data;
 *                step2: call api[chip_serdes_macro_init] to initialize macro
 * @param [in] : usemode - macro initialization param, such as PCIe/Eth etc.
 */
u32 chip_serdes_macro_init_by_mode(u32 chip_id, u32 macro_id, hilink_use_mode_e usemode)
{
    u32 init_info_len = 0;
    hilink_api_serdes_init_s *init_info = NULL;
    chip_info_s chip_info = {(u8)chip_id, (u8)macro_id, 0, NULL};

    HILINK_CHK_RET(hilink_api_check_para(&chip_info), HILINK_ERR_CODE_01);

    init_info = chip_serdes_get_init_data_by_mode(chip_id, macro_id, usemode, &init_info_len);
    HILINK_CHK_RET(chip_serdes_macro_init(chip_id, init_info, init_info_len), HILINK_ERR_CODE_02);
    return 0;
}
