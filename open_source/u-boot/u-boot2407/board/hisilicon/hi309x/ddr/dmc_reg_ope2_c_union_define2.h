// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE2_C_UNION_DEFINE2_H__
#define __DMC_REG_OPE2_C_UNION_DEFINE2_H__

/* define the union ddrc_his_ddr_wcmd_bl32_u */
typedef union {
    struct {
        /*
         * dram写命令个数统计。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。       ddr4：表示统计bl8的写命令个数；
         * ddr5：分两种情况：                   1、bl32 otf模式：表示统计bl32的写命令个数；
         *          2、bl16 otf模式：表示统计bl16的写命令个数；
         *  lpddr4/5：表示统计bl32的写命令个数。
         * hihbm:表示统计bl2的写命令的个数
         */
        unsigned int ddr_wcmd_bl32           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ddr_wcmd_bl32_u;

/* define the union ddrc_his_ddr_rcmd_u */
typedef union {
    struct {
        /*
         * ddr读命令个数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int ddr_rcmd                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ddr_rcmd_u;

/* define the union ddrc_his_ddr_wcmd_u */
typedef union {
    struct {
        /*
         * ddr写命令个数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int ddr_wcmd                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ddr_wcmd_u;

/* define the union ddrc_his_ref_cmd_u */
typedef union {
    struct {
        /*
         * ddr刷新命令个数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int ref_cmd                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ref_cmd_u;

/* define the union ddrc_his_wmsk_cmd_cnt_u */
typedef union {
    struct {
        /*
         * ddr刷新命令个数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int ddr_wmsk_cmd_cnt        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_wmsk_cmd_cnt_u;

/* define the union ddrc_his_act_fg_cmd_cnt_u */
typedef union {
    struct {
        /*
         * ddr active状态下fg命令个数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int act_fg_num              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_act_fg_cmd_cnt_u;

/* define the union ddrc_his_idle_fg_cmd_cnt_u */
typedef union {
    struct {
        /*
         * ddr idle状态下fg命令个数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int idle_fg_num             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_idle_fg_cmd_cnt_u;

/* define the union ddrc_his_as_cnt_u */
typedef union {
    struct {
        /*
         * autosync命令个数。                  在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int autosync_cnt            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_as_cnt_u;

/* define the union ddrc_his_b3_cnt_u */
typedef union {
    struct {
        /*
         * cas_b3命令个数。                  在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int cb3_cnt                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_b3_cnt_u;

/* define the union ddrc_his_bcast_cnt_u */
typedef union {
    struct {
        /*
         * 广播个数。                      在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int bcast_cnt               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_bcast_cnt_u;

/* define the union ddrc_his_wx_cnt_u */
typedef union {
    struct {
        /*
         * writex命令个数。                  在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int writex_cnt              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_wx_cnt_u;

/* define the union ddrc_his_dif_bg_rdcmd0_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，只属于所有bg中的1个bg的计数器结果
           在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd0      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd0_u;

/* define the union ddrc_his_dif_bg_rdcmd1_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，属于所有bg中的2个bg的计数器结果
          在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd1      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd1_u;

/* define the union ddrc_his_dif_bg_rdcmd2_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，属于所有bg中的3个bg的计数器结果
           在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。        注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd2      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd2_u;

/* define the union ddrc_his_dif_bg_rdcmd3_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，属于所有bg中的4个bg的计数器结果
         在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，
         n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd3      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd3_u;

/* define the union ddrc_his_dif_bg_rdcmd4_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，属于所有bg中的5个bg的计数器结果   (仅ddr支持，lpddr为0)
                      在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。           注意：n可以通过配置rank_sel来选择，
         最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd4      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd4_u;

/* define the union ddrc_his_dif_bg_rdcmd5_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，属于所有bg中的6个bg的计数器结果        (仅ddr支持，lpddr为0)
                             在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。         注意：n可以通过配置rank_sel来选择，最多8个rank，
         * n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd5      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd5_u;

/* define the union ddrc_his_dif_bg_rdcmd6_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，属于所有bg中的7个bg的计数器结果    (仅ddr支持，lpddr为0)
                        在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。        注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd6      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd6_u;

/* define the union ddrc_his_dif_bg_rdcmd7_u */
typedef union {
    struct {
        /*
         * queue中所有读命令，属于所有bg中的8个bg的计数器结果    (仅ddr支持，lpddr为0)
                             在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_rdcmd7      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_rdcmd7_u;

/* define the union ddrc_his_dif_bg_wrcmd0_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，只属于所有bg中的1个bg的计数器结果
          在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd0      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd0_u;

/* define the union ddrc_his_dif_bg_wrcmd1_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，属于所有bg中的2个bg的计数器结果
          在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd1      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd1_u;

/* define the union ddrc_his_dif_bg_wrcmd2_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，属于所有bg中的3个bg的计数器结果
         在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。        注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd2      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd2_u;

/* define the union ddrc_his_dif_bg_wrcmd3_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，属于所有bg中的4个bg的计数器结果
         在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd3      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd3_u;

/* define the union ddrc_his_dif_bg_wrcmd4_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，属于所有bg中的5个bg的计数器结果 (仅ddr支持，lpddr为0)
                            在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。           注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd4      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd4_u;

/* define the union ddrc_his_dif_bg_wrcmd5_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，属于所有bg中的6个bg的计数器结果      (仅ddr支持，lpddr为0)
                              在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。         注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd5      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd5_u;

/* define the union ddrc_his_dif_bg_wrcmd6_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，属于所有bg中的7个bg的计数器结果  (仅ddr支持，lpddr为0)
                       在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。        注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd6      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd6_u;

/* define the union ddrc_his_dif_bg_wrcmd7_u */
typedef union {
    struct {
        /*
         * queue中所有写命令，属于所有bg中的8个bg的计数器结果  (仅ddr支持，lpddr为0)
            在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。          注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int dif_bg_rank_wrcmd7      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dif_bg_wrcmd7_u;

/* define the union ddrc_his_flux_sum_u */
typedef union {
    struct {
        /* 当前dmc暂存数据统计的值按周期累积，单次触发模式下，溢出保持，连续触发模式下和阈值触发模式下，溢出卷绕 */
        unsigned int dmc_flux_sum            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_flux_sum_u;

/* define the union ddrc_ctrl_staflux_u */
typedef union {
    struct {
        /*
         * ddr数据统计使能。
         * 1：使能；
         * 0：禁止。
         *  注意：在stat_mode=0时，此位使能表示性能统计寄存器将开始循环计数。在load_stat_mode=1时，完成一次统计之后，
         * 该位自动清零
         */
        unsigned int flux_stat_en            : 1;       /* [0] */
        /*
         * dmc流量计数的命令类型
         * 11：默认，读写命令都统计
         * 10：只统计写命令
         * 01：只统计读命令
         */
        unsigned int flux_stat_cmd_mode      : 2;       /* [2:1] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_ctrl_staflux_u;

/* define the union ddrc_cfg_staflux_u */
typedef union {
    struct {
        /*
         * 数据统计周期。
         * 0x0~0x1：无效配置。
         * 0x2～0xfffffff：统计周期。
         * 实际统计周期为flux_stat_prd*16*tclk（tclk为dmc clk1x时钟周期）。
         * 注意：此配置只在flux_stat_mode=2'b01或2'b10时有效。当flux_stat_mode=0的连续统计模式下，
         * 数据统计相关计数器会一直计数。
         */
        unsigned int flux_stat_prd           : 28;      /* [27:0] */
        /*
         * 数据统计模式。
         * 2'b00：连续触发模式。数据统计相关计数器连续计数。可保证连续统计模式下，1s内统计不溢出（1ghzmhz）。
         * 2'b01：单次触发模式。统计时间计满flux_stat_prd后，统计结果保持，并停止统计。
         * 2'b10：基于阈值触发。当统计周期到达后，如果在规定的阈值范围内，则不上报中断，同时重新启动一次统计，
         * 直到超出规定的阈值范围，并上报中断。超出阈值范围后停止计数。
         * 注意：在flux_stat_mode为2'b01和2'b10时，当统计值溢出后保持；在flux_stat_mode为2'b00时，统计值溢出后会回绕。
         */
        unsigned int flux_stat_mode          : 2;       /* [29:28] */
        /*
         * 流量统计归一化配置：
         * 1'b1：读写访问流量为1个128bit时，流量统计按照2个128bit数据量去统计；
         * 1'b0：正常按照访问length+1进行统计
         */
        unsigned int staflux_uni             : 1;       /* [30] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_staflux_u;

/* define the union ddrc_cfg_fluxmin_u */
typedef union {
    struct {
        /*
         * 数据统计阈值寄存器，当命令小于或等于该阈值时，上报中断。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_flux_min            : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_fluxmin_u;

/* define the union ddrc_cfg_fluxmax_u */
typedef union {
    struct {
        /*
         * 数据统计阈值寄存器，当命令在大于或等于该阈值时，上报中断。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_flux_max            : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_fluxmax_u;

/* define the union ddrc_cfg_fluxth_u */
typedef union {
    struct {
        /* 阈值触发模式下，向下调频计数的次数。其中每次为flux_stat_prd所配置的周期数。 */
        unsigned int dmc_flux_minth          : 8;       /* [7:0] */
        /* 阈值触发模式下，向上调频计数的次数。其中每次为flux_stat_prd所配置的周期数。 */
        unsigned int dmc_flux_maxth          : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_fluxth_u;

/* define the union ddrc_cfg_flux_scmax_u */
typedef union {
    struct {
        /*
         * 当在dmc_flux_minth次计数中的数值低于设定的阈值，并且任何一次没有高于dmc_flux_scmax的，则向下调频。
         * 注意：这里阈值以128为单位，即如果配置为n，则最终阈值为n*128.
         */
        unsigned int dmc_flux_scmax          : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_flux_scmax_u;

/* define the union ddrc_his_wrap_wr_num_u */
typedef union {
    struct {
        /*
         * wrap写命令个数的统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int wrap_wr_num             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_wrap_wr_num_u;

/* define the union ddrc_his_wrap_rd_num_u */
typedef union {
    struct {
        /*
         * wrap读命令个数的统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int wrap_rd_num             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_wrap_rd_num_u;

/* define the union ddrc_his_wrap_mid_u */
typedef union {
    struct {
        /* 指定的mid配置。可以通过此寄存器和wrap_mid_mask联合使用，统计指定一个或者一组mid的wrap命令个数，用法如下：
         * cmd_mid&wra_mid_msk==icfg_wrap_mid。 */
        unsigned int wrap_mid                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_wrap_mid_u;

/* define the union ddrc_his_wrap_midmsk_u */
typedef union {
    struct {
        /* mid的mask信息，为0时，mask有效。 */
        unsigned int wrap_midmsk             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_wrap_midmsk_u;

/* define the union ddrc_his_rank_asref_cnt_u */
typedef union {
    struct {
        /*
         * 进入asref时间统计(rankn)，使用power_stat_en进行统计使能。
          在power_stat_mode=1 时溢出后维持
         * 在power_stat_mode=0 时溢出后卷绕         注意：n可以通过配置rank_sel来选择，
         * 最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int rank_asref_cnt          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rank_asref_cnt_u;

/* define the union ddrc_his_allrnk_asref_cnt_u */
typedef union {
    struct {
        /*
         * 所有rank同时进入asref时间统计。使用power_stat_en进行统计使能
         * 在power_stat_mode=1 时溢出后维持
         * 在power_stat_mode=0 时溢出后卷绕
         */
        unsigned int allrnk_asref_cnt        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_allrnk_asref_cnt_u;

/* define the union ddrc_his_rank_asref_num_u */
typedef union {
    struct {
        /*
         * 进入asref次数统计(rank0)。       在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。        注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int rank_asref_num          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rank_asref_num_u;

/* define the union ddrc_his_allrnk_pd_num_u */
typedef union {
    struct {
        /*
         * 所有rank同时进入pd次数统计，使用power_stat_en进行统计使能。
         * 在power_stat_mode=1 时溢出后维持
         * 在power_stat_mode=0 时溢出后卷绕
         */
        unsigned int allrnk_pd_num           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_allrnk_pd_num_u;

/* define the union ddrc_his_rank_pd_num_u */
typedef union {
    struct {
        /*
         * 进入pd次数统计(rankn,n=0-7)，使用power_stat_en进行统计使能。         在power_stat_mode=1 时溢出后维持
         * 在power_stat_mode=0 时溢出后卷绕          注意：n可以通过配置rank_sel来选择，最多支持8个rank。
         */
        unsigned int rank_pd_num             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rank_pd_num_u;

/* define the union ddrc_ctrl_power_u */
typedef union {
    struct {
        /*
         * 低功耗统计周期。
         * 0x0~0x1：无效配置。
         * 0x2～0xfffffff：统计周期。
         * 实际统计周期为perf_prd*16*tclk（tclk为dmc clk1x时钟周期）。
         * 注意1：此配置只在power_stat_mode=1时有效。当power_stat_mode=0的连续统计模式下，低功耗统计相关计数器会一直计数。
         */
        unsigned int power_stat_prd          : 28;      /* [27:0] */
        /*
         * 低功耗统计模式。
         * 0：连续触发模式。低功耗统计相关计数器连续计数。可保证在连续统计模式下，1s内统计不溢出（1ghzmhz）。
         * 1：单次触发模式。低功耗统计时间计满power_stat_prd后，统计结果保持，并停止统计。
         * 注意：当统计值溢出后保持。
         */
        unsigned int power_stat_mode         : 1;       /* [28] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_ctrl_power_u;

/* define the union ddrc_his_lp_num_u */
typedef union {
    struct {
        /*
         * 进入lp次数统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int lp_num                  : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_lp_num_u;

/* define the union ddrc_his_bhs_tim_u */
typedef union {
    struct {
        /*
         * bhs进入时长寄存器
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int bhs_tim                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_bhs_tim_u;

/* define the union ddrc_his_bhs_num_u */
typedef union {
    struct {
        /*
         * bhs进入次数寄存器
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int bhs_num                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_bhs_num_u;

/* define the union ddrc_his_to_num_u */
typedef union {
    struct {
        /*
         * timeout生效的命令个数统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int timeout_num             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_to_num_u;

/* define the union ddrc_his_to_midmsk_u */
typedef union {
    struct {
        /* mid的mask信息，为0时，mask有效. */
        unsigned int sta_to_midmsk           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_to_midmsk_u;

/* define the union ddrc_his_to_mid_u */
typedef union {
    struct {
        /* 统计指定mid的timeout命令个数。            指定的mid配置。可以通过此寄存器和
        sta_mid_msk联合使用，统计指定一个或者一组mid的timeout命令个数，用法如下：
         cmd_mid&sta_mid_msk==icfg_sta_to_mid。 */
        unsigned int sta_to_mid              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_to_mid_u;

/* define the union ddrc_his_rhit_break_num_u */
typedef union {
    struct {
        /*
         * rowhit打断次数的统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int rhit_break_num          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rhit_break_num_u;

/* define the union ddrc_his_rowhit_num_u */
typedef union {
    struct {
        /*
         * rowhit命令个数的统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int rhit_cmd_num            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rowhit_num_u;

/* define the union ddrc_his_pbr_rank_num_u */
typedef union {
    struct {
        /*
         * pbr成功次数的统计(rankn)。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。         注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int pbr_success_rank_num    : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_pbr_rank_num_u;

/* define the union ddrc_his_pbr_cmd_rank_num_u */
typedef union {
    struct {
        /*
         * pbr命令个数的统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int pbr_num                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_pbr_cmd_rank_num_u;

#endif /* __DMC_REG_OPE2_C_UNION_DEFINE2_H__ */
