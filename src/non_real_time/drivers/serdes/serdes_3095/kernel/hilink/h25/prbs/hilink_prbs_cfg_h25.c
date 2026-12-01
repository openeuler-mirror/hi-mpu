// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h25 prbs cfg func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_serdes.h"
#include "hilink_comm.h"
#include "hilink_log.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_com_cfg_h25.h"

u32 g_prbs_save_regs[2] = {0}; /* 2: reg num */

static u32 hisds_get_prbs_type_h25(const chip_info_s *chip_info, serdes_prbs_type_e *prbs_type, u32 reg_id,
    u32 prbs_en, u32 prbs_patt_sel)
{
    serdes_prbs_type_e type[] = {
        SERDES_PRBS_PRBS7, SERDES_PRBS_PRBS9, SERDES_PRBS_PRBS10, SERDES_PRBS_PRBS11, SERDES_PRBS_PRBS15,
        SERDES_PRBS_PRBS20, SERDES_PRBS_PRBS23, SERDES_PRBS_PRBS31, SERDES_PRBS_PRBS58, SERDES_PRBS_PRBS63
    };
    u32 enable = 0;
    u32 value = 0;
    u32 ret = 0;

    /* prbs is en or not */
    ret |= hisds_read_reg(chip_info, reg_id, prbs_en, &enable);
    if (enable == (u32)SERDES_DISABLE) {
        *prbs_type = SERDES_PRBS_DISABLE;
    } else {
        /* read type */
        ret |= hisds_read_reg(chip_info, reg_id, prbs_patt_sel, &value);
        /* self define is 0x1X */
        if ((value & BIT_(4)) != 0x0) { /* BIT_(4) : 1u << 4 */
            *prbs_type = SERDES_PRBS_SELF_DEFINE;
        } else {
            HILINK_CHK_RET(value >= HILINK_ARRAY_CNT(type), HILINK_ERR_CODE_01);
            *prbs_type = type[value];
        }
    }

    return ret;
}

u32 hisds_get_prbs_h25(const chip_info_s *chip_info, serdes_direction_e direction,
    serdes_prbs_type_e *prbs_type)
{
    u32 ret = 0;

    if (direction == SERDES_DIRECTION_TX) {
        ret |= hisds_get_prbs_type_h25(chip_info, prbs_type, TX_CSR32r, H25_TX_PRBS_ENf, H25_TX_PRBS_PATT_SELf);
    } else if (direction == SERDES_DIRECTION_RX) {
        ret |= hisds_get_prbs_type_h25(chip_info, prbs_type, RX_CSR23r, H25_RX_PRBS_ENf, H25_RX_PRBS_PATT_SELf);
    }
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_01);
    return SERDES_OK;
}

static u32 hisds_disable_tx_prbs_gen_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, TX_CSR51r, H25_TX_WIDTHf, g_prbs_save_regs[0]);
    ret |= hisds_write_reg(chip_info, TX_CSR51r, H25_TXCP_PREDIV_SELf, g_prbs_save_regs[1]);
    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_PRBS_CLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR32r, H25_TX_PRBS_ENf, 0x0);

    return ret;
}

static u32 hisds_get_prbs_pattern_h25(serdes_prbs_type_e prbs_type, u32 *pattern)
{
    serdes_prbs_type_e prbs_map[] = {
        SERDES_PRBS_PRBS7, SERDES_PRBS_PRBS9, SERDES_PRBS_PRBS10, SERDES_PRBS_PRBS11, SERDES_PRBS_PRBS15,
        SERDES_PRBS_PRBS20, SERDES_PRBS_PRBS23, SERDES_PRBS_PRBS31, SERDES_PRBS_PRBS58, SERDES_PRBS_PRBS63
    };
    u32 i;

    for (i = 0; i < HILINK_ARRAY_CNT(prbs_map); i++) {
        if (prbs_type == prbs_map[i]) {
            *pattern = i;
            return SERDES_OK;
        }
    }
    return HILINK_ERR_CODE_01;
}

static u32 hisds_enable_tx_prbs_gen_h25(const chip_info_s *chip_info, serdes_prbs_type_e prbs_type,
    const hilink_prbs_self_define_data_s *self_define_data)
{
    u32 ret = 0;
    u32 pattern = 0;
    u32 tx_width = 0;
    u32 tx_width_cfg[] = {
    /* resv,   10b,    16,     20b,    32b     40b     64b     resv */
        0,      1,      0,      1,      2,      3,      2,      0,
    };

    ret |= hisds_write_reg(chip_info, TX_CSR25r, H25_TX_ELECIDLEf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR32r, H25_TX_PRBS_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_PRBS_CLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_PRBS_SOFT_RSTNf, 0x1);

    ret |= hisds_write_reg(chip_info, TX_CSR32r, H25_TX_PRBS_ERR_INJ_ONCEf, 0x1);
    if (prbs_type < SERDES_PRBS_SELF_DEFINE) {
        HILINK_CHK_RET(hisds_get_prbs_pattern_h25(prbs_type, &pattern), HILINK_ERR_CODE_01);
        ret |= hisds_write_reg(chip_info, TX_CSR32r, H25_TX_PRBS_PATT_SELf, pattern);
    } else {
        ret |= hisds_write_reg(chip_info, TX_CSR32r, H25_TX_PRBS_PATT_SELf, self_define_data->data[0]);
        ret |= hisds_write_reg(chip_info, TX_CSR36r, H25_TX_PRBS_CUST_PATT_3f,
            (self_define_data->data[1] << 16U) | self_define_data->data[2]); /* 16: data offset, 1, 2: index */
        ret |= hisds_write_reg(chip_info, TX_CSR35r, H25_TX_PRBS_CUST_PATT_2f,
            (self_define_data->data[3] << 16U) | self_define_data->data[4]); /* 16: data offset, 3, 4: index */
        ret |= hisds_write_reg(chip_info, TX_CSR34r, H25_TX_PRBS_CUST_PATT_1f,
            (self_define_data->data[5] << 16U) | self_define_data->data[6]); /* 16: data offset, 5, 6: index */
        ret |= hisds_write_reg(chip_info, TX_CSR33r, H25_TX_PRBS_CUST_PATT_0f,
            (self_define_data->data[7] << 16U) | self_define_data->data[8]); /* 16: data offset, 7, 8: index */
    }
    ret |= hisds_read_reg(chip_info, TX_CSR51r, H25_TX_WIDTHf, &g_prbs_save_regs[0]);
    ret |= hisds_read_reg(chip_info, TX_CSR51r, H25_TXCP_PREDIV_SELf, &g_prbs_save_regs[1]);
    ret |= hisds_read_reg(chip_info, TX_CSR51r, H25_TX_WIDTHf, &tx_width);
    if (tx_width == 1) { // PRBS 不支持10bit 位宽, 如果是10bit 需要改成20bit
        ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_WCLK_ENf, 0x0);
        ret |= hisds_write_reg(chip_info, TX_CSR51r, H25_TX_WIDTHf, 0x3);
        ret |= hisds_write_reg(chip_info, TX_CSR51r, H25_TXCP_PREDIV_SELf, g_prbs_save_regs[1] + 1);
        ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_WCLK_ENf, 0x1);
    }
    ret |= hisds_write_reg(chip_info, TX_CSR32r, H25_TX_PRBS_WIDTH_SELf, tx_width_cfg[tx_width & 0x7]);
    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_PRBS_CLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR32r, H25_TX_PRBS_ENf, 0x1);

    return ret;
}

static u32 hisds_set_tx_prbs_h25(const chip_info_s *chip_info, serdes_prbs_type_e prbs_type,
    const hilink_prbs_self_define_data_s *self_define_data)
{
    u32 ret = 0;

    if (prbs_type == SERDES_PRBS_DISABLE) {
        HILINK_CHK_RET(hisds_disable_tx_prbs_gen_h25(chip_info), HILINK_ERR_CODE_01);
    } else {
        ret |= hisds_enable_tx_prbs_gen_h25(chip_info, prbs_type, self_define_data);
        HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);
    }
    return SERDES_OK;
}

static u32 hisds_enable_rx_prbs_check_h25(const chip_info_s *chip_info, serdes_prbs_type_e prbs_type)
{
    u32 ret = 0;
    u32 pattern = 0;

    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_PRBS_CLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR22r, H25_RX_PRBS_SOFT_RSTNf, 0x1);
    if (prbs_type < SERDES_PRBS_SELF_DEFINE) {
        HILINK_CHK_RET(hisds_get_prbs_pattern_h25(prbs_type, &pattern), HILINK_ERR_CODE_01);
        ret |= hisds_write_reg(chip_info, RX_CSR23r, H25_RX_PRBS_PATT_SELf, pattern);
    } else {
        ret |= hisds_write_reg(chip_info, RX_CSR23r, H25_RX_PRBS_PATT_SELf, 0x10);
    }
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_PRBS_CLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR32r, H25_RX_CDR_SOFT_ENf, 0x0);
    osal_us_delay(1UL);
    ret |= hisds_write_reg(chip_info, RX_CSR32r, H25_RX_CDR_SOFT_ENf, 0x1);
    osal_us_delay(100UL);

    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    return SERDES_OK;
}

static u32 hisds_set_rx_prbs_h25(const chip_info_s *chip_info, serdes_prbs_type_e prbs_type)
{
    u32 ret = 0;
    serdes_prbs_type_e prbs_type_tmp = SERDES_PRBS_END;

    /* just read to clear when nothing change */
    HILINK_CHK_RET(hisds_get_prbs_h25(chip_info, SERDES_DIRECTION_RX, &prbs_type_tmp), HILINK_ERR_CODE_01);
    if (prbs_type == prbs_type_tmp) {
        return ret;
    }

    if (prbs_type == SERDES_PRBS_DISABLE) {
        ret |= hisds_write_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ENf, 0x0);
        ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_PRBS_CLK_ENf, 0x0);
        return ret;
    }

    ret |= hisds_enable_rx_prbs_check_h25(chip_info, prbs_type);
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_06);
    return SERDES_OK;
}

u32 hisds_set_prbs_h25(const chip_info_s *chip_info, serdes_prbs_set_s *prbs_set_info)
{
    u32 ret = 0;

    HILINK_CHK_RET(hisds_power_mode_switch_h25(chip_info, 0), HILINK_ERR_CODE_01);

    if (prbs_set_info->direction == SERDES_DIRECTION_TX) {
        ret |= hisds_set_tx_prbs_h25(chip_info, prbs_set_info->prbs_type, prbs_set_info->self_define_data);
    } else if (prbs_set_info->direction == SERDES_DIRECTION_RX) {
        ret |= hisds_set_rx_prbs_h25(chip_info, prbs_set_info->prbs_type);
    } else {
        ret |= hisds_set_tx_prbs_h25(chip_info, prbs_set_info->prbs_type, prbs_set_info->self_define_data);
        ret |= hisds_set_rx_prbs_h25(chip_info, prbs_set_info->prbs_type);
    }
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    return SERDES_OK;
}

u32 hisds_get_prbs_status_h25(const chip_info_s *chip_info, serdes_prbs_status_s *status)
{
    u32 err_cnt; /* prbs error 统计个数 */
    u32 cnt_exp = 0; /* prbs error counter 的指数 */
    u32 cnt_mts = 0; /* prbs error counter 的底数 */
    u32 ret = 0;
    serdes_prbs_type_e prbs_type = SERDES_PRBS_DISABLE;
    u32 check_en = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ENf, &check_en);
    /* PRBS error 读清使能寄存器，更新 prbs 检测结果 */
    ret |= hisds_write_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ERROR_READ_CLEARf, 0x1);
    osal_us_delay(1UL);

    /* 计算 Rx prbs error */
    ret |= hisds_read_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ERRCNT_EXPf, &cnt_exp);
    ret |= hisds_read_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ERRCNT_MTSf, &cnt_mts);
    ret |= hisds_write_reg(chip_info, RX_CSR23r, H25_RX_PRBS_ERROR_READ_CLEARf, 0x0);

    err_cnt = cnt_mts << cnt_exp;
    ret |= hisds_get_prbs_h25(chip_info, SERDES_DIRECTION_RX, &prbs_type);

    status->check_en = check_en;
    status->error_cnt = err_cnt;
    status->check_type = (u32)prbs_type;

    return ret;
}
