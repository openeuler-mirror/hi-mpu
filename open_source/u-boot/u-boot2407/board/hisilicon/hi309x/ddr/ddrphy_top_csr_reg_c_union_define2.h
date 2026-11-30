// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DDRPHY_TOP_CSR_REG_C_UNION_DEFINE2_H__
#define __DDRPHY_TOP_CSR_REG_C_UNION_DEFINE2_H__

/* define the union rg_ssc_r_sscdiv_en_b_u */
typedef union {
    struct {
        /* pll a triangular clk divider enable */
        unsigned int rg_ssc_r_sscdiv_en_b    : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_r_sscdiv_en_b_u;

/* define the union rg_ssc_resetn_b_u */
typedef union {
    struct {
        /* pll a reset,timing control */
        unsigned int rg_ssc_resetn_b         : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_resetn_b_u;

/* define the union rg_ssc_resetj_b_u */
typedef union {
    struct {
        /* pll a reset,timing control */
        unsigned int rg_ssc_resetj_b         : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_resetj_b_u;

/* define the union rg_ssc_resetsj_b_u */
typedef union {
    struct {
        /* pll a reset,timing control */
        unsigned int rg_ssc_resetsj_b        : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_resetsj_b_u;

/* define the union rg_clk_release_pll_en_u */
typedef union {
    struct {
        /* pll b output select */
        unsigned int rg_clk_release_pll_en_b : 1;       /* [0] */
        /* pll a output select */
        unsigned int rg_clk_release_pll_en_a : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rg_clk_release_pll_en_u;

/* define the union rg_clk_test_en_u */
typedef union {
    struct {
        /* pll测试时钟输出使能控制，0：关闭，1: 使能 */
        unsigned int rg_clk_test_en          : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_clk_test_en_u;

/* define the union rg_clk_test_sel_u */
typedef union {
    struct {
        /* pll测试时钟选择 */
        unsigned int rg_clk_test_sel         : 2;       /* [1:0] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rg_clk_test_sel_u;

/* define the union rg_pll_clk_ctrl_u */
typedef union {
    struct {
        /*
         * pll test buffer测试时钟与bypass时钟选择控制:
         * rg_pll_clk_ctrl<0>控制pll测试pad输入ac buffer使能，高有效；
         * rg_pll_clk_ctrl<1>控制pll测试pad输出buffer使能，高有效；
         * rg_pll_clk_ctrl<2>控制pll输入参考时钟源选择：
         * 1'b0: 选择数字输入的参考时钟da_ref_clk；
         * 1'b1: 选择测试pad外灌时钟作为pll的参考时钟输入；
         * rg_pll_clk_ctrl<3>控制bypass模式时钟源选择：
         * 1'b0: 选择数字输入的da_byp_pll_clk作为bypass时钟；
         * 1'b1: 选择测试pad外灌时钟作为bypass时钟；
         */
        unsigned int rg_pll_clk_ctrl         : 4;       /* [3:0] */
        unsigned int reserved                : 28;      /* [31:4] */
    } bits;

    unsigned int val;
} rg_pll_clk_ctrl_u;

/* define the union rg_pll_bypass_u */
typedef union {
    struct {
        /* pll bypass模式控制，1：输出pll时钟，0：bypass pll时钟； */
        unsigned int rg_pll_bypass           : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_bypass_u;

/* define the union rg_clk_gate_ckdq_sel_u */
typedef union {
    struct {
        /* second level phase clken for clk_out */
        unsigned int rg_clk_gate_ckdq_sel    : 1;       /* [0] */
        /* clken for bit_clkdiv */
        unsigned int rg_clk_gate_bitclkdiv_sel : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rg_clk_gate_ckdq_sel_u;

/* define the union rg_clk_gate_phcfg_u */
typedef union {
    struct {
        /*
         * phase cfg for second level phase clken
         * set 8x clkgate phase
         * 00:1:1 mode;
         * 01:1:2 mode;
         * 10:1:4 mode;
         * 11:1:4 mode;
         * 与参数dficlk_ratio关联
         */
        unsigned int rg_clk_gate_phcfg       : 2;       /* [1:0] */
        /*
         * dphy divider config:(分频比待确认)
         * 00:/1
         * 01:/2
         * 10:/4
         * 11:/8
         */
        unsigned int rg_dphy_div_sel         : 2;       /* [3:2] */
        unsigned int reserved                : 28;      /* [31:4] */
    } bits;

    unsigned int val;
} rg_clk_gate_phcfg_u;

/* define the union rg_clk_gate_pll_gate_u */
typedef union {
    struct {
        /* first level clken */
        unsigned int rg_clk_gate_pll_gate    : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_clk_gate_pll_gate_u;

/* define the union rg_clk_gate_rst_h_u */
typedef union {
    struct {
        /* async hw reset , high active */
        unsigned int rg_clk_gate_rst_h       : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_clk_gate_rst_h_u;

/* define the union rg_clk_gate_rst_s_u */
typedef union {
    struct {
        /* async sw reset, high active */
        unsigned int rg_clk_gate_rst_s       : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_clk_gate_rst_s_u;

/* define the union rg_dphy_div_en_u */
typedef union {
    struct {
        /*
         * dphy divider control:
         * 0x0 disable
         * 0x1 enable
         */
        unsigned int rg_dphy_div_en          : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_dphy_div_en_u;

/* define the union rg_pll_dcc_ctrl_u */
typedef union {
    struct {
        /* 调节pll输出dutycycle */
        unsigned int rg_pll_dcc_ctrl         : 5;       /* [4:0] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rg_pll_dcc_ctrl_u;

/* define the union rg_pll_dcc_bypass_u */
typedef union {
    struct {
        /* dcc bypass控制信号 */
        unsigned int rg_pll_dcc_bypass       : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_dcc_bypass_u;

/* define the union rg_pll_dcc_en_u */
typedef union {
    struct {
        /* dcc使能控制信号 */
        unsigned int rg_pll_dcc_en           : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_dcc_en_u;

/* define the union ad_pll_lock_u */
typedef union {
    struct {
        /* pll b flag for locked state, 1 for locked */
        unsigned int ad_pll_lock_b           : 1;       /* [0] */
        /* pll a flag for locked state, 1 for locked */
        unsigned int ad_pll_lock_a           : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ad_pll_lock_u;

/* define the union ad_pll_band_u */
typedef union {
    struct {
        /* pll b kband code output，for debug */
        unsigned int ad_pll_band_b           : 9;       /* [8:0] */
        unsigned int reserved0               : 7;       /* [15:9] */
        /* pll a kband code output，for debug */
        unsigned int ad_pll_band_a           : 9;       /* [24:16] */
        unsigned int reserved1               : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ad_pll_band_u;

/* define the union ad_ssc_div_mode_dbgo_a_u */
typedef union {
    struct {
        /* pll a div mode output，for debug */
        unsigned int ad_ssc_div_mode_dbgo_a  : 17;      /* [16:0] */
        unsigned int reserved                : 15;      /* [31:17] */
    } bits;

    unsigned int val;
} ad_ssc_div_mode_dbgo_a_u;

/* define the union ad_ssc_div_mode_dbgo_b_u */
typedef union {
    struct {
        /* pll b div mode output，for debug */
        unsigned int ad_ssc_div_mode_dbgo_b  : 17;      /* [16:0] */
        unsigned int reserved                : 15;      /* [31:17] */
    } bits;

    unsigned int val;
} ad_ssc_div_mode_dbgo_b_u;

/* define the union ad_kband_bug_u */
typedef union {
    struct {
        /* pll_b dfx寄存器，上报解复位后的等待周期计数值 */
        unsigned int ad_kband_bit_num_a      : 4;       /* [3:0] */
        /* pll_a dfx寄存器，上报二分法调整时，一个调整周期内的计数值 */
        unsigned int ad_kband_init_cnt_a     : 4;       /* [7:4] */
        /* pll_a dfx寄存器，上报解复位后的等待周期计数值 */
        unsigned int ad_kband_cal_win_a      : 2;       /* [9:8] */
        /* pll_b dfx寄存器，上报二分法调整时，一个调整周期内的计数值 */
        unsigned int ad_kband_bit_num_b      : 4;       /* [13:10] */
        /* pll_b dfx寄存器，上报二分法调整时正在计算的bit所在位置 */
        unsigned int ad_kband_init_cnt_b     : 4;       /* [17:14] */
        /* pll_a dfx寄存器，上报二分法调整时正在计算的bit所在位置 */
        unsigned int ad_kband_cal_win_b      : 2;       /* [19:18] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ad_kband_bug_u;

/* define the union pll_unlock_a_int_set_u */
typedef union {
    struct {
        /*
         * pll_b失锁中断置位使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int pll_unlock_b_int_set    : 1;       /* [0] */
        /*
         * pll_a失锁中断置位使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int pll_unlock_a_int_set    : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} pll_unlock_a_int_set_u;

/* define the union pll_unlock_a_int_en_u */
typedef union {
    struct {
        /*
         * pll_b失锁中断使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int pll_unlock_b_int_en     : 1;       /* [0] */
        /*
         * pll_a失锁中断使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int pll_unlock_a_int_en     : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} pll_unlock_a_int_en_u;

/* define the union pll_unlock_a_u */
typedef union {
    struct {
        /*
         * pll_b失锁中断告警：
         * 0：无告警；
         * 1：有告警；
         */
        unsigned int pll_unlock_b            : 1;       /* [0] */
        /*
         * pll_a失锁中断告警：
         * 0：无告警；
         * 1：有告警；
         */
        unsigned int pll_unlock_a            : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} pll_unlock_a_u;

/* define the union ddrphy_int_u */
typedef union {
    struct {
        /*
         * pack中断告警：
         * 0：无告警；
         * 1：有告警；
         */
        unsigned int ddrphy_pack_csr_int     : 1;       /* [0] */
        /*
         * i3c中断告警：
         * 0：无告警；
         * 1：有告警；
         */
        unsigned int i3c_int                 : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrphy_int_u;

/* define the union ddrphy_int_en_u */
typedef union {
    struct {
        /*
         * pack中断使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int ddrphy_pack_csr_int_en  : 1;       /* [0] */
        /*
         * i3c中断使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int i3c_int_en              : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrphy_int_en_u;

/* define the union topcsr_rsv_u */
typedef union {
    struct {
        /* 保留寄存器 */
        unsigned int topcsr_rsv              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} topcsr_rsv_u;


#endif /* __DDRPHY_TOP_CSR_REG_C_UNION_DEFINE2_H__ */