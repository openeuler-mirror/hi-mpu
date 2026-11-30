// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DDRPHY_TOP_CSR_REG_C_UNION_DEFINE_H__
#define __DDRPHY_TOP_CSR_REG_C_UNION_DEFINE_H__


/*
 * define register union
 */
/* define the union rv_core_bypass_ahb_bus_u */
typedef union {
    struct {
        /*
         * rv_sys逃生通道：
         * 0：通过仲裁器；
         * 1：不经过仲裁器；
         */
        unsigned int rv_core_bypass_ahb_bus  : 1;       /* [0] */
        /*
         * i2c和i3c选择信号：
         * 0：选择i3c;
         * 1：选择i2c;
         */
        unsigned int i2c_sel_cfg             : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rv_core_bypass_ahb_bus_u;

/* define the union ip_version_u */
typedef union {
    struct {
        /*
         * ddrphy digital verdion
         * 4'b0000 = v100
         * 4'b0001 = v200
         * 4'b0010 = v300
         * others = tbd
         */
        unsigned int ana_version             : 4;       /* [3:0] */
        /*
         * ddrphy ana version
         * 4'b0000 = v100
         * 4'b0001 = v200
         * 4'b0010 = v300
         * others = tbd
         */
        unsigned int dig_version             : 4;       /* [7:4] */
        /*
         * technology node
         * 3'b000 = 40nm
         * 3'b001 = 28nm
         * 3'b010 = 16nm
         * 3'b011 = 12nm
         * 3'b100 = 7nm
         * 3'b101 = 5nm
         * others = tbd
         */
        unsigned int technode                : 3;       /* [10:8] */
        /*
         * foundry
         * 2'b00 = tsmc
         * 2'b01 = ruby
         * 2'b10 = c2x
         * others = tbd
         */
        unsigned int foundry                 : 2;       /* [12:11] */
        unsigned int reserved                : 19;      /* [31:13] */
    } bits;

    unsigned int val;
} ip_version_u;

/* define the union ddrphy_clken_u */
typedef union {
    struct {
        /*
         * mcu门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int mcu_clken               : 1;       /* [0] */
        /*
         * pack门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int pack_clken              : 1;       /* [1] */
        /*
         * all scan测试门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int sc_all_scan_disable     : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrphy_clken_u;

/* define the union dfi_block_clken_u */
typedef union {
    struct {
        /*
         * dxac block dfi门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int dfi_block_clken         : 1;       /* [0] */
        /*
         * dxac block dfi门控源选择：
         * 0：自动门控；
         * 1：寄存器控制；
         */
        unsigned int dfi_block_clk_sel       : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} dfi_block_clken_u;

/* define the union ddrphy_cfg_rst_u */
typedef union {
    struct {
        /*
         * 配置复位使能：
         * 0：不使能（不复位）；
         * 1：使能（复位）；
         */
        unsigned int soft_ddrphy_cfg_rst     : 1;       /* [0] */
        /*
         * mcu配置复位使能：
         * 0：不使能（不复位）；
         * 1：使能（复位）；
         */
        unsigned int soft_mcu_cfg_rst        : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrphy_cfg_rst_u;

/* define the union clk_div_cfg_u */
typedef union {
    struct {
        /*
         * 产生clk_charge的分频系数；
         * 0/1：禁止配置；
         * 2：二分频；
         * 4：四分频；
         * 依次类推，只支持偶数分频，不支持奇数分频；
         */
        unsigned int charge_div_cfg          : 5;       /* [4:0] */
        unsigned int reserved0               : 3;       /* [7:5] */
        /*
         * 产生da_ldo_sc_clk的分频系数；
         * 0/1：一分频；
         * 2：二分频；
         * 4：四分频；
         * 依次类推，只支持偶数分频，不支持奇数分频；
         */
        unsigned int ldo_sc_div_cfg          : 5;       /* [12:8] */
        unsigned int reserved1               : 3;       /* [15:13] */
        /*
         * 产生da_dcm_calck的分频系数；
         * 0/1：禁止配置；
         * 2：二分频；
         * 4：四分频；
         * 依次类推，只支持偶数分频，不支持奇数分频；
         */
        unsigned int dcm_cal_div_cfg         : 5;       /* [20:16] */
        /*
         * 产生clk_sa_offset的分频系数；
         * 0/1：禁止配置；
         * 2：二分频；
         * 4：四分频；
         * 依次类推，只支持偶数分频，不支持奇数分频；
         */
        unsigned int sa_offset_div_cfg       : 6;       /* [26:21] */
        unsigned int reserved2               : 5;       /* [31:27] */
    } bits;

    unsigned int val;
} clk_div_cfg_u;

/* define the union func_ref_sel_u */
typedef union {
    struct {
        /*
         * pll输出时钟和ref_clk选择：
         * 0：pll输出时钟；
         * 1：ref_clk；
         */
        unsigned int func_ref_sel            : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} func_ref_sel_u;

/* define the union ddrphy_rst_u */
typedef union {
    struct {
        /*
         * 逻辑复位使能：
         * 0：不使能（不复位）；
         * 1：使能（复位）；
         */
        unsigned int soft_ddrphy_lgc_rst     : 1;       /* [0] */
        /*
         * mcu逻辑复位使能：
         * 0：不使能（不复位）；
         * 1：使能（复位）；
         * testchip不使用。
         */
        unsigned int soft_mcu_lgc_rst        : 1;       /* [1] */
        /*
         * dcm_cal逻辑复位使能：
         * 0：不使能（不复位）；
         * 1：使能（复位）；
         */
        unsigned int soft_dcm_cal_lgc_rst    : 1;       /* [2] */
        /*
         * i3c ip全局复位使能：
         * 0：不使能（不复位）；
         * 1：使能（复位）；
         */
        unsigned int soft_i3c_rst            : 1;       /* [3] */
        /*
         * i2c ip全局复位使能：
         * 0：不使能（不复位）；
         * 1：使能（复位）；
         */
        unsigned int soft_i2c_rst            : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} ddrphy_rst_u;

/* define the union lp_ctrl_clken_u */
typedef union {
    struct {
        /*
         * dpcp门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int dpcp_clken              : 1;       /* [0] */
        /*
         * dxac block mpi门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         * 软件不可配置
         */
        unsigned int dfi_mpi_clken           : 1;       /* [1] */
        /*
         * clk_charge门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int charge_clken            : 1;       /* [2] */
        /*
         * da_ldo_sc_clk门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int ldo_sc_clken            : 1;       /* [3] */
        /*
         * da_dcm_calck门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int dcm_cal_clken           : 1;       /* [4] */
        /*
         * bdl/dlm测试门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int bdl_dlm_test_clken      : 1;       /* [5] */
        /*
         * sa offset测试门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int sa_offset_clken         : 1;       /* [6] */
        /*
         * rank切换功能门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_rank_sw_clken       : 1;       /* [7] */
        /*
         * update ctrl逻辑门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_phyupd_clken        : 1;       /* [8] */
        /*
         * dfi lp逻辑门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_lowpower_clken      : 1;       /* [9] */
        /*
         * hphy train逻辑门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_train_clken         : 1;       /* [10] */
        /*
         * hphy rww寄存器门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_rww_clken           : 1;       /* [11] */
        /*
         * pib rs门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_pib_rs_clken        : 1;       /* [12] */
        /*
         * ac lpbk回读数据链路门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_aclp_rx_clken       : 1;       /* [13] */
        /*
         * rx cal回读数据链路门控时钟静态使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int cfg_rx_cal_clken        : 1;       /* [14] */
        unsigned int reserved                : 17;      /* [31:15] */
    } bits;

    unsigned int val;
} lp_ctrl_clken_u;

/* define the union dphy_dfi_en_u */
typedef union {
    struct {
        /*
         * dphy dfi时钟使能：
         * 0：不使能；
         * 1：使能；
         */
        unsigned int dphy_dfi_en             : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} dphy_dfi_en_u;

/* define the union dphy_ref_sel_u */
typedef union {
    struct {
        /*
         * dphy时钟和ref/byp时钟选择：
         * 0：dphy时钟；
         * 1：ref/byp时钟；
         */
        unsigned int dphy_ref_sel            : 1;       /* [0] */
        /*
         * ref和byp时钟选择：
         * 0：byp时钟；
         * 1：ref时钟；
         */
        unsigned int byp_ref_sel             : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} dphy_ref_sel_u;

/* define the union pack_lp_clk_sel_u */
typedef union {
    struct {
        /*
         * ranksw时钟门控来源
         * 0：自动门控；
         * 1：静态配置cfg_rank_sw_clken；
         */
        unsigned int cfg_rank_sw_clk_sel     : 1;       /* [0] */
        /*
         * pib rs时钟门控来源
         * 0：自动门控；
         * 1：静态配置cfg_rank_sw_clken；
         */
        unsigned int cfg_pib_rs_clken_sel    : 1;       /* [1] */
        /* pib rs自动时钟门控展宽拍数 */
        unsigned int cfg_pib_rs_ext          : 6;       /* [7:2] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} pack_lp_clk_sel_u;

/* define the union rg_dmy_ctr_u */
typedef union {
    struct {
        /*
         * reserved register input for pll，
         * dmy_ctr<0>为lockdet模块锁定历史记录功能pd信号，1=pd，0=en
         * dmy_ctr<1>为lockdet模块的rstn信号，0=lockdet启动由pll内部逻辑控制
         * dmy_ctr<3:2>为lockdet模块的锁定检测范围（容限范围）=00~11，lockdet模块的锁定检测容限范围依次增大
         * dmy_ctr<4>为lockdet的bypass信号
         * dmy_ctr<5>为pll老化测试模式控制信号，1=pll老化测试模式开启，0=退出pll老化测试模式
         * dmy_ctr<6>为lockdet模块锁定历史记录功能的启动信号，1=启动，0=关闭
         * dmy_ctr<7>为lockdet反沿锁定检测功能使能信号，1=disable，0=enable
         * rg_dmy_ctr<12:8>为test_buf控制信号
         */
        unsigned int rg_dmy_ctr              : 13;      /* [12:0] */
        unsigned int reserved                : 19;      /* [31:13] */
    } bits;

    unsigned int val;
} rg_dmy_ctr_u;

/* define the union rg_freq_sweep_en_a_u */
typedef union {
    struct {
        /* pll a切频使能控制信号 */
        unsigned int rg_freq_sweep_en_a      : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_freq_sweep_en_a_u;

/* define the union rg_kband_startfrommsb_a_u */
typedef union {
    struct {
        /*
         * pll_a切频模式(单pll)kband校准精度配置
         * 2'b00: 从da_kband<8>开始校准；
         * 2'b01: 从da_kband<7>开始校准，da_kband<8>不进行校准，直接配置1'b0；
         * 2'b10: 从da_kband<6>开始校准，da_kband<8:7>不进行校准，直接配置2'b00;
         * 2'b11: 从da_kband<5>开始校准，da_kband<8:6>不进行校准，直接配置3'b000;
         */
        unsigned int rg_kband_startfrommsb_a : 2;       /* [1:0] */
        /*
         * pll_a切频模式(单pll)kband校准精度配置
         * 2'b00: 校准至da_kband<0>结束；
         * 2'b01: 校准至da_kband<1>结束，da_kband<0>不进行校准，直接配置1'b1；
         * 2'b10: 校准至da_kband<2>结束，da_kband<1:0>不进行校准，直接配置2'b10;
         * 2'b11: 校准至da_kband<3>结束，da_kband<2:0>不进行校准，直接配置3'b100;
         */
        unsigned int rg_kband_stopfromlsb_a  : 2;       /* [3:2] */
        /* kband code input for pll a，load_en信号为1时生效 */
        unsigned int rg_kban_band_a          : 12;      /* [15:4] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rg_kband_startfrommsb_a_u;

/* define the union rg_pll_bias_en_a_u */
typedef union {
    struct {
        /* pll a bias enable , 优先级最高 */
        unsigned int rg_pll_bias_en_a        : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_bias_en_a_u;

/* define the union rg_pll_en_a_u */
typedef union {
    struct {
        /* pll a enable */
        unsigned int rg_pll_en_a             : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_en_a_u;

/* define the union rg_pll_load_band_en_a_u */
typedef union {
    struct {
        /* load pll a kband code from register */
        unsigned int rg_pll_load_band_en_a   : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_load_band_en_a_u;

/* define the union rg_pll_div_cfg_a_u */
typedef union {
    struct {
        /*
         * pll a reference divider config:
         * 000:/1
         * 001:/2
         * 010:/4
         * 011:/8
         * 100:/16
         * 101:/32
         * 110: forbidden
         * 111: forbidden
         */
        unsigned int rg_pll_prediv_a         : 3;       /* [2:0] */
        /*
         * pll a post divider config:
         * 000:/1
         * 001:/2
         * 010:/4
         * 011:/8
         * 100:/16
         * 101:/32
         * 110: forbidden
         * 111: forbidden
         */
        unsigned int rg_pll_phy_posdiv_a     : 3;       /* [5:3] */
        /* pll a lpf resistor config */
        unsigned int rg_pll_lpf_r_a          : 2;       /* [7:6] */
        /* pll a dividing ratio control bits for integer.控制整数分频比(最小为6，默认值为10) */
        unsigned int rg_ssc_r_div_int_a      : 11;      /* [18:8] */
        unsigned int reserved                : 13;      /* [31:19] */
    } bits;

    unsigned int val;
} rg_pll_div_cfg_a_u;

/* define the union rg_pll_reserve_a_u */
typedef union {
    struct {
        /* pll预留接口 */
        unsigned int rg_pll_reserve_a        : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rg_pll_reserve_a_u;

/* define the union rg_ssc_r_cfg1_a_u */
typedef union {
    struct {
        /* pll a dividing ratio control bits for fraction.控制小数分频比 */
        unsigned int rg_ssc_r_div_frac_a     : 24;      /* [23:0] */
        /* <7>is reserved,<6:0>:triangular increase 0000000~1111111=1~128，控制展频步长 */
        unsigned int rg_ssc_r_triinc_a       : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rg_ssc_r_cfg1_a_u;

/* define the union rg_ssc_r_frac_en_a_u */
typedef union {
    struct {
        /* pll a ssc enable, 1 for ssc on, 0 for ssc off */
        unsigned int rg_ssc_r_fracssc_en_a   : 1;       /* [0] */
        /* pll a dividing mode control, 1 for frac. mode on, 0 for integer mode on. */
        unsigned int rg_ssc_r_frac_en_a      : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rg_ssc_r_frac_en_a_u;

/* define the union rg_ssc_r_prbs_en_a_u */
typedef union {
    struct {
        /* pll a 3rd stage prbs enable */
        unsigned int rg_ssc_r_prbs3_en_a     : 1;       /* [0] */
        /* pll a 2nd stage prbs enable */
        unsigned int rg_ssc_r_prbs2_en_a     : 1;       /* [1] */
        /* pll a 1st stage prbs enable */
        unsigned int rg_ssc_r_prbs1_en_a     : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} rg_ssc_r_prbs_en_a_u;

/* define the union rg_ssc_r_sdmtype_a_u */
typedef union {
    struct {
        /* pll a sdmtype selection 0: mash11, 1:mash111 */
        unsigned int rg_ssc_r_sdmtype_a      : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_r_sdmtype_a_u;

/* define the union rg_ssc_r_spread_en_a_u */
typedef union {
    struct {
        /* pll a spread enable */
        unsigned int rg_ssc_r_spread_en_a    : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_r_spread_en_a_u;

/* define the union rg_ssc_r_cfg2_a_u */
typedef union {
    struct {
        /* pll a spread max config */
        unsigned int rg_ssc_r_spreadmax_a    : 8;       /* [7:0] */
        /* pll a divider config for trangular clock, range 0000~1111=2~17 */
        unsigned int rg_ssc_r_sscdivnum_a    : 4;       /* [11:8] */
        /* pll a ssc config 1: up-spread 0:down-spread */
        unsigned int rg_ssc_r_ups_en_a       : 1;       /* [12] */
        /* pll a triangular profile selector 0:crystal clk 1:feedback clk */
        unsigned int rg_ssc_r_triangular_sel_a : 1;       /* [13] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} rg_ssc_r_cfg2_a_u;

/* define the union rg_ssc_r_sscdiv_en_a_u */
typedef union {
    struct {
        /* pll a triangular clk divider enable */
        unsigned int rg_ssc_r_sscdiv_en_a    : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_r_sscdiv_en_a_u;

/* define the union rg_ssc_resetn_a_u */
typedef union {
    struct {
        /* pll a reset,timing control */
        unsigned int rg_ssc_resetn_a         : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_resetn_a_u;

/* define the union rg_ssc_resetj_a_u */
typedef union {
    struct {
        /* pll a reset,timing control */
        unsigned int rg_ssc_resetj_a         : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_resetj_a_u;

/* define the union rg_ssc_resetsj_a_u */
typedef union {
    struct {
        /* pll a reset,timing control */
        unsigned int rg_ssc_resetsj_a        : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_resetsj_a_u;

/* define the union rg_freq_sweep_en_b_u */
typedef union {
    struct {
        /* pll a切频使能控制信号 */
        unsigned int rg_freq_sweep_en_b      : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_freq_sweep_en_b_u;

/* define the union rg_kband_startfrommsb_b_u */
typedef union {
    struct {
        /*
         * pll_b切频模式(单pll)kband校准精度配置
         * 2'b00: 从da_kband<8>开始校准；
         * 2'b01: 从da_kband<7>开始校准，da_kband<8>不进行校准，直接配置1'b0；
         * 2'b10: 从da_kband<6>开始校准，da_kband<8:7>不进行校准，直接配置2'b00;
         * 2'b11: 从da_kband<5>开始校准，da_kband<8:6>不进行校准，直接配置3'b000;
         */
        unsigned int rg_kband_startfrommsb_b : 2;       /* [1:0] */
        /*
         * pll_b切频模式(单pll)kband校准精度配置
         * 2'b00: 校准至da_kband<0>结束；
         * 2'b01: 校准至da_kband<1>结束，da_kband<0>不进行校准，直接配置1'b1；
         * 2'b10: 校准至da_kband<2>结束，da_kband<1:0>不进行校准，直接配置2'b10;
         * 2'b11: 校准至da_kband<3>结束，da_kband<2:0>不进行校准，直接配置3'b100;
         */
        unsigned int rg_kband_stopfromlsb_b  : 2;       /* [3:2] */
        /* kband code input for pll a，load_en信号为1时生效 */
        unsigned int rg_kban_band_b          : 12;      /* [15:4] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rg_kband_startfrommsb_b_u;

/* define the union rg_pll_bias_en_b_u */
typedef union {
    struct {
        /* pll a bias enable , 优先级最高 */
        unsigned int rg_pll_bias_en_b        : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_bias_en_b_u;

/* define the union rg_pll_en_b_u */
typedef union {
    struct {
        /* pll a enable */
        unsigned int rg_pll_en_b             : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_en_b_u;

/* define the union rg_pll_load_band_en_b_u */
typedef union {
    struct {
        /* load pll a kband code from register */
        unsigned int rg_pll_load_band_en_b   : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_pll_load_band_en_b_u;

/* define the union rg_pll_div_cfg_b_u */
typedef union {
    struct {
        /*
         * pll a reference divider config:
         * 000:/1
         * 001:/2
         * 010:/4
         * 011:/8
         * 100:/16
         * 101:/32
         * 110: forbidden
         * 111: forbidden
         */
        unsigned int rg_pll_prediv_b         : 3;       /* [2:0] */
        /*
         * pll a post divider config:
         * 000:/1
         * 001:/2
         * 010:/4
         * 011:/8
         * 100:/16
         * 101:/32
         * 110: forbidden
         * 111: forbidden
         */
        unsigned int rg_pll_phy_posdiv_b     : 3;       /* [5:3] */
        /* pll a lpf resistor config */
        unsigned int rg_pll_lpf_r_b          : 2;       /* [7:6] */
        /* pll a dividing ratio control bits for integer.控制整数分频比(最小为6，默认值为10) */
        unsigned int rg_ssc_r_div_int_b      : 11;      /* [18:8] */
        unsigned int reserved                : 13;      /* [31:19] */
    } bits;

    unsigned int val;
} rg_pll_div_cfg_b_u;

/* define the union rg_pll_reserve_b_u */
typedef union {
    struct {
        /* pll预留接口 */
        unsigned int rg_pll_reserve_b        : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rg_pll_reserve_b_u;

/* define the union rg_ssc_r_cfg1_b_u */
typedef union {
    struct {
        /* pll a dividing ratio control bits for fraction.控制小数分频比 */
        unsigned int rg_ssc_r_div_frac_b     : 24;      /* [23:0] */
        /* <7>is reserved,<6:0>:triangular increase 0000000~1111111=1~128，控制展频步长 */
        unsigned int rg_ssc_r_triinc_b       : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rg_ssc_r_cfg1_b_u;

/* define the union rg_ssc_r_frac_en_b_u */
typedef union {
    struct {
        /* pll a ssc enable, 1 for ssc on, 0 for ssc off */
        unsigned int rg_ssc_r_fracssc_en_b   : 1;       /* [0] */
        /* pll a dividing mode control, 1 for frac. mode on, 0 for integer mode on. */
        unsigned int rg_ssc_r_frac_en_b      : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rg_ssc_r_frac_en_b_u;

/* define the union rg_ssc_r_prbs1_en_b_u */
typedef union {
    struct {
        /* pll a 3rd stage prbs enable */
        unsigned int rg_ssc_r_prbs3_en_b     : 1;       /* [0] */
        /* pll a 2nd stage prbs enable */
        unsigned int rg_ssc_r_prbs2_en_b     : 1;       /* [1] */
        /* pll a 1st stage prbs enable */
        unsigned int rg_ssc_r_prbs1_en_b     : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} rg_ssc_r_prbs1_en_b_u;

/* define the union rg_ssc_r_sdmtype_b_u */
typedef union {
    struct {
        /* pll a sdmtype selection 0: mash11, 1:mash111 */
        unsigned int rg_ssc_r_sdmtype_b      : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_r_sdmtype_b_u;

/* define the union rg_ssc_r_spread_en_b_u */
typedef union {
    struct {
        /* pll a spread enable */
        unsigned int rg_ssc_r_spread_en_b    : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rg_ssc_r_spread_en_b_u;

/* define the union rg_ssc_r_cfg2_b_u */
typedef union {
    struct {
        /* pll a spread max config */
        unsigned int rg_ssc_r_spreadmax_b    : 8;       /* [7:0] */
        /* pll a divider config for trangular clock, range 0000~1111=2~17 */
        unsigned int rg_ssc_r_sscdivnum_b    : 4;       /* [11:8] */
        /* pll a ssc config 1: up-spread 0:down-spread */
        unsigned int rg_ssc_r_ups_en_b       : 1;       /* [12] */
        /* pll a triangular profile selector 0:crystal clk 1:feedback clk */
        unsigned int rg_ssc_r_triangular_sel_b : 1;       /* [13] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} rg_ssc_r_cfg2_b_u;


#endif /* __DDRPHY_TOP_CSR_REG_C_UNION_DEFINE_H__ */
