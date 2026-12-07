// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "can_drv_mttcan.h"

#include <linux/securec.h>

#include "log_api.h"
#include "can_drv_fault_mgr.h"
#include "can_drv_core.h"
#include "mttcan_usr_api.h"
#include "can_drv_dfx.h"

#define NDAT_BITS 32
#define WRITE_REGISTER_COUNT 3
#define CAN_FRAME_MAX_EQUAL_BITS (5)
#define BITS_OF_2BYTES          (16)
#define TX_TS_LOST_REPORT_THRESHOLD 3

enum data_size {
    DS8 = 0,
    DS12,
    DS16,
    DS20,
    DS24,
    DS32,
    DS48,
    DS64
};

s32 write_reg_and_report_fault(const struct net_device *ndev, void __iomem *addr_base, s32 addr_offset, u32 val)
{
    s32 try_times = WRITE_REGISTER_COUNT;

    while (try_times--) {
        writel(val, addr_base + addr_offset);
        if ((u32)readl(addr_base + addr_offset) == val) {
            break;
        }
    }

    if (try_times < 0) {
        LOG(LOG_ERROR, "%s: write register failed for %d times.", ndev->name, WRITE_REGISTER_COUNT);
        mttcan_dump_reg(ndev);
        return -EFAULT;
    }

    return 0;
}

s32 mttcan_set_loopback_mode(const struct net_device *ndev, bool enable)
{
    const struct mttcan_priv *priv = NULL;
    u32 cccr; /* CAN Core Control Register */
    u32 test; /* Test Register */

    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "Invalid input.");
        return -EFAULT;
    }

    priv = netdev_priv(ndev);
    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    cccr |= CCCR_TEST_BIT;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
        LOG(LOG_ERROR, "write CCCR_TEST_BIT failed.");
        return -EFAULT;
    }

    test = mttcan_read_reg(&priv->addr, REG_TEST);
    if (enable) {
        test |= TEST_LBCK_BIT;
        mttcan_write_reg(&priv->addr, REG_TEST, test);
    } else {
        /* TSET.LBCK is auto reset when CCCR.TEST is reset. */
        cccr &= ~CCCR_TEST_BIT;
        if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
            LOG(LOG_ERROR, "write CCCR_TEST_BIT failed.");
            return -EFAULT;
        }
    }
    return 0;
}

s32 mttcan_set_bus_monitor_mode(const struct net_device *ndev, bool enable)
{
    const struct mttcan_priv *priv = NULL;
    u32 cccr; /* CAN Core Control Register */

    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "mttcan_set_bus_monitor_mode Invalid input.");
        return -EFAULT;
    }

    priv = netdev_priv(ndev);
    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    if (enable) {
        cccr |= CCCR_MON_BIT;
        if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
            LOG(LOG_ERROR, "enable bus monitor mode failed.");
            return -EFAULT;
        }
    } else {
        cccr &= ~CCCR_MON_BIT;
        if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
            LOG(LOG_ERROR, "disable bus monitor mode failed.");
            return -EFAULT;
        }
    }
    return 0;
}

s32 mttcan_set_auto_retrans(const struct net_device *ndev, bool enable)
{
    const struct mttcan_priv *priv = NULL;
    u32 cccr; /* CAN Core Control Register */

    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "mttcan_set_auto_retrans Invalid input.");
        return -EFAULT;
    }

    priv = netdev_priv(ndev);
    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    if (enable) {
        cccr &= ~CCCR_DAR_BIT;
    } else {
        cccr |= CCCR_DAR_BIT;
    }

    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
        LOG(LOG_ERROR, "write REG_CCCR failed.");
        return -EFAULT;
    }
    return 0;
}

s32 mttcan_enable_canfd(const struct net_device *ndev, bool enable)
{
    const struct mttcan_priv *priv = NULL;
    u32 cccr;

    priv = netdev_priv(ndev);
    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    if (enable) {
        cccr |= CCCR_FDOE_BIT | CCCR_BRSE_BIT;
    } else {
        cccr &= ~(CCCR_FDOE_BIT | CCCR_BRSE_BIT);
    }

    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
        LOG(LOG_ERROR, "write REG_CCCR failed.");
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_set_bit_cccr_init(const struct net_device *ndev)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    s32 timeout = SET_INIT_TIMEOUT_US;
    u32 cccr; /* CAN Core Control Register */

    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    if (cccr & CCCR_INIT_BIT) {
        return 0;
    }

    cccr |= CCCR_INIT_BIT;
    mttcan_write_reg(&priv->addr, REG_CCCR, cccr);
    do {
        udelay(1);
        cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
        timeout--;
        if (timeout <= 0) {
            LOG(LOG_ERROR, "%s: set cccr_init timeout.", ndev->name);
            return -ETIMEDOUT;
        }
    } while (!(cccr & CCCR_INIT_BIT));

    return 0;
}

static s32 mttcan_set_bit_cccr_cce(const struct net_device *ndev)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 cccr; /* CAN Core Control Register */

    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    if (cccr & CCCR_CCE_BIT) {
        return 0;
    }

    cccr |= CCCR_CCE_BIT;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
        LOG(LOG_ERROR, "write REG_CCCR failed.");
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_clear_bit_cccr_init(const struct net_device *ndev)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    s32 timeout = SET_INIT_TIMEOUT_US;
    u32 cccr; /* CAN Core Control Register */

    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    if (!(cccr & CCCR_INIT_BIT)) {
        return 0;
    }

    cccr &= ~CCCR_INIT_BIT;
    mttcan_write_reg(&priv->addr, REG_CCCR, cccr);

    do {
        udelay(1);
        cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
        timeout--;
        if (timeout <= 0) {
            LOG(LOG_ERROR, "%s: clear cccr_init timeout.", ndev->name);
            return -ETIMEDOUT;
        }
    } while (cccr & CCCR_INIT_BIT);

    return 0;
}


s32 mttcan_set_init_mode(const struct net_device *ndev)
{
    s32 ret;

    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "Invalid input.");
        return -EINVAL;
    }

    /* set cccr.init, start initialization */
    ret = mttcan_set_bit_cccr_init(ndev);
    if (ret != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_bit_cccr_init failed.", ndev->name);
        return ret;
    }

    /* set cccr.cce, configuration chang enable */
    if (mttcan_set_bit_cccr_cce(ndev) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_set_bit_cccr_cce failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

s32 mttcan_set_normal_mode(const struct net_device *ndev)
{
    s32 ret;

    /* clear cccr.init */
    ret = mttcan_clear_bit_cccr_init(ndev);
    if (ret != 0) {
        LOG(LOG_ERROR, "%s: failed to clear bit cccr.init", ndev->name);
        return ret;
    }

    return 0;
}

s32 mttcan_set_bittiming(struct net_device *ndev)
{
    struct can_bittiming *bittiming = NULL;
    struct mttcan_priv *priv = NULL;
    u32 nbtp = 0; /* Nominal Bit Timing & Prescaler Register */
    
    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "set bittiming error:input arg ndev is null.");
        return -EFAULT;
    }

    priv = netdev_priv(ndev);
    bittiming = &priv->can.bittiming;
    if (bittiming->bitrate > MAX_BITRATE) {
        LOG(LOG_ERROR, "Invalid bitrate, the value must be smaller than %d.", MAX_BITRATE);
        (void)memcpy_s(bittiming, sizeof(struct can_bittiming),
                       &priv->old_bittiming, sizeof(struct can_bittiming));
        return -EINVAL;
    }
    nbtp |= ((u64)(bittiming->sjw - 1) << NBTP_NSJW_SHIFT) & NBTP_NSJW_MASK;
    nbtp |= ((u64)(bittiming->brp - 1) << NBTP_NBRP_SHIFT) & NBTP_NBRP_MASK;
    nbtp |= ((u64)(bittiming->prop_seg + bittiming->phase_seg1 - 1) << NBTP_NTSEG1_SHIFT) & NBTP_NTSEG1_MASK;
    nbtp |= ((u64)(bittiming->phase_seg2 - 1) << NBTP_NTSEG2_SHIFT) & NBTP_NTSEG2_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_NBTP, nbtp) != 0) {
        LOG(LOG_ERROR, "%s:set bitrate failed.", ndev->name);
        return -EFAULT;
    }
    (void)memcpy_s(&priv->old_bittiming, sizeof(struct can_bittiming),
                   bittiming, sizeof(struct can_bittiming));
 
    LOG(LOG_PRINT, "%s set bittiming, bitrate: %u, nbtp: 0x%x", ndev->name, bittiming->bitrate, nbtp);

    return 0;
}

static s32 mttcan_set_tx_delay_compensation(const struct mttcan_priv *priv, struct net_device *ndev)
{
    u32 ssp;
    u32 tdco;

    if (priv->can.data_bittiming.bitrate == 0) {
        LOG(LOG_ERROR, "bitrate is zero!!");
        return -EINVAL;
    }

    /* Adaptive configuration TDC */
    /* Use the same value of secondary sampling point
     * as the data sampling point
     */
    ssp = priv->can.data_bittiming.sample_point;

    /* Equation based on Bosch's M_CAN User Manual's
     * Transmitter Delay Compensation Section
     */
    tdco = (priv->can.clock.freq / CAN_CLOCK_FREQ_DGREE) *
        ssp / priv->can.data_bittiming.bitrate;

    /* Max valid TDCO value is 127 */
    if (tdco > MAX_TDCR_TDCO) {
        LOG(LOG_WARN, "%s:TDCO value of %u is beyond maximum. Using maximum possible value",
            ndev->name, tdco);
        tdco = MAX_TDCR_TDCO;
    }

    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TDCR, tdco << TDCR_TDCO_SHIFT) != 0) {
        LOG(LOG_ERROR, "write REG_TDCR failed.");
        return -EFAULT;
    }

    return 0;
}

static bool need_config_tdc(unsigned char tdc_flag, const struct can_bittiming *data_bittiming)
{
    if ((tdc_flag == TDC_FLAG_AUTOADAPTER) && (data_bittiming->bitrate > MIN_TDCO_DBITRATE)) {
        return true;
    }
        return false;
}

s32 mttcan_set_data_bittiming(struct net_device *ndev)
{
    struct can_bittiming *data_bittiming = NULL;
    struct mttcan_priv *priv = NULL;
    u32 dbtp = 0; /* Data Bit Timing & Prescaler Register */
    
    if (unlikely(ndev == NULL)) {
        LOG(LOG_ERROR, "set data bittiming error：input arg ndev is null.");
        return -EFAULT;
    }

    priv = netdev_priv(ndev);
    if (!(priv->can.ctrlmode & CAN_CTRLMODE_FD)) {
        LOG(LOG_ERROR, "%s: No support for CAN_CTRLMODE_FD.", ndev->name);
        return -EFAULT;
    }

    data_bittiming = &priv->can.data_bittiming;
    if (data_bittiming->bitrate > MAX_DATA_BITRATE) {
        LOG(LOG_ERROR, "Invalid data bitrate, the value must be smaller than %d.", MAX_DATA_BITRATE);
        (void)memcpy_s(data_bittiming, sizeof(struct can_bittiming),
                       &priv->old_data_bittiming, sizeof(struct can_bittiming));
        return -EINVAL;
    }

    /* TDC is only needed for bitrates beyond 2.5 MBit/s.
     * This is mentioned in the "Bit Time Requirements for CAN FD"
     * paper presented at the International CAN Conference 2013
     */
    if (need_config_tdc(priv->tdc_flag, data_bittiming)) {
        if (mttcan_set_tx_delay_compensation(priv, ndev) != 0) {
            return -EFAULT;
        }
        dbtp |= DBTP_TDC_EN;
    }

    dbtp |= ((u64)(data_bittiming->brp - 1) << DBTP_DBRP_SHIFT) & DBTP_DBRP_MASK;
    dbtp |= ((u64)(data_bittiming->prop_seg + data_bittiming->phase_seg1 - 1) << DBTP_DTSEG1_SHIFT) & DBTP_DTSEG1_MASK;
    dbtp |= ((u64)(data_bittiming->phase_seg2 - 1) << DBTP_DTSEG2_SHIFT) & DBTP_DTSEG2_MASK;
    dbtp |= ((u64)(data_bittiming->sjw - 1) << DBTP_DSJW_SHIFT) & DBTP_DSJW_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_DBTP, dbtp) != 0) {
        LOG(LOG_ERROR, "%s:set data bitrate failed.", ndev->name);
        return -EFAULT;
    }
    (void)memcpy_s(&priv->old_data_bittiming, sizeof(struct can_bittiming),
                   data_bittiming, sizeof(struct can_bittiming));

    return 0;
}

static s32 mttcan_reg_gfc_init(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);

    /* Global Filter Configuration */
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_GFC, cfg->global_filter_cfg) != 0) {
        LOG(LOG_ERROR, "%s: configure gfc = 0x%08x failed.", ndev->name, cfg->global_filter_cfg);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_reg_xidam_init(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);

    /* Extended ID AND Mask */
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_XIDAM, cfg->extend_id_and_mask) != 0) {
        LOG(LOG_ERROR, "%s: configure xidam = 0x%08x failed.", ndev->name, cfg->extend_id_and_mask);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_reg_sidfc_init(const struct net_device *ndev)
{
    u32 sidfc = 0; /* Standard ID Filter Configuration */
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 elmt_num = priv->elmt_param[ELMT_SIDF].num;
    u32 start_addr = priv->elmt_param[ELMT_SIDF].off / BYTES_OF_WORD;

    sidfc |= ((u64)elmt_num << SIDFC_LSS_SHIFT) & SIDFC_LSS_MASK;
    sidfc |= ((u64)start_addr << SIDFC_FLSSA_SHIFT) & SIDFC_FLSSA_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_SIDFC, sidfc) != 0) {
        LOG(LOG_ERROR, "%s: configure sidfc = 0x%08x failed.", ndev->name, sidfc);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_reg_xidfc_init(const struct net_device *ndev)
{
    u32 xidfc = 0; /* Extended ID Filter Configuration */
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 elmt_num = priv->elmt_param[ELMT_XIDF].num;
    u32 start_addr = priv->elmt_param[ELMT_XIDF].off / BYTES_OF_WORD;

    xidfc |= ((u64)elmt_num << XIDFC_LES_SHIFT) & XIDFC_LES_MASK;
    xidfc |= ((u64)start_addr << XIDFC_FLESA_SHIFT) & XIDFC_FLESA_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_XIDFC, xidfc) != 0) {
        LOG(LOG_ERROR, "%s: configure xidfc = 0x%08x failed.", ndev->name, xidfc);
        return -EFAULT;
    }

    LOG(LOG_PRINT,  "%s: configure xidfc = 0x%08x", ndev->name, xidfc);

    return 0;
}

static s32 init_reg_rxf0c(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 start_addr = priv->elmt_param[ELMT_RXF0].off / BYTES_OF_WORD;
    u32 elmt_num = priv->elmt_param[ELMT_RXF0].num;
    u32 f0wm = cfg->watermark[WATERMARK_RXF0];
    u32 rxf0c = 0; /* Rx FIFO 0 Configuration */

    if (cfg->mode[MODE_RXF0]) {
        rxf0c |= RXF0C_F0OM_BIT;
    }

    rxf0c |= ((u64)f0wm << RXF0C_F0WM_SHIFT) & RXF0C_F0WM_MASK;
    rxf0c |= ((u64)elmt_num << RXF0C_F0S_SHIFT) & RXF0C_F0S_MASK;
    rxf0c |= ((u64)start_addr << RXF0C_F0SA_SHIFT) & RXF0C_F0SA_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_RXF0C, rxf0c) != 0) {
        LOG(LOG_ERROR, "%s: configure rxf0c = 0x%08x failed.", ndev->name, rxf0c);
        return -EFAULT;
    }

    return 0;
}

static s32 init_reg_rxf1c(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 start_addr = priv->elmt_param[ELMT_RXF1].off / BYTES_OF_WORD;
    u32 elmt_num = priv->elmt_param[ELMT_RXF1].num;
    u32 f1wm = cfg->watermark[WATERMARK_RXF1];
    u32 rxf1c = 0; /* Rx FIFO 1 Configuration */

    if (cfg->mode[MODE_RXF1]) {
        rxf1c |= RXF1C_F1OM_BIT;
    }

    rxf1c |= ((u64)f1wm << RXF1C_F1WM_SHIFT) & RXF1C_F1WM_MASK;
    rxf1c |= ((u64)elmt_num << RXF1C_F1S_SHIFT) & RXF1C_F1S_MASK;
    rxf1c |= ((u64)start_addr << RXF1C_F1SA_SHIFT) & RXF1C_F1SA_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_RXF1C, rxf1c) != 0) {
        LOG(LOG_ERROR, "%s: configure rxf1c = 0x%08x failed.", ndev->name, rxf1c);
        return -EFAULT;
    }

    return 0;
}

static s32 init_reg_rxbc(const struct net_device *ndev)
{
    u32 rxbc = 0; /* Rx Buffer Configuration */
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 start_addr = priv->elmt_param[ELMT_RXB].off / BYTES_OF_WORD;

    rxbc |= ((u64)start_addr << RXBC_RBSA_SHIFT) & RXBC_RBSA_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_RXBC, rxbc) != 0) {
        LOG(LOG_ERROR, "%s: configure rxbc = 0x%08x failed.", ndev->name, rxbc);
        return -EFAULT;
    }

    return 0;
}

static enum data_size encode_data_size(u32 dsize)
{
    switch (dsize) {
        case DATA_SIZE_8:
            return DS8;
        case DATA_SIZE_12:
            return DS12;
        case DATA_SIZE_16:
            return DS16;
        case DATA_SIZE_20:
            return DS20;
        case DATA_SIZE_24:
            return DS24;
        case DATA_SIZE_32:
            return DS32;
        case DATA_SIZE_48:
            return DS48;
        case DATA_SIZE_64:
            return DS64;
        default:
            return DS8;
    }
}

static s32 init_reg_rxesc(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    u32 rxesc = 0; /* Rx Buffer / FIFO Element Size Configuration */
    const struct mttcan_priv *priv = netdev_priv(ndev);

    u32 rxb_ds = encode_data_size(cfg->dsize[DSIZE_RXB]);   /* Rx Buffer Data Field Size */
    u32 rxf1_ds = encode_data_size(cfg->dsize[DSIZE_RXF1]); /* Rx FIFO 1 Data Field Size */
    u32 rxf0_ds = encode_data_size(cfg->dsize[DSIZE_RXF0]); /* Rx FIFO 0 Data Field Size */

    rxesc |= ((u64)rxb_ds << RXESC_RBDS_SHIFT) & RXESC_RBDS_MASK;
    rxesc |= ((u64)rxf1_ds << RXESC_F1DS_SHIFT) & RXESC_F1DS_MASK;
    rxesc |= ((u64)rxf0_ds << RXESC_F0DS_SHIFT) & RXESC_F0DS_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_RXESC, rxesc) != 0) {
        LOG(LOG_ERROR, "%s: configure rxesc = 0x%08x failed.", ndev->name, rxesc);
        return -EFAULT;
    }

    return 0;
}

static s32 init_reg_txbc(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    u32 txbc = 0;
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 start_addr = priv->elmt_param[ELMT_TXB].off / BYTES_OF_WORD;

    if (cfg->mode[MODE_TXFQ]) {
        txbc |= TXBC_TFQM_BIT;
    }

    txbc |= ((u64)cfg->tx_element_num[TX_ELMT_FQ] << TXBC_TFQS_SHIFT) & TXBC_TFQS_MASK;
    txbc |= ((u64)cfg->tx_element_num[TX_ELMT_BUF] << TXBC_NDTB_SHIFT) & TXBC_NDTB_MASK;
    txbc |= ((u64)start_addr << TXBC_TBSA_SHIFT) & TXBC_TBSA_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TXBC, txbc) != 0) {
        LOG(LOG_ERROR, "%s: configure txbc = 0x%08x failed.", ndev->name, txbc);
        return -EFAULT;
    }

    return 0;
}

static s32 init_reg_txesc(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    u32 txesc = 0;
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 tbds = encode_data_size(cfg->dsize[DSIZE_TXB]); /* Tx Buffer Data Field Size */

    txesc |= ((u64)tbds << TXESC_TBDS_SHIFT) & TXESC_TBDS_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TXESC, txesc) != 0) {
        LOG(LOG_ERROR, "%s: configure txesc = 0x%08x failed.", ndev->name, txesc);
        return -EFAULT;
    }

    return 0;
}

static s32 init_reg_txbtie(const struct net_device *ndev)
{
    u32 txbtie = 0; /* Tx Buffer Transmission Interrupt Enable */
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 elmt_num = priv->elmt_param[ELMT_TXB].num;

    txbtie |= (1 << elmt_num) - 1;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TXBTIE, txbtie) != 0) {
        LOG(LOG_ERROR, "%s:configure txbtie = 0x%08x failed.", ndev->name, txbtie);
        return -EFAULT;
    }

    return 0;
}

static s32 init_reg_txbcie(const struct net_device *ndev)
{
    u32 txbcie = 0; /* Tx Buffer Cancellation Finished Interrupt Enable */
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 elmt_num = priv->elmt_param[ELMT_TXB].num;

    txbcie |= (1 << elmt_num) - 1;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TXBCIE, txbcie) != 0) {
        LOG(LOG_ERROR, "configure txbcie = 0x%08x failed.", txbcie);
        return -EFAULT;
    }
    return 0;
}

static s32 init_reg_txefc(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    u32 txefc = 0;
    const struct mttcan_priv *priv = netdev_priv(ndev);
    u32 efwm = cfg->watermark[WATERMARK_TXEF];
    u32 elmt_num = priv->elmt_param[ELMT_TXEF].num;
    u32 start_addr = priv->elmt_param[ELMT_TXEF].off / BYTES_OF_WORD;

    txefc |= ((u64)efwm << TXEFC_EFWM_SHIFT) & TXEFC_EFWM_MASK;
    txefc |= ((u64)elmt_num << TXEFC_EFS_SHIFT) & TXEFC_EFS_MASK;
    txefc |= ((u64)start_addr << TXEFC_EFSA_SHIFT) & TXEFC_EFSA_MASK;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TXEFC, txefc) != 0) {
        LOG(LOG_ERROR, "configure txefc = 0x%08x failed.", txefc);
        return -EFAULT;
    }
    return 0;
}

static s32 mttcan_sid_filter_config(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    void __iomem *element_addr = priv->addr.mram_base + priv->elmt_param[ELMT_SIDF].off;
    u32 i;
    u32 data_word;

    for (i = 0; i < priv->elmt_param[ELMT_SIDF].num; i++) {
        data_word = cfg->sid_filter[i];
        if (write_reg_and_report_fault(ndev, element_addr, i * ELMT_SIZE_SIDF, data_word) != 0) {
            LOG(LOG_ERROR, "configure sid filter %03u = 0x%08x failed.", i, data_word);
            return -EFAULT;
        }
    }
    return 0;
}

static s32 mttcan_xid_filter_config(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);
    void __iomem *element_addr = priv->addr.mram_base + priv->elmt_param[ELMT_XIDF].off;
    u32 i;
    u32 data_word;

    for (i = 0; i < priv->elmt_param[ELMT_XIDF].num; i++) {
        /* Configure upper 32 bits of the xid filter */
        data_word = cfg->xid_filter[(u64)i << 1];
        if (write_reg_and_report_fault(ndev, element_addr, i * ELMT_SIZE_XIDF, data_word) != 0) {
            LOG(LOG_ERROR, "configure xid filter %03u f0 = 0x%08x failed.", i << 1, data_word);
            return -EFAULT;
        }

        /* Configure lower 32 bits of the xid filter */
        data_word = cfg->xid_filter[((u64)i << 1) + 1];
        if (write_reg_and_report_fault(ndev, element_addr, i * ELMT_SIZE_XIDF + BYTES_OF_WORD, data_word) != 0) {
            LOG(LOG_ERROR, "configure xid filter %03u f1 = 0x%08x failed.", (i << 1) + 1, data_word);
            return -EFAULT;
        }
    }

    return 0;
}

static s32 mttcan_config_filter(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    /* Global Filter Configuration */
    if (mttcan_reg_gfc_init(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_reg_gfc_init failed.", ndev->name);
        return -EFAULT;
    }

    /* Extended ID AND Mask  */
    if (mttcan_reg_xidam_init(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_reg_xidam_init failed.", ndev->name);
        return -EFAULT;
    }

    /* Standard ID Filter Configuration */
    if (mttcan_reg_sidfc_init(ndev) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_reg_sidfc_init failed.", ndev->name);
        return -EFAULT;
    }

    /* Extended ID Filter Configuration */
    if (mttcan_reg_xidfc_init(ndev) != 0) {
        LOG(LOG_ERROR, "%s: mttcan_reg_xidfc_init failed.", ndev->name);
        return -EFAULT;
    }

    /* Standard Message ID Filter Element */
    mutex_lock(&priv->flt_lock);
    if (mttcan_sid_filter_config(ndev, cfg) != 0) {
        mutex_unlock(&priv->flt_lock);
        LOG(LOG_ERROR, "%s: mttcan_sid_filter_config failed.", ndev->name);
        return -EFAULT;
    }

    /* Extended Message ID Filter Element */
    if (mttcan_xid_filter_config(ndev, cfg) != 0) {
        mutex_unlock(&priv->flt_lock);
        LOG(LOG_ERROR, "%s: mttcan_xid_filter_config failed.", ndev->name);
        return -EFAULT;
    }
    mutex_unlock(&priv->flt_lock);
    return 0;
}

static s32 mttcan_config_rx(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    /* Rx FIFO 0 Configuration */
    if (init_reg_rxf0c(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_rxf0c failed.", ndev->name);
        return -EFAULT;
    }

    /* Rx FIFO 1 Configuration */
    if (init_reg_rxf1c(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_rxf1c failed.", ndev->name);
        return -EFAULT;
    }

    /* Rx Buffer Configuration */
    if (init_reg_rxbc(ndev) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_rxbc failed.", ndev->name);
        return -EFAULT;
    }

    /* Rx Buffer / FIFO Element Size Configuration */
    if (init_reg_rxesc(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_rxesc failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_config_tx(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    /* Tx Buffer Configuration */
    if (init_reg_txbc(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_txbc failed.", ndev->name);
        return -EFAULT;
    }

    /* Tx Buffer Element Size Configuration */
    if (init_reg_txesc(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_txesc failed.", ndev->name);
        return -EFAULT;
    }

    /* Tx Buffer Transmission Interrupt Enable */
    if (init_reg_txbtie(ndev) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_txbtie failed.", ndev->name);
        return -EFAULT;
    }

    /* Tx Buffer Cancellation Finished Interrupt Enable */
    if (init_reg_txbcie(ndev) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_txbcie failed.", ndev->name);
        return -EFAULT;
    }

    /* Tx Event FIFO Configuration */
    if (init_reg_txefc(ndev, cfg) != 0) {
        LOG(LOG_ERROR, "%s: init_reg_txefc failed.", ndev->name);
        return -EFAULT;
    }
    return 0;
}

static s32 mttcan_config_tsu(const struct net_device *ndev, const struct mttcan_config *cfg)
{
    u32 tscfg; /* Timestamp Configuration */
    u32 tbpre = cfg->ts_cnt_prescaler - 1;
    const struct mttcan_priv *priv = netdev_priv(ndev);

    tscfg = mttcan_read_reg(&priv->addr, REG_TSU_TSCFG);
    tscfg |= ((u64)tbpre << TSCFG_TBPRE_SHIFT) & TSCFG_TBPRE_MASK;
    tscfg |= TSCFG_TSUE_BIT; /* enable tsu */
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_TSU_TSCFG, tscfg) != 0) {
        LOG(LOG_ERROR, "configure tscfg = 0x%08x failed.", tscfg);
        return -EFAULT;
    }
    return 0;
}

static s32 mttcan_select_int_line(const struct net_device *ndev)
{
    const struct mttcan_priv *priv = netdev_priv(ndev);

    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_ILS, INT_LINE1_SEL) != 0) {
        LOG(LOG_ERROR, "configure ils = 0x%08x failed.", (u32)INT_LINE1_SEL);
        return -EFAULT;
    }

    return 0;
}

s32 mttcan_wait_clock_stop_ack(const struct net_device *ndev)
{
    u32 cccr;
    s32 timeout = WAIT_CSA_TIMEOUT_MS;
    struct mttcan_priv *priv = netdev_priv(ndev);

    /* Clock Stop Request */
    cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
    cccr |= CCCR_CSR_BIT;
    if (write_reg_and_report_fault(ndev, priv->addr.reg_base, REG_CCCR, cccr) != 0) {
        LOG(LOG_ERROR, "write REG_CCCR failed.");
    }

    /* wait for Clock Stop Acknowledge */
    do {
        usleep_range(1000, 1000 + 100); /* wait time at most 1000 + 100 us */
        cccr = mttcan_read_reg(&priv->addr, REG_CCCR);
        timeout--;
        if (timeout <= 0) {
            LOG(LOG_WARN, "%s: wait Clock Stop Acknowledge timeout.", ndev->name);
            return -ETIMEDOUT;
        }
    } while (!(cccr & CCCR_CSA_BIT));

    return 0;
}

s32 mttcan_config_controller(const struct net_device *ndev)
{
    s32 ret;
    struct mttcan_priv *priv = netdev_priv(ndev);

    ret = mttcan_set_init_mode(ndev);
    if (ret) {
        LOG(LOG_ERROR, "%s: mttcan_set_init_mode failed.", ndev->name);
        return ret;
    }

    if (mttcan_config_filter(ndev, &priv->cfg)) {
        LOG(LOG_ERROR, "%s: mttcan_config_filter failed.", ndev->name);
        return -EFAULT;
    }

    if (mttcan_config_rx(ndev, &priv->cfg)) {
        LOG(LOG_ERROR, "%s: mttcan_config_rx failed.", ndev->name);
        return -EFAULT;
    }

    if (mttcan_config_tx(ndev, &priv->cfg)) {
        LOG(LOG_ERROR, "%s: mttcan_config_tx failed.", ndev->name);
        return -EFAULT;
    }

    if (mttcan_config_tsu(ndev, &priv->cfg)) {
        LOG(LOG_ERROR, "%s: mttcan_config_tsu failed.", ndev->name);
        return -EFAULT;
    }

    if (mttcan_select_int_line(ndev)) {
        LOG(LOG_ERROR, "%s: mttcan_select_int_line failed.", ndev->name);
        return -EFAULT;
    }

    return 0;
}

static void mttcan_handle_rx_timestamp(const struct net_device *ndev, u8 rxtsp, struct sk_buff *skb)
{
    unsigned long irq_flags;
    struct mttcan_priv *priv = netdev_priv(ndev);
    struct skb_shared_hwtstamps *hwtstamps = skb_hwtstamps(skb);
    u32 timestamp;
    u64 ns;
    s32 ret;

    timestamp = mttcan_read_reg(&priv->addr, REG_TSU_TS0 + ((u32)rxtsp * BYTES_OF_WORD));
    raw_spin_lock_irqsave(&priv->tc_lock, irq_flags);
    ns = timecounter_cyc2time(&priv->tc, timestamp);
    raw_spin_unlock_irqrestore(&priv->tc_lock, irq_flags);
    ret = memset_s(hwtstamps, sizeof(struct skb_shared_hwtstamps), 0, sizeof(struct skb_shared_hwtstamps));
    if (ret != EOK) {
        LOG(LOG_WARN, "%s:rx timestamp not cleared.(ret=%d)", ndev->name, ret);
    }
    hwtstamps->hwtstamp = ns_to_ktime(ns);

    return;
}

static void mttcan_read_rxb_r0(const void __iomem *element_addr, struct canfd_frame *cfd)
{
    u32 rxb_r0;

    rxb_r0 = readl(element_addr);
    if (rxb_r0 & RXB_R0_ESI) {
        cfd->flags |= CANFD_ESI;
    }

    if (rxb_r0 & RXB_R0_XTD) {
        cfd->can_id = rxb_r0 & RXB_R0_ID_MASK;
        cfd->can_id |= CAN_EFF_FLAG;
    } else {
        cfd->can_id = (rxb_r0 >> (CAN_EFF_ID_BITS - CAN_SFF_ID_BITS)) & CAN_SFF_MASK;
    }

    if (rxb_r0 & RXB_R0_RTR) {
        cfd->can_id |= CAN_RTR_FLAG;
    }
}

static struct canfd_frame *mttcan_read_rxb_r1(struct net_device *ndev, const void __iomem *element_addr,
    struct sk_buff **skb)
{
    u32 rxb_r1;
    struct canfd_frame *cfd = NULL;

    /* read R1 */
    rxb_r1 = readl(element_addr + BYTES_OF_WORD);
    if (rxb_r1 & RXB_R1_FDF) {
        *skb = alloc_canfd_skb(ndev, &cfd);
        if (unlikely(*skb == NULL)) {
            LOG(LOG_ERROR, "%s: alloc_canfd_skb failed.", ndev->name);
            goto exit;
        }

        cfd->len = can_fd_dlc2len((rxb_r1 & RXB_R1_DLC_MASK) >> RXB_R1_DLC_SHIFT);
        if (rxb_r1 & RXB_R1_BRS) {
            cfd->flags |= CANFD_BRS;
        }
    } else {
        *skb = alloc_can_skb(ndev, (struct can_frame **)&cfd);
        if (unlikely(*skb == NULL)) {
            LOG(LOG_ERROR, "%s: alloc_can_skb failed.", ndev->name);
            goto exit;
        }

        cfd->len = can_fd_dlc2len((rxb_r1 & RXB_R1_DLC_MASK) >> RXB_R1_DLC_SHIFT);
        if (cfd->len > CAN_MAX_DLC) {
            cfd->len = CAN_MAX_DLC;
        }
    }

    if (rxb_r1 & RXB_R1_TSC_BIT) {
        mttcan_handle_rx_timestamp(ndev, rxb_r1 & RXB_R1_RXTSP_MASK, *skb);
    }

    (*skb)->tstamp = ktime_get_real();
    return cfd;

exit:
    ndev->stats.rx_dropped++;
    return NULL;
}

static void mttcan_read_rx_element(struct net_device *ndev, u32 addr_offset)
{
    u32 ret;
    u32 data_word;
    u8 remain_bytes;
    u8 read_bytes = 0;
    struct mttcan_priv *priv = netdev_priv(ndev);
    void __iomem *element_addr = priv->addr.mram_base + addr_offset;
    struct sk_buff *skb = NULL;
    struct canfd_frame *cfd = NULL;

    /* read R1 */
    cfd = mttcan_read_rxb_r1(ndev, element_addr, &skb);
    if (cfd == NULL) {
        LOG(LOG_ERROR, "%s: mttcan_read_rxb_r1 failed.", ndev->name);
        return;
    }

    /* read R0 */
    mttcan_read_rxb_r0(element_addr, cfd);

    /* read data */
    remain_bytes = cfd->len;

    while (remain_bytes >= BYTES_OF_WORD) {
        /* read data_word from message ram */
        data_word = readl(element_addr + DATA_OFFSET + read_bytes);
        *(u32 *)(cfd->data + read_bytes) = data_word;
        read_bytes += BYTES_OF_WORD;
        remain_bytes -= BYTES_OF_WORD;
    }

    data_word = readl(element_addr + DATA_OFFSET + read_bytes);
    if (remain_bytes == 0x3) {
        cfd->data[read_bytes + 0x2] = (data_word >> DATA_BYTE2_OFF) & 0xFF;
        remain_bytes--;
    }

    if (remain_bytes == 0x2) {
        cfd->data[read_bytes + 1] = (data_word >> DATA_BYTE1_OFF) & 0xFF;
        remain_bytes--;
    }

    if (remain_bytes == 1) {
        cfd->data[read_bytes + 0] = (data_word >> DATA_BYTE0_OFF) & 0xFF;
    }

    ndev->stats.rx_packets++;
    ndev->stats.rx_bytes += cfd->len;

    ret = kfifo_put(&priv->rx_skb_kfifo, (const struct sk_buff *)skb);
    if (ret == 0) {
        priv->status_cnt.rx_kfifo_full_cnt++;
        kfree_skb(skb);
    }
}

static void mttcan_check_and_handle_ts_lost(const struct net_device *ndev, u32 txtsp)
{
    u32 tss1;
    struct mttcan_priv *priv = netdev_priv(ndev);

    tss1 = mttcan_read_reg(&priv->addr, REG_TSU_TSS1);
    if (tss1 & BIT(txtsp + TSS1_BIT_SHIFT)) {
        LOG(LOG_ERROR, "%s: TSS1=0x%08x", ndev->name, tss1);
        LOG(LOG_ERROR, "%s: timestamp lost", ndev->name);
    }
}

static void mttcan_set_skb_hwtstamps(const struct net_device *ndev, struct sk_buff * skb, u64 ns)
{
    s32 ret;
    struct skb_shared_hwtstamps *hwtstamps = skb_hwtstamps(skb);

    ret = memset_s(hwtstamps, sizeof(struct skb_shared_hwtstamps), 0, sizeof(struct skb_shared_hwtstamps));
    if (ret != EOK) {
        LOG(LOG_WARN, "%s:tx timestamp not cleared.(ret=%d)", ndev->name, ret);
    }
    hwtstamps->hwtstamp = ns_to_ktime(ns);
}

static void mttcan_handle_tx_timestamp(const struct net_device *ndev, u32 txe_e1)
{
    u32 ret;
    u32 txtsp;
    u32 mm_low;
    unsigned long irq_flags;
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 timestamp;
    u64 ns;
    mm_low = (txe_e1 & TXE_E1_MM_MASK) >> TXE_E1_MM_SHIFT;

    if (priv->can.echo_skb[mm_low]) {
        /* Using "struct canfd_frame::len" for the frame
         * length is supported on both CAN and CANFD frames.
        */
        struct sk_buff *skb = priv->can.echo_skb[mm_low];
        struct sk_buff *tmp_skb = skb_copy(skb, GFP_ATOMIC);
        if (tmp_skb == NULL) {
            return;
        }
        txtsp = txe_e1 & TXE_E1_TXTSP_MASK;
        timestamp = mttcan_read_reg(&priv->addr, REG_TSU_TS0 + ((u32)txtsp * BYTES_OF_WORD));

        raw_spin_lock_irqsave(&priv->tc_lock, irq_flags);
        ns = timecounter_cyc2time(&priv->tc, timestamp);
        raw_spin_unlock_irqrestore(&priv->tc_lock, irq_flags);

        mttcan_set_skb_hwtstamps(ndev, tmp_skb, ns);
        mttcan_set_skb_hwtstamps(ndev, skb, ns);

        ret = kfifo_put(&priv->tx_skb_kfifo, (const struct sk_buff *)tmp_skb);
        if (ret == 0) {
            priv->status_cnt.tx_kfifo_full_cnt++;
            kfree_skb(tmp_skb);
        }
        mttcan_check_and_handle_ts_lost(ndev, txtsp);
    }
}

static void mttcan_read_tx_event_element(const struct net_device *ndev, u32 addr_offset)
{
    u32 txe_e1;
    const struct mttcan_priv *priv = netdev_priv(ndev);
    void __iomem *element_addr = priv->addr.mram_base + addr_offset;
	
    /* read E1 */
    txe_e1 = readl(element_addr + BYTES_OF_WORD);
    if (txe_e1 & TXE_E1_TSC_MASK) {
        mttcan_handle_tx_timestamp(ndev, txe_e1);
    }
}

static void mttcan_write_txb_t0(void __iomem *element_addr, struct canfd_frame *cf)
{
    u32 txb_t0 = 0;

    if (cf->flags & CANFD_ESI) {
        txb_t0 |= TXB_T0_ESI;
    }

    if (cf->can_id & CAN_EFF_FLAG) {
        txb_t0 |= TXB_T0_XTD;
        txb_t0 |= cf->can_id & CAN_EFF_MASK;
    } else {
        txb_t0 |= ((cf->can_id & CAN_SFF_MASK) << (CAN_EFF_ID_BITS - CAN_SFF_ID_BITS));
    }

    if (cf->can_id & CAN_RTR_FLAG) {
        txb_t0 |= TXB_T0_RTR;
    }

    LOG(LOG_INFO, "txb_t0 = 0x%x", txb_t0);
    writel(txb_t0, element_addr);
}

static void mttcan_write_txb_t1(void __iomem *element_addr, struct canfd_frame *cf, u32 flags,
                                  struct mttcan_priv *priv, u32 txb_mm)
{
    u32 txb_t1, txb_dlc;

    txb_t1 = ((u64)txb_mm << TXB_T1_MML_SHIFT) & TXB_T1_MML_MASK;
    if (priv->elmt_param[ELMT_TXEF].num) {
        txb_t1 |= TXB_T1_EFC;
    }

    if (flags & MTTCAN_SEND_FLAG_FD) {
        txb_t1 |= TXB_T1_FDF;
        if (cf->flags & CANFD_BRS) {
            txb_t1 |= TXB_T1_BRS;
        }
    }

    txb_dlc = can_fd_len2dlc(cf->len);
    txb_t1 |= ((u64)txb_dlc << TXB_T1_DLC_SHIFT) & TXB_T1_DLC_MASK;

    LOG(LOG_INFO, "txb_t1 = 0x%x", txb_t1);

    writel(txb_t1, element_addr + BYTES_OF_WORD);
}

static void mttcan_write_tx_element(const struct net_device *ndev, u32 addr_offset,
                                    struct canfd_frame *cf, u32 flags, u32 txb_mm)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    void __iomem *element_addr = priv->addr.mram_base + addr_offset;
    u8 write_bytes = 0;
    u8 remain_bytes;
    u32 data_word;

    LOG(LOG_INFO, "%s write frame, flags: 0x%x, id: 0x%x, txb_idx: %u", ndev->name, flags, cf->can_id, txb_mm);

    /* write T0 */
    mttcan_write_txb_t0(element_addr, cf);

    /* write T1 */
    mttcan_write_txb_t1(element_addr, cf, flags, priv, txb_mm);

    /* write data */
    remain_bytes = cf->len;
    while (remain_bytes >= BYTES_OF_WORD) {
        data_word = *(u32 *)(cf->data + write_bytes);

        /* write data_word to message ram */
        writel(data_word, element_addr + DATA_OFFSET + write_bytes);
        write_bytes += BYTES_OF_WORD;
        remain_bytes -= BYTES_OF_WORD;
    }

    data_word = 0;
    if (remain_bytes == 0x3) {
        data_word |= cf->data[write_bytes + 0x2] << DATA_BYTE2_OFF;
        remain_bytes--;
    }

    if (remain_bytes == 0x2) {
        data_word |= cf->data[write_bytes + 1] << DATA_BYTE1_OFF;
        remain_bytes--;
    }

    if (remain_bytes == 1) {
        data_word |= cf->data[write_bytes + 0] << DATA_BYTE0_OFF;
        writel(data_word, element_addr + DATA_OFFSET + write_bytes);
    }
}

/* read-write control of message ram */
static u32 get_rxb_index(const struct net_device *ndev, u32 *ndat1, u32 *ndat2)
{
    s32 index1, index2;
    u32 rxb_idx;
    u32 temp;
    const struct mttcan_priv *priv = netdev_priv(ndev);

    index1 = ffs(*ndat1) - 1;
    index2 = ffs(*ndat2) - 1;

    if (index1 >= 0) {
        rxb_idx = (u32)index1;
        temp = 1U << rxb_idx;
        mttcan_write_reg(&priv->addr, REG_NDAT1, temp);
        (*ndat1) &= ~temp;
    } else {
        rxb_idx = (u32)index2 + NDAT_BITS;
        temp = 1U << (u32)index2;
        mttcan_write_reg(&priv->addr, REG_NDAT2, temp);
        (*ndat2) &= ~temp;
    }

    return rxb_idx;
}

static s32 get_txb_index(const struct net_device *ndev, u32 *txb_idx)
{
    u32 txbrp;        /* Tx Buffer Request Pending */
    u32 txfqs;        /* Tx FIFO/Queue Status */
    u32 ded_txb_free; /* Dedicated Tx Buffers free */
    u32 txf_put_idx;
    struct mttcan_priv *priv = netdev_priv(ndev);

    /* 1. get dedicated tx buffer index which is free */
    txbrp = mttcan_read_reg(&priv->addr, REG_TXBRP);
    ded_txb_free = ~(txbrp | (u32)priv->tx_obj);
    ded_txb_free &= priv->dedicated_txb_mask;
    if (ded_txb_free != 0) {
        *txb_idx = (u32)(ffs(ded_txb_free) - 1);
        return 0;
    }

    /* 2. get tx fifo/queue put_index if tx buffer full */
    txfqs = mttcan_read_reg(&priv->addr, REG_TXFQS);
    if (txfqs & TXFQS_TFQF_BIT) {
        return -EBUSY;
    }

    txf_put_idx = (txfqs & TXFQS_TFQPI_MASK) >> TXFQS_TFQPI_SHIFT;
    if (unlikely((u32)priv->tx_obj & (1U << txf_put_idx))) {
        return -EBUSY;
    }
    *txb_idx = txf_put_idx;

    return 0;
}

s32 mttcan_read_rx_fifo(struct net_device *ndev, u32 fifo_num, s32 weight)
{
    u32 reg_rxfs, reg_rxfa, elmt_type, elmt_size;
    u32 fifo_fill_level, addr_offset, rxfs, fgi;
    struct mttcan_priv *priv = netdev_priv(ndev);
    s32 packets = 0;

    if (weight <= 0) {
        return 0;
    }

    if (fifo_num == 0) {
        reg_rxfs = REG_RXF0S;
        elmt_type = ELMT_RXF0;
        reg_rxfa = REG_RXF0A;
        elmt_size = priv->elmt_size.rxf0;
        } else {
        reg_rxfs = REG_RXF1S;
        elmt_type = ELMT_RXF1;
        reg_rxfa = REG_RXF1A;
        elmt_size = priv->elmt_size.rxf1;
    }

    rxfs = mttcan_read_reg(&priv->addr, reg_rxfs);
    fifo_fill_level = rxfs & RXFS_FFL_MASK;

    while ((fifo_fill_level > 0) && (packets < weight)) {
        fgi = (rxfs & RXFS_FGI_MASK) >> RXFS_FGI_SHIFT;
        if (unlikely(priv->elmt_param[elmt_type].num <= fgi)) {
            LOG(LOG_ERROR, "%s: reg err fgi >= rxf ram size.", ndev->name);
        } else {
            addr_offset = priv->elmt_param[elmt_type].off + fgi * elmt_size;
            mttcan_read_rx_element(ndev, addr_offset);
        }
        mttcan_write_reg(&priv->addr, reg_rxfa, fgi);
        packets++;
        rxfs = mttcan_read_reg(&priv->addr, reg_rxfs);
        fifo_fill_level = rxfs & RXFS_FFL_MASK;
    }

    return packets;
}

s32 mttcan_read_rx_buffer(struct net_device *ndev, s32 weight)
{
    u32 addr_offset;
    u32 ndat1, ndat2; /* new data */
    u32 rxb_idx;
    s32 packets = 0;
    const struct mttcan_priv *priv = netdev_priv(ndev);
	
    if (weight <= 0) {
        return 0;
    }

    ndat1 = mttcan_read_reg(&priv->addr, REG_NDAT1);
    ndat2 = mttcan_read_reg(&priv->addr, REG_NDAT2);

    while ((ndat1 | ndat2) && (packets < weight)) {
        rxb_idx = get_rxb_index(ndev, &ndat1, &ndat2);
        if (unlikely(priv->elmt_param[ELMT_RXB].num <= rxb_idx)) {
            LOG(LOG_ERROR, "%s: reg err rxb_idx >= rxb ram size.", ndev->name);
            continue;
        } else {
            addr_offset = priv->elmt_param[ELMT_RXB].off + rxb_idx * priv->elmt_size.rxb;
            mttcan_read_rx_element(ndev, addr_offset);
        }
        packets++;
    }

    return packets;
}

static u32 mttcan_tx_free_skb(struct net_device *ndev, u32 tc_idx, u32 skb_max, struct sk_buff *skb)
{
    u32 bytes = 0;

    if (likely(tc_idx < skb_max)) {
        if (skb != NULL) {
            /* struct canfd is compatible with can frame */
            struct canfd_frame *cf = (struct canfd_frame *)skb->data;
            bytes = cf->len;
            can_free_echo_skb(ndev, tc_idx, NULL);
        }
    } else {
        bytes = CAN_ERR_DLC;
    }

    return bytes;
}

static void mttcan_get_tx_latency(struct mttcan_priv *priv, u32 tx_idx)
{
    struct sk_buff *skb = priv->can.echo_skb[tx_idx];
    u32 index;
    s64 ns_delta;

    if (unlikely(skb == NULL)) {
        return;
    }

    index = priv->can_perf_record[CAN_XMIT].index;

    ns_delta = ktime_to_ns(ktime_get_real()) - ktime_to_ns(skb->tstamp);
    if (ns_delta >= priv->can_perf_record[CAN_XMIT].latency_threshold) {
        if (index >= PERF_RECORD_SIZE) {
            index = 0;
        }
        priv->can_perf_record[CAN_XMIT].data[index].start_time = ktime_to_ns(skb->tstamp);
        priv->can_perf_record[CAN_XMIT].data[index].latency = ns_delta;
        index++;
    }
    priv->can_perf_record[CAN_XMIT].index = index;
    skb->tstamp = (ktime_t)0;

    return;
}

static struct sk_buff* get_echo_skb(struct mttcan_priv *priv, u32 tc_idx)
{
    if (tc_idx >= priv->can.echo_skb_max) {
        return NULL;
    }

    if (priv->can.echo_skb[tc_idx] != NULL) {
        struct sk_buff *skb = priv->can.echo_skb[tc_idx];
        priv->can.echo_skb[tc_idx] = NULL;
        return skb;
    }

    return NULL;
}

static void mttcan_tx_complete_done(struct net_device *ndev, u32 tc_idx, u32 *tx_complete)
{
    struct net_device_stats *ndev_stats = &ndev->stats;
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 bytes = 0;
    struct sk_buff *skb = NULL;
    u32 ret;

    if (!netif_running(ndev)) {
        skb = priv->can.echo_skb[tc_idx];
        bytes = mttcan_tx_free_skb(ndev, tc_idx, priv->can.echo_skb_max, skb);
    } else {
        mttcan_get_tx_latency(priv, tc_idx);
        skb = get_echo_skb(priv, tc_idx);
        if (skb != NULL) {
            struct canfd_frame *cf = (struct canfd_frame *)skb->data;
            bytes = (u32)cf->len;

            ret = kfifo_put(&priv->tx_skb_kfifo, (const struct sk_buff *)skb);
            if (ret == 0) {
                priv->status_cnt.tx_kfifo_full_cnt++;
                kfree_skb(skb);
            }
        }
    }
    LOG(LOG_INFO, "%s: tx_complete ok.", ndev->name);

    ndev_stats->tx_bytes += bytes;
    ndev_stats->tx_packets++;
    clear_bit(tc_idx, (void *)&priv->tx_obj);
    *tx_complete &= ~(1U << tc_idx);

    return;
}

static void mttcan_tx_complete_from_buf(struct net_device *ndev, u32 *tx_complete)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 buff_mask = 0; /* buff mask */
    u32 tc_idx;

    if (priv->cfg.tx_element_num[TX_ELMT_BUF] != 0) {
        buff_mask = GEN_MASK(priv->cfg.tx_element_num[TX_ELMT_BUF], 0);
    } else {
        return;
    }

    while (*tx_complete & buff_mask) {
        tc_idx = (u32)ffs(*tx_complete) - 1;
        if (tc_idx >= priv->cfg.tx_element_num[TX_ELMT_BUF]) {
            /* buff fetch finished. */
            break;
        }
        mttcan_tx_complete_done(ndev, tc_idx, tx_complete);
    }

    return;
}

static void mttcan_tx_complete_from_queue(struct net_device *ndev, u32 *tx_complete)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 tc_idx;

    while (*tx_complete) {
        tc_idx = (u32)ffs(*tx_complete) - 1;
        if (tc_idx >= priv->cfg.tx_element_num[TX_ELMT_FQ] + priv->cfg.tx_element_num[TX_ELMT_BUF]) {
            /* buff fetch finished. */
            break;
        }
        mttcan_tx_complete_done(ndev, tc_idx, tx_complete);
    }

    return;
}

static void mttcan_tx_complete_from_fifo(struct net_device *ndev, u32 *tx_complete, u32 fifo_len)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 tc_idx, tfqs;
    bool find_first_bit = false;
    u32 i;

    tfqs = mttcan_read_reg(&priv->addr, REG_TXFQS);
    tc_idx = (tfqs & TXFQS_TFQPI_MASK) >> TXFQS_TFQPI_SHIFT;

    for (i = 0; i < fifo_len; i++, tc_idx++) {
        if (tc_idx >= priv->cfg.tx_element_num[TX_ELMT_FQ] + priv->cfg.tx_element_num[TX_ELMT_BUF]) {
            tc_idx = priv->cfg.tx_element_num[TX_ELMT_BUF];
        }

        /* find the first set position */
        if (!find_first_bit) {
            if ((*tx_complete & (1 << tc_idx)) == 0) {
                continue;
            } else {
                find_first_bit = true;
            }
        }

        if (find_first_bit) {
            if ((*tx_complete & (1 << tc_idx)) == 0) {
                break;
            }
        }
        LOG(LOG_INFO, "%s: tx_complete = %u tc_idx = %u.", ndev->name, *tx_complete, tc_idx);
        mttcan_tx_complete_done(ndev, tc_idx, tx_complete);
    }

    return;
}

void mttcan_tx_complete(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    unsigned long irq_flags;
    u32 tx_complete;
    u32 txbc;
    u32 txbc_tfqs; /* fifo or queue size */
    u32 txbto; /* Tx Buffer Transmission Occurred */

    raw_spin_lock_irqsave(&priv->tx_complete, irq_flags);
    txbto = mttcan_read_reg(&priv->addr, REG_TXBTO);
    tx_complete = txbto & (u32)priv->tx_obj;

    if (unlikely(!tx_complete)) {
        raw_spin_unlock_irqrestore(&priv->tx_complete, irq_flags);
        return;
    }

    txbc = mttcan_read_reg(&priv->addr, REG_TXBC);
    txbc_tfqs = (txbc & TXBC_TFQS_MASK) >> TXBC_TFQS_SHIFT;

    LOG(LOG_INFO, "%s, txbc = %u,tx_complete = %u.", ndev->name, txbc, tx_complete);
    /* first buff */
    mttcan_tx_complete_from_buf(ndev, &tx_complete);

    /* check fifo/queue size */
    if (txbc_tfqs == 0) {
        raw_spin_unlock_irqrestore(&priv->tx_complete, irq_flags);
        return;
    }

    if (txbc & TXBC_TFQM_BIT) { /* queue */
        mttcan_tx_complete_from_queue(ndev, &tx_complete);
    } else { /* fifo */
        mttcan_tx_complete_from_fifo(ndev, &tx_complete, txbc_tfqs);
    }
    raw_spin_unlock_irqrestore(&priv->tx_complete, irq_flags);
}

void mttcan_tx_event(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 max_cnt = priv->elmt_param[ELMT_TXEF].num;
    u32 addr_offset, txefs, fill_level;
    u32 efgi = 0;

    txefs = mttcan_read_reg(&priv->addr, REG_TXEFS);
    fill_level = (txefs & TXEFS_EFFL_MASK) >> TXEFS_EFFL_SHIFT;
    if (unlikely(fill_level == 0)) {
        return;
    }

    do {
        efgi = (txefs & TXEFS_EFGI_MASK) >> TXEFS_EFGI_SHIFT;
        if (unlikely(priv->elmt_param[ELMT_TXEF].num <= efgi)) {
            LOG(LOG_ERROR, "%s: reg err, efgi >= txef ram size.", ndev->name);
        } else {
            addr_offset = priv->elmt_param[ELMT_TXEF].off + efgi * ELMT_SIZE_TXEF;
            /* read tx event fifo */
            mttcan_read_tx_event_element(ndev, addr_offset);
        }

        mttcan_write_reg(&priv->addr, REG_TXEFA, efgi);
        txefs = mttcan_read_reg(&priv->addr, REG_TXEFS);
        fill_level = (txefs & TXEFS_EFFL_MASK) >> TXEFS_EFFL_SHIFT;
        max_cnt--;
    } while ((fill_level > 0) && (max_cnt != 0));
}

void mttcan_tx_cancel_finish(struct net_device *ndev)
{
    struct net_device_stats *ndev_stats = &ndev->stats;
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 tx_cancel_idx;
    u32 tx_cancel, txbcf;
    unsigned long irq_flags;

    raw_spin_lock_irqsave(&priv->tx_complete, irq_flags);
    txbcf = mttcan_read_reg(&priv->addr, REG_TXBCF);
    tx_cancel = txbcf & priv->tx_obj;

    while (tx_cancel) {
        tx_cancel_idx = (u32)ffs(tx_cancel) - 1;
        can_free_echo_skb(ndev, tx_cancel_idx, NULL);
        clear_bit(tx_cancel_idx, (void *)&priv->tx_obj);
        tx_cancel &= ~(1U << tx_cancel_idx);
        ndev_stats->tx_aborted_errors++;
    }
    raw_spin_unlock_irqrestore(&priv->tx_complete, irq_flags);
}

static s32 mttcan_add_tx_request(struct sk_buff *skb, const struct net_device *ndev, u32 txb_idx)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    unsigned long irq_flags;

    raw_spin_lock_irqsave(&priv->tx_complete, irq_flags);
    if ((!netif_carrier_ok(priv->ndev)) || test_and_set_bit(txb_idx, (void *)&priv->tx_obj) == 1) {
        raw_spin_unlock_irqrestore(&priv->tx_complete, irq_flags);
        if (skb) {
            skb->tstamp = (ktime_t)0;
        }
        LOG(LOG_ERROR, "%s: index %u is in use.", priv->ndev->name, txb_idx);
        return -EBUSY;
    }
    /* used for local loopback */
    if (skb) {
        (void)can_put_echo_skb(skb, priv->ndev, txb_idx, 0);
    }
    mttcan_write_reg(&priv->addr, REG_TXBAR, (1U << txb_idx));
    raw_spin_unlock_irqrestore(&priv->tx_complete, irq_flags);

    return 0;
}

static void mttcan_tx_fifo_check_stop(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 txfq_free;

    /* If the TX buffer/FIFO/queue is full, stop tx queue.
     * this step must before call mttcan_add_tx_request function.
     */
    txfq_free = mttcan_tx_fifo_free_level(priv);
    if (txfq_free == 1 && priv->dedicated_txb_mask == 0) {
        netif_stop_queue(priv->ndev);
    }

    if (txfq_free == 0 && mttcan_tx_buff_free_less_one(priv)) {
        netif_stop_queue(priv->ndev);
    }
}

static void mttcan_remediate_tx_queue(const struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    if (priv->can.state == CAN_STATE_BUS_OFF) {
        return;
    }

    if (mttcan_tx_fifo_full(priv)) {
        if (!netif_queue_stopped(ndev)) {
            netif_stop_queue(priv->ndev);
        }
        return;
    }

    if (netif_queue_stopped(ndev)) {
        netif_wake_queue(priv->ndev);
    }

    return;
}

s32 mttcan_write_tx_message(const struct net_device *ndev, struct sk_buff *skb, struct canfd_frame *cf, u32 flags)
{
    u32 len_max = (flags & MTTCAN_SEND_FLAG_FD) ? CANFD_MAX_DLEN : CAN_MAX_DLEN;
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 addr_offset, txbto, txfqs, txb_idx;
    s32 ret;

    if (cf->len > len_max) {
        LOG(LOG_ERROR, "frame len(%u) out range %u", cf->len, len_max);
        return -EINVAL;
    }

    spin_lock(&priv->tx_lock);
    /* get dedicated tx buffer or tx fifo/queue index */
    ret = get_txb_index(ndev, &txb_idx);
    if (unlikely(ret != 0)) {
        txbto = mttcan_read_reg(&priv->addr, REG_TXBTO);
        txfqs = mttcan_read_reg(&priv->addr, REG_TXFQS);
        LOG(LOG_INFO, "get txb idx failed, tx_obj: 0x%llx, txfqs: 0x%x, txbto: 0x%x", priv->tx_obj, txfqs, txbto);
        goto err_full;
    }

    if (unlikely(txb_idx >= priv->cfg.element_num[ELMT_TXB])) {
        LOG(LOG_ERROR, "%s: get_txb_index error, index is invalid.", ndev->name);
        goto err_full;
    }

    addr_offset = priv->elmt_param[ELMT_TXB].off + (txb_idx) * priv->elmt_size.txb;
    mttcan_write_tx_element(ndev, addr_offset, cf, flags, txb_idx);

    mttcan_tx_fifo_check_stop(ndev);

    ret = mttcan_add_tx_request(skb, ndev, txb_idx);
    spin_unlock(&priv->tx_lock);

    if ((ret == 0) && (skb != NULL)) {
        skb->tstamp = ktime_get_real();
    }

    return ret;

err_full:
    spin_unlock(&priv->tx_lock);
    mttcan_remediate_tx_queue(ndev);
    priv->status_cnt.tx_buffer_full_err_cnt++;

    return -EBUSY;
}
