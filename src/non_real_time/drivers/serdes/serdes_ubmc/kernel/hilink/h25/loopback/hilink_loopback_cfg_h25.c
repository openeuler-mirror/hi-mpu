// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is detail implementation of h32 loopback func.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_log.h"
#include "hilink_comm.h"
#include "hilink_serdes.h"
#include "serdesreg_handle.h"
#include "hilink_reg_data_h25.h"
#include "hilink_fw_com_cfg_h25.h"

static u32 g_ser_lpbk_save = 0;

u32 hisds_get_loopback_h25(const chip_info_s *chip_info, serdes_loopback_type_e *loopback_type)
{
    u32 ret = 0;
    serdes_loopback_type_e loopback_type_tmp = SERDES_LOOPBACK_ALL_DISABLE;
    u32 tx2rx_par = 0;
    u32 rx2tx_par = 0;
    u32 tx2rx_serial = 0;

    ret |= hisds_read_reg(chip_info, TX_CSR31r, H25_TX_RX2TX_PARLPBK_ENf, &rx2tx_par);
    ret |= hisds_read_reg(chip_info, TX_CSR31r, H25_TX_TX2RX_PARLPBK_ENf, &tx2rx_par);
    ret |= hisds_read_reg(chip_info, RX_CSR92r, H25_RXCTLE_LPBK_ENf, &tx2rx_serial);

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

static u32 hisds_disable_tx_to_rx_ser_lpbk_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, TX_CSR58r, H25_TXDP_LPBK_SELf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR58r, H25_TX2RX_LPBK_LOCAL_PWRDNBf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR58r, H25_TXDP_LPBK_PATH_PWRDNBf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR92r, H25_RXCTLE_LPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR32r, H25_RX_CDR_HARD_EN_MASKf, g_ser_lpbk_save);
    ret |= hisds_write_reg(chip_info, TX_CSR59r, H25_TXDRV_DN_OCf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR55r, H25_TXDRV_DN_SCBf, 0xFFFFFFF);
    ret |= hisds_write_reg(chip_info, RX_CSR81r, H25_RXCTLE_EQ1_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR81r, H25_RXCTLE_EQ2_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR92r, H25_RXCTLE_VGA1_IND_BYPASSf, 0x0);

    return ret;
}

static u32 hisds_disable_tx_to_rx_par_lpbk_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 wclk_state = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, &wclk_state);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, 0x0);
    osal_us_delay(1UL);
    ret |= hisds_write_reg(chip_info, RX_CSR26r, H25_RX_GRBX_TX2RX_PARALPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, TX_CSR31r, H25_TX_TX2RX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, wclk_state);

    return ret;
}

static u32 hisds_disable_rx_to_tx_par_lpbk_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, TX_CSR31r, H25_TX_RX2TX_PARLPBK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_RX2TX_PARLPBK_CLK_ENf, 0x0);

    return ret;
}

static u32 hisds_set_loopback_disable_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;
    serdes_loopback_type_e type = SERDES_LOOPBACK_END;

    HILINK_CHK_RET(hisds_get_loopback_h25(chip_info, &type), HILINK_ERR_CODE_01);
    if (type == SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX) {
        ret |= hisds_disable_tx_to_rx_ser_lpbk_h25(chip_info);
    } else if (type == SERDES_LOOPBACK_PARALLEL_TX_TO_RX) {
        ret |= hisds_disable_tx_to_rx_par_lpbk_h25(chip_info);
    } else if (type == SERDES_LOOPBACK_PARALLEL_RX_TO_TX) {
        ret |= hisds_disable_rx_to_tx_par_lpbk_h25(chip_info);
    }
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_02);
    HILINK_CHK_RET(hisds_dfx_flow_out_h25(chip_info, BIT_(chip_info->csds_id)), HILINK_ERR_CODE_03);

    return SERDES_OK;
}

static u32 hisds_enable_tx_to_rx_par_lpbk_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;
    u32 wclk_state = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, &wclk_state);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, 0x0);
    osal_us_delay(1UL);
    ret |= hisds_write_reg(chip_info, TX_CSR31r, H25_TX_TX2RX_PARLPBK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR26r, H25_RX_GRBX_TX2RX_PARALPBK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, wclk_state);

    return ret;
}

static u32 hisds_enable_rx_to_tx_par_lpbk_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_WCLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_RX2TX_PARLPBK_CLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR31r, H25_TX_RX2TX_PARLPBK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_WCLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR21r, H25_RX_WCLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_PA_CLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR22r, H25_TX_PA_CLK_ENf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR31r, H25_TX_PA_STARTf, 0x1);
    ret |= HISDS_WAIT_REG_VALUE(chip_info, TX_CSR31r, H25_TX_PA_STARTf, 0, 1000, 1);  /* wait 1000*1us : 1ms */

    return ret;
}

static u32 hisds_enable_tx_to_rx_ser_lpbk_h25(const chip_info_s *chip_info)
{
    u32 ret = 0;

    ret |= hisds_read_reg(chip_info, RX_CSR32r, H25_RX_CDR_HARD_EN_MASKf, &g_ser_lpbk_save);
    ret |= hisds_write_reg(chip_info, TX_CSR58r, H25_TXDP_LPBK_PATH_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR58r, H25_TX2RX_LPBK_LOCAL_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, TX_CSR58r, H25_TXDP_LPBK_SELf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR81r, H25_RXCTLE_EQ1_PWRDNBf, 0x0);
    ret |= hisds_write_reg(chip_info, RX_CSR81r, H25_RXCTLE_EQ2_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR81r, H25_RXCTLE_VGA1_PWRDNBf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR32r, H25_RX_CDR_HARD_EN_MASKf, 0x1);
    ret |= hisds_write_reg(chip_info, RX_CSR92r, H25_RXCTLE_LPBK_BUF_GAINf, 0x2);
    ret |= hisds_write_reg(chip_info, RX_CSR92r, H25_RXCTLE_LPBK_ENf, 0x1);

    return ret;
}

static u32 hisds_set_loopback_process_h25(const chip_info_s *chip_info, serdes_loopback_type_e loopback_type)
{
    switch (loopback_type) {
        case SERDES_LOOPBACK_ALL_DISABLE:
            return hisds_set_loopback_disable_h25(chip_info);
        case SERDES_LOOPBACK_PARALLEL_TX_TO_RX:
            return hisds_enable_tx_to_rx_par_lpbk_h25(chip_info);
        case SERDES_LOOPBACK_PARALLEL_RX_TO_TX:
            return hisds_enable_rx_to_tx_par_lpbk_h25(chip_info);
        case SERDES_LOOPBACK_SERIAL_PREDRV_TX_TO_RX:
            return hisds_enable_tx_to_rx_ser_lpbk_h25(chip_info);
        default:
            HILINK_ERROR("Warning: unsupported hilink loopback type!\n");
            return HILINK_ERR_CODE_01;
    }
}


u32 hisds_set_loopback_h25(const chip_info_s *chip_info, serdes_loopback_type_e loopback_type)
{
    u32 ret;
    serdes_loopback_type_e cur_lpbk_type = SERDES_LOOPBACK_END;

    /* get current loopback type, If the type is the same as the target type, returned. */
    HILINK_CHK_RET(hisds_get_loopback_h25(chip_info, &cur_lpbk_type), HILINK_ERR_CODE_01);
    if (cur_lpbk_type == loopback_type) {
        return SERDES_OK;
    }

    /* witch loop mode: disable one type before enable another type */
    if ((cur_lpbk_type != SERDES_LOOPBACK_ALL_DISABLE) &&
        (loopback_type != SERDES_LOOPBACK_ALL_DISABLE)) {
        ret = hisds_set_loopback_disable_h25(chip_info);
        if (ret != SERDES_OK) {
            HILINK_ERROR("Warning: disable hilink loopback fail\n");
            goto exit;
        }
    }

    HILINK_CHK_RET(hisds_dfx_flow_in_h25(chip_info, BIT_(chip_info->csds_id)), HILINK_ERR_CODE_02);
    ret = hisds_set_loopback_process_h25(chip_info, loopback_type);

exit:
    HILINK_CHK_RET(ret, HILINK_ERR_CODE_03);
    return SERDES_OK;
}
