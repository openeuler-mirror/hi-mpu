// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DMC_REG_OPE1_C_UNION_DEFINE_H__
#define __DMC_REG_OPE1_C_UNION_DEFINE_H__

#include "dmc_reg_ope1_c_union_define2.h"
#include "dmc_reg_ope1_c_union_define4.h"


/*
 * define register union
 */
/* define the union ddrc_cfg_remap_mode_u */
typedef union {
    struct {
        /*
         * timing_sel是0x34c~0x468寄存器和影子寄存器的映射关系
         * 3'b100:映射到第三套影子寄存器
         * 3'b010:映射到第二套影子寄存器
         * 3'b001:映射到第一套影子寄存器
         * 其它:不存在的映射关系，写无效，读返回全0
         * 确定映射关系后，才能开始读写对应的影子寄存器实体
         */
        unsigned int timing_sel              : 3;       /* [2:0] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_cfg_remap_mode_u;

/* define the union ddrc_cfg_ddrvmode_u */
typedef union {
    struct {
        /*
         * 控制器的频率比模式。
         * 00：1:1模式；
         * 01：1:2模式；
         * 10：1:4模式；
         * 11：reserved.
         */
        unsigned int clk_ratio               : 2;       /* [1:0] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * [lpddrx/ddr5/ddr4支持]
         * lpddr4模式下，写操作bl32/bl16 otf使能。
         * 0：禁止；
         * 1：使能。
         * 只有在配置lpddr4为bl32，且lpddr4_bl32标记有效，并且brst_len,brst_len2的配置正确的前提下，rd_otf_en才允许配置为1。
         * 其他模式下，必须配置为0。
         * 注意：该bit在运行过程中不能动态改变，如果是由于dfs时，由于brst_len/brst_len2改变后而需要相应调整，
         *      则需要先配置该位为合适的值，然后再配置brst_len/brst_len2.
         */
        unsigned int wr_otf_en               : 1;       /* [4] */
        /*
         * [lpddrx/ddr5支持]
         * lpddr4模式下，读操作bl32/bl16 otf使能。
         * 0：禁止；
         * 1：使能。
         * 只有在配置lpddr4为bl32，且lpddr4_bl32标记有效，并且brst_len,brst_len2的配置正确的前提下，rd_otf_en才允许配置为1。
         * 其他模式下，必须配置为0。
         * 注意：该bit在运行过程中不能动态改变，如果是由于dfs时，由于brst_len/brst_len2改变后而需要相应调整，
         *      则需要先配置该位为合适的值，然后再配置brst_len/brst_len2.
         */
        unsigned int rd_otf_en               : 1;       /* [5] */
        /*
         * 读方向dbi使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int rd_dbi_en               : 1;       /* [6] */
        /*
         * 写方向dbi使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int wr_dbi_en               : 1;       /* [7] */
        /*
         * 自动刷新rank间交织模式
         * 1：表示同一时刻只能一个rank发送refresh；
         * 0：表示rank间refresh可以独立发送
         */
        unsigned int aref_ch_mode            : 1;       /* [8] */
        /*
         * [lpddr5/ddr4/ddr5支持]
         * bg mode配置，bg_mode是指dram按照bank group的存储矩阵，对于ddr4/ddr5都是bg mode，对于lpddr5支持两种模式。
         * 0：表示16bank;
         * 1：表示bg mode.
         */
        unsigned int bg_mode                 : 1;       /* [9] */
        /*
         * 【仅lpddr5使用】
         * 仲裁相位选择：
         * 0：命令仲裁在tick的0相位
         * 1：命令仲裁在tick的1相位
         */
        unsigned int lp5_ofreq_phase         : 1;       /* [10] */
        /*
         * 【仅lpddr5使用】
         * 是否使能超频模式，即dmc频率高于ddr ck频率。
         */
        unsigned int lp5_ofreq_en            : 1;       /* [11] */
        /*
         * ddr burst length配置。
         * 000：bl4；
         * 001：bl8；
         * 010：bl16；
         * 011：bl32；                       111：bl2；
         * 注意，对于lp4和lp5,仅支持bl16或bl32.hihbm仅支持bl4.
         */
        unsigned int brstlen                 : 3;       /* [14:12] */
        unsigned int reserved1               : 1;       /* [15] */
        /* lp4时表示max(7.5ns,8ck)，lp5时表示max(7.5ns,4tck)。 */
        unsigned int t7p5ns_8ck              : 6;       /* [21:16] */
        unsigned int reserved2               : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_ddrvmode_u;

/* define the union ddrc_cfg_timing0_u */
typedef union {
    struct {
        /*
         * 同bank的激活命令到到关闭命令（act to pre）的等待周期。
         * 0x00～0x01：1个时钟周期；
         * 0x02～0x0f：n个时钟周期。
         */
        unsigned int tras                    : 9;       /* [8:0] */
        unsigned int reserved0               : 3;       /* [11:9] */
        /*
         * 打开bank a 到打开bank b的（act bank a to act bank b）等待周期，非bg模式使用此时序，bg模式时表示trrd_s。
         * lpddr5超频模式时trrd为2时，trrd应配为1，tact2pbr配为2。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         */
        unsigned int trrd                    : 6;       /* [17:12] */
        unsigned int reserved1               : 2;       /* [19:18] */
        /*
         * 打开bank a 到打开bank b的（act bank a to act bank b）等待周期。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         */
        unsigned int trrd_l                  : 6;       /* [25:20] */
        unsigned int reserved2               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing0_u;

/* define the union ddrc_cfg_timing1_u */
typedef union {
    struct {
        /*
         * 同bank激活到写（act to write）命令的等待周期。
         * 0x0～0x3f：n时钟周期。
         */
        unsigned int trcdw                   : 8;       /* [7:0] */
        /*
         * 同bank激活到读或写（act to read or write）命令的等待周期。
         * 0x0～0x3f：n时钟周期。
         */
        unsigned int trcd                    : 8;       /* [15:8] */
        unsigned int reserved0               : 4;       /* [19:16] */
        /*
         * 连续4个激活命令周期。
         * 0x00～0x7f：n个时钟周期；
         * 如：0x14：20个时钟周期。
         * 该参数必须配置大于trrd*4
         */
        unsigned int tfaw                    : 8;       /* [27:20] */
        unsigned int reserved1               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing1_u;

/* define the union ddrc_cfg_timing2_u */
typedef union {
    struct {
        /*
         * pre到pre的时间。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         */
        unsigned int tppd                    : 7;       /* [6:0] */
        /* all bank的precharge命令的时间参数。 */
        unsigned int trp_ab                  : 11;      /* [17:7] */
        /*
         * per bank关闭（pre period）命令的等待周期。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x3f：n个时钟周期。
         */
        unsigned int trp_pb                  : 9;       /* [26:18] */
        unsigned int reserved                : 5;       /* [31:27] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing2_u;

/* define the union ddrc_cfg_timing3_u */
typedef union {
    struct {
        /*
         * 自动刷新周期。
         * 0x000：自动刷新禁止；
         * 0x001～0x7ff：sdram刷新周期时间为n时钟周期。
         * 静态配置，仅初始化配置，不允许在func使能之后改配。                注意：该周期为dram周期，在func降频后该配置需要减半。
         */
        unsigned int trefi                   : 31;      /* [30:0] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing3_u;

/* define the union ddrc_cfg_timing4_u */
typedef union {
    struct {
        /*
         * trfmab命令时序参数。
         * rfm命令的等待周期。
         * 0x00：保留；
         * 0x01～0x7ff：n个时钟周期。
         */
        unsigned int trfmab                  : 11;      /* [10:0] */
        /* per bank的自刷新周期时间参数。rm_d的trfcdst */
        unsigned int trfc_pb                 : 10;      /* [20:11] */
        /*
         * 自动刷新命令周期和自动刷新到激活（aref period or aref to act）命令的等待周期。该寄存器选择配置max{trfc,tzqcs}的大值。
         * 0x00：保留；
         * 0x01～0x7ff：n个时钟周期。
         */
        unsigned int trfc_ab                 : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing4_u;

/* define the union ddrc_cfg_timing5_u */
typedef union {
    struct {
        /*
         * act到pbr的时序。普通模式下和trrd一样，但在超频模式下配置和trrd不同，在trrd为时tact2pbr为2，但trrd需要配为1。
         * rm_d的跨bg tact2rfcdst_s
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         * 注：ddr5此配置因等于trrd_l
         */
        unsigned int tact2pbr                : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /*
         * [lpddrx/ddr5支持]
         * pbr到不同bank的act的时序参数。rm_d的跨bg trfcdst2act_s
         * 0x~0x1：1个时钟周期
         * 0x2~0xf：n个时钟周期。
         * 注：ddr5此配置实际是协议的trefsbrd。
         */
        unsigned int tpbr2act                : 8;       /* [15:8] */
        /*
         * per bank refresh到per bank refresh命令之间的参数。rm_d的trfcdst2dst_s
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xn： n个时钟周期。
         * 注意：该参数在8gb及以下的die一般来说应该与trfcpb相同。具体配置请参考最新协议。
         */
        unsigned int tpbr2pbr                : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing5_u;

/* define the union ddrc_cfg_timing6_u */
typedef union {
    struct {
        /*
         * rm_d 同bg跨bk dst到act刷新的时序。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x3f：n个时钟周期。
         */
        unsigned int trfc_dst2act_l          : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /*
         * rm_d 同bg跨bk dst到dst刷新的时序。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x3f：n个时钟周期。
         */
        unsigned int trfc_dst2dst_l          : 6;       /* [13:8] */
        unsigned int reserved1               : 2;       /* [15:14] */
        /*
         * rm_d 同bg跨bk act到dst刷新的时序。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x3f：n个时钟周期。
         */
        unsigned int trfc_act2dst_l          : 6;       /* [21:16] */
        unsigned int reserved2               : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing6_u;

/* define the union ddrc_cfg_timing7_u */
typedef union {
    struct {
        /*
         * rm_d fg刷新单个bank的时序。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x1f：n个时钟周期。
         */
        unsigned int trfc_fg_pb              : 7;       /* [6:0] */
        unsigned int tppd_l                  : 8;       /* [14:7] */
        unsigned int reserved0               : 9;       /* [23:15] */
        unsigned int pre_bp_ref              : 7;       /* [30:24] */
        unsigned int reserved1               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing7_u;

/* define the union ddrc_cfg_timing8_u */
typedef union {
    struct {
        /*
         * 在读读命令未能按tccd发送时，命令间必须要再错开tccd_nsr拍才能发送下一个读命令。lp4时以颗粒时钟为单位，lp5时以wck时钟为单位。
         * 0x0:不用错开；
         * 0x1~0x1f:错开n+1个时钟周期。
         * lp5 1:2 超频模式下，或其他协议1:1模式，最大配置0xf
         */
        unsigned int tccd_nsr                : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /*
         * bank group之内的tccd等待周期。仅bg模式用，非bg模式仅用到不带后缀_l的参数。
         * 0x0~0x1：1个时钟周期
         * 0x2~0x1f：n个时钟周期。
         */
        unsigned int tccd_l                  : 6;       /* [13:8] */
        unsigned int reserved1               : 2;       /* [15:14] */
        /* 保留。 */
        unsigned int tccd_m                  : 6;       /* [21:16] */
        unsigned int reserved2               : 2;       /* [23:22] */
        /* tccd_s时序参数，读写命令之间的最小间隔。 */
        unsigned int tccd                    : 6;       /* [29:24] */
        unsigned int reserved3               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing8_u;

/* define the union ddrc_cfg_timing9_u */
typedef union {
    struct {
        /*
         * 在写写命令未能按tccd发送时，命令间必须要再错开tccd_nsw拍才能发送下一个写命令。lp4时以颗粒时钟为单位，
         * lp5时以wck时钟为单位。
         * 0x0:不用错开；
         * 0x1~0x1f:错开n+1个时钟周期。
         * lp5 1:2 超频模式下，或其他协议1:1模式，最大配置0xf
         */
        unsigned int tccd_nsw                : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /*
         * lpddr4 bl16 mask write tccd参数
         * ddr5 tccd_l_wr时序参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x3f： n个时钟周期。
         */
        unsigned int tccdmw16                : 7;       /* [14:8] */
        unsigned int reserved1               : 1;       /* [15] */
        /* 保留。 */
        unsigned int tccd_m_wr               : 7;       /* [22:16] */
        unsigned int reserved2               : 1;       /* [23] */
        /*
         * lpddr4 bl32 mask write tccd参数。ddrx作为同bg的写到写的tccd参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x3f： n个时钟周期。
         * 注：ddr5此配置为协议中的tccd_l_wr2
         * ddr4 tccd没有读写的区分，此配置为tccd_l
         */
        unsigned int tccdmw32                : 7;       /* [30:24] */
        unsigned int reserved3               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing9_u;

/* define the union ddrc_cfg_timing10_u */
typedef union {
    struct {
        /*
         * nwr参数的值。
         * 0x0～0x1： 1个时钟周期；
         * 0x2～0xf： n个时钟周期。
         * 。
         */
        unsigned int nwr                     : 8;       /* [7:0] */
        /*
         * 写恢复（write recovery）等待周期。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x1f：n个时钟周期。
         * 注意：在有dfs的需求下，twr参数需要按照dfs中芯片可能使用最高频率配置。并且不能随ddr的频率变化修改twr的配置。
         */
        unsigned int twr                     : 8;       /* [15:8] */
        /*
         * 写命令到写数据的等待周期。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         * 如：0x3：3个时钟周期。
         */
        unsigned int twl                     : 7;       /* [22:16] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing10_u;

/* define the union ddrc_cfg_timing11_u */
typedef union {
    struct {
        /*
         * nrtp参数的值。对lp5来说是nrbtp时序参数。
         * 0x0～0x1： 1个时钟周期；
         * 0x2～0xf： n个时钟周期。
         * 。
         */
        unsigned int nrtp                    : 7;       /* [6:0] */
        unsigned int reserved0               : 1;       /* [7] */
        /*
         * 读命令到precharge命令的等待周期。对lp5来说是trbtp，即读dq结束到pre的时间。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         */
        unsigned int trtp                    : 7;       /* [14:8] */
        unsigned int reserved1               : 1;       /* [15] */
        /*
         * ddr的读命令到读数据的延迟（cas latency）。
         * 0x0～0x1： 1个时钟周期；
         * 0x2～0xf： n个时钟周期。
         * 。
         */
        unsigned int tcl                     : 8;       /* [23:16] */
        unsigned int reserved2               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing11_u;

/* define the union ddrc_cfg_timing12_u */
typedef union {
    struct {
        /*
         * lp5 wck的后导，取值对应wck的拍数。
         * 0x0~0xf：即为0-15加0.5拍。
         */
        unsigned int wck_pst                 : 4;       /* [3:0] */
        /*
         * lp5 中twck2dqo(max)时序参数。
         * 0x0-0x3：n拍ck周期
         */
        unsigned int wck2dqo_max             : 2;       /* [5:4] */
        unsigned int reserved                : 2;       /* [7:6] */
        /*
         * 写方向后导。
         * 0x0~0xf：n.5t写后导
         */
        unsigned int wr_pst                  : 4;       /* [11:8] */
        /*
         * 写方向前导。
         * 0x0~0xf：nt写前导
         * 备注：硬件仅支持最大7t前导
         */
        unsigned int wr_pre                  : 4;       /* [15:12] */
        /*
         * [仅lpddrx支持]
         * dqs相对于ck的最大输出访问时间。该参数会自动叠加到所有读到其它命令的参数上。
         * 注：在lp5中复用给twck2ck(max)时序。
         */
        unsigned int tdqsckmax               : 4;       /* [19:16] */
        /*
         * [仅lpddrx支持]
         * dqs相对于ck的输出访问时间。该值用于计算read latency，会自动叠加到rl上。
         */
        unsigned int tdqsck                  : 4;       /* [23:20] */
        /*
         * 读方向后导。
         * 0x0~0xf：n.5t读后导
         */
        unsigned int rd_pst                  : 4;       /* [27:24] */
        /*
         * 读方向前导。
         * 0x0~0xf：nt读前导
         * 备注：硬件仅支持最大7t前导
         */
        unsigned int rd_pre                  : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing12_u;

/* define the union ddrc_cfg_timing13_u */
typedef union {
    struct {
        /*
         * 最后一个读数据到第一个写数据延迟。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n+1个时钟周期。
         * 注意：在ddrx模式下，trtw参数主要考虑单板、封装、io的延时；在lpddr/lpddr2/lpddr3模式下，除了单板、封装、io的延时，
         *      还需要加上tdqsckmax。
         */
        unsigned int trtw                    : 5;       /* [4:0] */
        unsigned int reserved0               : 3;       /* [7:5] */
        /*
         * 写操作最后一个写数据到读命令（write to read）的等待周期。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         * 如0x3：3个时钟周期。
         */
        unsigned int twtr                    : 5;       /* [12:8] */
        unsigned int reserved1               : 3;       /* [15:13] */
        /*
         * 同bank的最后一个写burst到带precharge的读命令等待周期。
         * 0x0~0x1：1个时钟周期
         * 0x2~0x7f：n个时钟周期。
         */
        unsigned int twtra                   : 7;       /* [22:16] */
        unsigned int reserved2               : 1;       /* [23] */
        /*
         * bank group之内的twtr等待周期。仅bg模式用，非bg模式仅用到不带后缀_l的参数。
         * 0x0~0x1：1个时钟周期
         * 0x2~0x3f：n个时钟周期。
         */
        unsigned int twtr_l                  : 6;       /* [29:24] */
        unsigned int reserved3               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing13_u;

/* define the union ddrc_cfg_timing14_u */
typedef union {
    struct {
        /*
         * 注：复用给tcksrx
         * 在退出自刷新之前时钟需要提前的有效拍数。
         * 0x0～0x1：1个周期；
         * 0x2～0x1ff： n个周期。
         * ddr4_rdimm_en=1时，每1个周期代表16个时钟周期。
         * ddr4_rdimm_en=0时，每1个周期代表1个时钟周期
         */
        unsigned int tckckeh                 : 9;       /* [8:0] */
        /*
         * 注：复用给ddr5中tcasrx
         * lp5退pd时ca有效到cs拉高的时间，暂未用。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x3： n个时钟周期。
         */
        unsigned int tca2cs_pre              : 7;       /* [15:9] */
        /*
         * 注：复用给ddr4、lpddrx、hihbm中tcksre和ddr5中tcklcs
         * 在进入自刷新后时钟需要保持的拍数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x1f： n个时钟周期。
         */
        unsigned int tckckel                 : 7;       /* [22:16] */
        /*
         * lpddr4在进入自刷新后到进入powerdown的时间参数。
         * ddr5时复用为tcpded，进入自刷新后到拉低cs的时间。
         */
        unsigned int tescke                  : 7;       /* [29:23] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing14_u;

/* define the union ddrc_cfg_timing15_u */
typedef union {
    struct {
        /*
         * ddrx退出自刷新（self-refresh）到下一个需要dll的有效命令的等待周期。
         * 0x0： 保留；
         * 0x01～0x1ff：n个时钟周期。
         */
        unsigned int txs_dll                 : 12;      /* [11:0] */
        /*
         * 注：复用给ddrx和hihbm中txs，ddr5下需要配置为（txs + 4)，这里的4为了抵消pipeline。
         * 退出自刷新（self-refresh）到有效命令的等待周期。
         * 0x0： 保留；
         * 0x01～0x1ff：n个时钟周期。
         */
        unsigned int txsr                    : 12;      /* [23:12] */
        /*
         * 注：复用给ddr4和hihbm中tckesr和ddr5中tcsl
         * 进入自刷新的最小时间的时间参数。
         */
        unsigned int tsr                     : 7;       /* [30:24] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing15_u;

/* define the union ddrc_cfg_timing16_u */
typedef union {
    struct {
        /* lpddr4在退出powerdown到退自刷新的时间参数。 */
        unsigned int tckehcmd                : 5;       /* [4:0] */
        unsigned int reserved0               : 3;       /* [7:5] */
        /*
         * 注：复用给ddr5中tcsl_srexit
         * lp5的tcsl时序参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x7： n个时钟周期。
         */
        unsigned int tcsl                    : 7;       /* [14:8] */
        unsigned int reserved1               : 1;       /* [15] */
        /*
         * 注：在ddr5初始化时，复用于时序参数tinit4统计，在初始化时使用复位值。
         * 初始化结束后复用给ddr5中tcsh_srexit，因此在初始化结束后才可以配置为tcsh。
         * lp5的tcsh时序参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x7： n个时钟周期。
         */
        unsigned int tcsh                    : 13;      /* [28:16] */
        unsigned int reserved2               : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing16_u;

/* define the union ddrc_cfg_timing17_u */
typedef union {
    struct {
        /*
         * 退出ddr、hihbm低功耗状态等待周期。
         * 0x0～0xf：n个时钟周期，n代表十进制数；
         * 如：0x7：为7个时钟周期。
         */
        unsigned int txp                     : 7;       /* [6:0] */
        unsigned int reserved0               : 1;       /* [7] */
        /*
         * 注：复用为tpd
         * 低功耗状态维持的最短时间。
         * 0x0：保留；
         * 0x1～0xf：n个时钟周期。
         */
        unsigned int tcke                    : 7;       /* [14:8] */
        unsigned int reserved1               : 1;       /* [15] */
        /*
         * 【仅lpddr5用】
         * 进pd到退pd的时间。
         * 0x0～0x1f：n个时钟周期。
         */
        unsigned int tcspd                   : 5;       /* [20:16] */
        unsigned int reserved2               : 3;       /* [23:21] */
        /* 有效命令到cke拉低的时间tcmdcke。如果时序参数在dmc时钟域小于4，可以配成0以节省功耗。 */
        unsigned int tcmdcke                 : 4;       /* [27:24] */
        unsigned int reserved3               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing17_u;

/* define the union ddrc_cfg_timing18_u */
typedef union {
    struct {
        /* ecs操作需要的时间               注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int tecsc                   : 10;      /* [9:0] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing18_u;

/* define the union ddrc_cfg_timing19_u */
typedef union {
    struct {
        /*
         * 注：复用给ddr4中tmod。
         * lpddr4中的tmrw参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0x1f：n个时钟周期。
         */
        unsigned int tmrw                    : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /*
         * [仅ddr4中不使用]
         * tmrr参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         */
        unsigned int tmrr                    : 6;       /* [13:8] */
        unsigned int reserved1               : 2;       /* [15:14] */
        /*
         * tmrd延时参数。
         * 0x0~0x1:1个时钟周期；
         * 02~0x1f:n个时钟周期。
         */
        unsigned int tmrd                    : 7;       /* [22:16] */
        unsigned int reserved2               : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing19_u;

/* define the union ddrc_cfg_timing20_u */
typedef union {
    struct {
        /*
         * 注：复用给ddr4中tzqinit。
         * zq校准延迟周期。
         * 0x0～0xfff：n个时钟周期。
         * 该值配置tzqinit，tdllk的最大值。
         */
        unsigned int tzqcal                  : 13;      /* [12:0] */
        unsigned int reserved0               : 3;       /* [15:13] */
        /*
         * 注：复用给ddr4中tzqcs
         * zqlatch校准延迟周期。
         * 0x0～0x1ff：n个时钟周期。
         * 由于dmc的设计，该值需要约束为大于等于10。且该值要为协议要求最小值再加2。
         */
        unsigned int tzqlat                  : 9;       /* [24:16] */
        unsigned int reserved1               : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing20_u;

/* define the union ddrc_cfg_timing21_u */
typedef union {
    struct {
        /* 表示dram的odt使能。这个寄存器用于控制trtw参数的计算。这位配置为1后，就会采用todtlon和todtlmin来计算trtw参数。 */
        unsigned int wodt_on                 : 1;       /* [0] */
        unsigned int reserved0               : 7;       /* [7:1] */
        /*
         * 对应odtlon参数。
         * 0x0～0x1： 1个时钟周期；
         * 0x2～0xf： n个时钟周期。
         */
        unsigned int odtlon                  : 5;       /* [12:8] */
        unsigned int reserved1               : 3;       /* [15:13] */
        /*
         * 对应todtonmin参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf： n个时钟周期。
         */
        unsigned int todton_min              : 4;       /* [19:16] */
        unsigned int reserved2               : 4;       /* [23:20] */
        /*
         * 对应todtoff（max）参数。
         * 0x0～0xf： n个时钟周期。
         */
        unsigned int todtoff_max             : 4;       /* [27:24] */
        unsigned int reserved3               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing21_u;

/* define the union ddrc_cfg_timing22_u */
typedef union {
    struct {
        /* 不同逻辑rank之间的自动刷新周期时间参数。 */
        unsigned int trfc_dlr                : 10;      /* [9:0] */
        /* 同逻辑rank内的act命令窗口时间。 */
        unsigned int trrd_slr                : 6;       /* [15:10] */
        /* 同逻辑rank内的act命令窗口时间。 */
        unsigned int tfaw_slr                : 8;       /* [23:16] */
        /*
         * 约束dmc对同一个rankgroup连续发送16个act命令的最小窗口时间。对非3ds器件或lpddr器件时，配置为0。
         * 0：无约束；
         * n：n*16个ddr周期；
         */
        unsigned int tdcaw                   : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing22_u;

/* define the union ddrc_cfg_timing23_u */
typedef union {
    struct {
        /* 不同逻辑rank之间的读到读间隔。 */
        unsigned int tccd_r_dlr              : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /* 不同逻辑rank之间的写到写间隔。 */
        unsigned int tccd_w_dlr              : 6;       /* [13:8] */
        unsigned int reserved1               : 2;       /* [15:14] */
        /* 不同逻辑rank之间的写到读间隔。 */
        unsigned int twtr_dlr                : 7;       /* [22:16] */
        unsigned int reserved2               : 1;       /* [23] */
        /* 不同逻辑rank之间的读到写间隔。 */
        unsigned int trtw_dlr                : 7;       /* [30:24] */
        unsigned int reserved3               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing23_u;

/* define the union ddrc_cfg_timing24_u */
typedef union {
    struct {
        /* rank间写到读的延时。 */
        unsigned int rnk_twtr                : 5;       /* [4:0] */
        unsigned int reserved0               : 3;       /* [7:5] */
        /* rank间读到写的延时。 */
        unsigned int rnk_trtw                : 5;       /* [12:8] */
        unsigned int reserved1               : 3;       /* [15:13] */
        /* rank间写到写的延时。 */
        unsigned int rnk_twtw                : 5;       /* [20:16] */
        unsigned int reserved2               : 3;       /* [23:21] */
        /* rank间读到读的延时。 */
        unsigned int rnk_trtr                : 5;       /* [28:24] */
        unsigned int reserved3               : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing24_u;

/* define the union ddrc_cfg_timing25_u */
typedef union {
    struct {
        /* lp5的twckenl_wr时序值。 */
        unsigned int twckenl_wr              : 5;       /* [4:0] */
        /* lp5的cas_fs到cas_off的时序值。 */
        unsigned int cas_fs2off_tim          : 4;       /* [7:4] */
        /* lp5的twckenl_rd时序值。 */
        unsigned int twckenl_rd              : 4;       /* [11:8] */
        unsigned int reserved0               : 3;       /* [15:13] */
        /* lp5的twckpre_static时序值。 */
        unsigned int twckpre_static          : 4;       /* [19:16] */
        unsigned int reserved1               : 4;       /* [23:20] */
        /* lp5的twckenl_fs时序值。 */
        unsigned int twckenl_fs              : 4;       /* [27:24] */
        /* lp5的cas_off命令到其它cas命令的时间。 */
        unsigned int cas_off_tim             : 4;       /* [31:28] */
    } bits;
    unsigned int val;
} ddrc_cfg_timing25_u;
typedef union {
    struct {
        unsigned int tras_max                : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing26_u;

typedef union {
    struct {
        unsigned int tras_pre_req_lvl        : 16;      /* [15:0] */
        unsigned int tras_pre_req_force_lvl  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_timing27_u;
/* define the union ddrc_cfg_tim_osc0_u */
typedef union {
    struct {
        unsigned int tbhs_req_dly            : 5;       /* [4:0] */
        unsigned int tbhs_req_n_dly          : 5;       /* [9:5] */
        unsigned int tbhs_wakeup             : 5;       /* [14:10] */
        unsigned int tbhs_end                : 5;       /* [19:15] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;
        /* oscillator在oscstart后到停止的时间间隔。该配置值要根据mr的配置值来确定。 */
        /* 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
    unsigned int val;
} ddrc_cfg_tim_bhs_u;
typedef union {
    struct {
        unsigned int tpdx                    : 15;      /* [14:0] */
        unsigned int reserved0               : 1;       /* [15] */
        unsigned int tpdx_clkoff             : 15;      /* [30:16] */
        unsigned int reserved1               : 1;       /* [31] */
    } bits;
    unsigned int val;
} ddrc_cfg_timing28_u;
typedef union {
    struct {
        unsigned int osc_o_run_time          : 16;      /* [15:0] */
        /* dqs2dqi oscillator在oscstart后到停止的时间间隔。该配置值要根据mr23的配置值来确定。
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int osc_i_run_time          : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_osc0_u;

/* define the union ddrc_cfg_tim_osc1_u */
typedef union {
    struct {
        /* osc_o的tosco时序参数，和run_time配合使用。 */
        unsigned int tosco_o                 : 8;       /* [7:0] */
        /* osc_i的tosco时序参数，和run_time配合使用。 */
        unsigned int tosco_i                 : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_osc1_u;

/* define the union ddrc_cfg_tim_bak0_u */
typedef union {
    struct {
        /* 备份timing寄存器，在非特殊情况，软件需要保证默认值为0，不能随意修改。 */
        unsigned int trmrw                   : 8;       /* [7:0] */
        /* 备份timing寄存器，在非特殊情况，软件需要保证默认值为0，不能随意修改。 */
        unsigned int trapmrw                 : 8;       /* [15:8] */
        /* 备份timing寄存器，在非特殊情况，软件需要保证默认值为0，不能随意修改。 */
        unsigned int trtrrd                  : 8;       /* [23:16] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak0_u;

/* define the union ddrc_cfg_tim_bak1_u */
typedef union {
    struct {
        /* 备份timing寄存器，在非特殊情况，软件需要保证默认值为0，不能随意修改。 */
        unsigned int twmrw                   : 8;       /* [7:0] */
        /* 备份timing寄存器，在非特殊情况，软件需要保证默认值为0，不能随意修改。 */
        unsigned int twapmrw                 : 8;       /* [15:8] */
        /* 备份timing寄存器，在非特殊情况，软件需要保证默认值为0，不能随意修改。 */
        unsigned int twrwtr                  : 8;       /* [23:16] */
        /* lp5 twtr备份timing寄存器，在非特殊情况，软件需要保证默认值为0，不能随意修改。仅bg模式用。 */
        unsigned int cmdtwtr_l               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak1_u;

/* define the union ddrc_cfg_tim_bak2_u */
typedef union {
    struct {
        /* lpddr4模式下，txp结束后，到mrr需要额外等待的时间。 */
        unsigned int tmrri                   : 8;       /* [7:0] */
        /*
         * 退出pd到mpc wfifo之间的时序参数。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         * 如0x3：3个时钟周期。
         */
        unsigned int tmpcwr                  : 8;       /* [15:8] */
        unsigned int reserved                : 8;       /* [23:16] */
        /*
         * 【仅lp5用】
         * rd到mrr，或mrr到rd的时序。
         */
        unsigned int trtmrr                  : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak2_u;

/* define the union ddrc_cfg_tim_bak3_u */
typedef union {
    struct {
        /* 读到pd的备份时序参数。 */
        unsigned int trtpd                   : 8;       /* [7:0] */
        /* 写到读的备份时序参数。非bg模式均用此参数 */
        unsigned int cmdtwtr                 : 8;       /* [15:8] */
        /* 读到写的备份时序参数。 */
        unsigned int cmdtrtw                 : 8;       /* [23:16] */
        /* 带ap的读到pre的备份时序参数。 */
        unsigned int cmdnrtp                 : 7;       /* [30:24] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak3_u;

/* define the union ddrc_cfg_tim_bak4_u */
typedef union {
    struct {
        /* nwr的备份时序参数。 */
        unsigned int cmdnwr                  : 8;       /* [7:0] */
        /* twr的备份时序参数。 */
        unsigned int cmdtwr                  : 8;       /* [15:8] */
        /* func用的twr的备份时序参数。 */
        unsigned int twr_func                : 8;       /* [23:16] */
        /* 读到pre的备份时序参数。 */
        unsigned int cmdtrtp                 : 7;       /* [30:24] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak4_u;

/* define the union ddrc_cfg_tim_bak5_u */
typedef union {
    struct {
        /* rank间写到写的备份时序参数。 */
        unsigned int ranktwtw                : 8;       /* [7:0] */
        /* rank间写到读的备份时序参数。 */
        unsigned int ranktwtr                : 8;       /* [15:8] */
        /* rank间读到读的备份时序参数。 */
        unsigned int ranktrtr                : 8;       /* [23:16] */
        /* rank间读到写的备份时序参数。 */
        unsigned int ranktrtw                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak5_u;

/* define the union ddrc_cfg_tim_bak6_u */
typedef union {
    struct {
        /* bl32写命令后扩展wck有效的时间。 */
        unsigned int wsync_tim               : 8;       /* [7:0] */
        /* bl32读命令后扩展wck有效的时间。 */
        unsigned int rsync_tim               : 8;       /* [15:8] */
        /* bl16写命令后扩展wck有效的时间。 */
        unsigned int wsync_otf               : 8;       /* [23:16] */
        /* bl16读命令后扩展wck有效的时间。 */
        unsigned int rsync_otf               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak6_u;

/* define the union ddrc_cfg_tim_bak7_u */
typedef union {
    struct {
        /* trc时序参数的备份。 */
        unsigned int trc                     : 10;      /* [9:0] */
        unsigned int reserved                : 6;       /* [15:10] */
        /* lp5适配phy对wck时序的要求，支持对wck的phase前后移动。和wck_dir一起使用，决定wck前移还是后移。 */
        unsigned int wck_shift               : 3;       /* [18:16] */
        /*
         * lp5 wck移动的方向。
         * 0：表示向后移
         * 1：表示向前移
         */
        unsigned int wck_dir                 : 1;       /* [19] */
        /* lp5的bg内读到写的备份时序参数。 */
        unsigned int cmdtrtw_l               : 8;       /* [27:20] */
        /* 和pack/phy的rl打拍计算公式中，应取几拍前导减在打拍上。lp4时如果前导为toggle则减1，如果为static则减0；
         * lp5时减前导中toggle的部分。 */
        unsigned int rl_rd_pre               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak7_u;

/* define the union ddrc_cfg_tim_bak8_u */
typedef union {
    struct {
        /*
         * 【仅lpddr5和ddrx rdimm使用】
         * lp5 cas广播模式时rank间写到写的时序参数。
         * ddrx 不同dimm写到写的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktwtw_bc             : 8;       /* [7:0] */
        /*
         * 【仅lpddr5和ddrx rdimm使用】
         * lp5 cas广播模式时rank间写到读的时序参数。
         * ddrx 不同dimm写到读的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktwtr_bc             : 8;       /* [15:8] */
        /*
         * 【仅lpddr5 和ddrx rdimm使用】
         * lp5 cas广播模式时rank间读到读的时序参数。
         * ddrx 不同dimm读到读的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktrtr_bc             : 8;       /* [23:16] */
        /*
         * 【仅lpddr5 和ddrx rdimm使用】
         * lp5 cas广播模式时rank间读到写的时序参数。
         * ddrx 不同dimm读到写的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktrtw_bc             : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak8_u;

/* define the union ddrc_cfg_tim_bak9_u */
typedef union {
    struct {
        /*
         * 【仅lpddr5使用 和ddrx rdimm使用】
         * lp5 cas广播模式时rank间otf写到写的时序参数。
         * ddrx 不同dimmotf写到写的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktwtw_bc_otf         : 8;       /* [7:0] */
        /*
         * 【仅lpddr5使用 和ddrx rdimm使用】
         * lp5 cas广播模式时rank间otf写到读的时序参数。
         * ddrx 不同dimmotf写到读的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktwtr_bc_otf         : 8;       /* [15:8] */
        /*
         * 【仅lpddr5使用 和ddrx rdimm使用】
         * lp5 cas广播模式时rank间otf读到读的时序参数。
         * ddrx 不同dimmotf读到读的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktrtr_bc_otf         : 8;       /* [23:16] */
        /*
         * 【仅lpddr5使用 和ddrx rdimm使用】
         * lp5 cas广播模式时rank间otf读到写的时序参数。
         * ddrx 不同dimm otf读到写的时序参数。
         * ddrx的时候若非dimm模式也需要配置，配置与rank间时序一致的值。
         */
        unsigned int ranktrtw_bc_otf         : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak9_u;

/* define the union ddrc_cfg_tim_bak10_u */
typedef union {
    struct {
        /*
         * 【仅lpddr5使用】
         * lpddr5协议中mask write用的4bl备份时序参数
         * 0：不使用
         * 0x1～0x3f： n个时钟周期。
         */
        unsigned int tccdmw_4bl              : 7;       /* [6:0] */
        unsigned int reserved0               : 1;       /* [7] */
        /*
         * 【仅lpddr5使用】
         * lpddr5协议中mask wirte用的2.5bl备份时序参数
         * 0：不使用
         * 0x1～0x3f： n个时钟周期。
         */
        unsigned int tccdmw_2p5bl            : 7;       /* [14:8] */
        unsigned int reserved1               : 1;       /* [15] */
        /*
         * 【仅lpddr5使用】
         * lpddr5协议中mask write用的4bl备份时序参数
         * 0：不使用
         * 0x1～0x3f： n个时钟周期。
         */
        unsigned int tccdmw_1bl              : 7;       /* [22:16] */
        unsigned int reserved2               : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak10_u;
typedef union {
    struct {
        unsigned int rd2casfs                : 8;       /* [7:0] */
        unsigned int rd2casfs_otf            : 8;       /* [15:8] */
        unsigned int wr2casfs                : 8;       /* [23:16] */
        unsigned int wr2casfs_otf            : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tim_bak11_u;
/* define the union ddrc_cfg_wck_bak0_u */
typedef union {
    struct {
        unsigned int reserved                : 4;       /* [3:0] */
        /*
         * 【仅lpddr5使用】
         * 使用软件备份分支控制wck full toggle时间，用与bl32的读命令。
         * 0x0～0x7f：为n个dmc时钟。
         */
        unsigned int fulltog_prd_rd          : 7;       /* [10:4] */
        /*
         * 【仅lpddr5使用】
         * 使用软件备份分支控制wck full toggle时间，用与bl16的读命令。
         * 0x0～0x7f：为n个dmc时钟。
         */
        unsigned int fulltog_prd_rd_otf      : 7;       /* [17:11] */
        /*
         * 【仅lpddr5使用】
         * 使用软件备份分支控制wck full toggle时间，用与bl32的写命令。
         * 0x0～0x7f：为n个dmc时钟。
         */
        unsigned int fulltog_prd_wr          : 7;       /* [24:18] */
        /*
         * 【仅lpddr5使用】
         * 使用软件备份分支控制wck full toggle时间，用与bl32的写命令。
         * 0x0～0x7f：为n个dmc时钟。
         */
        unsigned int fulltog_prd_wr_otf      : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_cfg_wck_bak0_u;

/* define the union ddrc_cfg_wck_bak1_u */
typedef union {
    struct {
        /*
         * 【仅lpddr5使用】
         * 使用软件备份分支控制设计中sync_cnt计到多少时不仲裁命令。wck_invld_en为高电平时才生效。
         * 0x0：1
         * 0x1～0xf：计到n时开始不仲裁。
         */
        unsigned int wck_invld               : 4;       /* [3:0] */
        /*
         * 【仅lpddr5使用】
         * 使用软件备份分支控制设计中sync_cnt计到多少时不仲裁的范围。wck_invld_en为高电平时才生效。
         * 0x0～0xf：计到n时不仲裁的扩展拍数。
         */
        unsigned int wck_invld_ext           : 4;       /* [7:4] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_wck_bak1_u;

#endif /* __DMC_REG_OPE1_C_UNION_DEFINE_H__ */
