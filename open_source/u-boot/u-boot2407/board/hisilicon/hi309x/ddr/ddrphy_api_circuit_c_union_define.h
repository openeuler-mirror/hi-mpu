/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: DDR driver REGs
 * Create: 2023-07-06
 */

#ifndef __C_UNION_DEFINE_CIRCUIT_API_H__
#define __C_UNION_DEFINE_CIRCUIT_API_H__

/* define the union u_circuit_api_csr0 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    ac_block_num_api      : 3   ; /* [2..0]  */
        unsigned int    ldo_bypass_api        : 1   ; /* [3]  */
        unsigned int    dq_pathsel_api        : 2   ; /* [5..4]  */
        unsigned int    dqs_oe_margin_api     : 4   ; /* [9..6]  */
        unsigned int    ac_vref_mask_api      : 8   ; /* [17..10]  */
        unsigned int    dqs_pathsel_api       : 2   ; /* [19..18]  */
        unsigned int    bdl_rx_dl_dq_api      : 6   ; /* [25..20]  */
        unsigned int    ip_drop_version_api   : 5   ; /* [30..26]  */
        unsigned int    pll_sel_api           : 1   ; /* [31]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr0;

/* define the union u_circuit_api_csr2 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    zq_mask_api           : 24  ; /* [23..0]  */
        unsigned int    circuit_csr2_spare31to24 : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr2;

/* define the union u_circuit_api_csr3 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    ac_block0_ac_dq_num_api : 4   ; /* [3..0]  */
        unsigned int    ac_block1_ac_dq_num_api : 4   ; /* [7..4]  */
        unsigned int    ac_block2_ac_dq_num_api : 4   ; /* [11..8]  */
        unsigned int    ac_block3_ac_dq_num_api : 4   ; /* [15..12]  */
        unsigned int    ac_block4_ac_dq_num_api : 4   ; /* [19..16]  */
        unsigned int    ac_block5_ac_dq_num_api : 4   ; /* [23..20]  */
        unsigned int    ac_block6_ac_dq_num_api : 4   ; /* [27..24]  */
        unsigned int    ac_block7_ac_dq_num_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr3;

/* define the union u_circuit_api_csr4 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank0_byte0_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank0_byte0_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank0_byte0_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank0_byte1_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank0_byte1_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank0_byte1_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank0_byte2_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank0_byte2_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank0_byte2_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank0_byte3_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank0_byte3_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank0_byte3_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr4;

/* define the union u_circuit_api_csr5 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank0_byte4_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank0_byte4_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank0_byte4_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank0_byte5_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank0_byte5_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank0_byte5_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank0_byte6_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank0_byte6_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank0_byte6_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank0_byte7_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank0_byte7_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank0_byte7_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr5;

/* define the union u_circuit_api_csr6 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank0_byte8_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank0_byte8_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank0_byte8_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank0_byte9_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank0_byte9_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank0_byte9_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank1_byte0_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank1_byte0_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank1_byte0_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank1_byte1_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank1_byte1_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank1_byte1_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr6;

/* define the union u_circuit_api_csr7 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank1_byte2_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank1_byte2_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank1_byte2_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank1_byte3_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank1_byte3_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank1_byte3_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank1_byte4_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank1_byte4_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank1_byte4_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank1_byte5_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank1_byte5_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank1_byte5_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr7;

/* define the union u_circuit_api_csr8 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank1_byte6_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank1_byte6_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank1_byte6_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank1_byte7_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank1_byte7_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank1_byte7_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank1_byte8_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank1_byte8_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank1_byte8_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank1_byte9_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank1_byte9_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank1_byte9_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr8;

/* define the union u_circuit_api_csr9 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank2_byte0_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank2_byte0_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank2_byte0_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank2_byte1_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank2_byte1_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank2_byte1_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank2_byte2_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank2_byte2_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank2_byte2_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank2_byte3_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank2_byte3_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank2_byte3_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr9;

/* define the union u_circuit_api_csr10 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank2_byte4_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank2_byte4_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank2_byte4_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank2_byte5_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank2_byte5_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank2_byte5_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank2_byte6_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank2_byte6_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank2_byte6_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank2_byte7_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank2_byte7_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank2_byte7_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr10;

/* define the union u_circuit_api_csr11 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank2_byte8_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank2_byte8_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank2_byte8_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank2_byte9_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank2_byte9_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank2_byte9_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank3_byte0_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank3_byte0_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank3_byte0_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank3_byte1_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank3_byte1_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank3_byte1_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr11;

/* define the union u_circuit_api_csr12 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank3_byte2_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank3_byte2_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank3_byte2_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank3_byte3_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank3_byte3_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank3_byte3_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank3_byte4_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank3_byte4_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank3_byte4_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank3_byte5_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank3_byte5_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank3_byte5_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr12;

/* define the union u_circuit_api_csr13 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rank3_byte6_eq_c_api  : 2   ; /* [1..0]  */
        unsigned int    rank3_byte6_eq_r_api  : 2   ; /* [3..2]  */
        unsigned int    rank3_byte6_dfe_tap1_api : 4   ; /* [7..4]  */
        unsigned int    rank3_byte7_eq_c_api  : 2   ; /* [9..8]  */
        unsigned int    rank3_byte7_eq_r_api  : 2   ; /* [11..10]  */
        unsigned int    rank3_byte7_dfe_tap1_api : 4   ; /* [15..12]  */
        unsigned int    rank3_byte8_eq_c_api  : 2   ; /* [17..16]  */
        unsigned int    rank3_byte8_eq_r_api  : 2   ; /* [19..18]  */
        unsigned int    rank3_byte8_dfe_tap1_api : 4   ; /* [23..20]  */
        unsigned int    rank3_byte9_eq_c_api  : 2   ; /* [25..24]  */
        unsigned int    rank3_byte9_eq_r_api  : 2   ; /* [27..26]  */
        unsigned int    rank3_byte9_dfe_tap1_api : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr13;

/* define the union u_circuit_api_csr14 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rg_pll_phy_posdiv_l_api : 3   ; /* [2..0]  */
        unsigned int    rg_pll_dll_posdiv_l_api : 2   ; /* [4..3]  */
        unsigned int    rg_pll_prediv_l_api   : 3   ; /* [7..5]  */
        unsigned int    rg_ssc_r_div_int_l_api : 11  ; /* [18..8]  */
        unsigned int    circuit_spare_csr14_api : 13  ; /* [31..19]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr14;

/* define the union u_circuit_api_csr15 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    rg_pll_phy_posdiv_h_api : 3   ; /* [2..0]  */
        unsigned int    rg_pll_dll_posdiv_h_api : 2   ; /* [4..3]  */
        unsigned int    rg_pll_prediv_h_api   : 3   ; /* [7..5]  */
        unsigned int    rg_ssc_r_div_int_h_api : 11  ; /* [18..8]  */
        unsigned int    circuit_spare_csr15_api : 13  ; /* [31..19]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_circuit_api_csr15;

#endif /* __C_UNION_DEFINE_CIRCUIT_API_H__ */
