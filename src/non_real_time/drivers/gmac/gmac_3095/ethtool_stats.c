// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Files related to gmac statistics
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include "comm_knl_api.h"
#include "gmac_csr_addr_define.h"
#include "pcu_csr_addr_define.h"
#include "gmac.h"
#include "gmac_hw.h"
#include "ethtool.h"

static void gmac_ethtool_get_estats_rx_cnt(unsigned long base_addr, struct gmac_ethtool_stats *pges)
{
    u64 read_val = 0;

    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_UC_PKTS_OFFSET_ADDR), read_val);
    pges->rx_uc_pkts_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_MC_PKTS_OFFSET_ADDR), read_val);
    pges->rx_mc_pkts_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_BC_PKTS_OFFSET_ADDR), read_val);
    pges->rx_bc_pkts_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_TAGGED_OFFSET_ADDR), read_val);
    pges->rx_vlan_pkt_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PAUSE_MACCONTROL_FRAMCOUNTER_OFFSET_ADDR), read_val);
    pges->rx_fw_ctrl_frame_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_OCTETS_TOTAL_OK_OFFSET_ADDR), read_val);
    pges->rx_octets_total_ok_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_OCTETS_BAD_OFFSET_ADDR), read_val);
    pges->rx_octets_bad_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_OCTETS_TOTAL_FILT_OFFSET_ADDR), read_val);
    pges->rx_octets_total_filt_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_FILT_PKT_CNT_OFFSET_ADDR), read_val);
    pges->rx_filt_pkt_cnt += read_val;

    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PKTS_64OCTETS_OFFSET_ADDR), read_val);
    pges->rx_framsize_64 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PKTS_65TO127OCTETS_OFFSET_ADDR), read_val);
    pges->rx_framsize_65_127 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PKTS_128TO255OCTETS_OFFSET_ADDR), read_val);
    pges->rx_framsize_128_255 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PKTS_255TO511OCTETS_OFFSET_ADDR), read_val);
    pges->rx_framsize_256_511 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PKTS_512TO1023OCTETS_OFFSET_ADDR), read_val);
    pges->rx_framsize_512_1023 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PKTS_1024TO1518OCTETS_OFFSET_ADDR), read_val);
    pges->rx_framsize_1024_1518 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_PKTS_1519TOMAXOCTETS_OFFSET_ADDR), read_val);
    pges->rx_framsize_bt_1518 += read_val;

    return;
}

static void gmac_ethtool_get_estats_rx_errcnt(unsigned long base_addr, struct gmac_ethtool_stats *pges)
{
    u64 read_val = 0;

    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_LONG_ERRORS_OFFSET_ADDR), read_val);
    pges->rx_frame_long_err_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_VERY_LONG_ERR_CNT_OFFSET_ADDR), read_val);
    pges->rx_frame_very_long_err_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_RUNT_ERR_CNT_OFFSET_ADDR), read_val);
    pges->rx_frame_runt_err_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_SHORT_ERR_CNT_OFFSET_ADDR), read_val);
    pges->rx_frame_short_err_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_OVERRUN_CNT_OFFSET_ADDR), read_val);
    pges->rx_overrun_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_FCS_ERRORS_OFFSET_ADDR), read_val);
    pges->rx_fcs_error_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_DATA_ERR_OFFSET_ADDR), read_val);
    pges->rx_data_error_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_RX_ALIGN_ERRORS_OFFSET_ADDR), read_val);
    pges->rx_align_error_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_RX_BUFRQ_ERR_CNT_OFFSET_ADDR), read_val);
    pges->rx_rbuff_rq_err_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_RX_WE_ERR_CNT_OFFSET_ADDR), read_val);
    pges->rx_we_err_cnt += read_val;

    return;
}

static void gmac_ethtool_get_estats_tx_cnt(unsigned long base_addr, struct gmac_ethtool_stats *pges)
{
    u64 read_val = 0;

    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_UC_PKTS_OFFSET_ADDR), read_val);
    pges->tx_uc_pkts_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_MC_PKTS_OFFSET_ADDR), read_val);
    pges->tx_mc_pkts_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_BC_PKTS_OFFSET_ADDR), read_val);
    pges->tx_bc_pkts_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_TAGGED_OFFSET_ADDR), read_val);
    pges->tx_vlan_pkt_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PAUSE_FRAMES_OFFSET_ADDR), read_val);
    pges->tx_fw_ctrl_frame_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_OCTETS_TRANSMITTED_OK_OFFSET_ADDR), read_val);
    pges->tx_octets_total_ok_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_OCTETS_TRANSMITTED_BAD_OFFSET_ADDR), read_val);
    pges->tx_octets_bad_cnt += read_val;

    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PKTS_64OCTETS_OFFSET_ADDR), read_val);
    pges->tx_framsize_64 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PKTS_65TO127OCTETS_OFFSET_ADDR), read_val);
    pges->tx_framsize_65_127 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PKTS_128TO255OCTETS_OFFSET_ADDR), read_val);
    pges->tx_framsize_128_255 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PKTS_255TO511OCTETS_OFFSET_ADDR), read_val);
    pges->tx_framsize_256_511 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PKTS_512TO1023OCTETS_OFFSET_ADDR), read_val);
    pges->tx_framsize_512_1023 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PKTS_1024TO1518OCTETS_OFFSET_ADDR), read_val);
    pges->tx_framsize_1024_1518 += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_PKTS_1519TOMAXOCTETS_OFFSET_ADDR), read_val);
    pges->tx_framsize_bt_1518 += read_val;

    return;
}

static void gmac_ethtool_get_estats_tx_errcnt(unsigned long base_addr, struct gmac_ethtool_stats *pges)
{
    u64 read_val = 0;

    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_CRC_ERROR_OFFSET_ADDR), read_val);
    pges->tx_fcs_error_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_UNDERRUN_OFFSET_ADDR), read_val);
    pges->tx_underrun_err_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_TX_CS_FAIL_CNT_OFFSET_ADDR), read_val);
    pges->tx_add_cs_fail_cnt += read_val;

    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_TX_BUFRL_ERR_CNT_OFFSET_ADDR), read_val);
    pges->tx_buffrl_err_cnt += read_val;

    return;
}

static void gmac_ethtool_get_estats_rx_drpcnt(
    unsigned long base_addr, gmac_private_s *gmac_priv, struct gmac_ethtool_stats *pges)
{
    u64 read_val = 0;

    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_RX_OVER_FLOW_CNT_OFFSET_ADDR), read_val);
    pges->rx_overrun_drop_cnt += read_val;

    return;
}

static void gmac_ethtool_get_estats_tx_drpcnt(unsigned long base_addr, struct gmac_ethtool_stats *pges)
{
    u64 read_val = 0;

    GMAC_REG_READ((uintptr_t)(base_addr + GMAC_CSR_TX_EXCESSIVE_LENGTH_DROP_OFFSET_ADDR), read_val);
    pges->tx_excessive_drop_cnt += read_val;
    GMAC_REG_READ((uintptr_t)(base_addr + PCU_CSR_TX_DROP_CNT_OFFSET_ADDR), read_val);
    pges->tx_overrun_drop_cnt += read_val;

    return;
}

struct gmac_ethtool_stats *gmac_ethtool_get_estats(gmac_private_s *gmac_priv)
{
    struct gmac_ethtool_stats *pges = &gmac_priv->ges;
    unsigned long base_addr = g_gmac_dev->mac_devs[gmac_priv->id]->base_addr;

    /* RX COUNT */
    gmac_ethtool_get_estats_rx_cnt(base_addr, pges);

    /* RX ERROR COUNT */
    gmac_ethtool_get_estats_rx_errcnt(base_addr, pges);

    /* TX COUNT */
    gmac_ethtool_get_estats_tx_cnt(base_addr, pges);

    /* TX ERROR COUNT */
    gmac_ethtool_get_estats_tx_errcnt(base_addr, pges);

    /* RX DROP COUNT */
    gmac_ethtool_get_estats_rx_drpcnt(base_addr, gmac_priv, pges);

    /* TX DROP COUNT */
    gmac_ethtool_get_estats_tx_drpcnt(base_addr, pges);

    return pges;
}
