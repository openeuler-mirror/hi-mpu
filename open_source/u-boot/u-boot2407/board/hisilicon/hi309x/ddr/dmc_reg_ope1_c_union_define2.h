// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE1_C_UNION_DEFINE2_H__
#define __DMC_REG_OPE1_C_UNION_DEFINE2_H__

/* define the union ddrc_cfg_ram_pd_u */
typedef union {
    struct {
        /* ram的sd信号拉低到ds信号拉低的时间。 */
        unsigned int tsd2ds                  : 5;       /* [4:0] */
        /* ram的ds信号拉低到可以接收命令的时间。 */
        unsigned int tdslpwk2clk             : 7;       /* [11:5] */
        /* ram进到pd状态后最小维持拍数。 */
        unsigned int tsdds                   : 8;       /* [19:12] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_cfg_ram_pd_u;

/* define the union ddrc_cfg_dfi_lat5_u */
typedef union {
    struct {
        /*
         * dfi_wck_xx延时的拍数
         * 注意：当前只有[3:0]位有效。
         */
        unsigned int phyif_tim_wck           : 8;       /* [7:0] */
        /*
         * wodt延时的拍数
         * 注意：当前只有[13:8]位有效。
         */
        unsigned int phyif_tim_wodt          : 8;       /* [15:8] */
        /*
         * rodt延时的拍数
         * 注意：当前只有[21:16]位有效。
         */
        unsigned int phyif_tim_rodt          : 8;       /* [23:16] */
        /*
         * dfi_wdata_en延时的拍数
         * 注意：当前只有[30:24]位有效。
         */
        unsigned int phyif_tim_wden          : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_dfi_lat5_u;

/* define the union ddrc_cfg_dfi_lat6_u */
typedef union {
    struct {
        /*
         * dfi_wrdata_cs_n延时的拍数
         * 注意：当前只有[6:0]位有效。
         */
        unsigned int phyif_tim_wdcs          : 8;       /* [7:0] */
        /*
         * dfi_wrdata延时的拍数
         * 注意：当前只有[14:8]位有效。
         */
        unsigned int phyif_tim_wdda          : 8;       /* [15:8] */
        /*
         * dfi_rddata_en延时的拍数
         * 注意：当前只有[22:16]位有效。
         */
        unsigned int phyif_tim_rden          : 8;       /* [23:16] */
        /*
         * dfi_rddata_cs_n延时的拍数
         * 注意：当前只有[30:24]位有效。
         */
        unsigned int phyif_tim_rdcs          : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_dfi_lat6_u;
typedef union {
    struct {
        unsigned int tbhs_timeout            : 10;      /* [9:0] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} ddrc_cfg_bhs_timing_u;
/* define the union ddrc_intmsk0_u */
typedef union {
    struct {
        /*
         * ddrphy 读数据超时中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int rdtimeout_int_mask      : 1;       /* [0] */
        /*
         * ddr aref命令错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int aref_alarm_int_mask     : 1;       /* [1] */
        /*
         * oscillator run time count溢出中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int osc_o_overflow_int_mask : 1;       /* [2] */
        /*
         * oscillator run time count溢出中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int osc_i_overflow_int_mask : 1;       /* [3] */
        /*
         * sbram多比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int sbram_merr_int_mask     : 1;       /* [4] */
        /*
         * recram多比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int recram_merr_int_mask    : 1;       /* [5] */
        /*
         * rpram多比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int rpram_merr_int_mask     : 1;       /* [6] */
        /* rec double error interrupt  mask */
        unsigned int rec_derr_int_mask       : 1;       /* [7] */
        /* rec address collision interrupt mask */
        unsigned int rec_col_int_mask        : 1;       /* [8] */
        /* rec unsupport command interrupt mask */
        unsigned int rec_unsup_int_mask      : 1;       /* [9] */
        /*
         * gbuf模块ram多比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int gbram_merr_int_mask     : 1;       /* [10] */
        /*
         * 读数据parity错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int par_rd_int_mask         : 1;       /* [11] */
        /*
         * lp ddr 器件温度轮询异常中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int tmon_err_int_mask       : 8;       /* [19:12] */
        /*
         * 访问disable rank中断屏蔽使能。
         * 1：屏蔽中断；                      0：使能中断。
         */
        unsigned int dis_rnk_int_mask        : 1;       /* [20] */
        /*
         * 自刷新接口有命令访问中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int sref_err_int_mask       : 1;       /* [21] */
        /*
         * ddr 器件返回alert（ca parity或者写crc检查失败）错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         * 注意：在使能crc功能不使能ca parity功能将不能产生这个中断。
         */
        unsigned int alert_int_mask          : 1;       /* [22] */
        /*
         * 写数据parity错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int par_wd_int_mask         : 1;       /* [23] */
        /* crc rdata error int mask */
        unsigned int crc_rderr_int_mask      : 1;       /* [24] */
        /*
         * wsram多比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int wsram_merr_int_mask     : 1;       /* [25] */
        /*
         * oscillator超出阀值中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int osc_o_ovth_int_mask     : 1;       /* [26] */
        /*
         * oscillator超出阀值中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int osc_i_ovth_int_mask     : 1;       /* [27] */
        /* rcmdre多bit中断屏蔽使能。         1：屏蔽中断；                      0：使能中断。 */
        unsigned int rcmdre_merr_int_mask    : 1;       /* [28] */
        /* phy多bit中断屏蔽使能。           1：屏蔽使能；                   0：使能中断。 */
        unsigned int phyram_merr_int_mask    : 1;       /* [29] */
        /* uceram多bit中断屏蔽使能。           1：屏蔽使能；                   0：使能中断。 */
        unsigned int uceram_merr_int_mask    : 1;       /* [30] */
        /* link ecc 2 bit中断屏蔽使能。           1：屏蔽使能；                   0：使能中断。 */
        unsigned int lecc_merr_int_mask      : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_intmsk0_u;

/* define the union ddrc_intmsk1_u */
typedef union {
    struct {
        /*
         * lp ddr 器件温度轮询更新中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int tmon_upd_int_mask       : 8;       /* [7:0] */
        /*
         * oscillator读取中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int osc_o_rd_int_mask       : 1;       /* [8] */
        /*
         * oscillator读取中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int osc_i_rd_int_mask       : 1;       /* [9] */
        /*
         * ddr flux统计周期到达中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int flux_int_mask           : 1;       /* [10] */
        /*
         * ddr load统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stacmd_min_int_mask     : 1;       /* [11] */
        /*
         * ddr load统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stacmd_max_int_mask     : 1;       /* [12] */
        /*
         * ddr 数据统计周期到达或下溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stadat_min_int_mask     : 1;       /* [13] */
        /*
         * ddr 数据统计上溢中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int stadat_max_int_mask     : 1;       /* [14] */
        /*
         * rmw buf wsram单比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int rmw_wsram_serr_int_mask : 1;       /* [15] */
        /*
         * rmw buf wsram多比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int rmw_wsram_derr_int_mask : 1;       /* [16] */
        /*
         * wsram单比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int wsram_serr_int_mask     : 1;       /* [17] */
        /*
         * sbram单比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int sbram_serr_int_mask     : 1;       /* [18] */
        /*
         * rpram单比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int rpram_serr_int_mask     : 1;       /* [19] */
        /*
         * recram单比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int recram_serr_int_mask    : 1;       /* [20] */
        /*
         * group buffer模块 sram单比特错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         */
        unsigned int gbram_serr_int_mask     : 1;       /* [21] */
        /* rcmdre单bit中断屏蔽使能。
        1：屏蔽中断；
        0：使能中断。 */
        unsigned int rcmdre_serr_int_mask    : 1;       /* [22] */
        /* phyram单bit中断屏蔽使能。
        1：屏蔽使能；
        0：使能中断。 */
        unsigned int phyram_serr_int_mask    : 1;       /* [23] */
        /* uceram单bit中断屏蔽使能。
        1：屏蔽使能；
        0：使能中断
        */
        unsigned int uceram_serr_int_mask    : 1;       /* [24] */
        /*
         ddr 带宽统计周期到达或下溢中断屏蔽使能。
        */
        unsigned int staflux_min_int_mask    : 1;       /* [25] */
        unsigned int staflux_max_int_mask    : 1;       /* [26] */
         /* ddr 器件返回alert并且打开rec重传功能（ca parity或者写crc检查失败）错误中断屏蔽使能。
         * 1：屏蔽中断；
         * 0：使能中断。
         * 注意：在使能crc功能不使能ca parity功能将不能产生这个中断。
         */
        unsigned int alert_rec_int_mask      : 1;       /* [27] */
        /*
         * link ecc模块单bit错误中断屏蔽使能。
         * 1：屏蔽使能；                   0：使能中断。
         */
        unsigned int lecc_serr_int_mask      : 1;       /* [28] */
        /*
         * uce告知系统有严重事件需要系统处理中断屏蔽使能。
         * 1：屏蔽使能；                   0：使能中断。
         */
        unsigned int uce_int_sys_fatal_int_mask : 1;       /* [29] */
        /*
         * uce告知系统有普通事件需要系统处理中断屏蔽使能。
         * 1：屏蔽使能；                   0：使能中断。
         */
        unsigned int uce_int_sys_int_mask    : 1;       /* [30] */
        /*
         * uce告诉系统watch dog复位请求中断屏蔽使能
         * 1：屏蔽使能；                   0：使能中断。
         */
        unsigned int uce_wdog_rst_int_mask   : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_intmsk1_u;

/* define the union ddrc_rint0_u */
typedef union {
    struct {
        /*
         * ddrphy 读数据超时原始中断。写1中断清除
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int rdtimeout_rint          : 1;       /* [0] */
        /*
         * ddr aref命令错误原始中断。写1中断清除
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int aref_alarm_rint         : 1;       /* [1] */
        /* oscillator的runtime count溢出中断。写1清除。 */
        unsigned int osc_o_overflow_rint     : 1;       /* [2] */
        /* oscillator的runtime count溢出中断。写1清除。 */
        unsigned int osc_i_overflow_rint     : 1;       /* [3] */
        /*
         * sbram多比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int sbram_merr_rint         : 1;       /* [4] */
        /*
         * recram单比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int recram_merr_rint        : 1;       /* [5] */
        /*
         * rpram多比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int rpram_merr_rint         : 1;       /* [6] */
        /* rec double error interrupt,写1清除。 */
        unsigned int rec_derr_rint           : 1;       /* [7] */
        /* rec address collision interrupt,写1清除。 */
        unsigned int rec_col_rint            : 1;       /* [8] */
        /* rec unsupport command interrupt,写1清除。 */
        unsigned int rec_unsup_rint          : 1;       /* [9] */
        /* group buffer模块 ram多比特错误中断。写1中断清除。 */
        unsigned int gbram_merr_rint         : 1;       /* [10] */
        /*
         * 读数据parity错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int par_rd_rint             : 1;       /* [11] */
        /*
         * lp ddr 器件温度轮询异常中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int tmon_err_rint           : 8;       /* [19:12] */
        /*
         * 访问disable rank中断。写1中断清除
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int dis_rnk_rint            : 1;       /* [20] */
        /*
         * 自刷新接口有命令访问中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int sref_err_rint           : 1;       /* [21] */
        /*
         * ddr dddr 器件返回alert（ca parity或者写crc检查失败）验错误中断。
         * 注意：在使能crc功能不使能ca parity功能将不能产生这个中断。
         */
        unsigned int alert_rint              : 1;       /* [22] */
        /*
         * 写数据parity错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int par_wd_rint             : 1;       /* [23] */
        /* crc rdata error interrupt,写1清除。 */
        unsigned int crc_rderr_rint          : 1;       /* [24] */
        /*
         * wsram多比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int wsram_merr_rint         : 1;       /* [25] */
        /* oscillator超出阀值中断。写1中断清除。 */
        unsigned int osc_o_ovth_rint         : 1;       /* [26] */
        /* oscillator超出阀值中断。写1中断清除。 */
        unsigned int osc_i_ovth_rint         : 1;       /* [27] */
        /* rcmdre多bit中断。写1中断清除。 */
        unsigned int rcmdre_merr_rint        : 1;       /* [28] */
        /* phyram多bit中断。写1中断清除。 */
        unsigned int phyram_merr_rint        : 1;       /* [29] */
        /* uceram多bit中断。写1中断清除。 */
        unsigned int uceram_merr_rint        : 1;       /* [30] */
        /* link ecc2bit错误中断。写1中断清除 */
        unsigned int lecc_merr_rint          : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_rint0_u;

/* define the union ddrc_rint1_u */
typedef union {
    struct {
        /* lp ddr 器件温度轮询更新中断。写1中断清除。 */
        unsigned int tmon_upd_rint           : 8;       /* [7:0] */
        /* oscillator读取中断。写1中断清除。 */
        unsigned int osc_o_rd_rint           : 1;       /* [8] */
        /* oscillator读取中断。写1中断清除。 */
        unsigned int osc_i_rd_rint           : 1;       /* [9] */
        /* ddr flux统计周期到达中断。写1中断清除。 */
        unsigned int flux_rint               : 1;       /* [10] */
        /* ddr load统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stacmd_min_rint         : 1;       /* [11] */
        /* ddr load超出阀值中断(上溢）。写1中断清除 */
        unsigned int stacmd_max_rint         : 1;       /* [12] */
        /* ddr 数据统计周期到达中断或超出阀值中断(下溢）。写1中断清除 */
        unsigned int stadat_min_rint         : 1;       /* [13] */
        /* ddr 数据统计超出阀值中断(上溢）。写1中断清除 */
        unsigned int stadat_max_rint         : 1;       /* [14] */
        /*
         * rmw wsram单比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int rmw_wsram_serr_rint     : 1;       /* [15] */
        /*
         * rmw wsram多比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int rmw_wsram_derr_rint     : 1;       /* [16] */
        /*
         * wsram单比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int wsram_serr_rint         : 1;       /* [17] */
        /*
         * sbram单比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int sbram_serr_rint         : 1;       /* [18] */
        /*
         * rpram多比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int rpram_serr_rint         : 1;       /* [19] */
        /*
         * recram单比特错误中断。写1中断清除。
         * 注意：该寄存器不带复位端，如果要使用该中断，上电后需通过写1来清0。
         */
        unsigned int recram_serr_rint        : 1;       /* [20] */
        /* group buffer模块单比特错误中断。写1中断清除。 */
        unsigned int gbram_serr_rint         : 1;       /* [21] */
        /* rcmdre单bit中断。写1中断清除。 */
        unsigned int rcmdre_serr_rint        : 1;       /* [22] */
        /* phyram单bit中断。写1中断清除。 */
        unsigned int phyram_serr_rint        : 1;       /* [23] */
        /* uceram单bit中断。写1中断清除。 */
        unsigned int uceram_serr_rint        : 1;       /* [24] */
        unsigned int staflux_min_rint        : 1;       /* [25] */
        unsigned int staflux_max_rint        : 1;       /* [26] */
        /*
         * ddr dddr 器件返回alert并且打开rec功能（ca parity或者写crc检查失败）验错误中断，
         * 此时由于rec功能存在会进行重传处理，为非严重中断。
         * 注意：在使能crc功能不使能ca parity功能将不能产生这个中断。
         */
        unsigned int alert_rec_rint          : 1;       /* [27] */
        /* link ecc单bit错误中断。写1中断清除 */
        unsigned int lecc_serr_rint          : 1;       /* [28] */
        /* uce告知系统有严重事件需要系统处理。 */
        unsigned int uce_int_sys_fatal_rint  : 1;       /* [29] */
        /* uce告知系统有普通事件需要系统处理。 */
        unsigned int uce_int_sys_rint        : 1;       /* [30] */
        /* uce告诉系统watch dog复位请求 */
        unsigned int uce_wdog_rst_rint       : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_rint1_u;

/* define the union ddrc_intsts0_u */
typedef union {
    struct {
        /* ddrphy 读数据超时中断。 */
        unsigned int rdtimeout_intsts        : 1;       /* [0] */
        /* ddr aref命令错误中断。 */
        unsigned int aref_alarm_intsts       : 1;       /* [1] */
        /* oscillator run time count溢出中断。 */
        unsigned int osc_o_overflow_intsts   : 1;       /* [2] */
        /* oscillator run time count溢出中断。 */
        unsigned int osc_i_overflow_intsts   : 1;       /* [3] */
        /* sbram多比特错误中断。 */
        unsigned int sbram_merr_intsts       : 1;       /* [4] */
        /* recram多比特错误中断。 */
        unsigned int recram_merr_intsts      : 1;       /* [5] */
        /* rpram多比特错误中断。 */
        unsigned int rpram_merr_intsts       : 1;       /* [6] */
        /* rec double error interrupt */
        unsigned int rec_derr_intsts         : 1;       /* [7] */
        /* rec address collision interrupt */
        unsigned int rec_col_intsts          : 1;       /* [8] */
        /* rec unsupport command interrupt */
        unsigned int rec_unsup_intsts        : 1;       /* [9] */
        /* group buffer模块多比特错误中断。 */
        unsigned int gbram_merr_intsts       : 1;       /* [10] */
        /* 读数据parity错误中断。 */
        unsigned int par_rd_intsts           : 1;       /* [11] */
        /* lp ddr 器件温度轮询异常中断。 */
        unsigned int tmon_err_intsts         : 8;       /* [19:12] */
        /* 访问disable rank中断。 */
        unsigned int dis_rnk_intsts          : 1;       /* [20] */
        /* 自刷新接口有命令访问中断。 */
        unsigned int sref_err_intsts         : 1;       /* [21] */
        /*
         * ddr ddr 器件返回alert（ca parity或者写crc检查失败）错误中断。
         * 注意：在使能crc功能不使能ca parity功能将不能产生这个中断。
         */
        unsigned int alert_intsts            : 1;       /* [22] */
        /* 写数据parity错误中断。 */
        unsigned int par_wd_intsts           : 1;       /* [23] */
        /* crc rdata error interrupt */
        unsigned int crc_rderr_intsts        : 1;       /* [24] */
        /* wsram多比特错误中断。 */
        unsigned int wsram_merr_intsts       : 1;       /* [25] */
        /* oscillator超出阀值中断。 */
        unsigned int osc_o_ovth_intsts       : 1;       /* [26] */
        /* oscillator超出阀值中断。 */
        unsigned int osc_i_ovth_intsts       : 1;       /* [27] */
        /* rcmdre多bit中断。 */
        unsigned int rcmdre_merr_intsts      : 1;       /* [28] */
        /* phyram多bit中断。 */
        unsigned int phyram_merr_intsts      : 1;       /* [29] */
        /* uceram多bit中断。 */
        unsigned int uceram_merr_intsts      : 1;       /* [30] */
        /* link ecc 2 bit错误中断 */
        unsigned int lecc_merr_intsts        : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_intsts0_u;

/* define the union ddrc_intsts1_u */
typedef union {
    struct {
        /* lp ddr 器件温度轮询更新中断。 */
        unsigned int tmon_upd_intsts         : 8;       /* [7:0] */
        /* oscillator读取中断。 */
        unsigned int osc_o_rd_intsts         : 1;       /* [8] */
        /* oscillator读取中断。 */
        unsigned int osc_i_rd_intsts         : 1;       /* [9] */
        /* ddr flux统计周期到达中断 */
        unsigned int flux_intsts             : 1;       /* [10] */
        /* ddr load统计周期到达或下溢中断。 */
        unsigned int stacmd_min_intsts       : 1;       /* [11] */
        /* ddr load统计上溢中断。 */
        unsigned int stacmd_max_intsts       : 1;       /* [12] */
        /* ddr 数据统计周期到达或下溢中断。 */
        unsigned int stadat_min_intsts       : 1;       /* [13] */
        /* ddr 数据统计上溢中断。 */
        unsigned int stadat_max_intsts       : 1;       /* [14] */
        /* rmw_buf wsram的单比特错误 */
        unsigned int rmw_wsram_serr_intsts   : 1;       /* [15] */
        /* rmw_buf wsram的多比特错误 */
        unsigned int rmw_wsram_derr_intsts   : 1;       /* [16] */
        /* wsram单比特错误中断。 */
        unsigned int wsram_serr_intsts       : 1;       /* [17] */
        /* sbram单比特错误中断。 */
        unsigned int sbram_serr_intsts       : 1;       /* [18] */
        /* rpram单比特错误中断。 */
        unsigned int rpram_serr_intsts       : 1;       /* [19] */
        /* recram单比特错误中断。 */
        unsigned int recram_serr_intsts      : 1;       /* [20] */
        /* group buffer模块单比特错误中断。 */
        unsigned int gbram_serr_intsts       : 1;       /* [21] */
        /* rcmdre单bit中断状态。 */
        unsigned int rcmdre_serr_intsts      : 1;       /* [22] */
        /* phyram单bit中断状态。 */
        unsigned int phyram_serr_intsts      : 1;       /* [23] */
        /* uceram单bit中断状态。 */
        unsigned int uceram_serr_intsts      : 1;       /* [24] */
        /* ddr 带宽统计周期到达或下溢中断。 */
        unsigned int staflux_min_intsts      : 1;       /* [25] */
        unsigned int staflux_max_intsts      : 1;       /* [26] */
        /*
         * ddr ddr 器件返回alert同时打开rec功能（ca parity或者写crc检查失败）错误中断。此时由于有rec重传功能，中断为非严重中断。
         * 注意：在使能crc功能不使能ca parity功能将不能产生这个中断。
         */
        unsigned int alert_rec_intsts        : 1;       /* [27] */
        /* link ecc 1 bit错误中断 */
        unsigned int lecc_serr_intsts        : 1;       /* [28] */
        /* uce告知系统有严重事件需要系统处理中断状态。 */
        unsigned int uce_int_sys_fatal_intsts : 1;       /* [29] */
        /* uce告知系统有普通事件需要系统处理中断状态。 */
        unsigned int uce_int_sys_intsts      : 1;       /* [30] */
        /* uce告诉系统watch dog复位请求中断状态。 */
        unsigned int uce_wdog_rst_intsts     : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_intsts1_u;

#endif /* __DMC_REG_OPE1_C_UNION_DEFINE2_H__ */