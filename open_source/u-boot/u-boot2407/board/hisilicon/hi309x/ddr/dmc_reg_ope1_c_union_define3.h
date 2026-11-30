// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE1_C_UNION_DEFINE3_H__
#define __DMC_REG_OPE1_C_UNION_DEFINE3_H__

/* define the union ddrc_intmsk2_u */
typedef union {
    struct {
        /*
         * 第0组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask0    : 1;       /* [0] */
        /*
         * 第0组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask0    : 1;       /* [1] */
        /*
         * 第1组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask1    : 1;       /* [2] */
        /*
         * 第1组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask1    : 1;       /* [3] */
        /*
         * 第2组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask2    : 1;       /* [4] */
        /*
         * 第2组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask2    : 1;       /* [5] */
        /*
         * 第3组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask3    : 1;       /* [6] */
        /*
         * 第3组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask3    : 1;       /* [7] */
        /*
         * 第4组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask4    : 1;       /* [8] */
        /*
         * 第4组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask4    : 1;       /* [9] */
        /*
         * 第5组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask5    : 1;       /* [10] */
        /*
         * 第5组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask5    : 1;       /* [11] */
        /*
         * 第6组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask6    : 1;       /* [12] */
        /*
         * 第6组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask6    : 1;       /* [13] */
        /*
         * 第7组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask7    : 1;       /* [14] */
        /*
         * 第7组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask7    : 1;       /* [15] */
        /*
         * 第8组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask8    : 1;       /* [16] */
        /*
         * 第8组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask8    : 1;       /* [17] */
        /*
         * 第9组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask9    : 1;       /* [18] */
        /*
         * 第9组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask9    : 1;       /* [19] */
        /*
         * 第10组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask10   : 1;       /* [20] */
        /*
         * 第10组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask10   : 1;       /* [21] */
        /*
         * 第11组ddr mid流量统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_min_int_mask11   : 1;       /* [22] */
        /*
         * 第11组ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stamid_max_int_mask11   : 1;       /* [23] */
        unsigned int matstatram_serr_int_mask : 1;       /* [24] */
        unsigned int matstatram_merr_int_mask : 1;       /* [25] */
        unsigned int bhs_overtime_int_mask   : 1;       /* [26] */
        unsigned int reserved                : 5;       /* [31:27] */
    } bits;

    unsigned int val;
} ddrc_intmsk2_u;

/* define the union ddrc_rint2_u */
typedef union {
    struct {
        /* 第0组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint0        : 1;       /* [0] */
        /* 第0组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint0        : 1;       /* [1] */
        /* 第1组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint1        : 1;       /* [2] */
        /* 第1组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint1        : 1;       /* [3] */
        /* 第2组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint2        : 1;       /* [4] */
        /* 第2组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint2        : 1;       /* [5] */
        /* 第3组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint3        : 1;       /* [6] */
        /* 第4组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint3        : 1;       /* [7] */
        /* 第4组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint4        : 1;       /* [8] */
        /* 第4组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint4        : 1;       /* [9] */
        /* 第5组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint5        : 1;       /* [10] */
        /* 第5组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint5        : 1;       /* [11] */
        /* 第6组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint6        : 1;       /* [12] */
        /* 第6组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint6        : 1;       /* [13] */
        /* 第7组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint7        : 1;       /* [14] */
        /* 第7组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint7        : 1;       /* [15] */
        /* 第8组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint8        : 1;       /* [16] */
        /* 第8组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint8        : 1;       /* [17] */
        /* 第9组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint9        : 1;       /* [18] */
        /* 第9组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint9        : 1;       /* [19] */
        /* 第10组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint10       : 1;       /* [20] */
        /* 第10组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint10       : 1;       /* [21] */
        /* 第11组ddr mid流量统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stamid_min_rint11       : 1;       /* [22] */
        /* 第11组ddr mid流量统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stamid_max_rint11       : 1;       /* [23] */
        unsigned int matstatram_serr_rint    : 1;       /* [24] */
        unsigned int matstatram_merr_rint    : 1;       /* [25] */
        unsigned int bhs_overtime_rint       : 1;       /* [26] */
        unsigned int reserved                : 5;       /* [31:27] */
    } bits;

    unsigned int val;
} ddrc_rint2_u;

/* define the union ddrc_intsts2_u */
typedef union {
    struct {
        /* 第0组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts0      : 1;       /* [0] */
        /* 第0组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts0      : 1;       /* [1] */
        /* 第1组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts1      : 1;       /* [2] */
        /* 第1组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts1      : 1;       /* [3] */
        /* 第2组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts2      : 1;       /* [4] */
        /* 第2组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts2      : 1;       /* [5] */
        /* 第3组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts3      : 1;       /* [6] */
        /* 第3组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts3      : 1;       /* [7] */
        /* 第4组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts4      : 1;       /* [8] */
        /* 第4组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts4      : 1;       /* [9] */
        /* 第5组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts5      : 1;       /* [10] */
        /* 第5组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts5      : 1;       /* [11] */
        /* 第6组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts6      : 1;       /* [12] */
        /* 第6组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts6      : 1;       /* [13] */
        /* 第7组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts7      : 1;       /* [14] */
        /* 第7组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts7      : 1;       /* [15] */
        /* 第8组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts8      : 1;       /* [16] */
        /* 第8组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts8      : 1;       /* [17] */
        /* 第9组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts9      : 1;       /* [18] */
        /* 第9组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts9      : 1;       /* [19] */
        /* 第10组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts10     : 1;       /* [20] */
        /* 第10组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts10     : 1;       /* [21] */
        /* 第11组ddr mid流量统计周期到达或下溢中断。 */
        unsigned int stamid_min_intsts11     : 1;       /* [22] */
        /* 第11组ddr mid流量统计上溢中断。 */
        unsigned int stamid_max_intsts11     : 1;       /* [23] */
        unsigned int matstatram_serr_intsts  : 1;       /* [24] */
        unsigned int matstatram_merr_intsts  : 1;       /* [25] */
        unsigned int bhs_overtime_intsts     : 1;       /* [26] */
        unsigned int reserved                : 5;       /* [31:27] */
    } bits;

    unsigned int val;
} ddrc_intsts2_u;
typedef union {
    struct {
        unsigned int stamid_lat_min_int_mask0 : 1;       /* [0] */
        unsigned int stamid_lat_max_int_mask0 : 1;       /* [1] */
        unsigned int stamid_lat_min_int_mask1 : 1;       /* [2] */
        unsigned int stamid_lat_max_int_mask1 : 1;       /* [3] */
        unsigned int stamid_lat_min_int_mask2 : 1;       /* [4] */
        unsigned int stamid_lat_max_int_mask2 : 1;       /* [5] */
        unsigned int stamid_lat_min_int_mask3 : 1;       /* [6] */
        unsigned int stamid_lat_max_int_mask3 : 1;       /* [7] */
        unsigned int stamid_lat_min_int_mask4 : 1;       /* [8] */
        unsigned int stamid_lat_max_int_mask4 : 1;       /* [9] */
        unsigned int stamid_lat_min_int_mask5 : 1;       /* [10] */
        unsigned int stamid_lat_max_int_mask5 : 1;       /* [11] */
        unsigned int stamid_lat_min_int_mask6 : 1;       /* [12] */
        unsigned int stamid_lat_max_int_mask6 : 1;       /* [13] */
        unsigned int stamid_lat_min_int_mask7 : 1;       /* [14] */
        unsigned int stamid_lat_max_int_mask7 : 1;       /* [15] */
        unsigned int stamid_lat_min_int_mask8 : 1;       /* [16] */
        unsigned int stamid_lat_max_int_mask8 : 1;       /* [17] */
        unsigned int stamid_lat_min_int_mask9 : 1;       /* [18] */
        unsigned int stamid_lat_max_int_mask9 : 1;       /* [19] */
        unsigned int stamid_lat_min_int_mask10 : 1;       /* [20] */
        unsigned int stamid_lat_max_int_mask10 : 1;       /* [21] */
        unsigned int stamid_lat_min_int_mask11 : 1;       /* [22] */
        unsigned int stamid_lat_max_int_mask11 : 1;       /* [23] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_intmsk3_u;
typedef union {
    struct {
        unsigned int stamid_lat_min_rint0    : 1;       /* [0] */
        unsigned int stamid_lat_max_rint0    : 1;       /* [1] */
        unsigned int stamid_lat_min_rint1    : 1;       /* [2] */
        unsigned int stamid_lat_max_rint1    : 1;       /* [3] */
        unsigned int stamid_lat_min_rint2    : 1;       /* [4] */
        unsigned int stamid_lat_max_rint2    : 1;       /* [5] */
        unsigned int stamid_lat_min_rint3    : 1;       /* [6] */
        unsigned int stamid_lat_max_rint3    : 1;       /* [7] */
        unsigned int stamid_lat_min_rint4    : 1;       /* [8] */
        unsigned int stamid_lat_max_rint4    : 1;       /* [9] */
        unsigned int stamid_lat_min_rint5    : 1;       /* [10] */
        unsigned int stamid_lat_max_rint5    : 1;       /* [11] */
        unsigned int stamid_lat_min_rint6    : 1;       /* [12] */
        unsigned int stamid_lat_max_rint6    : 1;       /* [13] */
        unsigned int stamid_lat_min_rint7    : 1;       /* [14] */
        unsigned int stamid_lat_max_rint7    : 1;       /* [15] */
        unsigned int stamid_lat_min_rint8    : 1;       /* [16] */
        unsigned int stamid_lat_max_rint8    : 1;       /* [17] */
        unsigned int stamid_lat_min_rint9    : 1;       /* [18] */
        unsigned int stamid_lat_max_rint9    : 1;       /* [19] */
        unsigned int stamid_lat_min_rint10   : 1;       /* [20] */
        unsigned int stamid_lat_max_rint10   : 1;       /* [21] */
        unsigned int stamid_lat_min_rint11   : 1;       /* [22] */
        unsigned int stamid_lat_max_rint11   : 1;       /* [23] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_rint3_u;
/* define the union ddrc_perf_intr_u */
typedef union {
    struct {
        unsigned int stamid_lat_min_intsts0  : 1;       /* [0] */
        unsigned int stamid_lat_max_intsts0  : 1;       /* [1] */
        unsigned int stamid_lat_min_intsts1  : 1;       /* [2] */
        unsigned int stamid_lat_max_intsts1  : 1;       /* [3] */
        unsigned int stamid_lat_min_intsts2  : 1;       /* [4] */
        unsigned int stamid_lat_max_intsts2  : 1;       /* [5] */
        unsigned int stamid_lat_min_intsts3  : 1;       /* [6] */
        unsigned int stamid_lat_max_intsts3  : 1;       /* [7] */
        unsigned int stamid_lat_min_intsts4  : 1;       /* [8] */
        unsigned int stamid_lat_max_intsts4  : 1;       /* [9] */
        unsigned int stamid_lat_min_intsts5  : 1;       /* [10] */
        unsigned int stamid_lat_max_intsts5  : 1;       /* [11] */
        unsigned int stamid_lat_min_intsts6  : 1;       /* [12] */
        unsigned int stamid_lat_max_intsts6  : 1;       /* [13] */
        unsigned int stamid_lat_min_intsts7  : 1;       /* [14] */
        unsigned int stamid_lat_max_intsts7  : 1;       /* [15] */
        unsigned int stamid_lat_min_intsts8  : 1;       /* [16] */
        unsigned int stamid_lat_max_intsts8  : 1;       /* [17] */
        unsigned int stamid_lat_min_intsts9  : 1;       /* [18] */
        unsigned int stamid_lat_max_intsts9  : 1;       /* [19] */
        unsigned int stamid_lat_min_intsts10 : 1;       /* [20] */
        unsigned int stamid_lat_max_intsts10 : 1;       /* [21] */
        unsigned int stamid_lat_min_intsts11 : 1;       /* [22] */
        unsigned int stamid_lat_max_intsts11 : 1;       /* [23] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;
    unsigned int val;
} ddrc_intsts3_u;
typedef union {
    struct {
        /* ddr的8个性能事件计数器对应的中断，每个计数器的具体含义灵活可配。 */
        unsigned int perf_intr               : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_perf_intr_u;

/* define the union ddrc_perf_intm_u */
typedef union {
    struct {
        /* 性能统计事件溢出中断屏蔽寄存器。具体事件含义请参考ddrc_perf_rint寄存器。 */
        unsigned int perf_intm               : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_perf_intm_u;

/* define the union ddrc_perf_ints_u */
typedef union {
    struct {
        /* 性能统计事件溢出中断状态寄存器。具体事件含义请参考ddrc_perf_rint寄存器。 */
        unsigned int perf_ints               : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_perf_ints_u;

/* define the union ddrc_perf_intc_u */
typedef union {
    struct {
        /* 性能统计事件溢出中断清除寄存器。具体事件含义请参考ddrc_perf_rint寄存器。 */
        unsigned int perf_intc               : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_perf_intc_u;

/* define the union ddrc_rh_int_address0_u */
typedef union {
    struct {
        /*
         * 1表示当前rank存在act计数超过配置的raa_alarm_num。
         * 每一个bit对应一个rank。
         */
        unsigned int rfm_alarm               : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_rh_int_address0_u;

/* define the union ddrc_cfg_dq_par_u */
typedef union {
    struct {
        unsigned int wdq_par_en              : 1;       /* [0] */
        unsigned int rdq_par_en              : 1;       /* [1] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /* dq parity延时参数配置。 */
        unsigned int tdqpl                   : 2;       /* [5:4] */
        unsigned int reserved1               : 26;      /* [31:6] */
    } bits;

    unsigned int val;
} ddrc_cfg_dq_par_u;

/* define the union ddrc_cfg_wdq_par_errinj_u */
typedef union {
    struct {
        unsigned int reserved0               : 8;       /* [7:0] */
        /*
         * 注入错误次数
         * 0：1次错误
         * 1：2次错误
         * 2：3次错误
         * ...
         * n：n+1次错误
         * ...
         * 31：32次错误
         */
        unsigned int wdq_par_inject_num      : 5;       /* [12:8] */
        unsigned int reserved1               : 3;       /* [15:13] */
        /*
         * 对使能注错的dword寻找注错的位置。
         * 0-31：对32bit写数据选择某bit注错
         * 32-35：对一个dword对应的写掩码选择某bit注错
         * 36-39：对一个dword对应的写dbi选择某bit注错
         * 41：对一个dword对应的写parity注错。
         */
        unsigned int wdq_par_errinj_pos      : 6;       /* [21:16] */
        unsigned int reserved2               : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_wdq_par_errinj_u;

/* define the union ddrc_cfg_rdq_par_errinj_u */
typedef union {
    struct {
        unsigned int reserved0               : 8;       /* [7:0] */
        /*
         * 注入错误次数
         * 0：1次错误
         * 1：2次错误
         * 2：3次错误
         * ...
         * n：n+1次错误
         * ...
         * 31：32次错误
         */
        unsigned int rdq_par_inject_num      : 5;       /* [12:8] */
        unsigned int reserved1               : 3;       /* [15:13] */
        /* 读方向数据注错不支持对某个特定bit注错，该配置无效。 */
        unsigned int rdq_par_errinj_pos      : 6;       /* [21:16] */
        unsigned int reserved2               : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_rdq_par_errinj_u;

/* define the union ddrc_his_derr_u */
typedef union {
    struct {
        /*
         * 当器件发现dq par 错误时，反馈器件的derr信息，指示出那个dword出现parity错误。
         * wdq_derr[1:0]中任意有1bit为1表明dword0出错；
         * wdq_derr[3:2]中任意有1bit为1表明dword1出错；
         * wdq_derr[5:4]中任意有1bit为1表明dword2出错；
         * wdq_derr[7:6]中任意有1bit为1表明dword3出错；
         * 高8bit无意义，置0.
         * 高bit为了匹配tdm中两个pc的结构，满足phy中的测试，实际不需要使用。
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。
         */
        unsigned int wdq_derr                : 16;      /* [15:0] */
        /*
         * 当读数据校验时，发现parity校验错误时，指示出那个dword出现parity错误。
         * rdq_derr[0]对应读数据的[31:0]中有错误；
         * rdq_derr[1]对应读数据的[63:32]中有错误；
         * …..
         * rdq_derr[7]对应读数据的[255:224]中有错误；
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。
         */
        unsigned int rdq_derr                : 8;       /* [23:16] */
        unsigned int reserved0               : 2;       /* [25:24] */
        /*
         * 写数据parity校验错误信息第一次和最后一次结果读取控制信号
         * 1：读取最后一次写数据parity校验错误信息；
         * 0：读取第一次写数据parity校验错误信息。
         */
        unsigned int wdq_derr_buf_sel        : 1;       /* [26] */
        /*
         * 读数据parity校验错误信息第一次和最后一次结果读取控制信号
         * 1：读取最后一次读数据parity校验错误信息；
         * 0：读取第一次读数据parity校验错误信息。
         */
        unsigned int rdq_derr_buf_sel        : 1;       /* [27] */
        unsigned int reserved1               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_his_derr_u;

/* define the union ddrc_ctrl_sfc_u */
typedef union {
    struct {
        /*
         * 控制器配置命令执行请求。
         * 1：请求执行命令；
         * 0：不执行命令或者当命令执行完成后，自动将该参数清零。这时再次写一后操作将生效
         */
        unsigned int cmd_req                 : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_ctrl_sfc_u;

/* define the union ddrc_cfg_sfc_u */
typedef union {
    struct {
        unsigned int reserved0               : 8;       /* [7:0] */
        /*
         * 无限循环配置位。
         * 1：sfc cmd queue中的命令会被重复执行。
         * 0：sfc cmd queue中的命令只会执行一次。
         * 注意：开始infinite_loop的流程只需要把infinite_loop置1，然后再将cmd_req置1。
         *      停止infinite_loop的流程应该是先将infinite_loop清0，然后查询cmd_req变为0.
         */
        unsigned int infinite_loop           : 1;       /* [8] */
        /*
         * sfc queue清除控制。
         * 1：将sfc cmd queue中的写指针清零；
         * 0：写指针根据写入的命令自动递增。
         */
        unsigned int sfc_que_clr             : 1;       /* [9] */
        unsigned int reserved1               : 2;       /* [11:10] */
        /*
         * 在rdmrs或者rd操作时，用来控制需要返回的数据拍数。
         * 0：表示dmc位宽的第0拍数据；
         * 1：表示dmc位宽的第1拍数据；
         * 2~15：以此类推。
         */
        unsigned int cmd_mrs                 : 4;       /* [15:12] */
        /*
         * sfc发送命令时是否会反压all rnk开关信号。
         * 配为1时会反压all rank。
         */
        unsigned int sfc_all_rnk_bp          : 1;       /* [16] */
        unsigned int reserved2               : 2;       /* [18:17] */
        /* sfc状态机回到idle态控制信号。 */
        unsigned int sfc_state_idle          : 1;       /* [19] */
        unsigned int reserved3               : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_u;

/* define the union ddrc_cfg_sfc_addr0_u */
typedef union {
    struct {
        /* sfc模块cmd que的入口寄存器0。该寄器存器是sfc cmd que的入口，只要写该地址写入命令，内部写指针会自动递增。
         * 如果有多个命令，则往该寄存器多次写入。命令的格式请见详细设计。 */
        unsigned int sfc_cmd_que0            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_addr0_u;

/* define the union ddrc_cfg_sfc_addr1_u */
typedef union {
    struct {
        /* sfc模块cmd que的入口寄存器1。该寄器存器是sfc cmd que的入口，只要写该地址写入命令，内部写指针会自动递增。
         * 如果有多个命令，则往该寄存器多次写入。命令的格式请见详细设计。 */
        unsigned int sfc_cmd_que1            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_addr1_u;

/* define the union ddrc_cfg_sfc_addr2_u */
typedef union {
    struct {
        /* sfc扩展命令列地址设置。（连读连写和rank切换测试时配置的初始地址） */
        unsigned int sfc_col                 : 11;      /* [10:0] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_addr2_u;

/* define the union ddrc_cfg_sfc_addr3_u */
typedef union {
    struct {
        /* sfc扩展命令行地址设置。（ddr5的read training pattern测试使用） */
        unsigned int sfc_row                 : 21;      /* [20:0] */
        /*
         * 执行命令的ddr rank。
         * 0：不执行配置命令；
         * 1：执行配置命令。
         * 注意：每比特对应一个rank的控制。例如，cmd_rank[0]控制ddr rank0
         * 注意：对于非读写命令，可以多个rank一起发送，但不能同时将所有rank都配置为0，且只能配未disable的rank
         * 对于ddr4来说，由于需要根据sfc_rank选择bank group的，所以如果每个rank的bank group不一样，
         * 则不能同时对多个rank发送写模式寄存器或写数据。而只能对一个rank操作。
         */
        unsigned int sfc_rank                : 8;       /* [27:20] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_addr3_u;

/* define the union ddrc_cfg_sfc_wdata_u */
typedef union {
    struct {
        /* 该寄存器为sfc的写数据。其中一个ddr burst的数据都通过该寄存器写入，每写入32bit数据，sfc_wdata_ptr会自动加1。
         * 另外注意，其中ecc数据统一放在正常数据之后。 */
        unsigned int wdata                   : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_wdata_u;

/* define the union ddrc_cfg_sfc_wctrl_u */
typedef union {
    struct {
        /*
         * sfc写入指针控制寄存器。在全部写入后，需要通过写该寄存器来将指针归位。
         * （注：ddr4模式下为bl8，最大数据量为64bitdata*8+8bitecc*8=576bit，指针最大为0d18；
         * ddr5模式下为bl16和bl32，最大数据量为32bitdata*32+8bitecc*32=1280bit，指针最大为0d40）
         * （注2：当每写一次ddrc_cfg_sfc_wdata时，该寄存器不再会自动加1，现在由内部信号wdata_ptr来指示加1.）
         */
        unsigned int sfc_wdata_ptr           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_wctrl_u;

/* define the union ddrc_cfg_sfc_mask0_u */
typedef union {
    struct {
        /*
         * 针对写命令每个byte数据所对应的mask配置。
         * 注意：某bit配1表示需要mask掉对应byte的写数据。
         * 该寄存器对应每拍dmc数据的每个byte。比如128bit的dmc，该寄存器为16bit。如256bit的dmc，则为32bit.
         */
        unsigned int sfc_mask0               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_mask0_u;

/* define the union ddrc_cfg_sfc_mask1_u */
typedef union {
    struct {
        /*
         * 当一个burst为64byte时，该寄存器用于指示后32个byte是否需要mask.
         * 注意：某bit配1表示需要mask掉对应byte的写数据。
         */
        unsigned int sfc_mask1               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_mask1_u;

/* define the union ddrc_cfg_sfc_wdata_ecc_u */
typedef union {
    struct {
        /* 该寄存器为sfc的写数据ecc。其中一个ddr burst的数据对应的ecc都通过该寄存器写入，
         * 每写入32bit的ecc数据，sfc_wdata_ptr会自动加1。 */
        unsigned int wdata_ecc               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_wdata_ecc_u;

/* define the union ddrc_cfg_sfc_wecc_ctrl_u */
typedef union {
    struct {
        /*
         * sfc wdata_ecc写入指针控制寄存器。在全部写入后，需要通过写该寄存器来将指针归位。
         * （注：当每写一次ddrc_cfg_sfc_wdata_ecc时，该寄存器不再会自动加1，现在由内部信号wdata_ptr来指示加1.）
         */
        unsigned int sfc_wdata_ecc_ptr       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_wecc_ctrl_u;

/* define the union ddrc_his_sfc_rdata_ecc_u */
typedef union {
    struct {
        /*
         * ddr的一个burst数据对应的ecc都从该寄存器读取，每读一次，sfc_ecc_rptr会自动加1。
         * （注意：在ddr4单通道模式下，由于实际data:ecc为64：8，而处理统一按照64:16处理，所以ecc位每16bit的高8bit为无效数据。
        * 该场景下实际有效的ecc位为[7:0]、[23:16])
         */
        unsigned int rdata_ecc               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sfc_rdata_ecc_u;

/* define the union ddrc_cfg_sfc_recc_ctrl_u */
typedef union {
    struct {
        /*
         * 该寄存器为sfc读数据ecc的指针寄存器。数据读取完毕，需要通过写入来将指针复位为0.该指针的位宽由实际配置决定。
         * （注：ddr4模式下为bl8，最大数据量为8bitecc*8=64bit，指针最大为0d2；
         * ddr5模式下为bl16和bl32，最大数据量为8bitecc*32=256bit，指针最大为0d8）
         * （注2：当每读一次ddrc_cfg_sfc_rdata_ecc时，该寄存器不再会自动加1，现在由内部信号rdata_ecc_ptr来指示加1.）
         */
        unsigned int sfc_rdata_ecc_ptr       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_recc_ctrl_u;

/* define the union ddrc_his_sfc_rdata_u */
typedef union {
    struct {
        /* ddr的一个burst数据都从该寄存器读取，每读一次，sfc_rptr会自动加1。其中rdata[7:0]为读模式寄存器的值。 */
        unsigned int rdata                   : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sfc_rdata_u;

/* define the union ddrc_cfg_sfc_rctrl_u */
typedef union {
    struct {
        /*
         * 该寄存器为sfc读数据的指针寄存器。数据读取完毕，需要通过写入来将指针复位为0.该指针的位宽由实际配置决定。
         * （注：ddr4模式下为bl8，最大数据量为64bitdata*8=512bit，指针最大为0d16；
         * ddr5模式下为bl16和bl32，最大数据量为32bitdata*32=1024bit，指针最大为0d32）
         * （注2：当每读一次ddrc_cfg_sfc_rdata时，该寄存器不再会自动加1，现在由内部信号rdata_ptr来指示加1.）
         */
        unsigned int sfc_rdata_ptr           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_rctrl_u;

/* define the union ddrc_his_sfc_rdata_dbi_u */
typedef union {
    struct {
        /*
         * sfc读数据每个byte对应的dbi信号。对应ddrc_his_sfc_rdata的dbi信息。每次读取一个读数据，
         * sfc_rdata_dbi低4bit为其对应对出的32bit读数据对应的dbi数据，高28bit为零。
         * 注意，该寄存器读取随着ddrc_his_sfc_rdata读出，也是根据sfc_rptr读取数据。
         *      但需要先读取ddrc_his_sfc_rdata_dbi寄存器数据再读取ddrc_his_sfc_rdata寄存器
         */
        unsigned int rdata_dbi               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sfc_rdata_dbi_u;

/* define the union ddrc_his_sfc_rdata_ecc_dbi_u */
typedef union {
    struct {
        /*
         * sfc读数据ecc码每个byte对应的dbi信号。对应ddrc_his_sfc_rdata_ecc的dbi信息。每次读取一个rdata_ecc，
         * sfc_rdata_ecc_dbi低4bit为其对应对出的32bit读数据对应的dbi数据，高28bit为零。
         * 注：在ddr4单通道模式下，由于实际data+ecc为64+8，ecc位中有一半为无效数据。
         *     则ecc_dbi域的实际4bit ecc_dbi中，只有bit[0]和bit[2]位为有效值，分别对应rdata_ecc中的[7:0]和[23:16]。
         * 注意，该寄存器读取随着ddrc_his_sfc_rdata_ecc读出，也是根据sfc_ecc_rptr读取数据。
         *      但需要先读取ddrc_his_sfc_rdata_ecc_dbi寄存器数据再读取ddrc_his_sfc_rdata_ecc寄存器
         */
        unsigned int rdata_ecc_dbi           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sfc_rdata_ecc_dbi_u;

/* define the union ddrc_his_sfc_cmd0_u */
typedef union {
    struct {
        /* sfc queue0的读取寄存器。每读取一个数，其指针会自动加一。也可以通过向sfc_que_rptr中写入来改写其读取指针。 */
        unsigned int sfc_cmd_out0            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sfc_cmd0_u;

/* define the union ddrc_his_sfc_cmd1_u */
typedef union {
    struct {
        /* sfc queue1的读取寄存器。每读取一个数，其指针会自动加一。也可以通过向sfc_que_rptr中写入来改写其读取指针。 */
        unsigned int sfc_cmd_out1            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sfc_cmd1_u;

/* define the union ddrc_cfg_sfc_loop_ctrl_u */
typedef union {
    struct {
        /*
         * sfc命令序列执行循环次数设置。设置为n时，序列将循环n+1次。
         * 注意：凡是使用码型发生器作为pattern，构造连续写读序列比较数据时， sfc_lp_num非0时，sfc_ber_rd_rtp必须为0；
         * （否则会因sfc_init_seed加载次数不一致，导致误报比对出错）
         */
        unsigned int sfc_lp_num              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_loop_ctrl_u;

/* define the union ddrc_cfg_sfc_tim_u */
typedef union {
    struct {
        /* sfc的备选时序参数。比如最后一个命令发完后，不确定dmc主通路会发送什么命令，就可以通过加载该参数，按所有最大的可能计算。 */
        unsigned int wait_tlast              : 8;       /* [7:0] */
        /* sfc的备选时间参数。可能存在一些未考虑到的时间参数，可能通过加载该时间参数。该时间参数为n*256，即最小粒度为256个周期。
         * 用于txsr_dsm时，计数单位是n*256*16，且需要配置比协议要求最小值+1。 */
        unsigned int wait_reserv             : 8;       /* [15:8] */
        /* sfc的备选时间参数。可能存在一些未考虑到的时间参数，可能通过加载该时间参数。 */
        unsigned int wait_reserv1            : 12;      /* [27:16] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_tim_u;

#endif /* __DMC_REG_OPE1_C_UNION_DEFINE3_H__ */