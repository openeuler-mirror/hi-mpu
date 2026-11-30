// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h10 loopback func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_comm.h"
#include "serdesreg_handle.h"
#include "hilink_serdes.h"
#include "hilink_reg_data_h10.h"

u32 hisds_get_loopback_h10(const chip_info_s *chip_info, serdes_loopback_type_e *loopback_type)
{
    u32 ret = 0;
    serdes_loopback_type_e loopback_type_tmp = SERDES_LOOPBACK_ALL_DISABLE;
    u32 tx2rx_par = 0;
    u32 rx2tx_par = 0;
    u32 tx2rx_serial = 0;

    ret |= hisds_read_reg(chip_info, H10_TX_CSR25r, H10_TX_RX2TX_PARLPBK_ENf, &rx2tx_par);
    ret |= hisds_read_reg(chip_info, H10_TX_CSR25r, H10_TX_TX2RX_PARLPBK_ENf, &tx2rx_par);
    ret |= hisds_read_reg(chip_info, H10_TX_CSR15r, H10_TXDP_LPBK_PATH_PWRDNBf, &tx2rx_serial);

    if (tx2rx_serial == 0x1) {
        loopback_type_tmp = SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX;
    } else if (tx2rx_par == 0x1) {
        loopback_type_tmp = SERDES_LOOPBACK_PARALLEL_TX_TO_RX;
    } else if (rx2tx_par == 0x1) {
        loopback_type_tmp = SERDES_LOOPBACK_PARALLEL_RX_TO_TX;
    }

    if (loopback_type != NULL) {
        *loopback_type = loopback_type_tmp;
    }

    return ret;
}

static u32 hisds_disable_tx_to_rx_ser_lpbk_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 reg_val = 0;

    ret |= hisds_write_reg(chip_info, H10_TX_CSR18r, H10_TXDP_LPBK_SELf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR15r, H10_TXDP_LPBK_LOCAL_PWRDNBf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR15r, H10_TXDP_LPBK_PATH_PWRDNBf, 0x0);

    ret |= hisds_read_reg(chip_info, H10_RX_CSR14r, H10_RXCTLE_STG2_PWRDNBf, &reg_val);
    if (reg_val == 0x1) {
        ret |= hisds_write_reg(chip_info, H10_RX_CSR14r, H10_RXCTLE_STG1_PWRDNBf, 0x1);
    }
    ret |= hisds_write_reg(chip_info, H10_RX_CSR15r, H10_RXCTLE_LPBK_PWRDNBf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR15r, H10_RXDP_LPBK_PATH_PWRDNBf, 0x0);

    ret |= hisds_read_reg(chip_info, H10_RX_CSR17r, H10_RX_SPAREf, &reg_val);
    if (reg_val == 0x1) {
        ret |= hisds_write_reg(chip_info, H10_RX_CSR15r, H10_RXCTLE_OFFSET_DAC_PWRDNBf, 0x1);
    }

    return ret;
}

static u32 hisds_disable_tx_to_rx_par_lpbk_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_TX2RX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR27r, H10_RX_TX2RX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR27r, H10_RX_WCLK_ENf, 0x1);

    return ret;
}

static u32 hisds_disable_rx_to_tx_par_lpbk_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_RX_CSR27r, H10_RX_RX2TX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_RX2TX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR24r, H10_TX_MCLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_PA_SYNC_STARTf, 0x1);
    ret |= HISDS_WAIT_REG_VALUE(chip_info, H10_TX_CSR25r, H10_TX_PA_SYNC_STARTf, 0, 1000, 1);  /* wait 1000*1us : 1ms */

    return ret;
}

static u32 hisds_set_loopback_disable_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;
    serdes_loopback_type_e type = SERDES_LOOPBACK_END;

    HILINK_CHK_RET(hisds_get_loopback_h10(chip_info, &type), HILINK_ERR_CODE_01);
    if (type == SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX) {
        ret |= hisds_disable_tx_to_rx_ser_lpbk_h10(chip_info);
    } else if (type == SERDES_LOOPBACK_PARALLEL_TX_TO_RX) {
        ret |= hisds_disable_tx_to_rx_par_lpbk_h10(chip_info);
    } else if (type == SERDES_LOOPBACK_PARALLEL_RX_TO_TX) {
        ret |= hisds_disable_rx_to_tx_par_lpbk_h10(chip_info);
    }
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    return SERDES_OK;
}

static u32 hisds_enable_tx_to_rx_par_lpbk_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_TX2RX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR27r, H10_RX_WCLK_ENf, 0x0);
    osal_us_delay(0x1);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR27r, H10_RX_TX2RX_PARLPBK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_TX2RX_PARLPBK_ENf, 0x1);

    return ret;
}

static u32 hisds_enable_rx_to_tx_par_lpbk_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_RX_CSR27r, H10_RX_RX2TX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR24r, H10_TX_MCLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_RX2TX_PARLPBK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR27r, H10_RX_RX2TX_PARLPBK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR25r, H10_TX_PA_SYNC_STARTf, 0x1);
    ret |= HISDS_WAIT_REG_VALUE(chip_info, H10_TX_CSR25r, H10_TX_PA_SYNC_STARTf, 0, 1000, 1);  /* wait 1000*1us : 1ms */

    return ret;
}

static u32 hisds_enable_tx_to_rx_ser_lpbk_h10(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, H10_TX_CSR15r, H10_TXDP_LPBK_PATH_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR15r, H10_TXDP_LPBK_LOCAL_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_TX_CSR18r, H10_TXDP_LPBK_SELf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR15r, H10_RXCTLE_OFFSET_DAC_PWRDNBf, 0x0);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR15r, H10_RXDP_LPBK_PATH_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR15r, H10_RXCTLE_LPBK_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, H10_RX_CSR14r, H10_RXCTLE_STG1_PWRDNBf, 0x0);

    return ret;
}

static u32 hisds_set_loopback_process_h10(const chip_info_s *chip_info, serdes_loopback_type_e loopback_type)
{
    switch (loopback_type) {
        case SERDES_LOOPBACK_ALL_DISABLE:
            return hisds_set_loopback_disable_h10(chip_info);
        case SERDES_LOOPBACK_PARALLEL_TX_TO_RX:
            return hisds_enable_tx_to_rx_par_lpbk_h10(chip_info);
        case SERDES_LOOPBACK_PARALLEL_RX_TO_TX:
            return hisds_enable_rx_to_tx_par_lpbk_h10(chip_info);
        case SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX:
            return hisds_enable_tx_to_rx_ser_lpbk_h10(chip_info);
        default:
            HILINK_ERROR("Warning: unsupported hilink loopback type!\n");
            return HILINK_ERR_CODE_01;
    }
}


u32 hisds_set_loopback_h10(const chip_info_s *chip_info, serdes_loopback_type_e loopback_type)
{
    u32 ret;
    serdes_loopback_type_e cur_lpbk_type = SERDES_LOOPBACK_END;

    /* get current loopback type, If the type is the same as the target type, returned. */
    HILINK_CHK_RET(hisds_get_loopback_h10(chip_info, &cur_lpbk_type), HILINK_ERR_CODE_01);
    if (cur_lpbk_type == loopback_type) {
        return SERDES_OK;
    }

    /* witch loop mode: disable one type before enable another type */
    if ((cur_lpbk_type != SERDES_LOOPBACK_ALL_DISABLE) &&
        (loopback_type != SERDES_LOOPBACK_ALL_DISABLE)) {
        ret = hisds_set_loopback_disable_h10(chip_info);
        if (ret != SERDES_OK) {
            HILINK_ERROR("Warning: disable hilink loopback fail\n");
            goto exit;
        }
    }
    ret = hisds_set_loopback_process_h10(chip_info, loopback_type);

exit:
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_04);
    return SERDES_OK;
}
