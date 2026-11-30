// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DMC_REG_OPE2_C_UNION_DEFINE_H__
#define __DMC_REG_OPE2_C_UNION_DEFINE_H__

#include "dmc_reg_ope2_c_union_define3.h"
#include "dmc_reg_ope2_c_union_define5.h"


/*
 * define register union
 */
/* define the union ddrc_his_dfx_inf_clr_u */
typedef union {
    struct {
        /*
         * sram错误地址清除信号。
         * 此寄存器对于wsram/phyram/rpram/sbram/recram/rcmdre出错地址清零
         */
        unsigned int sram_err_addr_clr       : 1;       /* [0] */
        unsigned int reserved0               : 13;      /* [13:1] */
        /* 时钟计数器的清除信号 */
        unsigned int clk1x_num_clear         : 1;       /* [14] */
        /* sref出错命令信息的清除信号。       1：清除sref出错命令信息；
         0：保留 */
        unsigned int sref_err_clr            : 1;       /* [15] */
        /*
         * row hammer出错命令信息的清除信号
         * 1：清除rfm_alarm出错命令信息；
         * 0：保留                                   注意：
         * 1)使用该信号前需要打开全局时钟门控global_clkon。
         * 2)使用该信号前需要软件查询出错rank的所有bank对应raa_cnt，
         * 所有raa_cnt需均已降到icfg_raa_alarm_num以下，确保错误均解决
         */
        unsigned int rfm_err_clr             : 1;       /* [16] */
        /*
         * 解扰时，指示读返回数据未hit信息清除信号：
         * 1'b1：对rdata_no_hit清零；
         * 1'b0：不对rdata_no_hit清零；
         */
        unsigned int rdata_no_hit_clr        : 1;       /* [17] */
        /*
         * read parity出错信息的清除信号
         * 1：清除read parity出错信息；
         * 0：保留
         */
        unsigned int par_rd_err_clr          : 1;       /* [18] */
        /*
         * write parity出错信息的清除信号
         * 1：清除write parity出错信息；
         * 0：保留
         */
        unsigned int par_wd_err_clr          : 1;       /* [19] */
        /*
         * 清除dmc_cmd_addr_find的状态
         * 1：清除状态
         * 0：保留
         */
        unsigned int dmc_cmd_addr_find_clr   : 1;       /* [20] */
        unsigned int reserved1               : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} ddrc_his_dfx_inf_clr_u;

/* define the union ddrc_cfg_sfc_ptr_u */
typedef union {
    struct {
        /*
         * sfc cmd que的读指针。每从ddrc_cfg_sfc_addr0中读取一个数据，则读指针会自动加1。也可以通过软件改写该读指针，
         用于读取指定的queue的位置。
         * 注意：该指针的位宽由queue的深度决定，比如queue的深度为16时，该寄存器域的有效位宽为4bit.
         */
        unsigned int sfc_que_rptr            : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_sfc_ptr_u;

/* define the union ddrc_pmu_version_u */
typedef union {
    struct {
        /* 保留 */
        unsigned int pmu_version             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_pmu_version_u;

/* define the union ddrc_ref_org_rate_u */
typedef union {
    struct {
        /* 记录器件的原始tmon信息。每个rank对应8bit。 */
        unsigned int tmon_org_rate           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_ref_org_rate_u;

/* define the union ddrc_ref_org_rate1_u */
typedef union {
    struct {
        /* 仅x8器件使用，记录x8颗粒高byte器件的原始tmon信息。每个rank对应8bit。 */
        unsigned int tmon_org_rate1          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_ref_org_rate1_u;

/* define the union ddrc_ref_rate_u */
typedef union {
    struct {
        /* 经tmon后的刷新率。每个rank对应8bit. */
        unsigned int tmon_rf_rate            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_ref_rate_u;

/* define the union ddrc_his_tmon_err_u */
typedef union {
    struct {
        /*
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_rank0          : 8;       /* [7:0] */
        /*
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_rank1          : 8;       /* [15:8] */
        /*
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_rank2          : 8;       /* [23:16] */
        /*
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_rank3          : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_his_tmon_err_u;

/* define the union ddrc_his_tmon_err_bf_u */
typedef union {
    struct {
        /* 从lpddr4/lpddr5读取的rank0的异常温度值的前一次的刷新率的值。 */
        unsigned int tmon_err_rank0_bf       : 8;       /* [7:0] */
        /* 从lpddr4/lpddr5读取的rank0的异常温度值的前一次的刷新率的值。 */
        unsigned int tmon_err_rank1_bf       : 8;       /* [15:8] */
        /* 从lpddr4/lpddr5读取的rank0的异常温度值的前一次的刷新率的值。 */
        unsigned int tmon_err_rank2_bf       : 8;       /* [23:16] */
        /* 从lpddr4/lpddr5读取rank1的异常温度值的前一次的刷新率的值。 */
        unsigned int tmon_err_rank3_bf       : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_his_tmon_err_bf_u;

/* define the union ddrc_his_tmon_err_xh8_u */
typedef union {
    struct {
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_x8h_rank0      : 8;       /* [7:0] */
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_x8h_rank1      : 8;       /* [15:8] */
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_x8h_rank2      : 8;       /* [23:16] */
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取的异常温度值。
         * 记录第一次错误的值，当温度错误中断清空以后，重新记录下一次异常值。
         */
        unsigned int tmon_err_x8h_rank3      : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_his_tmon_err_xh8_u;

/* define the union ddrc_his_tmon_err_x8h_bf_u */
typedef union {
    struct {
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取的rank0的异常温度值的前一次的刷新率的值。
         */
        unsigned int tmon_err_x8h_rank0_bf   : 8;       /* [7:0] */
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取的rank0的异常温度值的前一次的刷新率的值。
         */
        unsigned int tmon_err_x8h_rank1_bf   : 8;       /* [15:8] */
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取的rank0的异常温度值的前一次的刷新率的值。
         */
        unsigned int tmon_err_x8h_rank2_bf   : 8;       /* [23:16] */
        /*
         * 【仅lpddr4/5】
         * 仅x8器件使用，记录x8颗粒高byte器件的tmon信息。
         * 从lpddr4/lpddr5读取rank1的异常温度值的前一次的刷新率的值。
         */
        unsigned int tmon_err_x8h_rank3_bf   : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_his_tmon_err_x8h_bf_u;

/* define the union ddrc_sram_err_addr0_u */
typedef union {
    struct {
        unsigned int reserved                : 16;      /* [15:0] */
        /*
         * wsram_err_addr为wsram出现单bit或者多bit错误时的sram地址。
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int wsram_err_addr          : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_sram_err_addr0_u;

/* define the union ddrc_sram_err_addr1_u */
typedef union {
    struct {
        /*
         * sbram_err_addr为sbram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int sbram_err_addr          : 10;      /* [9:0] */
        unsigned int reserved0               : 1;       /* [10] */
        /*
         * rpram_err_addr为rpram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int rpram_err_addr          : 10;      /* [20:11] */
        unsigned int reserved1               : 1;       /* [21] */
        /*
         * phyram_err_addr为phyram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int phyram_err_addr         : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_sram_err_addr1_u;

/* define the union ddrc_sram_err_addr2_u */
typedef union {
    struct {
        /*
         * rcmdre_err_addr为rcmdre出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int rcmdre_err_addr         : 16;      /* [15:0] */
        /*
         * recram_err_addr为recram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int recram_err_addr         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_sram_err_addr2_u;

/* define the union ddrc_cfg_ram_clr_u */
typedef union {
    struct {
        /*
         * wsram_clr是ws sram清零控制信号    1：清零；                          0：不清零。
         * 注意：此sram清零完成后，此bit会自动完成清零操作。
         */
        unsigned int wsram_clr               : 1;       /* [0] */
        /*
         * allram_clr是所有sram清零控制信号   1：清零；                          0：不清零。
         * 注意：所有sram清零完成后，此bit会自动完成清零操作。
         */
        unsigned int allram_clr              : 1;       /* [1] */
        /*
         * matstatram_clr是mat stat下dstcntram、dstrowram、fgcntram、fgrowram清零控制信号    1：清零；                          0：不清零。
         * 注意：此sram清零完成后，此bit会自动完成清零操作。
         */
        unsigned int matstatram_clr          : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_cfg_ram_clr_u;

/* define the union ddrc_his_dat_sum_u */
typedef union {
    struct {
        /* 当前dmc暂存数据统计的值按周期累积，单次触发模式下，溢出保持，连续触发模式下和阈值触发模式下，溢出卷绕 */
        unsigned int dmc_dat_sum             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dat_sum_u;

/* define the union ddrc_ctrl_stadat_u */
typedef union {
    struct {
        /*
         * ddr数据统计使能。
         * 1：使能；
         * 0：禁止。
         *  注意：在stat_mode=0时，此位使能表示性能统计寄存器将开始循环计数。在dat_stat_mode=1时，完成一次统计之后，该位自动清零
         */
        unsigned int dat_stat_en             : 1;       /* [0] */
        /*
         * dmc流量计数的命令类型
         * 11：默认，读写命令都统计
         * 10：只统计写命令
         * 01：只统计读命令
         */
        unsigned int dat_stat_cmd_mode       : 2;       /* [2:1] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_ctrl_stadat_u;

/* define the union ddrc_cfg_stadat_u */
typedef union {
    struct {
        /*
         * 数据统计周期。
         * 0x0~0x1：无效配置。
         * 0x2～0xfffffff：统计周期。
         * 实际统计周期为dat_stat_prd*16*tclk（tclk为dmc clk1x时钟周期）。
         * 注意：此配置只在dat_stat_mode=2'b01或2'b10时有效。当dat_stat_mode=0的连续统计模式下，数据统计相关计数器会一直计数。
         */
        unsigned int dat_stat_prd            : 28;      /* [27:0] */
        /*
         * 数据统计模式。
         * 2'b00：连续触发模式。数据统计相关计数器连续计数。可保证连续统计模式下，1s内统计不溢出（1ghzmhz）。
         * 2'b01：单次触发模式。统计时间计满dat_stat_prd后，统计结果保持，并停止统计。
         * 2'b10：基于阈值触发。当统计周期到达后，如果在规定的阈值范围内，则不上报中断，同时重新启动一次统计，直到超出规定的阈值范
         *
         * 围，并上报中断。超出阈值范围后停止计数。
         * 注意：在dat_stat_mode为2'b01和2'b10时，当统计值溢出后保持；在dat_stat_mode为2'b00时，统计值溢出后会回绕。
         */
        unsigned int dat_stat_mode           : 2;       /* [29:28] */
        /*
         * 流量统计归一化配置：
         * 1'b1：读写访问流量为1个128bit时，流量统计按照2个128bit数据量去统计；
         * 1'b0：正常按照访问length+1进行统计
         */
        unsigned int stadat_uni              : 1;       /* [30] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_stadat_u;

/* define the union ddrc_cfg_datmin_u */
typedef union {
    struct {
        /*
         * 数据统计阈值寄存器，当命令小于或等于该阈值时，上报中断。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_dat_min             : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_datmin_u;

/* define the union ddrc_cfg_datmax_u */
typedef union {
    struct {
        /*
         * 数据统计阈值寄存器，当命令在大于或等于该阈值时，上报中断。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_dat_max             : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_datmax_u;

/* define the union ddrc_cfg_datth_u */
typedef union {
    struct {
        /* 阈值触发模式下，向下调频计数的次数。其中每次为dat_stat_prd所配置的周期数。 */
        unsigned int dmc_dat_minth           : 8;       /* [7:0] */
        /* 阈值触发模式下，向上调频计数的次数。其中每次为dat_stat_prd所配置的周期数。 */
        unsigned int dmc_dat_maxth           : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_datth_u;

/* define the union ddrc_cfg_dat_scmax_u */
typedef union {
    struct {
        /*
         * 当在dmc_dat_minth次计数中的数值低于设定的阈值，并且任何一次没有高于dmc_dat_scmax的，则向下调频。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_dat_scmax           : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_dat_scmax_u;

/* define the union ddrc_ctrl_stacmd_u */
typedef union {
    struct {
        /*
         * ddr负载统计使能。
         * 1：使能；
         * 0：禁止。
         *  注意：在stat_mode=0时，此位使能表示性能统计寄存器将开始循环计数。在load_stat_mode=1时，完成一次统计之后，该
         * 位自动清零
         */
        unsigned int load_stat_en            : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_ctrl_stacmd_u;

/* define the union ddrc_cfg_stacmd_u */
typedef union {
    struct {
        /*
         * 负载统计周期。
         * 0x0~0x1：无效配置。
         * 0x2～0xfffffff：统计周期。
         * 实际统计周期为load_stat_prd*16*tclk（tclk为dmc clk1x时钟周期）。
         * 注意：此配置只在load_stat_mode=2'b01或2'b10时有效。当load_stat_mode=0的连续统计模式下，性能统计相关计数器会
         * 一直计数。
         */
        unsigned int load_stat_prd           : 28;      /* [27:0] */
        /*
         * 负载统计模式。
         * 2'b00：连续触发模式。负载统计相关计数器连续计数。可保证连续统计模式下，1s内统计不溢出（1ghzmhz）。
         * 2'b01：单次触发模式。统计时间计满load_stat_prd后，统计结果保持，并停止统计。
         * 2'b10：基于阈值触发。当统计周期到达后，如果在规定的阈值范围内，则不上报中断，同时重新启动一次统计，
         * 直到超出规定的阈值范围，并上报中断。超出阈值范围后停止计数。
         * 注意：如果负载统计的结果超出最大计数范围，则会溢出后回绕。
         */
        unsigned int load_stat_mode          : 2;       /* [29:28] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_stacmd_u;

/* define the union ddrc_cfg_cmdmin_u */
typedef union {
    struct {
        /*
         * 命令统计阈值寄存器，当命令小于或等于该阈值时，上报中断。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_cmd_min             : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_cmdmin_u;

/* define the union ddrc_cfg_cmdmax_u */
typedef union {
    struct {
        /*
         * 命令统计阈值寄存器，当命令在大于或等于该阈值时，上报中断。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_cmd_max             : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_cmdmax_u;

/* define the union ddrc_cfg_cmdth_u */
typedef union {
    struct {
        /* 阈值触发模式下，向下调频计数的次数。其中每次为load_stat_prd所配置的周期数。 */
        unsigned int dmc_cmd_minth           : 8;       /* [7:0] */
        /* 阈值触发模式下，向上调频计数的次数。其中每次为load_stat_prd所配置的周期数。 */
        unsigned int dmc_cmd_maxth           : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_cmdth_u;

/* define the union ddrc_cfg_cmd_scmax_u */
typedef union {
    struct {
        /*
         * 当在dmc_cmd_minth次计数中的数值低于设定的阈值，并且任何一次没有高于dmc_cmd_scmax的，则向下调频。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_cmd_scmax           : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_cmd_scmax_u;

/* define the union ddrc_ctrl_perf_u */
typedef union {
    struct {
        /*
         * 性能统计使能。
         * 1：使能；
         * 0：禁止。
         *  注意：在perf_mode=0时，此位使能表示性能统计寄存器将开始循环计数。在perf_mode=1时，完成一次统计之后，该位自动清零
         */
        unsigned int perf_en                 : 1;       /* [0] */
        /*
         * 低功耗统计使能。
         * 1：使能；
         * 0：禁止。
         *  注意：在power_stat_mode=0时，此位使能表示低功耗统计寄存器将开始循环计数。在power_stat_mode=1时，完成一次统计
         * 之后，该位自动清零
         */
        unsigned int power_stat_en           : 1;       /* [1] */
        /*
         * 计数器选择：
         * 1'b0:统计周期计数器只在clk1x时钟域下计数；
         * 1'b1:统计周期计数器只在低频时钟域下(19.2mhz)计数。
         * 注意：此计数器只包括流量统计和负载统计，对于其它统计不包含。
         */
        unsigned int prd_sel                 : 1;       /* [2] */
        /*
         * 19.2mhz时钟域下计数时，统计周期计数器需要计数到此值，才能唤醒clk1x时钟。
         * 注意：低频计数时，dat_stat_prd和load_stat_prd的值必须远大于wup_val，预期dat_stat_prd和load_stat_prd的最小值为1ms。
         * 注意：wup_val的配置值需要最小比clr_prd_val大1，因为计数器在19.2mhz下计数的，所以此处的1，即1个19.2mhz时钟周期。
         */
        unsigned int wup_val                 : 4;       /* [6:3] */
        /*
         * 19.2mhz时钟域下计数时，统计周期计数器需要计数此值，才能对clk1x时钟域下计数器置1，从而上报中断。
         * 注意：低频计数时，dat_stat_prd和load_stat_prd的值必须远大于clr_prd_cnt，wup_val的配置值需要最小比clr_prd_val大1
         * ；另外dat_stat_prd和load_stat_prd的最小值为1ms。
         * 注意：wup_val的配置值需要最小比clr_prd_val大1，因为计数器在19.2mhz下计数的，所以此处的1，即1个19.2mhz时钟周期。
         */
        unsigned int clr_prd_val             : 4;       /* [10:7] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_ctrl_perf_u;

/* define the union ddrc_cfg_perf_u */
typedef union {
    struct {
        /*
         * 性能统计周期。
         * 0x0~0x1：无效配置。
         * 0x2～0xfffffff：统计周期。
         * 实际统计周期为perf_prd*16*tclk（tclk为dmc clk1x时钟周期）。
         * 注意：此配置只在perf_mode=1时有效。当perf_mode=0的连续统计模式下，性能统计相关计数器会一直计数。
         */
        unsigned int perf_prd                : 28;      /* [27:0] */
        /*
         * 性能统计模式。
         * 0：连续触发模式。性能统计相关计数器连续计数。可保证在连续统计模式下，1s内统计不溢出（1ghzmhz）。
         * 1：单次触发模式。性能统计时间计满perf_prd后，统计结果保持，并停止统计。
         * 注意：当统计值溢出后保持。
         */
        unsigned int perf_mode               : 1;       /* [28] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_perf_u;

/* define the union ddrc_cfg_staid0_u */
typedef union {
    struct {
        /*
         * 配置对指定的id，进行性能统计。与sta_idmask和sta_midmask配合使用。
         * 注意：这个寄存器只有id部分，而mid相对于id是在高位部分，和sta_mid配合使用，即指定的总id应该为{sta_mid,sta_id}。
         * 另外，该寄存器的位宽由id_width决定。超出部分为只读。使用的时候需要配置多少bit就配置多少bit,32bit是有一部分bit位为
         * 将来id位宽增加预留的
         */
        unsigned int sta_id                  : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_staid0_u;

/* define the union ddrc_cfg_staid1_u */
typedef union {
    struct {
        /*
         * 配置对指定的mid，进行性能统计。与sta_idmask和sta_midmask配合使用。
         * 注意：这个寄存器只有mid部分，而mid相对于id是在高位部分，和sta_id配合使用，即指定的总id应该为{sta_mid,sta_id}。
         * 另外，该寄存器的位宽由mid_width决定。超出部分为只读。使用的时候需要配置多少bit就配置多少bit,32bit是有一部分bit
         * 位为将来mid位宽增加预留的
         */
        unsigned int sta_mid                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_staid1_u;

/* define the union ddrc_cfg_staidmsk0_u */
typedef union {
    struct {
        /*
         * 配置对指定的id屏蔽信号。
         * ddrc中的性能统计相关寄存器，仅对特定id的命令进行统计。{cmd_mid,cmd_id}&{sta_midmsk,sta_idmsk}={sta_mid,sta_id}。
         * 另外，该寄存器的位宽由id_width决定。超出部分为只读。
         */
        unsigned int sta_idmsk               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_staidmsk0_u;

/* define the union ddrc_cfg_staidmsk1_u */
typedef union {
    struct {
        /*
         * 配置对指定的mid屏蔽信号。
         * ddrc中的性能统计相关寄存器，仅对特定id的命令进行统计。{cmd_mid,cmd_id}&{sta_id_midmsk,sta_id_idmsk}=
         * {sta_mid,sta_id}。
         * 另外，该寄存器的位宽由mid_width决定。超出部分为只读。
         */
        unsigned int sta_midmsk              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_staidmsk1_u;

/* define the union ddrc_his_flux_wr_u */
typedef union {
    struct {
        /*
         * ddrc所有id的master写流量统计。在有效统计周期内计数。
         * 单位为dmc数据位宽。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int flux_wr                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_flux_wr_u;

/* define the union ddrc_his_flux_rd_u */
typedef union {
    struct {
        /*
         * ddrc所有id的master读流量统计。在有效统计周期内计数。
         * 单位为dmc数据位宽。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int flux_rd                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_flux_rd_u;

/* define the union ddrc_his_flux_wcmd_u */
typedef union {
    struct {
        /*
         * ddrc所有id的master写命令个数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int flux_wr_cmd             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_flux_wcmd_u;

/* define the union ddrc_his_flux_rcmd_u */
typedef union {
    struct {
        /*
         * ddrc所有id的master读命令个数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int flux_rd_cmd             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_flux_rcmd_u;

/* define the union ddrc_his_fluxid_wr_u */
typedef union {
    struct {
        /*
         * ddrc指定id的master写流量统计。在有效统计周期内计数。
         * 单位为dmc数据位宽。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int fluxid_wr               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_fluxid_wr_u;

/* define the union ddrc_his_fluxid_rd_u */
typedef union {
    struct {
        /*
         * ddrc指定id的master读流量统计。在有效统计周期内计数。
         * 单位为dmc数据位宽。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int fluxid_rd               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_fluxid_rd_u;

/* define the union ddrc_his_fluxid_wcmd_u */
typedef union {
    struct {
        /*
         * ddrc指定id的master写命令个数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int fluxid_wr_cmd           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_fluxid_wcmd_u;

/* define the union ddrc_his_fluxid_rcmd_u */
typedef union {
    struct {
        /*
         * ddrc指定id的master读命令个数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int fluxid_rd_cmd           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_fluxid_rcmd_u;

/* define the union ddrc_his_wlatcnt0_u */
typedef union {
    struct {
        /* ddrc指定id的写命令最小latency统计。当下一次统计开始时，清零。 */
        unsigned int wlatcnt_min             : 16;      /* [15:0] */
        /*
         * ddrc指定id的写命令最大latency统计。
         * 下一次统计开始时，清零。
         */
        unsigned int wlatcnt_max             : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_wlatcnt0_u;

/* define the union ddrc_his_wlatcnt1_u */
typedef union {
    struct {
        /*
         * 在统计周期内，指定id的写命令的latency累加值。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当一下次统计开始时，清零。
         * 注意：软件可利用(wlatcnt_all)/fluxid_wr_cmd得到指定id的写命令的平均latency。有3拍固定流水未计入
         */
        unsigned int wlatcnt_all             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_wlatcnt1_u;

/* define the union ddrc_his_rlatcnt0_u */
typedef union {
    struct {
        /*
         * ddrc指定id的读命令最小latency统计
         * 。
         * 注意：真正读最小延时为rlatcnt_min+
         * inhere_rlatcnt.
         * 如果溢出维持最大值。当下一次统计开始时，清零。
         */
        unsigned int rlatcnt_min             : 16;      /* [15:0] */
        /*
         * ddrc指定id的读命令最大latency统计。
         * 真正读最大延时为rlatcnt_max+
         * inhere_rlatcnt.
         * 如果溢出维持最大值。当下一次统计开始时，清零。
         */
        unsigned int rlatcnt_max             : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_rlatcnt0_u;

/* define the union ddrc_his_rlatcnt1_u */
typedef union {
    struct {
        /*
         * 在统计周期内，指定id的读命令的latency累加值。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。一下次统计开始时，清零。
         * 注意：软件可利用(rlatcnt_all/fluxid_rd_cmd+inhere_rlatcnt得到指定id的读命令的平均latency。有3拍固定流水未计入
         */
        unsigned int rlatcnt_all             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rlatcnt1_u;

/* define the union ddrc_his_inhere_rlat_cnt_u */
typedef union {
    struct {
        /* 表示ddrc和phy对读数据通道的固有延时;此寄存器要和rlatcnt_min,rlatcnt_max,rlatcnt_all,fluxid_rd_cmd
        配合使用得到真正的latency。 */
        unsigned int inhere_rlatcnt          : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_inhere_rlat_cnt_u;

/* define the union ddrc_his_cmd_sum_u */
typedef union {
    struct {
        /* 当前dmc暂存命令的值按周期累积，单次触发模式下，溢出保持，连续触发模式下和阈值触发模式下，溢出卷绕 */
        unsigned int dmc_cmd_sum             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_cmd_sum_u;

/* define the union ddrc_his_pre_cmd_u */
typedef union {
    struct {
        /*
         * 对master precharge命令个数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int dmc_pre_cmd             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_pre_cmd_u;

/* define the union ddrc_his_act_cmd_u */
typedef union {
    struct {
        /*
         * 对master active命令个数统计（不包括cim的act命令）。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         */
        unsigned int dmc_act_cmd             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_act_cmd_u;

/* define the union ddrc_his_bnk_chg_u */
typedef union {
    struct {
        /*
         * 对指定id的master bank切换的命令个数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         * 注意：如果要统计所有id的master,可以通过将sta_id/sta_idmask全部配置为0来实现。
         */
        unsigned int dmc_bnk_chg             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_bnk_chg_u;

/* define the union ddrc_his_rnk_chg_u */
typedef union {
    struct {
        /*
         * 对指定id的master 读写命令rank切换次数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         * 注意：如果要统计所有id的master,可以通过将sta_id/sta_idmask全部配置为0来实现。
         */
        unsigned int dmc_rnk_chg             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rnk_chg_u;

/* define the union ddrc_his_rw_chg_u */
typedef union {
    struct {
        /*
         * 对指定id的master 读写e命令切换次数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         * 注意：如果要统计所有id的master,可以通过将sta_id/sta_idmask全部配置为0来实现。
         */
        unsigned int dmc_rw_chg              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rw_chg_u;

/* define the union ddrc_his_ddr_rcmd_bl32_u */
typedef union {
    struct {
        /*
         * dram读命令个数统计。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。       ddr4：表示统计bl8的读命令个数；
         *  ddr5：分两种情况：                   1、bl32 otf模式：表示统计bl32的读命令个数；
         *         2、bl16 otf模式：表示统计bl16的读命令个数；                      lpddr4/5：表示统计bl32的读命令个数。
         *
         * hihbm:表示统计bl2的读命令的个数
         */
        unsigned int ddr_rcmd_bl32           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ddr_rcmd_bl32_u;

#endif /* __DMC_REG_OPE2_C_UNION_DEFINE_H__ */
