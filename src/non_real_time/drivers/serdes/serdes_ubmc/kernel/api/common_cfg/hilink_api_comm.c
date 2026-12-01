// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of some common funcs used buy api funcs.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "hilink_log.h"
#include "chip.h"
#include "hilink_serdes.h"
#include "hilink_api_comm.h"

u32 hilink_eye_scan_check_para(const hilink_eye_scan_cfg_s *eye_scan_cfg)
{
    HILINK_CHECK_PARA(eye_scan_cfg == NULL, HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(eye_scan_cfg->eye_avg_num == 0, HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(eye_scan_cfg->eye_type >= EYE_TAP_END, HILINK_ERR_CODE_03);
    HILINK_CHECK_PARA(eye_scan_cfg->pattern_type >= EYE_PATTERN_END, HILINK_ERR_CODE_04);
    HILINK_CHECK_PARA(eye_scan_cfg->path_type > EYE_PATH_COMPOSITE, HILINK_ERR_CODE_05);
    HILINK_CHECK_PARA(eye_scan_cfg->scan_mode > EYE_SCAN_MODE_HEIGHT, HILINK_ERR_CODE_06);
    HILINK_CHECK_PARA(eye_scan_cfg->pre_tap >= EYE_PRE_TAP_END, HILINK_ERR_CODE_07);

    return SERDES_OK;
}

u32 hilink_api_check_para(chip_info_s *chip_info)
{
    u32 chip_id = chip_info->chip_id;
    u32 macro_id = chip_info->macro_id;
    u32 ds_id = chip_info->csds_id;
    chip_serdes_info_s *serdes_info = (chip_serdes_info_s*)chip_get_serdes_info(chip_id);

    HILINK_CHECK_PARA(serdes_info == NULL, HILINK_ERR_CODE_01);
    HILINK_CHECK_PARA(chip_id >= chip_get_chip_num(), HILINK_ERR_CODE_02);
    HILINK_CHECK_PARA(macro_id >= serdes_info->macro_num, HILINK_ERR_CODE_03);
    HILINK_CHECK_PARA(ds_id >= serdes_info->macro_info[macro_id].ds_num, HILINK_ERR_CODE_04);

    chip_info->serdes_info = serdes_info;
    return SERDES_OK;
}

void *hilink_api_get_function(const chip_info_s *chip_info, u32 func_id)
{
    hilink_serdes_model_e hilink_model = chip_info->serdes_info->macro_info[chip_info->macro_id].hilink_model;
    return get_hilink_function(hilink_model, func_id);
}

static void assemble_cs_init_data(const hilink_api_serdes_init_s *init_info,  hilink_macro_init_s *macro_init_info)
{
    hilink_cs_use_s *pll0_info = &(macro_init_info->cs_info[0]);
    hilink_cs_use_s *pll1_info = &(macro_init_info->cs_info[1]);

    pll0_info->serdes_rate = init_info->cs_rate_type[0];
    pll1_info->serdes_rate = init_info->cs_rate_type[1];
    pll0_info->ref_clock_sel = init_info->refclk_sel;
    pll1_info->ref_clock_sel = init_info->refclk_sel;
    pll0_info->ssc_type = (hilink_ssc_type_e)init_info->ssc_type;
    pll1_info->ssc_type = (hilink_ssc_type_e)init_info->ssc_type;

    pll0_info->use_mode = (pll0_info->use_mode == 0) ? pll1_info->use_mode : pll0_info->use_mode;
    pll1_info->use_mode = (pll1_info->use_mode == 0) ? pll0_info->use_mode : pll1_info->use_mode;
}

static void assemble_ds_init_data(const hilink_api_serdes_init_s *init_info, u32 ds_num,
    hilink_macro_init_s *macro_init_info)
{
    hilink_ds_use_s *ds_info = NULL;
    u32 lane_id;

    for (lane_id = 0; lane_id < ds_num; lane_id++) {
        if (GET_BIT(init_info->lane_mask, lane_id) == 0) {
            continue;
        }

        ds_info = &(macro_init_info->ds_info[lane_id]);
        ds_info->tx_cs_sel = GET_BIT(init_info->tx_use_cs_id, lane_id);
        ds_info->rx_cs_sel = GET_BIT(init_info->rx_use_cs_id, lane_id);
        ds_info->tx_rate = init_info->cs_rate_type[ds_info->tx_cs_sel];
        ds_info->rx_rate = init_info->cs_rate_type[ds_info->rx_cs_sel];
        ds_info->slave_en = GET_BIT(init_info->slave_en, lane_id);
        ds_info->tx_pn = GET_BIT(init_info->tx_pn_en, lane_id);
        ds_info->rx_pn = GET_BIT(init_info->rx_pn_en, lane_id);
        ds_info->tx_bitorder = GET_BIT(init_info->tx_bitorder, lane_id);
        ds_info->rx_bitorder = GET_BIT(init_info->rx_bitorder, lane_id);
        ds_info->rxtermfloating = GET_BIT(init_info->rxtermfloating, lane_id);
        ds_info->tx_cfg = init_info->tx_cfg;
        ds_info->rx_cfg = init_info->rx_cfg;
        ds_info->pam_mode = (hilink_pam_mode_e)init_info->pam_mode;
        ds_info->use_mode = (hilink_use_mode_e)init_info->use_mode;
        macro_init_info->cs_info[ds_info->tx_cs_sel].use_mode = (hilink_use_mode_e)init_info->use_mode;
        macro_init_info->cs_info[ds_info->rx_cs_sel].use_mode = (hilink_use_mode_e)init_info->use_mode;
    }
}

static void assemble_common_init_data(const hilink_api_serdes_init_s *init_info, hilink_macro_init_s *macro_init_info)
{
    macro_init_info->cs_info[0].init_type = init_info->init_type;
    macro_init_info->cs_info[1].init_type = init_info->init_type;
    macro_init_info->system_clk_khz = CHIP_SYSTEM_CLK_KHZ;
    macro_init_info->eye_lock = NULL;
    macro_init_info->handle = NULL;
    macro_init_info->app_mode = init_info->app_mode;
    macro_init_info->rsv[0] = (u8)init_info->rsv;
}

void assemble_macro_init_data(const hilink_api_serdes_init_s *init_info, u32 ds_num,
    hilink_macro_init_s *macro_init_info)
{
    assemble_common_init_data(init_info, macro_init_info);
    assemble_ds_init_data(init_info, ds_num, macro_init_info);
    assemble_cs_init_data(init_info, macro_init_info);
}
