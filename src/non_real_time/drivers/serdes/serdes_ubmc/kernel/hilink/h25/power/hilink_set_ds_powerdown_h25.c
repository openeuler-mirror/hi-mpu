// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is for h25 set serdes ds power down
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"
#include "hilink_com_cfg_h25.h"
#include "hilink_comm.h"

static u32 hisds_ds_disable_h25(const chip_info_s *chip_info, u32 ds_mask)
{
    chip_info_s chip_info_tmp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_num = 0;
    u32 ret = 0;
    u32 reg_val = 0;
    u32 ds_id;

    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_01);
    for (ds_id = 0; ds_id < ds_num; ds_id++) {
        if (GET_BIT(ds_mask, ds_id) == 0) {
            continue;
        }
        chip_info_tmp.csds_id = (u8)ds_id;

        // ###第一步: 切换功耗状态到最低状态
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR17r, H25_RX_SDPI_EVENT_CMDf, 0x6);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR19r, H25_TX_SDPI_EVENT_CMDf, 0x6);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_REQf, 0x1);
        osal_us_delay(10UL);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_REQf, 0x1);
        /* wait 20*1us */
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_tmp, RX_CSR15r, H25_RX_SDPI_EVENT_ACKf, 0x1, 20, 1),
            HILINK_ERR_CODE_02);
        /* wait 20*1us */
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_tmp, TX_CSR16r, H25_TX_SDPI_EVENT_ACKf, 0x1, 20, 1),
            HILINK_ERR_CODE_03);

        // ###第二步: 关断DsSq2ClkPowerDown TXCLK LDO
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_START_ADDRf, 0x4F);
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_STARTf, 0x1);
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_STARTf, 0x0, 20, 1), /* wait 20*1us */
            HILINK_ERR_CODE_04);
        HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_tmp, TX_CSR7r, H25_TX_FSM_DONEf, 0x1, 20, 1), /* wait 20*1us */
            HILINK_ERR_CODE_05);

        // ###第三步: 关断DaulDsSq1BiasPowerDown 根据DDs状态
        if (ds_mask == 0x3) {
            // 地址对应77，DDS SQ01 powerdown seq
            ret |= hisds_write_reg(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_START_ADDRf, 0x4D);
            ret |= hisds_write_reg(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_STARTf, 0x1);
            /* 20: wait 20*1us */
            HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_tmp, TX_CSR3r, H25_TX_FSM_STARTf, 0x0, 20, 1),
                HILINK_ERR_CODE_06);
            /* 20: wait 20*1us */
            HILINK_CHK_RET(HISDS_WAIT_REG_VALUE(&chip_info_tmp, TX_CSR7r, H25_TX_FSM_DONEf, 0x1, 20, 1),
                HILINK_ERR_CODE_07);
        }

        // ###第四步: 打开SDPI Pin使能及Reload&Store EVENT_FSM_EN使能，应对1801只初始化2Lane场景 ATE及实验室场景不需要开启
        ret |= hisds_read_reg(&chip_info_tmp, DSAPI_CSR1r, H25_DS_PIN_CTRL_ENB_APIf, &reg_val);
        if (reg_val == 0) {
            ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_PIN_ENf, 1);
            ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_PIN_ENf, 1);
        }
        ret |= hisds_write_reg(&chip_info_tmp, TX_CSR20r, H25_TX_SDPI_EVENT_FSM_ENf, 0x40);
        ret |= hisds_write_reg(&chip_info_tmp, RX_CSR18r, H25_RX_SDPI_EVENT_FSM_ENf, 0x80);

        HILINK_CHK_RET(ret, HILINK_ERR_CODE_08);
    }

    return SERDES_OK;
}

u32 hisds_set_ds_powerdown_h25(const chip_info_s *chip_info, u32 ds_mask, serdes_module_e module)
{
    chip_info_s chip_info_temp = {chip_info->chip_id, chip_info->macro_id, 0, chip_info->serdes_info};
    u32 ds_num = 0;
    s32 ds_index;
    u32 ret = 0;

    HILINK_CHK_RET(hisds_ds_stop_fw_task_h25(chip_info, ds_mask), HILINK_ERR_CODE_01);

    /* 两条lane属于同一个port的时候，disablb先DS1后DS0，enable先DS0后DS1 */
    HILINK_CHK_RET(hisds_get_ds_num_h25(chip_info, &ds_num), HILINK_ERR_CODE_02);
    for (ds_index = (s32)ds_num - 1; ds_index >= 0; ds_index--) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;
        HILINK_CHK_RET(hisds_ds_pin_disable_h25(&chip_info_temp, BIT(ds_index)), HILINK_ERR_CODE_03);
    }

    for (ds_index = (s32)ds_num - 1; ds_index >= 0; ds_index--) {
        if (GET_BIT(ds_mask, ds_index) == 0) {
            continue;
        }
        chip_info_temp.csds_id = (u8)ds_index;
        HILINK_CHK_RET(hisds_ds_disable_h25(&chip_info_temp, BIT(ds_index)), HILINK_ERR_CODE_04);
    }

    return ret;
}
