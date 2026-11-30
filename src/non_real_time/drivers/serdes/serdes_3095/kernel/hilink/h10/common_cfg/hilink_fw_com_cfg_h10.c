// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of firmware common func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_comm.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h10.h"
#include "hilink_fw_data_h10.h"
#include "hilink_com_cfg_h10.h"
#include "hilink_log.h"
#include "hilink_reg_data_comm_h10.h"
#include "chip_data.h"
#include "chip.h"
#include "serdes_ker.h"
#include "hilink_fw_com_cfg_h10.h"

/* DsAdaptationApiConfig */
u32 hisds_adapt_ds_api_config_h10(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_index;

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;

        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR1r, H10_DS_ADAPT_CM_SKEW_APIf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR1r, H10_DS_ADAPT_CEPHS_ADJ_NUM_APIf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR3r, H10_DS_INIT_SQUELCH_BYPASS_APIf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR3r, H10_DS_INIT_CENTERING_FINETUNE_BYPASS_APIf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR0r, H10_DS_ADAPT_LFLOS_PROT_EN_APIf, 0x1);
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR2r, H10_DS_CTLE_INDEX_MIN_APIf, 0x0);
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR2r, H10_DS_CTLE_INDEX_MAX_APIf, 0x9);
    }

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    return SERDES_OK;
}

static u32 hisds_load_firmware_process_h10(const chip_info_s *chip_info)
{
    u32 fw_index;
    u32 fw_data;
    u32 fw_addr;
    u32 ret = 0;
    u32 rd_val, i;

    for (fw_index = 0; fw_index < H10_FW_LEN; fw_index++) {
        fw_addr = MCU_RAM_BASE_10BP + fw_index * H10_FW_REG_LEN;
        fw_data = 0;
        if (fw_index < g_hilink10_calib_adapt_fw_len) {
            fw_data = g_hilink10_calib_adapt_fw_addr[fw_index];
        }
        ret |= hisds_write_reg_by_addr(chip_info, fw_addr, fw_data);
    }

    for (i = 0; i < 0x8; i++) {
        fw_addr = MCU_RAM_BASE_10BP + i * H10_FW_REG_LEN;
        (void)hisds_read_reg_by_addr(chip_info, fw_addr, &rd_val);
        HILINK_INFO("[0x%x]=0x%x", fw_addr, rd_val);
    }

    return ret;
}

u32 hisds_load_firmware_h10(const chip_info_s *chip_info)
{
    HILINK_CHK_RET(hisds_set_mcu_reset_h10(chip_info, SERDES_RESET), HILINK_ERR_CODE_01);
    HILINK_CHK_RET(chip_apb_interface_mode_h10(chip_info, SERDES_SYNC), HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_load_firmware_process_h10(chip_info), HILINK_ERR_CODE_03);
    HILINK_CHK_RET(chip_apb_interface_mode_h10(chip_info, SERDES_ASYNC), HILINK_ERR_CODE_04);

    return SERDES_OK;
}

u32 hisds_continous_adapt_h10(chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en)
{
    u32 ret = 0;
    u32 ds_id;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        /* Enable cont adapt */
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR0r, H10_DS_CONT_ADAPT_EN_APIf, (u32)en);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }

    return SERDES_OK;
}

u32 hisds_init_adapt_h10(chip_info_s *chip_info, u32 ds_mask, serdes_enable_e en)
{
    u32 ret = 0;
    u32 ds_id;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        /* Enable init adapt */
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR0r, H10_DS_INIT_ADAPT_EN_APIf, (u32)en);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }

    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        /* 1000 * 100us : wait 100ms */
        ret |= hisds_wait_reg_value(&chip_info_tmp, H10_DSAPI_CSR0r, H10_DS_INIT_ADAPT_EN_APIf, 0, 1000, 100);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);
    }

    return SERDES_OK;
}

u32 hisds_stop_ds_fw_task_h10(const chip_info_s *chip_info, u32 ds_mask)
{
    u32 ds_num = 0;
    u32 ds_index;
    u32 ret = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR0r, H10_DSAPI_CSR0_ALLf, 0x0);
    }

    for (ds_index = 0; ds_index < ds_num; ds_index++) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_index;
        HILINK_CHK_RET(hisds_wait_reg_value(&chip_info_tmp, H10_DSAPI_CSR5r, H10_DS_DONE_STATUS_APIf,
            1, 5000, 100), HILINK_ERR_CODE_02); /* wait 5000 * 100us : 100ms */
    }

    return ret;
}

u32 hisds_set_fw_stop_api_h10(chip_info_s *chip_info, u32 ds_mask)
{
    u32 ret = 0;
    u32 ds_id;
    u32 ds_num = 0;
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};

    HILINK_CHK_RET(hisds_get_ds_num_h10(chip_info, &ds_num), HILINK_ERR_CODE_01);
    ret |= hisds_write_reg(chip_info, H10_CSAPI_CSR0r, H10_CSAPI_CSR0_ALLf, 0x0);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;
        ret |= hisds_write_reg(&chip_info_tmp, H10_DSAPI_CSR0r, H10_DSAPI_CSR0_ALLf, 0x0);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    }

    return SERDES_OK;
}

#define CHECK_DS_FSM_TIMES 1000
u32 hisds_check_ds_fsm_done_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 top_fsm_start = 0, top_fsm_done = 0, tx_fsm_start = 0, tx_fsm_done = 0;
    u32 rx_fsm_start = 0, rx_fsm_done = 0, flag, check_cnt = 0;

    do {
        ret |= hisds_read_reg(chip_info, H10_CP_CSR3r, H10_TOP_FSM_STARTf, &top_fsm_start);
        ret |= hisds_read_reg(chip_info, H10_CP_CSR7r, H10_TOP_FSM_DONEf, &top_fsm_done);
        ret |= hisds_read_reg(chip_info, H10_TX_CSR3r, H10_TX_FSM_STARTf, &tx_fsm_start);
        ret |= hisds_read_reg(chip_info, H10_TX_CSR7r, H10_TX_FSM_DONEf, &tx_fsm_done);
        ret |= hisds_read_reg(chip_info, H10_RX_CSR3r, H10_RX_FSM_STARTf, &rx_fsm_start);
        ret |= hisds_read_reg(chip_info, H10_RX_CSR7r, H10_RX_FSM_DONEf, &rx_fsm_done);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
        flag = ((top_fsm_start == 1) || (top_fsm_done == 0) || (tx_fsm_start == 1) || (tx_fsm_done == 0) ||
            (rx_fsm_start == 1) || (rx_fsm_done == 0));
        osal_us_delay(2UL);
        check_cnt++;
    } while ((flag != 0) && (check_cnt < CHECK_DS_FSM_TIMES));

    if (check_cnt >= CHECK_DS_FSM_TIMES) {
        return SERDES_ERROR;
    }

    return SERDES_OK;
}
