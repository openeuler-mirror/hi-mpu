// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __C_UNION_DEFINE_PROTOCOL_API_H__
#define __C_UNION_DEFINE_PROTOCOL_API_H__

/* define the union u_protocol_api_csr0 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    byte_mask_api         : 16  ; /* [15..0]  */
        unsigned int    rank_mask_api         : 8   ; /* [23..16]  */
        unsigned int    channel_mask_api      : 2   ; /* [25..24]  */
        unsigned int    socket_mask_api       : 2   ; /* [27..26]  */
        unsigned int    protocol_type_api     : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr0;

/* define the union u_protocol_api_csr1 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_width_api        : 3   ; /* [2..0]  */
        unsigned int    memory_density_api    : 4   ; /* [6..3]  */
        unsigned int    protocol_csr1_spare14to7_api : 8   ; /* [14..7]  */
        unsigned int    dx_half_byte_vref_sel_api : 1   ; /* [15]  */
        unsigned int    dfi_lp_mode_api       : 1   ; /* [16]  */
        unsigned int    ac_dq_num_api         : 6   ; /* [22..17]  */
        unsigned int    ac_ckecs_num_api      : 4   ; /* [26..23]  */
        unsigned int    protocol_csr1_spare31to27_api : 5   ; /* [31..27]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr1;

/* define the union u_protocol_api_csr2 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    ddrdatarate_api       : 16  ; /* [15..0]  */
        unsigned int    protocol_csr2_spare31to16_api : 16  ; /* [31..16]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr2;

/* define the union u_protocol_api_csr3 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dfi_ratio_api         : 3   ; /* [2..0]  */
        unsigned int    wck2ck_ratio_api      : 3   ; /* [5..3]  */
        unsigned int    protocol_csr3_spare31to24_api : 26  ; /* [31..6]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr3;

/* define the union u_protocol_api_csr4 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    read_preamble_api     : 4   ; /* [3..0]  */
        unsigned int    read_postamble_api    : 4   ; /* [7..4]  */
        unsigned int    write_preamble_api    : 4   ; /* [11..8]  */
        unsigned int    write_postamble_api   : 4   ; /* [15..12]  */
        unsigned int    protocol_csr3_spare31to16_api : 16  ; /* [31..16]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr4;

/* define the union u_protocol_api_csr5 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    protocol_csr5_spare7to0_api : 8   ; /* [7..0]  */
        unsigned int    ck_status_api         : 4   ; /* [11..8]  */
        unsigned int    mirror_mode_api       : 4   ; /* [15..12]  */
        unsigned int    mirror_status_api     : 16  ; /* [31..16]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr5;

/* define the union u_protocol_api_csr6 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    d5_dq_inv_api         : 16  ; /* [15..0]  */
        unsigned int    d5_pattern_seed_api   : 16  ; /* [31..16]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr6;

/* define the union u_protocol_api_csr7 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    d5_lfsr_assign_api    : 8   ; /* [7..0]  */
        unsigned int    d5_lfsr_pattern_sel0_api : 1   ; /* [8]  */
        unsigned int    d5_lfsr_pattern_sel1_api : 1   ; /* [9]  */
        unsigned int    d5_burst_mode_api     : 1   ; /* [10]  */
        unsigned int    protocol_csr7_spare31to11_api : 21  ; /* [31..11]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr7;

/* define the union u_protocol_api_csr8 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    r_dbi_en_api          : 1   ; /* [0]  */
        unsigned int    w_dbi_en_api          : 1   ; /* [1]  */
        unsigned int    dm_en_api             : 1   ; /* [2]  */
        unsigned int    ca_parity_en_api      : 1   ; /* [3]  */
        unsigned int    dvfs_en_api           : 1   ; /* [4]  */
        unsigned int    byte_swap_en_api      : 1   ; /* [5]  */
        unsigned int    w_crc_en_api          : 1   ; /* [6]  */
        unsigned int    dfi_lp_en_api         : 1   ; /* [7]  */
        unsigned int    ck_lp_en_api          : 1   ; /* [8]  */
        unsigned int    single_mode_en_api    : 1   ; /* [9]  */
        unsigned int    wck_free_run_en_api   : 1   ; /* [10]  */
        unsigned int    retention_en_api      : 1   ; /* [11]  */
        unsigned int    ppr_en_api            : 1   ; /* [12]  */
        unsigned int    ati_aging_en_api      : 1   ; /* [13]  */
        unsigned int    phy_clk_gating_en_api : 1   ; /* [14]  */
        unsigned int    dmc_clk_gating_en_api : 1   ; /* [15]  */
        unsigned int    caxn_mode_api         : 1   ; /* [16]  */
        unsigned int    burst_length_api      : 2   ; /* [18..17]  */
        unsigned int    read_burst_type_api   : 1   ; /* [19]  */
        unsigned int    protocol_csr8_spare31to20_api : 12  ; /* [31..20]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr8;

/* define the union u_protocol_api_csr9 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rttwr_api        : 3   ; /* [2..0]  */
        unsigned int    dram_rtt_nom_api      : 3   ; /* [5..3]  */
        unsigned int    dram_rtt_nom_wr_api   : 3   ; /* [8..6]  */
        unsigned int    protocol_csr9_spare11to9_api : 3   ; /* [11..9]  */
        unsigned int    dram_rtt_park_api     : 3   ; /* [14..12]  */
        unsigned int    dram_dqs_rtt_park_api : 3   ; /* [17..15]  */
        unsigned int    protocol_csr9_spare31to18_api : 14  ; /* [31..18]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr9;

/* define the union u_protocol_api_csr10 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_ca_odta_api      : 3   ; /* [2..0]  */
        unsigned int    dram_ca_odtb_api      : 3   ; /* [5..3]  */
        unsigned int    dram_ckcke_odta_api   : 3   ; /* [8..6]  */
        unsigned int    dram_ckcke_odtb_api   : 3   ; /* [11..9]  */
        unsigned int    dram_cs_odta_api      : 3   ; /* [14..12]  */
        unsigned int    dram_cs_odtb_api      : 3   ; /* [17..15]  */
        unsigned int    protocol_csr10_spare31to18_api : 6   ; /* [23..18]  */
        unsigned int    dram_pulldn_drv_api   : 2   ; /* [25..24]  */
        unsigned int    dram_pullup_drv_api   : 2   ; /* [27..26]  */
        unsigned int    dram_pu_cal_api       : 4   ; /* [31..28]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr10;

/* define the union u_protocol_api_csr11 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank0_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank0_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank0_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr11_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr11;

/* define the union u_protocol_api_csr12 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank1_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank1_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank1_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr12_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr12;

/* define the union u_protocol_api_csr13 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank2_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank2_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank2_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr13_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr13;

/* define the union u_protocol_api_csr14 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank3_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank3_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank3_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr14_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr14;

/* define the union u_protocol_api_csr15 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank4_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank4_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank4_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr15_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr15;

/* define the union u_protocol_api_csr16 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank5_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank5_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank5_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr16_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr16;

/* define the union u_protocol_api_csr17 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank6_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank6_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank6_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr17_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr17;

/* define the union u_protocol_api_csr18 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    dram_rank7_ca_vref_api : 8   ; /* [7..0]  */
        unsigned int    dram_rank7_cs_vref_api : 8   ; /* [15..8]  */
        unsigned int    dram_rank7_dq_vref_api : 8   ; /* [23..16]  */
        unsigned int    protocol_csr18_spare31to24_api : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr18;

/* define the union u_protocol_api_csr19 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    phy_dq_odt_api        : 3   ; /* [2..0]  */
        unsigned int    phy_dqs_odt_api       : 3   ; /* [5..3]  */
        unsigned int    phy_cke_odt_api       : 3   ; /* [8..6]  */
        unsigned int    protocol_csr19_spare16to9_api : 8   ; /* [16..9]  */
        unsigned int    phy_dq_ron_api        : 3   ; /* [19..17]  */
        unsigned int    phy_dqs_ront_api      : 3   ; /* [22..20]  */
        unsigned int    phy_cke_ron_api       : 3   ; /* [25..23]  */
        unsigned int    phy_ck_ron_api        : 3   ; /* [28..26]  */
        unsigned int    phy_ca_ron_api        : 3   ; /* [31..29]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr19;

/* define the union u_protocol_api_csr20 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    phy_byte1_vref1_api   : 8   ; /* [7..0]  */
        unsigned int    phy_byte1_vref0_api   : 8   ; /* [15..8]  */
        unsigned int    phy_byte0_vref1_api   : 8   ; /* [23..16]  */
        unsigned int    phy_byte0_vref0_api   : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr20;

/* define the union u_protocol_api_csr21 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    phy_byte3_vref1_api   : 8   ; /* [7..0]  */
        unsigned int    phy_byte3_vref0_api   : 8   ; /* [15..8]  */
        unsigned int    phy_byte2_vref1_api   : 8   ; /* [23..16]  */
        unsigned int    phy_byte2_vref0_api   : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr21;

/* define the union u_protocol_api_csr22 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    phy_byte5_vref1_api   : 8   ; /* [7..0]  */
        unsigned int    phy_byte5_vref0_api   : 8   ; /* [15..8]  */
        unsigned int    phy_byte4_vref1_api   : 8   ; /* [23..16]  */
        unsigned int    phy_byte4_vref0_api   : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr22;

/* define the union u_protocol_api_csr23 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    phy_byte7_vref1_api   : 8   ; /* [7..0]  */
        unsigned int    phy_byte7_vref0_api   : 8   ; /* [15..8]  */
        unsigned int    phy_byte6_vref1_api   : 8   ; /* [23..16]  */
        unsigned int    phy_byte6_vref0_api   : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr23;

/* define the union u_protocol_api_csr24 */
typedef union {
    /* define the struct bits */
    struct {
        unsigned int    phy_byte9_vref1_api   : 8   ; /* [7..0]  */
        unsigned int    phy_byte9_vref0_api   : 8   ; /* [15..8]  */
        unsigned int    phy_byte8_vref1_api   : 8   ; /* [23..16]  */
        unsigned int    phy_byte8_vref0_api   : 8   ; /* [31..24]  */
    } bits;

    /* define an unsigned member */
    unsigned int    u32;
} u_protocol_api_csr24;

#endif /* __C_UNION_DEFINE_PROTOCOL_API_H__ */
