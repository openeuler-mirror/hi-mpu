// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: UCMI Controller hardware interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef UCMI_HW_H
#define UCMI_HW_H

#define UCMI_CTRL 0x000
typedef union {
    struct {
        u32 ucmi_work_mode : 1;
        u32 ucmi_loop_mode : 1;
        u32 rsvd : 1;
        u32 ucmi_sample_edge : 1;
        u32 ucmi_slv_crc_en : 1;
        u32 resp_err_en : 1;
        u32 ucmi_tx_edge : 1;
        u32 ucmi_rx_dly_sel : 1;
        u32 ucmi_out_dly_sel : 2;
        u32 ucmi_clk_cg_en : 1;
        u32 ucmi_auto_lock_en : 1;
        u32 ucmi_slv_dw_sel : 2;
        u32 rsvd14_31 : 18;
    } bits;
    u32 reg32;
} ucmi_ctrl_u;
#define UCMI_SCLK_OUT_DIV 0x004
#define UCMI_ABNOR_INTR_RAW	0x008
typedef union {
    struct {
        u32 mst_mode_err_raw : 1;        /* BIT 0 */
        u32 mst_invalid_rd_raw : 1;      /* BIT 1 */
        u32 mst_invalid_wr_raw : 1;      /* BIT 2 */
        u32 mst_rd_ot_err_raw : 1;       /* BIT 3 */
        u32 mst_rd_crc_err_raw : 1;      /* BIT 4 */
        u32 slv_wr_discard_err_raw : 1;  /* BIT 5 */
        u32 slv_rd_crc_err_raw : 1;      /* BIT 6 */
        u32 slv_wr_crc_err_raw : 1;      /* BIT 7 */
        u32 slv_axi_resp_err_raw : 1;    /* BIT 8 */
        u32 slv_axi_ot_err_raw : 1;      /* BIT 9 */
        u32 slv_pkt_err_raw : 1;         /* BIT 10 */
        u32 slv_rx_fifo_full_raw : 1;    /* BIT 11 */
        u32 slv_fsm_err_raw : 1;         /* BIT 12 */
        u32 mst_rx_fifo_full_raw : 1;    /* BIT 13 */
        u32 ucmi_pare_check_err_raw : 1; /* BIT 14 */
        u32 axi_m_poison_err_raw : 1;    /* BIT 15 */
        u32 rsvd : 16;                   /* BIT 16-31 */
    } bits;
    u32 reg32;
} ucmi_abnor_intr_raw_u;
#define UCMI_ABNOR_INTR_STAT 0x00C
#define UCMI_ABNOR_IMSK	0x010
#define UCMI_ABNOR_MASK_ALL 0xffff
#define UCMI_SRC_4M	UCMI 0x014
#define UCMI_SRC_16M 0x018
#define UCMI_OT_GATE 0x01C
#define UCMI_FAULT_ADDR	0x020
#define UCMI_FAULT_STATUS 0x024
#define UCMI_FAULT_CLR 0x028
#define UCMI_SLV_CRC_CNT 0x02C
#define UCMI_MST_CRC_CNT 0x030
#define UCMI_SLV_WR_DISCARD_CNT	0x034
#define UCMI_LOCK 0x038
#define UCMI_LOCK_KEY 0xffff0000
#define UCMI_UNLOCK_KEY 0x5a5a5a5a
#define UCMI_STATUS	0x03C
#define UCMI_VMID 0x040
#define UCMI_GRPID 0x044
#define UCMI_MPU_BYPASS 0x048
#define UCMI_MST_IDLE_CNT 0x04C
#define UCMI_AXI_BASE_ADDR 0x050
#define UCMI_REG_CFG_EN	0x054
#define UCMI_REMAP_4M(n) (0x100 + (n) * 4)
typedef union {
    struct {
        u32 remote_addr : 10;
        u32 rsvd : 6;
        u32 remote_id : 4;
        u32 busy : 1;
        u32 ucmi_dw_sel : 2;
        u32 ucmi_crc_en : 1;
        u32 rsvd1 : 8;
    } bits;
    u32 reg32;
} ucmi_remap_4m_u;

#define UCMI_REMAP_16M(n) (0x200 + (n) * 4)
typedef union {
    struct {
        u32 remote_addr : 8;
        u32 rsvd : 8;
        u32 remote_id : 4;
        u32 busy : 1;
        u32 ucmi_dw_sel : 2;
        u32 ucmi_crc_en : 1;
        u32 rsvd1 : 8;
    } bits;
    u32 reg32;
} ucmi_remap_16m_u;
#define UCMI0_WINDOW_IDX 10
#define UCMI1_WINDOW_IDX 31
#define UCMI_BT_REMOTE_ADDR 0x0

#define UCMI_SLV_PIPE_EN 0x300
#define UCMI_MST_PIPE_EN 0x304
#define UCMI_AXI_HIGH_ADDR_CFG(window_num) (0x400 + 0x04 * (window_num))
#define UCMI_SLV_RX_CFG	0x520
typedef union {
    struct {
        u32 ucmi_slv_rx_fifo_af_level : 9;
        u32 ucmi_slv_rx_cfg : 2;
        u32 high_addr_window_en : 1;
        u32 rsvd : 20;
    } bits;
    u32 reg32;
} ucmi_slv_rx_cfg_u;
#define UCMI_SLV_TX_CFG	0x528
#define UCMI_MST_TX_CFG	0x560
#define UCMI_MST_RX_CFG	0x568
#define UCMI_AXI_M_ARUSER_CFG0	0x580
#define UCMI_AXI_M_ARUSER_CFG1	0x584
#define UCMI_AXI_M_ARUSER_CFG2	0x588
#define UCMI_AXI_M_ARUSER_CFG3	0x58C
#define UCMI_AXI_M_AWUSER_CFG0	0x590
#define UCMI_AXI_M_AWUSER_CFG1	0x594
#define UCMI_AXI_M_AWUSER_CFG2	0x598
#define UCMI_AXI_M_AWUSER_CFG3	0x59C
#define UCMI_AXI_M_ARCACHE_CFG	0x5A0
#define UCMI_AXI_M_AWCACHE_CFG	0x5A4
#define UCMI_RAS_CE_EN 0x5B0
#define UCMI_RAS_NFE_EN 0x5B4
#define UCMI_RAS_FE_EN 0x5B8

#define LP_UCMI_CTRL(n) (0x870 + 0x8 * (n))
#define LP_UCMI_CTRL_SLV_DW(n) (((n) & 0x3) << 1)
#define LP_UCMI_ST(n) (0x874 + 0x8 * (n))

#endif
