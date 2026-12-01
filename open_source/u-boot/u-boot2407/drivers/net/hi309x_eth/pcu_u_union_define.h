// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __NET_PCU_U_UNION_DEFINE_H_
#define __NET_PCU_U_UNION_DEFINE_H_

/* Define the union u_transmit_control */
typedef union {
    /* Define the struct bits */
    struct {
        u32 Reserved_1 : 5;  /* [4..0] */
        u32 an_enable : 1;   /* [5] */
        u32 crc_add : 1;     /* [6] */
        u32 pad_enable : 1;  /* [7] */
        u32 Reserved_0 : 24; /* [31..8] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_transmit_control;

/* Define the union u_rx_ctrl */
typedef union tagRxCtrl {
    /* Define the struct bits */
    struct {
        u32 cf_rxbuf_1st_skip_size2 : 4;   /* [3..0] */
        u32 cf_cache_line : 3;             /* [6..4] */
        u32 cf_rx_cfg_req_en : 1;          /* [7] */
        u32 cf_cache_line_h : 2;           /* [9..8] */
        u32 cf_addr_mode : 2;              /* [11..10] */
        u32 cf_rx_get_addr_mode : 1;       /* [12] */
        u32 cf_port_num : 4;               /* [16..13] */
        u32 cf_rx_align_num : 2;           /* [18..17] */
        u32 cf_pool_num : 4;               /* [22..19] */
        u32 cf_time_inf_en : 1;            /* [23] */
        u32 cf_rxbuf_no_1st_skip_size : 4; /* [27..24] */
        u32 cf_rxbuf_1st_skip_size : 4;    /* [31..28] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_rx_ctrl;

/* Define the union u_mac_skip_len */
typedef union {
    /* Define the struct bits */
    struct {
        u32 mac_skip_len : 6; /* [5..0] */
        u32 mac_skip_crc : 1; /* [6] */
        u32 Reserved_0 : 25;  /* [31..7] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_mac_skip_len;

/* Define the union u_max_frm_size */
typedef union {
    /* Define the struct bits */
    struct {
        u32 max_frm_size : 16; /* [13..0] */
        u32 Reserved_0 : 16;   /* [31..14] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_max_frm_size;

/* Define the union u_short_runts_thr */
typedef union {
    /* Define the struct bits */
    struct {
        u32 short_runts_thr : 5; /* [4..0] */
        u32 Reserved_0 : 27;     /* [31..5] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_short_runts_thr;

/* Define the union u_recv_control */
typedef union {
    /* Define the struct bits */
    struct {
        u32 Reserved_1 : 3;   /* [2..0] */
        u32 strip_pad_en : 1; /* [3] */
        u32 runt_pkt_en : 1;  /* [4] */
        u32 Reserved_0 : 27;  /* [31..5] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_recv_control;

/* Define the union u_port_mode */
typedef union {
    /* Define the struct bits */
    struct {
        u32 port_mode : 4;         /* [3..0]  */
        u32 rgmii_1000m_delay : 1; /* [4]  */
        u32 reserved_0 : 1;        /* [5]  */
        u32 fifo_err_auto_rst : 1; /* [6]  */
        u32 dbg_clk_los_msk : 1;   /* [7]  */
        u32 rmii_clk_edge : 1;     /* [8]  */
        u32 rmii_rst : 1;          /* [9]  */
        u32 reserved_1 : 22;       /* [31..10]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_port_mode;

/* Define the union u_bus_ctrl */
typedef union {
    /* Define the struct bits */
    struct {
        u32 cf_rx_alloc : 1; /* [0] */
        u32 cf_endian : 2;   /* [2..1] */
        u32 cf_buf : 1;      /* [3] */
        u32 noncoh_en : 1;   /* [4] */
        u32 huser : 1;       /* [5] */
        u32 cf_pd_buf : 1;   /* [6] */
        u32 Reserved_0 : 25; /* [31..7] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_bus_ctrl;

/* Define the union u_mode_change_en */
typedef union {
    /* Define the struct bits */
    struct {
        u32 mode_change_en : 1; /* [0] */
        u32 Reserved_0 : 31;    /* [31..1] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_mode_change_en;

/* Define the union u_rec_filt_control */
typedef union tagRecFiltControl {
    /* Define the struct bits */
    struct {
        u32 uc_match_en : 1;    /* [0] */
        u32 mc_match_en : 1;    /* [1] */
        u32 bc_drop_en : 1;     /* [2] */
        u32 reserved_0 : 1;     /* [3] */
        u32 pause_frm_pass : 1; /* [4] */
        u32 crc_err_pass : 1;   /* [5] */
        u32 Reserved_0 : 26;    /* [31..6] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_rec_filt_control;

/* Define the union u_rx_max_frame_len */
typedef union {
    /* Define the struct bits */
    struct {
        u32 max_frame_len : 16; /* [15..0] */
        u32 Reserved_0 : 16;    /* [31..16] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_rx_max_frame_len;

/* Define the union u_cf_intrpt_stat */
typedef union {
    /* Define the struct bits */
    struct {
        u32 Reserved_1 : 20;          /* [19..0] */
        u32 stat_sram_parity_err : 1; /* [20] */
        u32 stat_tx_ahb_err : 1;      /* [21] */
        u32 stat_buf_avl : 1;         /* [22] */
        u32 stat_rel_err : 1;         /* [23] */
        u32 stat_txcfg_avl : 1;       /* [24] */
        u32 stat_tx_drop : 1;         /* [25] */
        u32 stat_rx_drop : 1;         /* [26] */
        u32 stat_rx_frm : 1;          /* [27] */
        u32 stat_ahb_err : 1;         /* [28] */
        u32 stat_mac_fifo_err : 1;    /* [29] */
        u32 stat_rbreq_err : 1;       /* [30] */
        u32 stat_we_err : 1;          /* [31] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_cf_intrpt_stat;

/* Define the union u_cf_intrpt_msk */
typedef union {
    /* Define the struct bits */
    struct {
        u32 cf_intrpt_time : 6;             /* [5..0] */
        u32 cf_intrpt_pkt : 6;              /* [11..6] */
        u32 Reserved_1 : 8;                 /* [19..12] */
        u32 cf_sram_parity_err_int_msk : 1; /* [20] */
        u32 cf_tx_ahb_err_int_msk : 1;      /* [21] */
        u32 cf_buf_avl_msk : 1;             /* [22] */
        u32 cf_rel_buf_msk : 1;             /* [23] */
        u32 cf_txcfg_avl_msk : 1;           /* [24] */
        u32 cf_tx_drop_int_msk : 1;         /* [25] */
        u32 cf_rx_drop_int_msk : 1;         /* [26] */
        u32 cf_pkg_intrpt_msk : 1;          /* [27] */
        u32 cf_ahb_err_int_msk : 1;         /* [28] */
        u32 cf_mac_ff_err_int_msk : 1;      /* [29] */
        u32 cf_rbreq_err_int_msk : 1;       /* [30] */
        u32 cf_we_err_int_msk : 1;          /* [31] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_cf_intrpt_msk;

/* Define the union DUPLEX TYPE */
typedef union {
    /* Define the struct bits */
    struct {
        u32 duplex_sel : 1;  /* [0] */
        u32 Reserved_0 : 31; /* [31..1] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_duplex_type;

/* Define the union u_port_en */
typedef union {
    /* Define the struct bits */
    struct {
        u32 Reserved_1 : 1;  /* [0] */
        u32 rx_en : 1;       /* [1] */
        u32 tx_en : 1;       /* [2] */
        u32 Reserved_0 : 29; /* [31..3] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_port_en;

typedef struct {
    union {
        struct {
            u32 l4_cs : 1;
            u32 wb : 1;    /* Wb为1时，当报文发送完成，向WORD3地址写0 */
            u32 l3_cs : 1; /* 需要做Checksum */
            u32 reserved2 : 16;
            u32 ds : 6; /* 数据段个数，当Sd==1时有效 */
            u32 sd : 1; /* 为0时，帧只包含一个数据段，直接指向数据段；为1时， */
            /* 帧包含多个数据段，指向数据段列表 */
            u32 ipoff : 5; /* 用来指明IP报文头在数据报中的起始偏移 */
            u32 reserved1 : 1;
        } bits;
        u32 u_32;
    } word0;

    union {
        struct {
            u32 pool : 4;    /* 释放的pool ID */
            u32 len : 16;    /* 发送长度 */
            u32 back : 6;    /* 数据所在cache line首地址与缓存首地址之间距离 */
            u32 fm : 1;      /* 发送完成释放缓存空间 */
            u32 l2cache : 1; /* 读分配L2 cache */
            u32 reserve : 4;
        } bits;
        u32 u_32;
    } word1;

    u32 ulPktAddr;   /* packet地址 */
    u32 ulClearAddr; /* 发包完成后该地址清0 */
} u_tx_pcu_cmd;

/* Define the union u_rx_pkt_mode */
typedef union {
    /* Define the struct bits */
    struct {
        u32 cf_gen_id : 8;          /* [7..0] */
        u32 Reserved_1 : 4;         /* [11..8] */
        u32 cf_match_offset : 9;    /* [20..12] */
        u32 cf_parse_mode : 2;      /* [22..21] */
        u32 cf_skip_len : 7;        /* [29..23] */
        u32 Reserved_0 : 1;         /* [30] */
        u32 cf_instr_head_mode : 1; /* [31] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_rx_pkt_mode;

/* Define the union u_we_addr */
typedef union {
    /* Define the struct bits */
    struct {
        u32 Reserved_0 : 1;   /* [0] */
        u32 cf_we_enable : 1; /* [1] */
        u32 cf_we_addr : 30;  /* [31..2] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_we_addr;

/* Define the union CF_CFG_FIFO_THRSLD_U */
typedef union {
    /* Define the struct bits */
    struct {
        u32 cfg_rx_p_empty_th : 8; /* [7..0] */
        u32 cfg_rx_p_full_th : 8;  /* [15..8] */
        u32 cfg_tx_p_empty_th : 8; /* [23..16] */
        u32 cfg_tx_p_full_th : 8;  /* [31..24] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_cf_cfg_fifo_thrsld;

typedef union {
    /* Define the struct bits */
    struct {
        u32 Reserved_1 : 20;            /* [19..0] */
        u32 cf_sram_parity_err_clr : 1; /* [20] */
        u32 cf_tx_ahb_err_clr : 1;      /* [21] */
        u32 cf_buf_avl_clr : 1;         /* [22] */
        u32 cf_rel_buf_clr : 1;         /* [23] */
        u32 cf_txcfg_avl_clr : 1;       /* [24] */
        u32 cf_tx_drop_clr : 1;         /* [25] */
        u32 cf_rx_drop_clr : 1;         /* [26] */
        u32 cf_rx_frm_clr : 1;          /* [27] */
        u32 cf_rx_ahb_err_clr : 1;      /* [28] */
        u32 cf_mac_fifo_err_clr : 1;    /* [29] */
        u32 cf_rbreq_err_clr : 1;       /* [30] */
        u32 cf_we_err_clr : 1;          /* [31] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_cf_intrpt_clr;

/* Define the union u_cf_cff_data_num */
typedef union {
    /* Define the struct bits */
    struct {
        u32 cf_tx_cfg_num : 9; /* [8..0] */
        u32 Reserved_1 : 7;    /* [15..9] */
        u32 cf_rx_cfg_num : 9; /* [24..16] */
        u32 Reserved_0 : 7;    /* [31..25] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_cf_cff_data_num;

/* Define the union u_cf_tx_fifo_thrsld */
typedef union {
    /* Define the struct bits */
    struct {
        u32 cf_tx_p_empty_th : 10; /* [9..0] */
        u32 Reserved_1 : 6;        /* [15..10] */
        u32 cf_tx_p_full_th : 10;  /* [25..16] */
        u32 Reserved_0 : 6;        /* [31..26] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_cf_tx_fifo_thrsld;

typedef union {
    /* Define the struct bits */
    struct {
        u32 tff_cf_full : 1;       /* [0]  */
        u32 tff_cf_p_full : 1;     /* [1]  */
        u32 tff_cf_empty : 1;      /* [2]  */
        u32 tff_cf_p_empty : 1;    /* [3]  */
        u32 rff_cf_full : 1;       /* [4]  */
        u32 rff_cf_p_full : 1;     /* [5]  */
        u32 rff_cf_empty : 1;      /* [6]  */
        u32 rff_cf_p_empty : 1;    /* [7]  */
        u32 cff_cf_rx_empty : 1;   /* [8]  */
        u32 cff_cf_rx_p_empty : 1; /* [9]  */
        u32 cff_cf_rx_full : 1;    /* [10]  */
        u32 cff_cf_rx_p_full : 1;  /* [11]  */
        u32 cff_cf_tx_empty : 1;   /* [12]  */
        u32 cff_cf_tx_p_empty : 1; /* [13]  */
        u32 cff_cf_tx_full : 1;    /* [14]  */
        u32 cff_cf_tx_p_full : 1;  /* [15]  */
        u32 reserved_0 : 16;       /* [31..16]  */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} u_fifo_curr_status;


/* Define the union u_debug_st_mch */
typedef union {
    /* Define the struct bits */
    struct {
        u32 tx_st_mch : 5;   /* [4..0] */
        u32 rx_st_mch : 4;   /* [8..5] */
        u32 Reserved_0 : 23; /* [31..9] */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_debug_st_mch;

/* END:   Added by duzhenquan 00219026, 2012/8/17 */

/* Define the union u_hp_clk_cfg */
typedef union {
    /* Define the struct bits */
    struct {
        u32 gmac0_sysclk_cfg      : 1; /* [0]  */
        u32 gmac0_macclk_cfg      : 1; /* [1]  */
        u32 gmac1_sysclk_cfg      : 1; /* [2]  */
        u32 gmac1_macclk_cfg      : 1; /* [3]  */
        u32 gmac2_sysclk_cfg      : 1; /* [4]  */
        u32 gmac2_macclk_cfg      : 1; /* [5]  */
        u32 gmac3_sysclk_cfg      : 1; /* [6]  */
        u32 gmac3_macclk_cfg      : 1; /* [7]  */
        u32 ptp_clk_cfg           : 1; /* [8]  */
        u32 usb3_sysclk_cfg       : 1; /* [9]  */
        u32 usb3_ref_clk_cfg      : 1; /* [10]  */
        u32 usb3_pipe_clk_cfg     : 1; /* [11]  */
        u32 usb0_clk_cfg          : 1; /* [12]  */
        u32 usb1_clk_cfg          : 1; /* [13]  */
        u32 usb2_clk_cfg          : 1; /* [14]  */
        u32 reserved_0            : 17; /* [31..15]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_hp_clk_cfg;

/* Define the union u_hp_clk_enb */
typedef union {
    /* Define the struct bits */
    struct {
        u32 gmac0_sysclk_en       : 1; /* [0]  */
        u32 gmac0_macclk_en       : 1; /* [1]  */
        u32 gmac1_sysclk_en       : 1; /* [2]  */
        u32 gmac1_macclk_en       : 1; /* [3]  */
        u32 gmac2_sysclk_en       : 1; /* [4]  */
        u32 gmac2_macclk_en       : 1; /* [5]  */
        u32 gmac3_sysclk_en       : 1; /* [6]  */
        u32 gmac3_macclk_en       : 1; /* [7]  */
        u32 ptp_clk_en            : 1; /* [8]  */
        u32 usb3_sysclk_en        : 1; /* [9]  */
        u32 usb3_ref_clk_en       : 1; /* [10]  */
        u32 usb3_pipe_clk_en      : 1; /* [11]  */
        u32 usb0_clk_en           : 1; /* [12]  */
        u32 usb1_clk_en           : 1; /* [13]  */
        u32 usb2_clk_en           : 1; /* [14]  */
        u32 reserved_0            : 17; /* [31..15]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_hp_clk_enb;

/* Define the union u_hp_mac_haddr_extend */
typedef union {
    /* Define the struct bits */
    struct {
        u32 m0_haddr_offset       : 6; /* [5..0]  */
        u32 m0_addr_remap_mode    : 2; /* [7..6]  */
        u32 m0_haddr_hi           : 2; /* [9..8]  */
        u32 m1_haddr_offset       : 6; /* [15..10]  */
        u32 m1_addr_remap_mode    : 2; /* [17..16]  */
        u32 m1_haddr_hi           : 2; /* [19..18]  */
        u32 reserved_0            : 12; /* [31..20]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_hp_mac_haddr_extend;

/* Define the union u_gmac_phy0_los_cfg */
typedef union {
    /* Define the struct bits */
    struct {
        u32 los_level_0 : 5;            /* [4..0]  */
        u32 los_bias_0 : 3;             /* [7..5]  */
        u32 rx0_los_filt_cnt_0 : 7;     /* [14..8]  */
        u32 tx_vboost_lvl_0 : 3;        /* [17..15]  */
        u32 rx_los_valid_rst_msk_0 : 2; /* [19..18]  */
        u32 reserved_0 : 12;            /* [31..20]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_gmac_phy_los_cfg;

/* Define the union u_gmac_phy0_cfg */
typedef union {
    /* Define the struct bits */
    struct {
        u32 tx0_invert_0 : 1;      /* [0]  */
        u32 lane_10bit_sel_0 : 1;  /* [1]  */
        u32 ref_ssp_en_0 : 1;      /* [2]  */
        u32 tx0_vboost_en_0 : 1;   /* [3]  */
        u32 tx0_reset_0 : 1;       /* [4]  */
        u32 tx0_en_0 : 1;          /* [5]  */
        u32 tx0_cm_en_0 : 1;       /* [6]  */
        u32 rx0_term_en_0 : 1;     /* [7]  */
        u32 rx0_reset_0 : 1;       /* [8]  */
        u32 rx0_pll_en_0 : 1;      /* [9]  */
        u32 rx0_los_en_0 : 1;      /* [10]  */
        u32 rx0_invert_0 : 1;      /* [11]  */
        u32 rx0_data_en_0 : 1;     /* [12]  */
        u32 rx0_align_en_0 : 1;    /* [13]  */
        u32 mpll_en_0 : 1;         /* [14]  */
        u32 lane0_loopbk_en_0 : 1; /* [15]  */
        u32 test_bypass_0 : 1;     /* [16]  */
        u32 test_burnin_0 : 1;     /* [17]  */
        u32 ssc_ref_clk_sel_0 : 1; /* [18]  */
        u32 mpll_multiplier_0 : 7; /* [25..19]  */
        u32 vreg_bypass_0 : 1;     /* [26]  */
        u32 test_powerdown_0 : 1;  /* [27]  */
        u32 ref_use_pad_0 : 1;     /* [28]  */
        u32 ref_clkdiv2_0 : 1;     /* [29]  */
        u32 phy_reset_0 : 1;       /* [30]  */
        u32 phy_rtune_req_0 : 1;   /* [31]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_gmac_phy_cfg;


typedef union {
    /* Define the struct bits */
    struct {
        u32 phy_rx0_eq_0 : 3;          /* [2..0]  */
        u32 phy_tx0_term_offset_0 : 5; /* [7..3]  */
        u32 tx0_amplitude_0 : 7;       /* [14..8]  */
        u32 tx0_detect_rx_req_0 : 1;   /* [15]  */
        u32 tx0_preemph_0 : 7;         /* [22..16]  */
        u32 tx0_data_en_0 : 1;         /* [23]  */
        u32 phy_data_reverse_en0 : 1;  /* [24]  */
        u32 reserved_0 : 7;            /* [31..25]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_gmac_phy_cfg2;

typedef union {
    /* Define the struct bits */
    struct {
        u32 tx0_state_0 : 1;            /* [0]  */
        u32 tx0_detect_rx_result_0 : 1; /* [1]  */
        u32 tx0_detect_rx_ack_0 : 1;    /* [2]  */
        u32 tx0_cm_state_0 : 1;         /* [3]  */
        u32 rx0_pll_state_0 : 1;        /* [4]  */
        u32 mpll_state_0 : 1;           /* [5]  */
        u32 rx_valid_0 : 1;             /* [6]  */
        u32 rx_los_0 : 1;               /* [7]  */
        u32 reserved_0 : 24;            /* [31..8]  */
    } bits;

    /* Define an unsigned member */
    u32 u32;
} u_gmac_phy_sts;

#endif