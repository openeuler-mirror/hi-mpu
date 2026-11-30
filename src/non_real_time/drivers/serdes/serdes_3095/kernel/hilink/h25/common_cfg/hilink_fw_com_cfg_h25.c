// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of hilink init func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_com_cfg_h25.h"
#include "hilink_reg_data_comm_h25.h"
#include "hilink_log.h"
#include "hilink_fw_data_h25.h"
#include "chip_data.h"
#include "serdes_ker.h"
#include "hilink_fw_com_cfg_h25.h"

static u32 hisds_get_fsm_done_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_index;
    u32 ds_num = chip_info->serdes_info->macro_info[chip_info->macro_id].ds_num;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 tx_fsm = 0, rx_fsm = 0, top_fsm = 0;

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        ret |= hisds_read_reg(&chip_info_tmp, TX_CSR7r, H25_TX_FSM_DONEf, &tx_fsm);
        ret |= hisds_read_reg(&chip_info_tmp, RX_CSR7r, H25_RX_FSM_DONEf, &rx_fsm);
        ret |= hisds_read_reg(&chip_info_tmp, CP_CSR7r, H25_TOP_FSM_DONEf, &top_fsm);
        if ((tx_fsm == 0) || (rx_fsm == 0) || (top_fsm == 0) || (ret != 0)) {
            return SERDES_ERROR;
        }
    }

    return SERDES_OK;
}

static u32 hisds_wait_fw_fsm_done_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 check_cnt = 0;
    u32 fsm_done;

    do {
        osal_us_delay(10UL);
        check_cnt++;
        fsm_done = hisds_get_fsm_done_h25(chip_info, ds_mask);
    } while (fsm_done != SERDES_OK && check_cnt < 10000); /* 10000: check_cnt */

    if (fsm_done != SERDES_OK || check_cnt >= 100) { /* 100: check_cnt */
        HILINK_ERROR("fsm_done=%u, check_cnt=%u\n", fsm_done, check_cnt);
        return SERDES_ERROR;
    }

    return SERDES_OK;
}

static u32 hisds_load_firmware_process_h25(const chip_info_s *chip_info)
{
    u32 fw_index;
    u32 fw_data;
    u32 fw_addr;
    u32 ret = 0;
    u32 rd_val, i;

    for (fw_index = 0; fw_index < FW_LEN; fw_index++) {
        fw_addr = MCU_RAM_BASE_25BP + fw_index * FW_REG_LEN;
        fw_data = 0;
        if (fw_index < g_hilink25_calib_adapt_fw_len) {
            fw_data = g_hilink25_calib_adapt_fw_addr[fw_index];
        }
        ret |= hisds_write_reg_by_addr(chip_info, fw_addr, fw_data);
    }

    for (i = 0; i < 0x8; i++) {
        fw_addr = MCU_RAM_BASE_25BP + i * FW_REG_LEN;
        (void)hisds_read_reg_by_addr(chip_info, fw_addr, &rd_val);
        HILINK_INFO("[0x%x]=0x%x", fw_addr, rd_val);
    }

    HILINK_INFO("h25 load_firmware success");
    return ret;
}

u32 hisds_load_firmware_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    HILINK_CHK_RET(hisds_set_mcu_reset_h25(chip_info, SERDES_RESET), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_wait_fw_fsm_done_h25(chip_info, H25_FULL_LANE_MASK), HILINK_ERR_CODE_02);
    ret |= hisds_write_reg(chip_info, CP_CSR16r, H25_CP_SRAM1_RETURN_CNTf, 0x1);
    ret |= hisds_write_reg(chip_info, CP_CSR16r, H25_CP_SRAM0_RETURN_CNTf, 0x1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);
    HILINK_CHK_RET(hisds_load_firmware_process_h25(chip_info), HILINK_ERR_CODE_04);

    return SERDES_OK;
}

u32 hisds_adapt_ds_api_config_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_index;

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR3r, H25_DSAPI_CSR3_ALLf, 0x8);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR4r, H25_DSAPI_CSR4_ALLf, 0x3D0021C0);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR5r, H25_DSAPI_CSR5_ALLf, 0x504EFBE0);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR6r, H25_DSAPI_CSR6_ALLf, 0x400A580);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR7r, H25_DSAPI_CSR7_ALLf, 0x64BDB88C);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR8r, H25_DSAPI_CSR8_ALLf, 0x400);
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR9r, H25_DSAPI_CSR9_ALLf, 0x0);
    }

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    return SERDES_OK;
}

u32 hisds_adapt_cs_cont_api_config_h25(const chip_info_s *chip_info)
{
    return hisds_write_reg(chip_info, CSAPI_CSR0r, H25_CS_TEMPERATURE_UPDATE_EN_APIf, 0x1);
}

u32 hisds_continous_adapt_h25(const chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en)
{
    u32 ret = 0;
    u32 ds_id;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        /* Enable cont adapt */
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR0r, H25_DS_CONT_ADAPT_EN_APIf, (u32)en);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }
    return SERDES_OK;
}

u32 hisds_init_adapt_h25(const chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en)
{
    u32 ret = 0;
    u32 ds_id;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        /* Enable init adapt */
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR0r, H25_DS_INIT_ADAPT_EN_APIf, (u32)en);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }

    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        /* 600 * 1000us : wait 600ms */
        ret |= hisds_wait_reg_value(&chip_info_tmp, DSAPI_CSR0r, H25_DS_INIT_ADAPT_EN_APIf, 0, 600, 1000);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);
    }
    return SERDES_OK;
}

u32 hisds_stop_fw_task_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ds_num = 0;
    u32 ds_index;
    u32 ret = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    if (GET_BIT(ds_mask, DS_MAX_NUM) != 0) {
        ret |= hisds_write_reg(chip_info, CSAPI_CSR0r, H25_CSAPI_CSR0_ALLf, 0x0);
        HILINK_CHK_RET(hisds_wait_reg_value(chip_info, CSAPI_CSR5r, H25_CS_DONE_STATUS_APIf,
            1, 5000, 100), HILINK_ERR_CODE_01); /* wait 5000 * 100us : 500ms */
    }

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_02);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR0r, H25_DSAPI_CSR0_ALLf, 0x0);
    }

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, DSAPI_CSR11r, H25_DS_DONE_STATUS_APIf,
            1, 5000, 100), HILINK_ERR_CODE_03); /* wait 5000 * 100us : 500ms */
    }

    return ret;
}

u32 g_save_task_en_api[3] = {0}; /* 3: 0-ds0, 1-ds1, 2-cs */
static u32 hisds_save_task_en_api_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_id;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    if (GET_BIT(ds_mask, DS_MAX_NUM) != 0) {
        ret |= hisds_read_reg(chip_info, CSAPI_CSR0r, H25_CSAPI_CSR0_ALLf, &g_save_task_en_api[2]); /* 2: cs index */
    }

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        ret |= hisds_read_reg(&chip_info_tmp, DSAPI_CSR0r, H25_DSAPI_CSR0_ALLf, &g_save_task_en_api[ds_id]);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }

    return SERDES_OK;
}

static u32 hisds_restore_task_en_api_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_id;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    if (GET_BIT(ds_mask, DS_MAX_NUM) != 0) {
        ret |= hisds_write_reg(chip_info, CSAPI_CSR0r, H25_CSAPI_CSR0_ALLf, g_save_task_en_api[2]); /* 2: cs index */
    }

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        ret |= hisds_write_reg(&chip_info_tmp, DSAPI_CSR0r, H25_DSAPI_CSR0_ALLf, g_save_task_en_api[ds_id]);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }

    return SERDES_OK;
}

static u32 hisds_fsm_irq_ctrl_h25(const chip_info_s *chip_info, u32 ds_mask, serdes_enable_e enable)
{
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_num = 0;
    u32 ret = 0;
    u32 ds_id;

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR75r, H25_RX_DIG_SPARE0f, (u32)enable);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }

    return SERDES_OK;
}

u32 hisds_ds_stop_fw_task_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    HILINK_CHK_RET(hisds_save_task_en_api_h25(chip_info, ds_mask), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_stop_fw_task_h25(chip_info, ds_mask), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_fsm_irq_ctrl_h25(chip_info, ds_mask, 0x1), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

u32 hisds_ds_start_fw_task_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    HILINK_CHK_RET(hisds_restore_task_en_api_h25(chip_info, ds_mask), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(hisds_fsm_irq_ctrl_h25(chip_info, ds_mask, 0x0), HILINK_ERR_CODE_02);

    return SERDES_OK;
}

u32 hisds_dfx_flow_in_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 core_wait = 0;

    ret = hisds_read_reg(chip_info, CP_CSR33r, H25_CORE_WAITf, &core_wait);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    if (core_wait == 0) {
        HILINK_CHK_RET(hisds_ds_stop_fw_task_h25(chip_info, ds_mask), HILINK_ERR_CODE_02);
    }
    HILINK_CHK_RET(hisds_wait_fw_fsm_done_h25(chip_info, ds_mask), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

u32 hisds_dfx_flow_out_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 core_wait = 0;

    ret = hisds_read_reg(chip_info, CP_CSR33r, H25_CORE_WAITf, &core_wait);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    if (core_wait == 0) {
        HILINK_CHK_RET(hisds_ds_start_fw_task_h25(chip_info, ds_mask), HILINK_ERR_CODE_02);
    }

    return SERDES_OK;
}

u32 g_tx_sdpi_event_fsm_en[2] = {0}; /* 2: 2 lane at most */
u32 g_rx_sdpi_event_fsm_en[2] = {0}; /* 2: 2 lane at most */

static u32 hisds_switch_mclk_to_sysclk_h25(const chip_info_s *chip_info, u32 offset, u32 check_val)
{
    u32 ret = 0, check_cnt = 0;
    u32 mclk_clk_sel = 0, pll_sel = 0;

    ret |= hisds_read_reg(chip_info, CP_CSR21r, H25_MCLK_CLK_SELf, &mclk_clk_sel);
    ret |= hisds_read_reg(chip_info, TX_CSR51r, H25_DSCP_SPINECLK_SELf, &pll_sel);
    if (GET_BIT(mclk_clk_sel, pll_sel) == check_val) {
        ret |= hisds_write_reg(chip_info, CP_CSR3r, H25_TOP_FSM_START_ADDRf, offset + pll_sel);
        ret |= hisds_write_reg(chip_info, CP_CSR3r, H25_TOP_FSM_STARTf, 0x1);
    }
    do {
        osal_us_delay(1);
        check_cnt++;
        ret |= hisds_read_reg(chip_info, CP_CSR21r, H25_MCLK_CLK_SELf, &mclk_clk_sel);
    } while ((GET_BIT(mclk_clk_sel, pll_sel) == check_val) && (check_cnt < 50)); /* 50: wait times */
    if (check_cnt >= 50) { /* 50: wait times */
        HILINK_ERROR("DsPinDisable err, ds %u cs %u switch mclk to sys fail", chip_info->csds_id, pll_sel);
        return HILINK_ERR_CODE_01;
    }

    return SERDES_OK;
}

static u32 hisds_ds_pin_disable_step1_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, TX_CSR12r, H25_TX_FSM_CLRf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR12r, H25_RX_FSM_CLRf, 0x1);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    /* 100: wait 100*1 us */
    HILINK_CHK_RET(hisds_wait_reg_value(chip_info, RX_CSR7r, H25_RX_FSM_DONEf, 1, 100, 1), HILINK_ERR_CODE_02);
    /* 100: wait 100*1 us */
    HILINK_CHK_RET(hisds_wait_reg_value(chip_info, TX_CSR7r, H25_TX_FSM_DONEf, 1, 100, 1), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

static u32 hisds_ds_pin_disable_step4_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, ADAP_CSR0r, H25_ADAP_SDPI_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, ADAP_CSR1r, H25_MUBS_CLR_ENf, 0x1);

    return ret;
}

static u32 hisds_ds_pin_disable_step5_h25(const chip_info_s *chip_info)
{
    u32 tx_sdpi_event_enable_sta = 0, rx_sdpi_event_enable_sta = 0;
    u32 ret = 0;

    ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_ENABLE_STATUSf, &tx_sdpi_event_enable_sta);
    ret |= hisds_read_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_ENABLE_STATUSf, &rx_sdpi_event_enable_sta);
    if (tx_sdpi_event_enable_sta) {
        ret |= hisds_write_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, 0x0);
        ret |= hisds_write_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, 0x1);
    }
    if (rx_sdpi_event_enable_sta) {
        ret |= hisds_write_reg(chip_info, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, 0x0);
        ret |= hisds_write_reg(chip_info, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, 0x1);
    }

    return ret;
}

static u32 hisds_ds_pin_disable_step8_tx_h25(const chip_info_s *chip_info)
{
    u32 tx_fsm_done = 0, tx_sdpi_event_req = 0x1, tx_fsm_curr_fw = 0x1;
    u8 ds_id = chip_info->csds_id;
    u32 check_cnt = 0;
    u32 curr_fw = 0;
    u32 ret = 0;

    ret |= hisds_read_reg(chip_info, TX_CSR16r, H25_TX_FSM_CURR_FWf, &curr_fw);
    if (curr_fw == 0x4) { /* 当前仲裁器状态为SDPI事件请求 */
        ret |= hisds_write_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, 0x0);
        ret |= hisds_write_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf,
            g_tx_sdpi_event_fsm_en[ds_id] | 0x80);
        ret |= hisds_write_reg(chip_info, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, 0xF0000000);
        ret |= hisds_write_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_REQf, 0x1);
        ret |= hisds_write_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, 0x0);
        ret |= hisds_write_reg(chip_info, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, 0x1);
    } else if (curr_fw == 0x1) {
        ret |= hisds_write_reg(chip_info, TX_CSR12r, H25_TX_FSM_CLRf, 0x0);
        ret |= hisds_write_reg(chip_info, TX_CSR3r, H25_TX_FSM_START_ADDRf, 27); /* 27: addr */
        ret |= hisds_write_reg(chip_info, TX_CSR3r, H25_TX_FSM_STARTf, 0x1);
    } else if (curr_fw != 0) {
        HILINK_ERROR("DsPinDisable err, ds %u tx curr_fw %u", ds_id, curr_fw);
        return HILINK_ERR_CODE_01;
    }

    check_cnt = 0;
    do {
        osal_us_delay(1);
        check_cnt++;
        ret |= hisds_read_reg(chip_info, TX_CSR7r, H25_TX_FSM_DONEf, &tx_fsm_done);
        ret |= hisds_read_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_REQf, &tx_sdpi_event_req);
        ret |= hisds_read_reg(chip_info, TX_CSR16r, H25_TX_FSM_CURR_FWf, &tx_fsm_curr_fw);
    } while ((tx_fsm_done == 0 || tx_sdpi_event_req == 1 || tx_fsm_curr_fw != 0) && (check_cnt < 20)); /* 20: cnt */
    if (check_cnt >= 20) { /* 20: cnt */
        HILINK_ERROR("DsPinDisable err, ds %u tx blank event fail", ds_id);
        return HILINK_ERR_CODE_02;
    }

    return ret;
}

static u32 hisds_ds_pin_disable_step8_rx_h25(const chip_info_s *chip_info)
{
    u32 rx_fsm_done = 0, rx_sdpi_event_req = 0x1, rx_fsm_curr_fw = 0x1;
    u8 ds_id = chip_info->csds_id;
    u32 check_cnt = 0;
    u32 curr_fw = 0;
    u32 ret = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR15r, H25_RX_FSM_CURR_FWf, &curr_fw);
    if (curr_fw == 0x4) { /* 当前仲裁器状态为SDPI EVENT事件 */
        ret |= hisds_write_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, 0x0);
        ret |= hisds_write_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf,
            g_rx_sdpi_event_fsm_en[ds_id] | 0x100);
        ret |= hisds_write_reg(chip_info, RX_CSR17r, H25_RX_SDPI_EVENT_CMDf, 0xF0000000);
        ret |= hisds_write_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_REQf, 0x1);
        ret |= hisds_write_reg(chip_info, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, 0x0);
        ret |= hisds_write_reg(chip_info, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, 0x1);
    } else if (curr_fw == 0x1) { /* 前仲裁器状态为寄存器启动 */
        ret |= hisds_write_reg(chip_info, RX_CSR12r, H25_RX_FSM_CLRf, 0x0);
        ret |= hisds_write_reg(chip_info, RX_CSR3r, H25_RX_FSM_START_ADDRf, 27); /* 27: addr */
        ret |= hisds_write_reg(chip_info, RX_CSR3r, H25_RX_FSM_STARTf, 0x1);
    } else if (curr_fw != 0) {
        HILINK_ERROR("DsPinDisable err, ds %u tx curr_fw %u", ds_id, curr_fw);
        return HILINK_ERR_CODE_01;
    }

    check_cnt = 0;
    do {
        osal_us_delay(1);
        check_cnt++;
        ret |= hisds_read_reg(chip_info, RX_CSR7r, H25_RX_FSM_DONEf, &rx_fsm_done);
        ret |= hisds_read_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_REQf, &rx_sdpi_event_req);
        ret |= hisds_read_reg(chip_info, RX_CSR15r, H25_RX_FSM_CURR_FWf, &rx_fsm_curr_fw);
    } while ((rx_fsm_done == 0 || rx_sdpi_event_req == 1 || rx_fsm_curr_fw != 0) && (check_cnt < 20)); /* 20: cnt */
    if (check_cnt >= 20) { /* 20: cnt */
        HILINK_ERROR("DsPinDisable err, ds %u rx blank event fail", ds_id);
        return HILINK_ERR_CODE_02;
    }

    return ret;
}

u32 hisds_ds_pin_disable_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_num = 0, ret = 0, ds_id;

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;

        /* 第一步: *_FSM_CLR 停止tx/rx状态机工作 */
        HILINK_CHK_RET(hisds_ds_pin_disable_step1_h25(&chip_info_tmp), HILINK_ERR_CODE_02);

        /* 第二步: 等待500us，确保当前ds发起的top状态机任务全部执行完成 */
        osal_us_delay(500UL);

        /* 第三步: 配置ADAP寄存器前先切换Mclk来源至Sys clk, SATA不涉及 */
        HILINK_CHK_RET(hisds_switch_mclk_to_sysclk_h25(&chip_info_tmp, 0x54, 0x1), HILINK_ERR_CODE_03);

        /* 第四步: 切断适配器pin使能 */
        HILINK_CHK_RET(hisds_ds_pin_disable_step4_h25(&chip_info_tmp), HILINK_ERR_CODE_04);

        /* 第五步: 如果因为CLR导致EVENT事件中断，此时外部*_EVENT_ACK写0写1 让EVENT_REQ拉低 */
        HILINK_CHK_RET(hisds_ds_pin_disable_step5_h25(&chip_info_tmp), HILINK_ERR_CODE_05);

        /* 第六步: 解除FSM CLR状态 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR12r, H25_TX_FSM_CLRf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR12r, H25_RX_FSM_CLRf, 0x0);
        /* 第七步: 保存EVENT FSM配置，待Enable流程中会将该值恢复回来 */
        ret |= hisds_read_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, &g_tx_sdpi_event_fsm_en[ds_id]);
        ret |= hisds_read_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, &g_rx_sdpi_event_fsm_en[ds_id]);
        /* 第八步: 根据仲裁器指示的事件来源，再重新执行一次对应的空事件 */
        HILINK_CHK_RET(hisds_ds_pin_disable_step8_tx_h25(&chip_info_tmp), HILINK_ERR_CODE_06);
        HILINK_CHK_RET(hisds_ds_pin_disable_step8_rx_h25(&chip_info_tmp), HILINK_ERR_CODE_07);
        ret |= hisds_write_reg(chip_info, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, g_tx_sdpi_event_fsm_en[ds_id]);
        ret |= hisds_write_reg(chip_info, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, g_rx_sdpi_event_fsm_en[ds_id]);

        /* 第九步: 配置*_SDPI_READY SDPI不再接收新的请求 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR16r, H25_TX_SDPI_READYf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR15r, H25_RX_SDPI_READYf, 0x0);
        /* 第十步: 关闭event Pin使能 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, 0x0);
        /* 第十一步: 将功耗状态置为P0，DsDisable可以执行完整的P0到P1.2的彻底下电 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR21r, H25_TX_CURR_POWER_STATUSf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR15r, H25_RX_CURR_POWER_STATUSf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR22r, H25_RX_CDR_SOFT_RSTNf, 0x0);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_08);
    }

    return SERDES_OK;
}

u32 hisds_ds_pin_enable_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_num = 0;
    u32 ds_id;
    u32 ds_pin_ctrl_enb_api = 0;

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        /* 第一步: PCIe场景 将功耗状态切换至P1。PCIe初始建链，Serdes功耗状态为P1 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, 0x2);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR17r, H25_RX_SDPI_EVENT_CMDf, 0x2);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_REQf, 0x1);
        osal_us_delay(10UL);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_REQf, 0x1);
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, 0x1,
            12, 10), HILINK_ERR_CODE_02); /* wait 12*10us */
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, 0x1,
            12, 10), HILINK_ERR_CODE_03); /* wait 12*10us */
        /* 第二步: 配置*_SDPI_READY SDPI接收新的请求，打开EVENT Pin使能 */
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR16r, H25_TX_SDPI_READYf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR15r, H25_RX_SDPI_READYf, 0x1);

        ret |= hisds_read_reg(&chip_info_tmp, DSAPI_CSR1r, H25_DS_PIN_CTRL_ENB_APIf, &ds_pin_ctrl_enb_api);
        if (ds_pin_ctrl_enb_api == 0) {
            ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, 0x1);
            ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, 0x1);
        }

        /* 第三步: 配置*_SDPI_READY SDPI接收新的请求，打开EVENT Pin使能 */
        HILINK_CHK_RET(hisds_switch_mclk_to_sysclk_h25(&chip_info_tmp, 0x54, 0x1), HILINK_ERR_CODE_04);

        /* 第四步: 开启适配器pin使能 */
        ret |= hisds_write_reg(&chip_info_tmp, ADAP_CSR0r, H25_ADAP_SDPI_ENf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, ADAP_CSR1r, H25_MUBS_CLR_ENf, 0x0);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_05);

        /* 第五步: 配置完ADAP寄存器后切换Mclk来源至cs */
        HILINK_CHK_RET(hisds_switch_mclk_to_sysclk_h25(&chip_info_tmp, 0x56, 0x0), HILINK_ERR_CODE_06);
    }

    return SERDES_OK;
}