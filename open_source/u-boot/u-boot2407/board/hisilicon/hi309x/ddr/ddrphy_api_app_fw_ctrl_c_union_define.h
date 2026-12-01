// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __C_UNION_DEFINE_APP_FW_CTRL_API_H__
#define __C_UNION_DEFINE_APP_FW_CTRL_API_H__

/* define the union u_app_fw_ctrl_api_csr0 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    phy_init_en_api       : 1   ; /* [0]  */
        unsigned int    retrain_en_api        : 1   ; /* [1]  */
        unsigned int    dfx_en_api            : 1   ; /* [2]  */
        unsigned int    app_csr0_spare_30to3_api : 28  ; /* [30..3]  */
        unsigned int    instruction_crc_enb_api : 1   ; /* [31]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr0;

/* define the union u_app_fw_ctrl_api_csr1 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    app_csr1_spare_21to0_api : 22  ; /* [21..0]  */
        unsigned int    mcu_clk_feq_api       : 10  ; /* [31..22]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr1;

/* define the union u_app_fw_ctrl_api_csr2 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    pack_phy_init_cfg_bypass_api : 1   ; /* [0]  */
        unsigned int    pll_ldo_cfg_bypass_api : 1   ; /* [1]  */
        unsigned int    dl_measure_bypass_api : 1   ; /* [2]  */
        unsigned int    zq_cal_bypass_api     : 1   ; /* [3]  */
        unsigned int    rx_offset_cal_bypass_api : 1   ; /* [4]  */
        unsigned int    dram_rst_bypass_api   : 1   ; /* [5]  */
        unsigned int    cs_train_bypass_api   : 1   ; /* [6]  */
        unsigned int    ca_train_bypass_api   : 1   ; /* [7]  */
        unsigned int    gt_train_bypass_api   : 1   ; /* [8]  */
        unsigned int    gds_train_bypass_api  : 1   ; /* [9]  */
        unsigned int    wl_train_bypass_api   : 1   ; /* [10]  */
        unsigned int    wl2_train_bypass_api  : 1   ; /* [11]  */
        unsigned int    eq_train_bypass_api   : 1   ; /* [12]  */
        unsigned int    rdet_train_bypass_api : 1   ; /* [13]  */
        unsigned int    wdet_train_bypass_api : 1   ; /* [14]  */
        unsigned int    host_vref_train_bypass_api : 1   ; /* [15]  */
        unsigned int    dram_vref_train_bypass_api : 1   ; /* [16]  */
        unsigned int    ck_dcc_train_bypass_api : 1   ; /* [17]  */
        unsigned int    wdqs_dcc_train_bypass_api : 1   ; /* [18]  */
        unsigned int    rdqs_dcc_train_bypass_api : 1   ; /* [19]  */
        unsigned int    wdm_train_bypass_api  : 1   ; /* [20]  */
        unsigned int    rdbi_train_bypass_api : 1   ; /* [21]  */
        unsigned int    dmc_takeover_bypass_api : 1   ; /* [22]  */
        unsigned int    app_csr2_spare_28to23_api : 6   ; /* [28..23]  */
        unsigned int    use_default_bypass_val_api : 1   ; /* [29]  */
        unsigned int    app_mode_api          : 2   ; /* [31..30]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr2;

/* define the union u_app_fw_ctrl_api_csr3 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    retrain_phy_zq_bypass_api : 1   ; /* [0]  */
        unsigned int    retrain_dram_zq_bypass_api : 1   ; /* [1]  */
        unsigned int    retrain_dl_measure_bypass_api : 1   ; /* [2]  */
        unsigned int    retrain_gt_bypass_api : 1   ; /* [3]  */
        unsigned int    retrain_gds_bypass_api : 1   ; /* [4]  */
        unsigned int    retrain_rdert_bypass_api : 1   ; /* [5]  */
        unsigned int    retrain_wdert_bypass_api : 1   ; /* [6]  */
        unsigned int    app_csr3_spare_25to7_api : 19  ; /* [25..7]  */
        unsigned int    retrain_interval_api  : 3   ; /* [28..26]  */
        unsigned int    retrain_mode_api      : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr3;

/* define the union u_app_fw_ctrl_api_csr4 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    scan_socket_api       : 2   ; /* [1..0]  */
        unsigned int    scan_channel_api      : 2   ; /* [3..2]  */
        unsigned int    scan_sub_channel_api  : 2   ; /* [5..4]  */
        unsigned int    scan_rank_in_ch_api   : 4   ; /* [9..6]  */
        unsigned int    scan_mode_api         : 3   ; /* [12..10]  */
        unsigned int    scancodetype_api      : 4   ; /* [16..13]  */
        unsigned int    scan_times_api        : 8   ; /* [24..17]  */
        unsigned int    app_csr4_spare_26to25_api : 2   ; /* [26..25]  */
        unsigned int    dfx_func_sel_api      : 5   ; /* [31..27]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr4;

/* define the union u_app_fw_ctrl_api_csr5 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    scan_delay_offset_api : 10  ; /* [9..0]  */
        unsigned int    scan_vref_offset_api  : 10  ; /* [19..10]  */
        unsigned int    scanctrl_api          : 2   ; /* [21..20]  */
        unsigned int    scandelaysetctrl_api  : 1   ; /* [22]  */
        unsigned int    scanvrefsetctrl_api   : 1   ; /* [23]  */
        unsigned int    vref_config_api       : 1   ; /* [24]  */
        unsigned int    app_csr5_spare_31to24_api : 7   ; /* [31..25]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr5;

/* define the union u_app_fw_ctrl_api_csr6 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    mode_reg_value_api    : 16  ; /* [15..0]  */
        unsigned int    mode_reg_index_api    : 9   ; /* [24..16]  */
        unsigned int    mode_reg_rw_api       : 1   ; /* [25]  */
        unsigned int    app_csr6_spare_api    : 3   ; /* [28..26]  */
        unsigned int    pattern_sel_api       : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr6;

/* define the union u_app_fw_ctrl_api_csr7 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dx_byte0_mask_api     : 13  ; /* [12..0]  */
        unsigned int    app_csr7_spare15to13_api : 3   ; /* [15..13]  */
        unsigned int    dx_byte1_mask_api     : 13  ; /* [28..16]  */
        unsigned int    app_csr7_spare31to29_api : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr7;

/* define the union u_app_fw_ctrl_api_csr8 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dx_byte2_mask_api     : 13  ; /* [12..0]  */
        unsigned int    app_csr8_spare15to13_api : 3   ; /* [15..13]  */
        unsigned int    dx_byte3_mask_api     : 13  ; /* [28..16]  */
        unsigned int    app_csr8_spare31to29_api : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr8;

/* define the union u_app_fw_ctrl_api_csr9 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dx_byte4_mask_api     : 13  ; /* [12..0]  */
        unsigned int    app_csr9_spare15to13_api : 3   ; /* [15..13]  */
        unsigned int    dx_byte5_mask_api     : 13  ; /* [28..16]  */
        unsigned int    app_csr9_spare31to29_api : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr9;

/* define the union u_app_fw_ctrl_api_csr10 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dx_byte6_mask_api     : 13  ; /* [12..0]  */
        unsigned int    app_csr10_spare15to13_api : 3   ; /* [15..13]  */
        unsigned int    dx_byte7_mask_api     : 13  ; /* [28..16]  */
        unsigned int    app_csr10_spare31to29_api : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr10;

/* define the union u_app_fw_ctrl_api_csr11 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dx_byte8_mask_api     : 13  ; /* [12..0]  */
        unsigned int    app_csr11_spare15to13_api : 3   ; /* [15..13]  */
        unsigned int    dx_byte9_mask_api     : 13  ; /* [28..16]  */
        unsigned int    app_csr11_spare31to29_api : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr11;

/* define the union u_app_fw_ctrl_api_csr13 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    bdl_location_api      : 3   ; /* [2..0]  */
        unsigned int    bdl_type_api          : 2   ; /* [4..3]  */
        unsigned int    io_group_api          : 3   ; /* [7..5]  */
        unsigned int    step_direction_api    : 4   ; /* [11..8]  */
        unsigned int    app_csr13_spare22to12_api : 11  ; /* [22..12]  */
        unsigned int    ac_dq_mask2_api       : 9   ; /* [31..23]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr13;

/* define the union u_app_fw_ctrl_api_csr14 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    ckecs_mask_api        : 16  ; /* [15..0]  */
        unsigned int    app_csr14_spare31to16_api : 16  ; /* [31..16]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr14;

/* define the union u_app_fw_ctrl_api_csr15 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    bg_addr               : 3   ; /* [2..0]  */
        unsigned int    ba_addr               : 4   ; /* [6..3]  */
        unsigned int    c_addr                : 11  ; /* [17..7]  */
        unsigned int    app_csr15_spare31to18_api : 14  ; /* [31..18]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr15;

/* define the union u_app_fw_ctrl_api_csr18 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    retain_count_api      : 8   ; /* [7..0]  */
        unsigned int    sub3_fsm_api          : 5   ; /* [12..8]  */
        unsigned int    sub2_fsm_api          : 5   ; /* [17..13]  */
        unsigned int    sub1_fsm_api          : 5   ; /* [22..18]  */
        unsigned int    sub0_fsm_api          : 5   ; /* [27..23]  */
        unsigned int    top_fsm_api           : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr18;

/* define the union u_app_fw_ctrl_api_csr19 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    instruction_crc_success_api : 1   ; /* [0]  */
        unsigned int    phy_init_success_status_api : 1   ; /* [1]  */
        unsigned int    retrain_success_status_api : 1   ; /* [2]  */
        unsigned int    dfx_success_status_api : 1   ; /* [3]  */
        unsigned int    app_csr19_spare_7to4_api : 4   ; /* [7..4]  */
        unsigned int    err_msg_api           : 16  ; /* [23..8]  */
        unsigned int    exception_msg_api     : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr19;

/* define the union u_app_fw_ctrl_api_csr20 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    result_len_api        : 20  ; /* [19..0]  */
        unsigned int    app_csr20_spare_23to20_api : 4   ; /* [23..20]  */
        unsigned int    app_dead_loop_api     : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr20;

/* define the union u_app_fw_ctrl_api_csr21 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    result_start_addr_api : 20  ; /* [19..0]  */
        unsigned int    app_csr21_spare_api   : 12  ; /* [31..20]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_app_fw_ctrl_api_csr21;

#endif /* __C_UNION_DEFINE_APP_FW_CTRL_API_H__ */
