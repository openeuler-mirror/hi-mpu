// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE2_C_UNION_DEFINE4_H__
#define __DMC_REG_OPE2_C_UNION_DEFINE4_H__

/* define the union ddrc_func_stat_rnk_sel_u */
typedef union {
    struct {
        /* 选择哪一个rank的func握手信息。       0x0：rank0的func握手信息；
        0x1：rank1的func握手信息；
        0x2：rank2的func握手信息；
        0x3：rank3的func握手信息；
        0x4：rank4的func握手信
        0x5：rank5的func握手信息；
        0x6：rank6的func握手信息；
        0x7：rank7的func握手信息。 */
        unsigned int rank_sel                : 3;       /* [2:0] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_func_stat_rnk_sel_u;

/* define the union ddrc_dmc_stat7_u */
typedef union {
    struct {
        /* sb_fifo_full的状态信息。 */
        unsigned int sb_fifo_full            : 1;       /* [0] */
        /* sb_fifo_empty的状态信息。 */
        unsigned int sb_fifo_empty           : 1;       /* [1] */
        /* rp_fifo_full的状态信息。 */
        unsigned int rp_fifo_full            : 1;       /* [2] */
        /* rp_fifo_empty的状态信息。 */
        unsigned int rp_fifo_empty           : 1;       /* [3] */
        /* dmcphy中写数据fifo的满状态信息。 */
        unsigned int phy_fifo_full           : 1;       /* [4] */
        /* dmcphy中写数据fifo的空状态信息。 */
        unsigned int phy_fifo_empty          : 1;       /* [5] */
        /* rcmdre模块fifo的fifo的满状态信息   注意：仅ddr使用。 */
        unsigned int rcmdre_fifo_full        : 1;       /* [6] */
        /* rcmdre模块fifo的空状态信息           注意：仅ddr使用。 */
        unsigned int rcmdre_fifo_empty       : 1;       /* [7] */
        /* dasw模块fifo的满状态信息 */
        unsigned int dasw_fifo_full          : 1;       /* [8] */
        /* dasw模块fifo的空状态信息 */
        unsigned int dasw_fifo_empty         : 1;       /* [9] */
        /* dasr模块fifo的满状态信息 */
        unsigned int dasr_fifo_full          : 1;       /* [10] */
        /* dasr模块fifo的空状态信息 */
        unsigned int dasr_fifo_empty         : 1;       /* [11] */
        /* crc_crcr模块fifo的满状态信息          注意：仅ddr使用。 */
        unsigned int crc_fifo_full           : 1;       /* [12] */
        /* crc_crcr模块fifo的空状态信息            注意：仅ddr使用。 */
        unsigned int crc_fifo_empty          : 1;       /* [13] */
        /* crc_crcw模块fifo的满状态信息        注意：仅ddr使用 */
        unsigned int crcw_fifo_full          : 1;       /* [14] */
        /* crc_crcw模块fifo的空状态信息        注意：仅ddr使用 */
        unsigned int crcw_fifo_empty         : 1;       /* [15] */
        /* 当前timeout命令的个数。 */
        unsigned int timeout_cnt             : 7;       /* [22:16] */
        /*
         * link ecc模块fifo的满状态
         * 注意：只有lpddrx才会使用
         */
        unsigned int lecc_fifo_full          : 1;       /* [23] */
        /*
         * link ecc模块fifo的空状态
         * 注意：只有lpddrx才会使用
         */
        unsigned int lecc_fifo_empty         : 1;       /* [24] */
        /*
         * cim命令的fifo为空
         * 注意:只有hihbm项目有cim命令
         */
        unsigned int cim_cmd_fifo_empty      : 1;       /* [25] */
        /*
         * cim命令的fifo为满
         * 注意:只有hihbm项目有cim命令
         */
        unsigned int cim_cmd_fifo_full       : 1;       /* [26] */
        /* cmd_respfifo空满状态信息 */
        unsigned int crsp_fifo_empty         : 1;       /* [27] */
        /* cmd_respfifo空满状态信息 */
        unsigned int crsp_fifo_full          : 1;       /* [28] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_dmc_stat7_u;

/* define the union ddrc_rec_stat0_u */
typedef union {
    struct {
        /* alert_n active duration */
        unsigned int rec_alrt_cnt            : 10;      /* [9:0] */
        /* ca parity error resend handled count */
        unsigned int rec_ca_rsnd_cnt         : 7;       /* [16:10] */
        /* wcrc resend handled count */
        unsigned int rec_wcrc_rsnd_cnt       : 7;       /* [23:17] */
        /* rcrc resend handled count */
        unsigned int rec_rcrc_rsnd_cnt       : 7;       /* [30:24] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_rec_stat0_u;

/* define the union ddrc_test_rtl_cfg0_u */
typedef union {
    struct {
        /*
         * dmc版本号。
         * 'h0610：表示himddrcv610版本
         */
        unsigned int mddrc_dmc_version       : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_test_rtl_cfg0_u;

/* define the union ddrc_asref_prd0_u */
typedef union {
    struct {
        /* rank0的自动自刷新周期。 */
        unsigned int asref_prd_rnk0          : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_asref_prd0_u;

/* define the union ddrc_asref_prd1_u */
typedef union {
    struct {
        /* rank1的自动自刷新周期。 */
        unsigned int asref_prd_rnk1          : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_asref_prd1_u;

/* define the union ddrc_rh_raacnt_stat0_u */
typedef union {
    struct {
        /* rh模块rank0的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk0            : 12;      /* [11:0] */
        /* rh模块rank1的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk1            : 12;      /* [23:12] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_rh_raacnt_stat0_u;

/* define the union ddrc_rh_raacnt_stat1_u */
typedef union {
    struct {
        /* rh模块rank2的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk2            : 12;      /* [11:0] */
        /* rh模块rank3的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk3            : 12;      /* [23:12] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_rh_raacnt_stat1_u;

/* define the union ddrc_rh_raacnt_stat2_u */
typedef union {
    struct {
        /* rh模块rank4的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk4            : 12;      /* [11:0] */
        /* rh模块rank5的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk5            : 12;      /* [23:12] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_rh_raacnt_stat2_u;

/* define the union ddrc_rh_raacnt_stat3_u */
typedef union {
    struct {
        /* rh模块rank6的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk6            : 12;      /* [11:0] */
        /* rh模块rank7的raa计数器状态信息。 */
        unsigned int raa_cnt_rnk7            : 12;      /* [23:12] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_rh_raacnt_stat3_u;

/* define the union ddrc_osc_count0_0_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_0           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_base_0      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count0_0_u;

/* define the union ddrc_osc_count0_1_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_1           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_base_1      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count0_1_u;

/* define the union ddrc_osc_count0_2_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_2           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_base_2      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count0_2_u;

/* define the union ddrc_osc_count0_3_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_3           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_base_3      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count0_3_u;

/* define the union ddrc_osc_count1_0_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_0           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_base_0      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count1_0_u;

/* define the union ddrc_osc_count1_1_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_1           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_base_1      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count1_1_u;

/* define the union ddrc_osc_count1_2_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_2           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_base_2      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count1_2_u;

/* define the union ddrc_osc_count1_3_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_3           : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_base_3      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count1_3_u;

/* define the union ddrc_osc_count2_0_u */
typedef union {
    struct {
        /* x8高byte器件osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_x8h_0       : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_x8h_base_0  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count2_0_u;

/* define the union ddrc_osc_count2_1_u */
typedef union {
    struct {
        /* x8高byte器件osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_x8h_1       : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_x8h_base_1  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count2_1_u;

/* define the union ddrc_osc_count2_2_u */
typedef union {
    struct {
        /* x8高byte器件osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_x8h_2       : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_x8h_base_2  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count2_2_u;

/* define the union ddrc_osc_count2_3_u */
typedef union {
    struct {
        /* x8高byte器件osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_o_count_x8h_3       : 16;      /* [15:0] */
        /* 基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_o_count_x8h_base_3  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count2_3_u;

/* define the union ddrc_osc_count3_0_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_x8h_0       : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_x8h_base_0  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count3_0_u;

/* define the union ddrc_osc_count3_1_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_x8h_1       : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_x8h_base_1  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count3_1_u;

/* define the union ddrc_osc_count3_2_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_x8h_2       : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_x8h_base_2  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count3_2_u;

/* define the union ddrc_osc_count3_3_u */
typedef union {
    struct {
        /* osc的值，dmc会在初始化完成后自动从器件中读取，在update时也会自动更新 */
        unsigned int osc_i_count_x8h_3       : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器改写，即基本寄存器通过ddrc_osc_base_rd读取后，可以通过该寄存器改写。 */
        unsigned int osc_i_count_x8h_base_3  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_count3_3_u;

/* define the union ddrc_osc_base_rd_0_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_base_rd_0   : 16;      /* [15:0] */
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_base_rd_0   : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd_0_u;

/* define the union ddrc_osc_base_rd_1_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_base_rd_1   : 16;      /* [15:0] */
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_base_rd_1   : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd_1_u;

/* define the union ddrc_osc_base_rd_2_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_base_rd_2   : 16;      /* [15:0] */
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_base_rd_2   : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd_2_u;

/* define the union ddrc_osc_base_rd_3_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_base_rd_3   : 16;      /* [15:0] */
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_base_rd_3   : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd_3_u;

/* define the union ddrc_osc_base_rd1_0_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_x8h_base_rd_0 : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_x8h_base_rd_0 : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd1_0_u;

/* define the union ddrc_osc_base_rd1_1_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_x8h_base_rd_1 : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_x8h_base_rd_1 : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd1_1_u;

/* define the union ddrc_osc_base_rd1_2_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_x8h_base_rd_2 : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_x8h_base_rd_2 : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd1_2_u;

/* define the union ddrc_osc_base_rd1_3_u */
typedef union {
    struct {
        /* 基准寄存器的读取寄存器。 */
        unsigned int osc_o_count_x8h_base_rd_3 : 16;      /* [15:0] */
        /* x8高byte器件基准寄存器的读取寄存器。 */
        unsigned int osc_i_count_x8h_base_rd_3 : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_osc_base_rd1_3_u;

/* define the union ddrc_openpage_time_u */
typedef union {
    struct {
        /* openage_time经adpt后的时间。 */
        unsigned int adpt_openpage_time      : 14;      /* [13:0] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} ddrc_openpage_time_u;

/* define the union ddrc_grp_stat_u */
typedef union {
    struct {
        /*
         * 是否处于group状态中。
         * 0：未在group状态
         * 1：处于group状态
         */
        unsigned int in_group                : 1;       /* [0] */
        /*
         * 处于读分组还是写分组。
         * 0：处于读分组
         * 1：处于写分组
         */
        unsigned int in_grp_rw               : 1;       /* [1] */
        /* 当前分组属于哪个rank。 */
        unsigned int in_grp_rank             : 3;       /* [4:2] */
        unsigned int reserved0               : 3;       /* [7:5] */
        /* 在读分组连续执行的命令个数。 */
        unsigned int stat_serial_rcnt        : 7;       /* [14:8] */
        /* 在写分组连续执行的命令个数。 */
        unsigned int stat_serial_wcnt        : 7;       /* [21:15] */
        /* 在rank分组时当前分组连续执行的命令个数。 */
        unsigned int stat_serial_rankcnt     : 7;       /* [28:22] */
        unsigned int reserved1               : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_grp_stat_u;

/* define the union ddrc_his_clk_off_u */
typedef union {
    struct {
        /* 全局时钟关闭控制信号，复位值为1。 */
        unsigned int dfx_glbclk_swi          : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_his_clk_off_u;

/* define the union ddrc_his_gate_clk0_u */
typedef union {
    struct {
        /* sb_fifo模块的门控使能信号 */
        unsigned int sb_fifo_clk_en          : 1;       /* [0] */
        /* rp_fifo模块的门控使能信号 */
        unsigned int rp_fifo_clk_en          : 1;       /* [1] */
        /* phy_lpgate模块的门控使能信号 */
        unsigned int dfi_access_clk_en       : 1;       /* [2] */
        /* global_gt模块的门控使能信号 */
        unsigned int glb_clk_en              : 1;       /* [3] */
        unsigned int reserved0               : 2;       /* [5:4] */
        /* func_lc模块的门控使能信号 */
        unsigned int funlc_clk_en            : 1;       /* [6] */
        /* fun_exec模块的门控使能信号 */
        unsigned int fexec_clk_en            : 1;       /* [7] */
        /* zq模块的门控使能信号 */
        unsigned int zq_clk_en               : 1;       /* [8] */
        /* sfc模块的门控使能信号 */
        unsigned int sfc_clk_en              : 1;       /* [9] */
        /* phyupd模块的门控使能信号 */
        unsigned int phyupd_clk_en           : 1;       /* [10] */
        /* lp模块的门控使能信号 */
        unsigned int lp_clk_en               : 1;       /* [11] */
        /* lvl2模块的门控使能信号 */
        unsigned int lvl2_clk_en             : 1;       /* [12] */
        /* intleav模块的门控使能信号 */
        unsigned int intleav_clk_en          : 1;       /* [13] */
        /* exec1模块的门控使能信号 */
        unsigned int exc_clk_en1             : 1;       /* [14] */
        /* exec0模块的门控使能信号 */
        unsigned int exc_clk_en0             : 1;       /* [15] */
        /* table模块的门控使能信号 */
        unsigned int tb_clk_en               : 1;       /* [16] */
        /* pstque模块的门控使能信号 */
        unsigned int pstque_clk_en           : 1;       /* [17] */
        /* preque模块的门控使能信号 */
        unsigned int pre_clk_en              : 1;       /* [18] */
        /* lc模块的门控使能信号 */
        unsigned int lc_clk_en               : 1;       /* [19] */
        /* ws模块的门控使能信号 */
        unsigned int ws_clk_en               : 1;       /* [20] */
        /* stat模块的门控使能信号 */
        unsigned int stat_clk_en             : 1;       /* [21] */
        /* staflux模块的门控使能信号 */
        unsigned int staflux_clk_en          : 1;       /* [22] */
        /* stadat模块的门控使能信号 */
        unsigned int stadat_clk_en           : 1;       /* [23] */
        /* stacmd模块的门控使能信号 */
        unsigned int stacmd_clk_en           : 1;       /* [24] */
        /* reg模块的门控使能信号 */
        unsigned int reg_clk_en              : 1;       /* [25] */
        /* pcfg模块的门控使能信号 */
        unsigned int pcfg_clk_en             : 1;       /* [26] */
        /* dmcphy模块的门控使能信号 */
        unsigned int dmcphy_clk_en           : 1;       /* [27] */
        unsigned int reserved1               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_his_gate_clk0_u;

/* define the union ddrc_his_gate_clk1_u */
typedef union {
    struct {
        /* slot模块门控使能信号(高32个) */
        unsigned int slt_gt_en_h32           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_gate_clk1_u;

/* define the union ddrc_his_gate_clk2_u */
typedef union {
    struct {
        /* slot模块门控使能信号(低32个) */
        unsigned int slt_gt_en_l32           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_gate_clk2_u;

/* define the union ddrc_his_gate_clk3_u */
typedef union {
    struct {
        /* pd门控使能信号(rank0) */
        unsigned int dmc_pd_gt0              : 1;       /* [0] */
        /* pd门控使能信号(rank1) */
        unsigned int dmc_pd_gt1              : 1;       /* [1] */
        /* pd门控使能信号(rank2) */
        unsigned int dmc_pd_gt2              : 1;       /* [2] */
        /* pd门控使能信号(rank3) */
        unsigned int dmc_pd_gt3              : 1;       /* [3] */
        /* pd门控使能信号(rank4) */
        unsigned int dmc_pd_gt4              : 1;       /* [4] */
        /* pd门控使能信号(rank5) */
        unsigned int dmc_pd_gt5              : 1;       /* [5] */
        /* pd门控使能信号(rank6) */
        unsigned int dmc_pd_gt6              : 1;       /* [6] */
        /* pd门控使能信号(rank7) */
        unsigned int dmc_pd_gt7              : 1;       /* [7] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_his_gate_clk3_u;

/* define the union ddrc_his_quecmd_num0_u */
typedef union {
    struct {
        /* rank0，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank0     : 7;       /* [6:0] */
        /* rank1，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank1     : 7;       /* [13:7] */
        /* rank0，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank0     : 7;       /* [20:14] */
        /* rank1，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank1     : 7;       /* [27:21] */
        /* que为空信号 */
        unsigned int que_empty               : 1;       /* [28] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_his_quecmd_num0_u;

/* define the union ddrc_his_quecmd_num1_u */
typedef union {
    struct {
        /* rank2，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank2     : 7;       /* [6:0] */
        /* rank3，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank3     : 7;       /* [13:7] */
        /* rank2，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank2     : 7;       /* [20:14] */
        /* rank3，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank3     : 7;       /* [27:21] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_his_quecmd_num1_u;

/* define the union ddrc_his_quecmd_num2_u */
typedef union {
    struct {
        /* rank4，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank4     : 7;       /* [6:0] */
        /* rank5，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank5     : 7;       /* [13:7] */
        /* rank4，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank4     : 7;       /* [20:14] */
        /* rank5，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank5     : 7;       /* [27:21] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_his_quecmd_num2_u;

/* define the union ddrc_his_quecmd_num3_u */
typedef union {
    struct {
        /* rank6，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank6     : 7;       /* [6:0] */
        /* rank7，queue中写命令个数。 */
        unsigned int que_wrcmd_num_rank7     : 7;       /* [13:7] */
        /* rank6，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank6     : 7;       /* [20:14] */
        /* rank7，queue中读命令个数。 */
        unsigned int que_rdcmd_num_rank7     : 7;       /* [27:21] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_his_quecmd_num3_u;

/* define the union ddrc_his_ec1_u */
typedef union {
    struct {
        /* ec寄存器1，供将来使用 */
        unsigned int ec_reg1                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ec1_u;

/* define the union ddrc_his_ec0_u */
typedef union {
    struct {
        /* ec寄存器0，供将来使用 */
        unsigned int ec_reg2                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ec0_u;

/* define the union ddrc_his_fsp_state_u */
typedef union {
    struct {
        /*
         * fsp状态信号。                  00：shadow0寄存器；
         * 01：shadow1寄存器；
         * 10：shadow2寄存器；
         * 11：reserved。                    注意，该寄存器不带复位端
         */
        unsigned int pcfg_fsp_op             : 2;       /* [1:0] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_his_fsp_state_u;

/* define the union ddrc_his_bp_state_u */
typedef union {
    struct {
        /* func 反压逻辑rank信号。通过rank_sel选择观测的位置。 */
        unsigned int func_quc_bp_lr          : 8;       /* [7:0] */
        unsigned int reserved                : 12;      /* [19:8] */
        /* hold反压 */
        unsigned int func_sch_hold           : 1;       /* [20] */
        /* 读数据反压信号 */
        unsigned int rp_quc_rfifo_full       : 1;       /* [21] */
        /* 对前一级的反压信号 */
        unsigned int resp_dmc_bp             : 1;       /* [22] */
        /* sref反压信号 */
        unsigned int pr_quc_sref_pending     : 1;       /* [23] */
        /* func反压信号。 */
        unsigned int func_quc_bp             : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_his_bp_state_u;

/* define the union ddrc_his_wrdata_over_u */
typedef union {
    struct {
        /* 写数据收全标志。当此信号递减为0时，则代表写数据收全。 */
        unsigned int all_write_cmd_len       : 11;      /* [10:0] */
        /* 命令resp回全标志。当此信号递减为0时，则代表收到的命令都回复了resp。 */
        unsigned int all_resp_cmd_cnt        : 8;       /* [18:11] */
        /*
         * 1：dmc有接收到指定的地址的命令
         * 0：dmc没有接受到过指定地址的命令
         */
        unsigned int dmc_cmd_addr_find       : 1;       /* [19] */
        /*
         * 找到的配置地址指定的命令类型
         * 0：普通读写命令
         * =tact_opcode：tact命令，参考配置
         * =cim命令的宏：cim命令
         * =其他：错误的opcode
         */
        unsigned int dmc_cmd_addr_find_opcode : 4;       /* [23:20] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_his_wrdata_over_u;

/* define the union ddrc_his_addr_find_h_u */
typedef union {
    struct {
        /* 配置需要寻找的系统地址高位 */
        unsigned int dmc_cmd_find_addr_h     : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_addr_find_h_u;

/* define the union ddrc_his_addr_find_l_u */
typedef union {
    struct {
        /* 配置需要寻找的系统地址低位 */
        unsigned int dmc_cmd_find_addr_l     : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_addr_find_l_u;

/* define the union ddrc_his_cmd_conf3_u */
typedef union {
    struct {
        /* 命令冲突中的id冲突(高32个slot)对应bit为0表示该slot与其他slot存在冲突。 */
        unsigned int idconf_vld_h32          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_cmd_conf3_u;

/* define the union ddrc_his_cmd_conf2_u */
typedef union {
    struct {
        /* 命令冲突中的id冲突(低32个slot)对应bit为0表示该slot与其他slot存在冲突。 */
        unsigned int idconf_vld_l32          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_cmd_conf2_u;

/* define the union ddrc_his_addr_conf1_u */
typedef union {
    struct {
        /* 地址冲突中的地址冲突(高32个slot)对应bit为0表示该slot与其他slot存在冲突。 */
        unsigned int adconf_vld_h32          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_addr_conf1_u;

/* define the union ddrc_his_addr_conf0_u */
typedef union {
    struct {
        /* 地址冲突中的地址冲突(低32个slot)对应bit为0表示该slot与其他slot存在冲突。 */
        unsigned int adconf_vld_l32          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_addr_conf0_u;

#endif /* __DMC_REG_OPE2_C_UNION_DEFINE4_H__ */