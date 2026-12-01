// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __IECC_REG_C_UNION_DEFINE2_H__
#define __IECC_REG_C_UNION_DEFINE2_H__

/* define the union iecc_dfx_st36_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org6      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st36_u;

/* define the union iecc_dfx_st37_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org7      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st37_u;

/* define the union iecc_dfx_st38_u */
typedef union {
    struct {
        unsigned int serr_psb_last_org       : 6;       /* [5:0] */
        unsigned int serr_chkin_last         : 10;      /* [15:6] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_st38_u;

/* define the union iecc_dfx_st39_u */
typedef union {
    struct {
        unsigned int serr_dat_last0          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st39_u;

/* define the union iecc_dfx_st40_u */
typedef union {
    struct {
        unsigned int serr_dat_last1          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st40_u;

/* define the union iecc_dfx_st41_u */
typedef union {
    struct {
        unsigned int serr_dat_last2          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st41_u;

/* define the union iecc_dfx_st42_u */
typedef union {
    struct {
        unsigned int serr_dat_last3          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st42_u;

/* define the union iecc_dfx_st43_u */
typedef union {
    struct {
        unsigned int serr_dat_last4          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st43_u;

/* define the union iecc_dfx_st44_u */
typedef union {
    struct {
        unsigned int serr_dat_last5          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st44_u;

/* define the union iecc_dfx_st45_u */
typedef union {
    struct {
        unsigned int serr_dat_last6          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st45_u;

/* define the union iecc_dfx_st46_u */
typedef union {
    struct {
        unsigned int serr_dat_last7          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st46_u;

/* define the union iecc_dfx_st47_u */
typedef union {
    struct {
        unsigned int serr_psb_last           : 6;       /* [5:0] */
        unsigned int serr_id_last            : 13;      /* [18:6] */
        /* iecc最近一次单比特错误的校验后的校验码 */
        unsigned int serr_chkout_last        : 10;      /* [28:19] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st47_u;

/* define the union iecc_dfx_st57_u */
typedef union {
    struct {
        unsigned int derr_dat_fst0           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st57_u;

/* define the union iecc_dfx_st58_u */
typedef union {
    struct {
        unsigned int derr_dat_fst1           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st58_u;

/* define the union iecc_dfx_st59_u */
typedef union {
    struct {
        unsigned int derr_dat_fst2           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st59_u;

/* define the union iecc_dfx_st60_u */
typedef union {
    struct {
        unsigned int derr_dat_fst3           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st60_u;

/* define the union iecc_dfx_st61_u */
typedef union {
    struct {
        unsigned int derr_dat_fst4           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st61_u;

/* define the union iecc_dfx_st62_u */
typedef union {
    struct {
        unsigned int derr_dat_fst5           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st62_u;

/* define the union iecc_dfx_st63_u */
typedef union {
    struct {
        unsigned int derr_dat_fst6           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st63_u;

/* define the union iecc_dfx_st64_u */
typedef union {
    struct {
        unsigned int derr_dat_fst7           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st64_u;

/* define the union iecc_dfx_st65_u */
typedef union {
    struct {
        unsigned int derr_psb_fst            : 6;       /* [5:0] */
        unsigned int derr_id_fst             : 13;      /* [18:6] */
        /* iecc第一次多比特错误的校验后的校验码 */
        unsigned int derr_chkout_fst         : 10;      /* [28:19] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st65_u;

/* define the union iecc_dfx_st75_u */
typedef union {
    struct {
        unsigned int derr_dat_last0          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st75_u;

/* define the union iecc_dfx_st76_u */
typedef union {
    struct {
        unsigned int derr_dat_last1          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st76_u;

/* define the union iecc_dfx_st77_u */
typedef union {
    struct {
        unsigned int derr_dat_last2          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st77_u;

/* define the union iecc_dfx_st78_u */
typedef union {
    struct {
        unsigned int derr_dat_last3          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st78_u;

/* define the union iecc_dfx_st79_u */
typedef union {
    struct {
        unsigned int derr_dat_last4          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st79_u;

/* define the union iecc_dfx_st80_u */
typedef union {
    struct {
        unsigned int derr_dat_last5          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st80_u;

/* define the union iecc_dfx_st81_u */
typedef union {
    struct {
        unsigned int derr_dat_last6          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st81_u;

/* define the union iecc_dfx_st82_u */
typedef union {
    struct {
        unsigned int derr_dat_last7          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st82_u;

/* define the union iecc_dfx_st83_u */
typedef union {
    struct {
        unsigned int derr_psb_last           : 6;       /* [5:0] */
        unsigned int derr_id_last            : 13;      /* [18:6] */
        /* iecc最近一次多比特错误的校验后的校验码 */
        unsigned int derr_chkout_last        : 10;      /* [28:19] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st83_u;

/* define the union iecc_int_clr_u */
typedef union {
    struct {
        /*
         * 原始中断地址为0x10的清除有效信号
         * 注意：此寄存器非功能寄存器，仅仅为清除原始中断和中断状态所使用。
         */
        unsigned int int_clr_h10             : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} iecc_int_clr_u;

/* define the union iecc_olm_reserved_low_row_u */
typedef union {
    struct {
        /* olm reserved area row下边界 */
        unsigned int olm_low_row             : 18;      /* [17:0] */
        unsigned int reserved                : 14;      /* [31:18] */
    } bits;

    unsigned int val;
} iecc_olm_reserved_low_row_u;

/* define the union iecc_olm_reserved_high_row_u */
typedef union {
    struct {
        /* olm reserved area row上边界 */
        unsigned int olm_high_row            : 18;      /* [17:0] */
        unsigned int reserved                : 14;      /* [31:18] */
    } bits;

    unsigned int val;
} iecc_olm_reserved_high_row_u;

/* define the union iecc_dfx_fifo_ctrl_u */
typedef union {
    struct {
        /* 16个不可纠正数据fifo的dfx fifo的读使能，脉冲信号 */
        unsigned int dfx_fifo_rd_en          : 1;       /* [0] */
        /*
         * err_buf_sel=0,iecc_dfx_st75、iecc_dfx_st76、iecc_dfx_st77、
         iecc_dfx_st78、iecc_dfx_st79、iecc_dfx_st80、iecc_dfx_st81、
         iecc_dfx_st82、iecc_dfx_st83寄存器的信息是最新的不可纠正错误
         * err_buf_sel=1,iecc_dfx_st75、iecc_dfx_st76、iecc_dfx_st77、
         iecc_dfx_st78、iecc_dfx_st79、iecc_dfx_st80、iecc_dfx_st81、
         iecc_dfx_st82、iecc_dfx_st83寄存器的信息是dfx fifo的不可纠正信息
         */
        unsigned int err_buf_sel             : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} iecc_dfx_fifo_ctrl_u;

/* define the union iecc_dfx_fifo_st_u */
typedef union {
    struct {
        /* dfx fifo满溢出 */
        unsigned int dfx_fifo_overflow       : 1;       /* [0] */
        /* dfx fifo空 */
        unsigned int dfx_fifo_empty          : 1;       /* [1] */
        /* dfx fifo满 */
        unsigned int dfx_fifo_full           : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} iecc_dfx_fifo_st_u;

/* define the union iecc_pdu_buf_thrd_u */
typedef union {
    struct {
        /*
         * 触发发送ecc写的阈值：写命令命中同一个pdu到达阈值pdu_buf_thrd后发送ecc写命令：
         * 1：表示是只要pdu 1个ecc被写过就出发ecc写
         * 2：表示是只要pdu 2个ecc被写过就出发ecc写
         * ………
         * 30：表示是只要pdu 30个ecc被写过就出发ecc写
         * :注意并非所有值都可以配置，最大配置等于一个row的最后一个pdu具有最多有多少ecc
         */
        unsigned int pdu_buf_thrd            : 5;       /* [4:0] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} iecc_pdu_buf_thrd_u;

/* define the union iecc_dfx_ha_err_cnt0_u */
typedef union {
    struct {
        /* iecc ha多bit错误统计个数。 */
        unsigned int ha_derr_cnt             : 16;      /* [15:0] */
        /* iecc ha单bit错误统计个数。 */
        unsigned int ha_serr_cnt             : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_ha_err_cnt0_u;

/* define the union iecc_dfx_ptr_err_cnt1_u */
typedef union {
    struct {
        /* iecc 巡检多bit错误统计个数。 */
        unsigned int ptr_derr_cnt            : 16;      /* [15:0] */
        /* iecc 巡检单bit错误统计个数。 */
        unsigned int ptr_serr_cnt            : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_ptr_err_cnt1_u;

/* define the union iecc_dfx_rmw_err_cnt2_u */
typedef union {
    struct {
        /* rmw读改写过程中读数据多bit错误统计个数。 */
        unsigned int rmw_derr_cnt            : 16;      /* [15:0] */
        /* rmw读改写过程中读数据单bit错误统计个数。 */
        unsigned int rmw_serr_cnt            : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_rmw_err_cnt2_u;

/* define the union iecc_dfx_olm_err_cnt0_u */
typedef union {
    struct {
        /* online mbist的读数据多bit错误统计个数。 */
        unsigned int olm_derr_cnt            : 16;      /* [15:0] */
        /* online mbist的读数据单bit错误统计个数。 */
        unsigned int olm_serr_cnt            : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_olm_err_cnt0_u;

/* define the union iecc_dfx_ds_err_cnt2_u */
typedef union {
    struct {
        /* ds过程中读数据多bit错误统计个数。 */
        unsigned int ds_derr_cnt             : 16;      /* [15:0] */
        /* ds过程中读数据单bit错误统计个数。 */
        unsigned int ds_serr_cnt             : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_ds_err_cnt2_u;

#endif /* __IECC_REG_C_UNION_DEFINE2_H__ */