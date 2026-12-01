// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * MCTP Controller Driver interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef MCTP_HW_H
#define MCTP_HW_H

#define MCTP_QUEUE_CTRL(queue_idx) (0x0000 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_en            : 1; /* [0] */
        u32    mctp_rx_en            : 1; /* [1] */
        u32    mctp_tx_reset         : 1; /* [2] */
        u32    mctp_rx_reset         : 1; /* [3] */
        u32    mctp_tx_coal_en       : 1; /* [4] */
        u32    mctp_rx_coal_en       : 1; /* [5] */
        u32    mctp_queue_work_mode  : 1; /* [6] */
        u32    mctp_queue_msg_type   : 3; /* [9..7] */
        u32    mctp_queue_ep_mapping : 4; /* [13..10] */
        u32    reserved_0            : 2; /* [15..14] */
        u32    mctp_queue_unit       : 2; /* [17..16] */
        u32    tx_abort_quit         : 1; /* [18] */
        u32    reserved_1            : 13; /* [31..19] */
    } bits;
    u32    reg32;
} mctp_queue_ctrl_u;

#define MCTP_RX_BASE_ADDR_HIGH(queue_idx) (0x0004 + (queue_idx) * 0x80)
#define MCTP_RX_BASE_ADDR_LOW(queue_idx) (0x0008 + (queue_idx) * 0x80)
#define MCTP_RX_QUEUE_DEPTH(queue_idx) (0x000C + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_rx_queue_depth   : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} mctp_rx_queue_depth_u;

#define MCTP_RX_AFULL_THRESHOLD(queue_idx) (0x0010 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_rx_afull_threshold : 8; /* [7..0] */
        u32    reserved_0            : 24; /* [31..8] */
    } bits;
    u32    reg32;
} mctp_rx_afull_threshold_u;

#define MCTP_RX_QUEUE_HEAD(queue_idx) (0x0014 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_rx_queue_head    : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} mctp_rx_queue_head_u;

#define MCTP_RX_QUEUE_TAIL(queue_idx) (0x0018 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_rx_queue_tail    : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} mctp_rx_queue_tail_u;

#define MCTP_TX_BASE_ADDR_HIGH(queue_idx) (0x001C + (queue_idx) * 0x80)
#define MCTP_TX_BASE_ADDR_LOW(queue_idx) (0x0020 + (queue_idx) * 0x80)
#define MCTP_TX_QUEUE_DEPTH(queue_idx) (0x0024 + (queue_idx) * 0x80)
/* Define the union mctp_tx_queue_depth_u */
typedef union {
    struct {
        u32    mctp_tx_queue_depth   : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} mctp_tx_queue_depth_u;

#define MCTP_TX_QUEUE_HEAD(queue_idx) (0x0028 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_queue_head    : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} mctp_tx_queue_head_u;

#define MCTP_TX_QUEUE_TAIL(queue_idx) (0x002C + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_queue_tail    : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} mctp_tx_queue_tail_u;

#define MCTP_INT_MAPPING(queue_idx) (0x0030 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_msg_cpl_int_map : 1; /* [0] */
        u32    mctp_rx_mctp_msg_cpl_int_map : 1; /* [1] */
        u32    mctp_rx_other_msg_cpl_int_map : 1; /* [2] */
        u32    mctp_rx_buffer_afull_int_map : 1; /* [3] */
        u32    mctp_tx_len_err_drop_int_map : 1; /* [4] */
        u32    mctp_tx_alloc_buff_fail_drop_int_map : 1; /* [5] */
        u32    mctp_rx_tlp_err_drop_int_map : 1; /* [6] */
        u32    mctp_rx_buff_full_drop_int_map : 1; /* [7] */
        u32    mctp_tx_axi_err_int_map : 1; /* [8] */
        u32    mctp_rx_axi_err_int_map : 1; /* [9] */
        u32    reserved_0            : 22; /* [31..10] */
    } bits;

    u32    reg32;
} U_MCTP_INT_MAPPING;

#define MCTP_INTRPT_STA(queue_idx) (0x0034 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_msg_cpl_int_sts : 1; /* [0] */
        u32    mctp_rx_mctp_msg_cpl_int_sts : 1; /* [1] */
        u32    mctp_rx_other_msg_cpl_int_sts : 1; /* [2] */
        u32    mctp_rx_buffer_afull_int_sts : 1; /* [3] */
        u32    mctp_tx_len_err_drop_int_sts : 1; /* [4] */
        u32    mctp_tx_alloc_buff_fail_drop_int_sts : 1; /* [5] */
        u32    mctp_rx_tlp_err_drop_int_sts : 1; /* [6] */
        u32    mctp_rx_buff_full_drop_int_sts : 1; /* [7] */
        u32    mctp_tx_axi_err_int_sts : 1; /* [8] */
        u32    mctp_rx_axi_err_int_sts : 1; /* [9] */
        u32    reserved_0            : 22; /* [31..10] */
    } bits;
    u32    reg32;
} U_MCTP_INTRPT_STA;

#define MCTP_INTRPT_SET(queue_idx) (0x0038 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_msg_cpl_int_set : 1; /* [0] */
        u32    mctp_rx_mctp_msg_cpl_int_set : 1; /* [1] */
        u32    mctp_rx_other_msg_cpl_int_set : 1; /* [2] */
        u32    mctp_rx_buffer_afull_int_set : 1; /* [3] */
        u32    mctp_tx_len_err_drop_int_set : 1; /* [4] */
        u32    mctp_tx_alloc_buff_fail_drop_int_set : 1; /* [5] */
        u32    mctp_rx_tlp_err_drop_int_set : 1; /* [6] */
        u32    mctp_rx_buff_full_drop_int_set : 1; /* [7] */
        u32    mctp_tx_axi_err_int_set : 1; /* [8] */
        u32    mctp_rx_axi_err_int_set : 1; /* [9] */
        u32    reserved_0            : 22; /* [31..10] */
    } bits;
    u32    reg32;
} U_MCTP_INTRPT_SET;

#define MCTP_INTRPT_MASK(queue_idx) (0x003C + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_msg_cpl_int_mask : 1; /* [0] */
        u32    mctp_rx_mctp_msg_cpl_int_mask : 1; /* [1] */
        u32    mctp_rx_other_msg_cpl_int_mask : 1; /* [2] */
        u32    mctp_rx_buffer_afull_int_mask : 1; /* [3] */
        u32    mctp_tx_len_err_drop_int_mask : 1; /* [4] */
        u32    mctp_tx_alloc_buff_fail_drop_int_mask : 1; /* [5] */
        u32    mctp_rx_tlp_err_drop_int_mask : 1; /* [6] */
        u32    mctp_rx_buff_full_drop_int_mask : 1; /* [7] */
        u32    mctp_tx_axi_err_int_mask : 1; /* [8] */
        u32    mctp_rx_axi_err_int_mask : 1; /* [9] */
        u32    reserved_0            : 22; /* [31..10] */
    } bits;
    u32    reg32;
} U_MCTP_INTRPT_MASK;

#define MCTP_INTRPT_SOURCE(queue_idx) (0x0040 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_msg_cpl_int_src : 1; /* [0] */
        u32    mctp_rx_mctp_msg_cpl_int_src : 1; /* [1] */
        u32    mctp_rx_other_msg_cpl_int_src : 1; /* [2] */
        u32    mctp_rx_buff_afull_int_src : 1; /* [3] */
        u32    mctp_tx_len_err_drop_int_src : 1; /* [4] */
        u32    mctp_tx_alloc_buff_fail_drop_int_src : 1; /* [5] */
        u32    mctp_rx_tlp_err_drop_int_src : 1; /* [6] */
        u32    mctp_rx_buff_full_drop_int_src : 1; /* [7] */
        u32    mctp_tx_axi_err_int_src : 1; /* [8] */
        u32    mctp_rx_axi_err_int_src : 1; /* [9] */
        u32    reserved_0            : 22; /* [31..10] */
    } bits;
    u32    reg32;
} U_MCTP_INTRPT_SOURCE;

#define MCTP_RX_SEND_HED_CTRL(queue_idx) (0x0044 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_rx_strmid        : 16; /* [15..0] */
        u32    mctp_rx_attr          : 3; /* [18..16] */
        u32    reserved_0            : 13; /* [31..19] */
    } bits;
    u32    reg32;
} U_MCTP_RX_SEND_HED_CTRL;

#define MCTP_TX_SEND_HED_CTRL(queue_idx) (0x0048 + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_tx_strmid        : 16; /* [15..0] */
        u32    mctp_tx_attr          : 3; /* [18..16] */
        u32    reserved_0            : 13; /* [31..19] */
    } bits;
    u32    reg32;
} U_MCTP_TX_SEND_HED_CTRL;

#define MCTP_HED_CHECK(queue_idx) (0x004C + (queue_idx) * 0x80)
typedef union {
    struct {
        u32    mctp_hdr_vdid_field   : 16; /* [15..0] */
        u32    mctp_rx_msg_code      : 8; /* [23..16] */
        u32    mctp_hdr_vdm_field    : 4; /* [27..24] */
        u32    reserved_0            : 4; /* [31..28] */
    } bits;
    u32    reg32;
} U_MCTP_HED_CHECK;

#define MCTP_COMMON_CTRL (0x0800)
typedef union {
    struct {
        u32    broadcast_ctrl        : 1; /* [0] */
        u32    tx_active_en_disable  : 1; /* [1] */
        u32    rx_active_en_disable  : 1; /* [2] */
        u32    tx_np_hed_cdt_clr     : 1; /* [3] */
        u32    rx_p_data_cdt_clr     : 1; /* [4] */
        u32    rx_p_hed_cdt_clr      : 1; /* [5] */
        u32    int_type_ctrl         : 1; /* [6] */
        u32    int_pulse_exp_ctrl    : 2; /* [8..7] */
        u32    reserved_0            : 2; /* [10..9] */
        u32    request_id_field_ctrl : 1; /* [11] */
        u32    reserved_1            : 4; /* [15..12] */
        u32    tqm_fail_cnt_th       : 4; /* [19..16] */
        u32    tx_abort_enable       : 1; /* [20] */
        u32    reserved_2            : 3; /* [23..21] */
        u32    cfg_mctp_tx_icg_en    : 1; /* [24] */
        u32    cfg_mctp_rx_icg_en    : 1; /* [25] */
        u32    reserved_3            : 2; /* [27..26] */
        u32    int_mode_sel          : 1; /* [28] */
        u32    cxl_port_bc_en        : 1; /* [29] */
        u32    reserved_4            : 2; /* [31..30] */
    } bits;
    u32    reg32;
} U_MCTP_COMMON_CTRL;

#define MCTP_RX_COAL_CNT_CTRL (0x0804)
typedef union {
    struct {
        u32    mctp_rx_multi_th      : 8; /* [7..0] */
        u32    reserved_0            : 24; /* [31..8] */
    } bits;
    u32    reg32;
} U_MCTP_RX_COAL_CNT_CTRL;

#define MCTP_RX_COAL_TIME_CTRL (0x0808)
typedef union {
    struct {
        u32    mctp_rx_coal_time     : 8; /* [7..0] */
        u32    reserved_0            : 24; /* [31..8] */
    } bits;
    u32    reg32;
} U_MCTP_RX_COAL_TIME_CTRL;

#define MCTP_TX_COAL_CNT_CTRL (0x080C)
typedef union {
    struct {
        u32    mctp_tx_multi_th      : 8; /* [7..0] */
        u32    reserved_0            : 24; /* [31..8] */
    } bits;
    u32    reg32;
} U_MCTP_TX_COAL_CNT_CTRL;

#define MCTP_TX_COAL_TIME_CTRL (0x0810)
typedef union {
    struct {
        u32    mctp_tx_coal_time     : 8; /* [7..0] */
        u32    reserved_0            : 24; /* [31..8] */
    } bits;
    u32    reg32;
} U_MCTP_TX_COAL_TIME_CTRL;

#define MCTP_ACK_CTRL (0x0814)
typedef union {
    struct {
        u32    p_ack_mode            : 1; /* [0] */
        u32    rx_drop_p_ack_user    : 4; /* [4..1] */
        u32    reserved_0            : 27; /* [31..5] */
    } bits;
    u32    reg32;
} U_MCTP_ACK_CTRL;

#define MCTP_ALOC_BUF_USER_CTRL (0x0818)
#define DFX_MCTP_STATUS (0x0A00)
typedef union {
    struct {
        u32    mctp_tx_if_fsm_st     : 4; /* [3..0] */
        u32    reserved_0            : 1; /* [4] */
        u32    mctp_rx_if_fsm_st     : 4; /* [8..5] */
        u32    reserved_1            : 7; /* [15..9] */
        u32    mctp_tx_idle          : 1; /* [16] */
        u32    mctp_rx_idle          : 1; /* [17] */
        u32    reserved_2            : 14; /* [31..18] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_STATUS;

#define DFX_MCTP_PORT_IDLE (0x0A04)
typedef union {
    struct {
        u32    mctp_port_idle        : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_PORT_IDLE;

#define DFX_MCTP_OST_CNT (0x0A10)
typedef union {
    struct {
        u32    mctp_tx_outstanding_cnt : 8; /* [7..0] */
        u32    reserved_0            : 8; /* [15..8] */
        u32    mctp_rx_outstanding_cnt : 8; /* [23..16] */
        u32    reserved_1            : 8; /* [31..24] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_OST_CNT;

#define DFX_MCTP_RX_CDT_CNT (0x0A14)
typedef union {
    struct {
        u32    rx_remaind_p_hed_cdt_cnt : 8; /* [7..0] */
        u32    reserved_0            : 8; /* [15..8] */
        u32    rx_remaind_p_data_cdt_cnt : 12; /* [27..16] */
        u32    reserved_1            : 4; /* [31..28] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_RX_CDT_CNT;

#define DFX_MCTP_TX_CDT_CNT (0x0A18)
typedef union {
    struct {
        u32    tx_remaind_np_hed_cdt_cnt : 8; /* [7..0] */
        u32    reserved_0            : 24; /* [31..8] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_TX_CDT_CNT;

#define DFX_MCTP_RX_REC_CDT_GAP_CNT (0x0A1C)
typedef union {
    struct {
        u32    rx_rec_hed_cdt_gap_cnt : 8; /* [7..0] */
        u32    reserved_0            : 8; /* [15..8] */
        u32    rx_rec_data_cdt_gap_cnt : 12; /* [27..16] */
        u32    reserved_1            : 4; /* [31..28] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_RX_REC_CDT_GAP_CNT;

#define DFX_MCTP_RX_SENT_CDT_GAP_CNT (0x0A20)
typedef union {
    struct {
        u32    rx_sent_hed_cdt_gap_cnt : 8; /* [7..0] */
        u32    reserved_0            : 8; /* [15..8] */
        u32    rx_sent_data_cdt_gap_cnt : 12; /* [27..16] */
        u32    reserved_1            : 4; /* [31..28] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_RX_SENT_CDT_GAP_CNT;

#define DFX_MCTP_TX_CDT_GAP_CNT (0x0A24)
typedef union {
    struct {
        u32    tx_rec_hed_cdt_gap_cnt : 8; /* [7..0] */
        u32    reserved_0            : 24; /* [31..8] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_TX_CDT_GAP_CNT;

#define DFX_MCTP_REMAIND_TQM_BUF_CNT (0x0A28)
#define DFX_MCTP_RX_AXI_ERR_ADDR_HIGH (0x0A80)
#define DFX_MCTP_RX_AXI_ERR_ADDR_LOW (0x0A84)
#define DFX_MCTP_COMMON_ERR (0x0A88)
typedef union {
    struct {
        u32    mctp_rx_route_err_drop : 1; /* [0] */
        u32    mctp_rx_route_err_drop_msg_port : 4; /* [4..1] */
        u32    reserved_0            : 27; /* [31..5] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_COMMON_ERR;

#define DFX_MCTP_STAT_CTRL (0x0B00)
typedef union {
    struct {
        u32    mctp_stat_mode        : 1; /* [0] */
        u32    mctp_stat_queue_num   : 5; /* [5..1] */
        u32    reserved_0            : 26; /* [31..6] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_STAT_CTRL;

#define DFX_MCTP_ERR_PKT_CNT (0x0B04)
typedef union {
    struct {
        u32    mctp_tx_err_msg_cnt   : 16; /* [15..0] */
        u32    mctp_rx_err_msg_cnt   : 16; /* [31..16] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_ERR_PKT_CNT;

#define DFX_MCTP_TX_ALL_PKT_CNT (0x0B08)

#define DFX_MCTP_RX_ALL_PKT_CNT (0x0B0C)
#define DFX_MCTP_TX_PKT_NUM(queue_idx) (0x0B80 + (queue_idx) * 0x20)
typedef union {
    struct {
        u32    mctp_tx_msg_num       : 16; /* [15..0] */
        u32    reserved_0            : 16; /* [31..16] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_TX_PKT_NUM;

#define DFX_MCTP_RX_PKT_NUM(queue_idx) (0x0B84 + (queue_idx) * 0x20)
typedef union {
    struct {
        u32    mctp_rx_other_msg_num : 16; /* [15..0] */
        u32    mctp_rx_mctp_msg_num  : 16; /* [31..16] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_RX_PKT_NUM;

#define DFX_MCTP_QUEUE_FSM(queue_idx) (0x0B88 + (queue_idx) * 0x20)
typedef union {
    struct {
        u32    mctp_tx_queue_fsm_st  : 4; /* [3..0] */
        u32    reserved_0            : 28; /* [31..4] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_QUEUE_FSM;

#define DFX_MCTP_RX_QUEUE_STA(queue_idx) (0x0B8C + (queue_idx) * 0x20)
typedef union {
    struct {
        u32    mctp_rx_queue_idle    : 1; /* [0] */
        u32    reserved_0            : 7; /* [7..1] */
        u32    mctp_rx_queue_ost_cnt : 7; /* [14..8] */
        u32    reserved_1            : 17; /* [31..15] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_RX_QUEUE_STA;

#define DFX_MCTP_TX_QUEUE_STA(queue_idx) (0x0B90 + (queue_idx) * 0x20)
typedef union {
    struct {
        u32    mctp_tx_queue_idle    : 1; /* [0] */
        u32    reserved_0            : 7; /* [7..1] */
        u32    mctp_tx_queue_shared_ost_cnt : 7; /* [14..8] */
        u32    reserved_1            : 1; /* [15] */
        u32    mctp_tx_queue_owned_ost_cnt : 4; /* [19..16] */
        u32    reserved_2            : 12; /* [31..20] */
    } bits;
    u32    reg32;
} U_DFX_MCTP_TX_QUEUE_STA;

#define DFX_MCTP_QUEUE_ERR_PTR(queue_idx) (0x0B94 + (queue_idx) * 0x20)
#define RBA_CTRL_SDI_MCTP_ATTR0 (0xA0 + 0x1000)
#define RBA_CTRL_SDI_MCTP_ATTR1 (0xA4 + 0x1000)
#define RBA_CTRL_SDI_MCTP_ATTR2 (0xA8 + 0x1000)

/* 中断使能屏蔽 */
#define MCTP_RX_OTHER_MSG_CPL_INT_MASK BIT(2)
#define MCTP_RX_MCTP_MSG_CPL_INT_MASK  BIT(1)
#define MCTP_TX_MSG_CPL_INT_MASK       BIT(0)

/* 中断状态 */
#define MCTP_TX_HED_ERR_INT_STS              BIT(10)
#define MCTP_RX_AXI_ERR_INT_STS              BIT(9)
#define MCTP_TX_AXI_ERR_INT_STS              BIT(8)
#define MCTP_RX_BUFF_FULL_DROP_INT_STS       BIT(7)
#define MCTP_RX_TLP_ERR_DROP_INT_STS         BIT(6)
#define MCTP_TX_ALLOC_BUFF_FAIL_DROP_INT_STS BIT(5)
#define MCTP_TX_LEN_ERR_DROP_INT_STS         BIT(4)
#define MCTP_RX_OTHER_MSG_CPL_INT_STS        BIT(2)
#define MCTP_RX_MCTP_MSG_CPL_INT_STS         BIT(1)
#define MCTP_TX_MSG_CPL_INT_STS              BIT(0)

/* queue状态 */
#define TX_QUEUE_IDLE BIT(0)
#define RX_QUEUE_IDLE BIT(0)

/* 区分SPI2和SPI3中断 */
#define SPI2_INTR_MAP 0x07
#define SPI3_INTR_MAP 0x07f8

/* PCIE_AP_GLOBAL的DFX_RBD_ACK_CNT2寄存器偏移，统计由于tx队列满导致的丢包个数 */
#define DFX_RBD_ACK_CNT2 0x1458

#endif