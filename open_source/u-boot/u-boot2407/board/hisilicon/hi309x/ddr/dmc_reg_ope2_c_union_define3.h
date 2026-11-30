// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE2_C_UNION_DEFINE3_H__
#define __DMC_REG_OPE2_C_UNION_DEFINE3_H__

/* define the union ddrc_his_ap_num_u */
typedef union {
    struct {
        /*
         * auto-precharge命令个数的统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int ap_num                  : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ap_num_u;

/* define the union ddrc_his_dfs_num_u */
typedef union {
    struct {
        /*
         * dfs切频次数的统计。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int dfs_num                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_dfs_num_u;

/* define the union ddrc_his_clk1x_num_u */
typedef union {
    struct {
        /*
         * dmc时钟的计数器。                 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int clk1x_num               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_clk1x_num_u;

/* define the union ddrc_his_rank_preall_num_u */
typedef union {
    struct {
        /*
         * precharge all命令的统计(rankn)。                       在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。        注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int rank_preall_num         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_rank_preall_num_u;

/* define the union ddrc_his_sref_err_num_u */
typedef union {
    struct {
        /*
         * sref_err命令个数的统计。                       在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int sref_err_num            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sref_err_num_u;

/* define the union ddrc_his_id_nm_num_u */
typedef union {
    struct {
        /*
         * id非匹配个数的统计。
         * 统计到来的读写命令不属于某个id或者某些id的个数。
         *  在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */

        unsigned int id_nmatch_num           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_id_nm_num_u;

/* define the union ddrc_his_byact_num_u */
typedef union {
    struct {
        /*
         * bypass activate命令个数的统计。
          在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int byact_num               : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_byact_num_u;

/* define the union ddrc_his_adconf_num_u */
typedef union {
    struct {
        /*
         * 地址冲突命令数量的统计。                       在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int adconf_num              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_adconf_num_u;

/* define the union ddrc_his_idconf_num_u */
typedef union {
    struct {
        /*
         * id冲突命令数量的统计。                       在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int idconf_num              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_idconf_num_u;

/* define the union ddrc_his_sr_pd_rank_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) sr power down时间，为背景功耗时间，使用power_stat_en进行统计使能。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int sr_pd_rnk_cnt           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sr_pd_rank_cnt_u;

/* define the union ddrc_his_idle_pd_rank_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) idle power down时间，为背景功耗时间，使用power_stat_en进行统计使能。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int idle_pd_rnk_cnt         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_idle_pd_rank_cnt_u;

/* define the union ddrc_his_pd_rank_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) power down时间，为背景功耗时间，使用power_stat_en进行统计使能。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int pd_rnk_cnt              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_pd_rank_cnt_u;

/* define the union ddrc_his_pd_allrnk_cnt_u */
typedef union {
    struct {
        /*
         * 所有rank同时进入power down时间，为背景功耗时间，使用power_stat_en进行统计使能。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         */
        unsigned int allrnk_pd_cnt           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_pd_allrnk_cnt_u;

/* define the union ddrc_his_act_pd_rank_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) active powe down时间。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int act_pd_rnk_cnt          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_act_pd_rank_cnt_u;

/* define the union ddrc_his_act_pd_rank_time_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) active powe down分rank统计时间。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int act_pd_rnk_time_cnt     : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_act_pd_rank_time_cnt_u;

/* define the union ddrc_his_act_npd_rank_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) active none power down时间。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int act_npd_rnk_cnt         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_act_npd_rank_cnt_u;

/* define the union ddrc_his_adpt_pd_status_u */
typedef union {
    struct {
        /* 输出pd_adpt_cnt当前计数值供软件查询。
        每次退出pd时将处于pd状态的时间与配置的几个自适应水线进行比较，
        根据比较结果对pd_adpt_cnt进行加或减操作，
        pd_adpt_cnt的计数值与初始值偏移大于等于pd_adpt_cnt_th时会进行档位切换。 */
        unsigned int pd_adpt_cnt             : 9;       /* [8:0] */
        /*
         * 自适应pd当前速度等级：
         * 00：预设档位
         * 01：快速档位
         * 10：慢速档位
         * 11：保留
         */
        unsigned int pd_speed_grade          : 2;       /* [10:9] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_his_adpt_pd_status_u;

/* define the union ddrc_his_bg_chg_num_u */
typedef union {
    struct {
        /*
         * bankgroup切换次数统计结果。
         * 对指定id的master bg切换次数统计。在有效统计周期内计数。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 当下一次统计开始时，清零。
         * 注意：如果要统计所有id的bg切换次数,可以通过将sta_id/sta_idmask全部配置为0来实现。
         */
        unsigned int dmc_bg_chg              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_bg_chg_num_u;

/* define the union ddrc_his_pre_act_cmd_cnt_u */
typedef union {
    struct {
        /*
         * pre active命令个数统计。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：此项统计内容为dmc控制器实际接收到的pre active命令个数
         */
        unsigned int pact_cmd_num            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_pre_act_cmd_cnt_u;

/* define the union ddrc_his_act_npd_rank_time_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) active none power down分rank统计时间。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int act_npd_rnk_time_cnt    : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_act_npd_rank_time_cnt_u;

/* define the union ddrc_his_pre_idle_rank_time_cnt_u */
typedef union {
    struct {
        /*
         * rankn(n=0-7) pre idle分rank统计时间。
         * 在perf_mode=1 时溢出后维持。
         * 在perf_mode=0 时溢出后卷绕。
         * 注意：n可以通过配置rank_sel来选择，最多8个rank，n的配置范围为0-7，默认为0.
         */
        unsigned int pre_idle_rnk_cnt        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_pre_idle_rank_time_cnt_u;

/* define the union ddrc_curr_status_u */
typedef union {
    struct {
        /*
         * ddrc dmc模块的忙状态寄存器。
         * 1：命令处理中；
         * 0：空闲。
         */
        unsigned int busy_dmc                : 1;       /* [0] */
        /*
         * ddrc rec 模块的忙状态寄存器。
         * 1：命令处理中；
         * 0：空闲。
         */
        unsigned int busy_rec                : 1;       /* [1] */
        /*
         * func反压主通路各rank是否已经成功。
         * 配置icfg_sref_bp_en之后查询此状态可知流程反压成功。
         * 注意,此反压只能反压主通路，对func的其他请求不能停止。
         */
        unsigned int func_bp_suc             : 8;       /* [9:2] */
        /* 除disable的rank外所有rank都bp成功。 */
        unsigned int func_bp_suc_all         : 1;       /* [10] */
        /* ddrc rec is in interrupt state after exception。 */
        unsigned int busy_rec_intr           : 1;       /* [11] */
        unsigned int reserved                : 4;       /* [15:12] */
        /*
         * ddrc func模块的忙状态寄存器。（复位处于pd状态）
         * 1：命令处理中；
         * 0：空闲。
         * 注意：这里的rank个数根据实际配置参数决定。为1表示相应的rank为busy状态。
         */
        unsigned int busy_func               : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_curr_status_u;

/* define the union ddrc_curr_func0_u */
typedef union {
    struct {
        /*
         * ddrc自刷新状态。
         * 1：自刷新状态；
         * 0：正常状态。
         * 注意：当asref_en配置为全0时，查到in_sref=0表示真正退出自刷新；
         * 否则，当asref_en不为全0，即使in_sref=0，可能当前也有rank处于自刷新状态。
         * 注2：ddr5的自刷新状态不能准确判断，原因是所有rank都进自刷新之后才会拉高
         * in_sref，但是退自刷新只看rank0是否退出，会导致dfx信息不准确，
         * 包括fmain中关于sre的dfx信息，需要注意。
         */
        unsigned int in_sref                 : 1;       /* [0] */
        /* 处于srdsm状态。 */
        unsigned int in_srdsm                : 1;       /* [1] */
        /*
         * ddrc处于zq过程当中。
         * 1：正在进行zq校准；
         * 0：空闲状态。
         */
        unsigned int in_zq                   : 1;       /* [2] */
        /*
         * 自动刷新优化模式状态指示。
         * 1：表示处理优化模式；
         * 0：表示已经退出优化模式。
         * 当taref配置为0时，该信号反映的是pstpnd的状态，为0即表示所有pstpnd已经排空，
         * 为1表示还存在pstpnd的命令没有排空。
         * 注意：在软件配置或通过csysreq接口请求进入自刷新前，
         * 需要确保已经退出自动刷新优化模式。因为处于自刷新优化模式时，可能会有未发送的postponed命令。
         */
        unsigned int aref_opt_stat           : 1;       /* [3] */
        /*
         * ddrc sfc状态寄存器。
         * 1：sfc命令处理中；
         * 0：空闲。
         */
        unsigned int in_sfc                  : 1;       /* [4] */
        unsigned int reserved0               : 1;       /* [5] */
        /*
         * ddrc phyupd状态寄存器。
         * 1：phy进行update；
         * 0：空闲。
         * 注意：从控制器响应phyup_req开始置1，此时不一定返回phyup_ack。
         */
        unsigned int in_phyupd               : 1;       /* [6] */
        /*
         * ddrc srefpd状态(lpddr4模式）。
         * 1：srefpd状态；
         * 0：正常状态。
         */
        unsigned int in_srpd                 : 1;       /* [7] */
        /*
         * ddrc ram pd状态。
         * 1：表示已经进入ram pd状态；
         * 0：表示没有进入ram pd。
         */
        unsigned int in_ram_pd               : 1;       /* [8] */
        /*
         * 退出aref_ch_mode的状态指示信号。
         * 0：表示处于非ch_mode状态。
         * 1：表示目前处于ch_mode状态。
         * 注意：在要出ch_mode时，首先需要把aref_ch_mode配置为0，然后查到aref_intlv_mode_stat为0，即表示已经退出。
         */
        unsigned int aref_intlv_mode_stat    : 1;       /* [9] */
        /*
         * 是否处于row hammar状态。
         * 0：非rh状态
         * 1：rh状态                             注意：最多8 rank，每一bit对应1个rank。
         */
        unsigned int in_rh                   : 8;       /* [17:10] */
        /*
         * ddrc powerdown状态。
         * 1：powerdown状态；
         * 0：正常状态。
         * 每一比特代表1个rank。默认多少bit为1和配置的rank数目有关。
         */
        unsigned int in_pd                   : 8;       /* [25:18] */
        /*
         * ddrc 是否处于bhs状态。
         * 1：bhs下电状态；
         * 0：非bhs下电状态。
         * 每一比特代表1个rank。默认多少bit为1和配置的rank数目有关。
         */
        unsigned int in_bhs                  : 1;       /* [26] */
        unsigned int reserved1               : 5;       /* [31:27] */
    } bits;

    unsigned int val;
} ddrc_curr_func0_u;

/* define the union ddrc_curr_func1_u */
typedef union {
    struct {
        /*
         * ddrc处于读取刷新率过程当中。
         * 1：正在读取刷新率真；
         * 0：空闲状态。
         * 注意：rank的个数由实际配置决定，最多支持8rank。
         */
        unsigned int in_tmon                 : 8;       /* [7:0] */
        /*
         * wck2dqi/wck2dqo的状态信息
         * 1：wck2dqi；
         * 0：wck2dqo。
         * 注意：rank的个数由实际配置决定，最多支持8rank。
         */
        unsigned int in_osc_io               : 8;       /* [15:8] */
        /*
         * 是否处于aref状态。
         * 0：非aref状态
         * 1：aref状态                           注意：最多支持8rank
         */
        unsigned int in_aref                 : 8;       /* [23:16] */
        /*
         * ddrc selfrefresh状态，不分软件还是硬件进入。
         * 1：selfrefresh状态；
         * 0：正常状态。
         * 每一比特代表1个rank。
         */
        unsigned int in_asref                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_curr_func1_u;

/* define the union ddrc_curr_func2_u */
typedef union {
    struct {
        /*
         * ddrc 处于dummy read状态。
         * 1:dummy read状态；
         * 0:正常状态。
         * 注意：实际位宽由rank数决定。
         */
        unsigned int in_dummy_rd             : 16;      /* [15:0] */
        /*
         * ddrc 处于读oscillator状态。
         * 1:oscillator状态；
         * 0:正常状态。
         * 注意：实际位宽由rank数决定。
         */
        unsigned int in_osc                  : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_curr_func2_u;

/* define the union ddrc_curr_execst0_u */
typedef union {
    struct {
        /*
         * 控制器命令类型。
         * 0：表示无命令；
         * 1：表示有命令。
         */
        unsigned int dmc_cv00_31             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_curr_execst0_u;

/* define the union ddrc_curr_execst1_u */
typedef union {
    struct {
        /*
         * 控制器命令类型。
         * 0：表示无命令；
         * 1：表示有命令。
         */
        unsigned int dmc_cv32_63             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_curr_execst1_u;

/* define the union ddrc_curr_execst2_u */
typedef union {
    struct {
        /*
         * 控制器命令类型。
         * 0:表示读命令；
         * 1：表示写命令。
         * 注意：此寄存器无复位端
         */
        unsigned int dmc_ct00_31             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_curr_execst2_u;

/* define the union ddrc_curr_execst3_u */
typedef union {
    struct {
        /*
         * 控制器命令类型。
         * 0:表示读命令；
         * 1：表示写命令。
         */
        unsigned int dmc_ct32_63             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_curr_execst3_u;

/* define the union ddrc_curr_wgfifost_u */
typedef union {
    struct {
        /*
         * wgnt_fifo空状态，空表示所有写数据已经接收完毕，非空表示写数据没有接收完成。
         * 1：fifo空；
         * 0：fifo非空。                          ws fifo空状态
         */
        unsigned int wgntfifo_e              : 1;       /* [0] */
        /*
         * wgnt_fifo满状态。
         * 1：fifo满；
         * 0：fifo非满。                         ws fifo满状态
         */
        unsigned int wgntfifo_f              : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_curr_wgfifost_u;

/* define the union ddrc_func_stat0_u */
typedef union {
    struct {
        /*
         * aref_fmain_ref_req的状态信息，根据rank_sel(0-7)来选择第几个rank的值。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int aref_fmain_ref_req      : 1;       /* [0] */
        /*
         * fmain_aref_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_aref_ack          : 1;       /* [1] */
        /*
         * rh_fmain_ref_req的状态信息，根据rank_sel(0-7)来选择第几个rank的值。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int rh_fmain_ref_req        : 1;       /* [2] */
        /*
         * fmain_rh_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_rh_ack            : 1;       /* [3] */
        /*
         * sref_fmain_sre_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int sref_fmain_sre_req      : 1;       /* [4] */
        /*
         * sref_fmain_srx_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int sref_fmain_srx_req      : 1;       /* [5] */
        /*
         * fmain_sre_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_sre_ack           : 1;       /* [6] */
        /*
         * fmain_srx_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_srx_ack           : 1;       /* [7] */
        /*
         * pd_fmain_pdex_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int pd_fmain_pdex_req       : 1;       /* [8] */
        /*
         * fmain_pd_exit_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_pd_exit_req       : 1;       /* [9] */
        /*
         * fmain_pd_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_pd_ack            : 1;       /* [10] */
        /*
         * pd_farb_cke的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int pd_farb_cke             : 1;       /* [11] */
        /*
         * zq_fmain_zqstart_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int zq_fmain_zqstart_req    : 1;       /* [12] */
        /*
         * zq_fmain_zqstart_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int zq_fmain_zqlatch_req    : 1;       /* [13] */
        /*
         * fmain_zq_zqstart_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_zq_zqstart_ack    : 1;       /* [14] */
        /*
         * fmain_zq_zqlatch_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_zq_zqlatch_ack    : 1;       /* [15] */
        /*
         * fmain_ret_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_ret_ack           : 1;       /* [16] */
        /*
         * phyupd_fmain_bp_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int phyupd_fmain_bp_req     : 1;       /* [17] */
        /*
         * phyupd_fmain_pre_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int phyupd_fmain_pre_req    : 1;       /* [18] */
        /*
         * fmain_phyupd_bp_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_phyupd_bp_ack     : 1;       /* [19] */
        /* rank0的fun_main状态机。              注意：最多8个rank，rank数可以通过配置rank_sel来选择 */
        unsigned int fun_main_state          : 5;       /* [24:20] */
        /*
         * sfc_fmain_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int sfc_fmain_req           : 1;       /* [25] */
        /*
         * fmain_sfc_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_sfc_ack           : 1;       /* [26] */
        unsigned int reserved                : 5;       /* [31:27] */
    } bits;

    unsigned int val;
} ddrc_func_stat0_u;

/* define the union ddrc_func_stat1_u */
typedef union {
    struct {
        /* phyupd模块状态机 */
        unsigned int phyupd_state            : 4;       /* [3:0] */
        unsigned int reserved0               : 4;       /* [7:4] */
        /* zq_state */
        unsigned int zq_state                : 4;       /* [11:8] */
        /* cur_lp_state的状态信息。 */
        unsigned int lp_state                : 3;       /* [14:12] */
        /* func exec的状态机信息。 */
        unsigned int fexec_state             : 2;       /* [16:15] */
        /*
         * sfc模块的状态机。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int sfc_state               : 5;       /* [21:17] */
        /* bhs的状态信息。 */
        unsigned int bhs_state               : 3;       /* [24:22] */
        unsigned int reserved1               : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_func_stat1_u;

/* define the union ddrc_func_stat2_u */
typedef union {
    struct {
        /* phyupd时，dmc内部所占用的反压最长时间统计。 */
        unsigned int phyupd_in_max           : 16;      /* [15:0] */
        /* phyupd时，pack或uce外部所占用的反压最长时间统计。 */
        unsigned int phyupd_out_max          : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_func_stat2_u;

/* define the union ddrc_func_stat3_u */
typedef union {
    struct {
        /* func模块中反压统计寄存器。其中高5bit代表状态。低16bti代表反压时间。
        注意：最多8个rank，rank数可以通过配置rank_sel来选择 */
        unsigned int func_bp_max             : 21;      /* [20:0] */
        /* rankn（n等于0-7）的refresh的pstpnd cout
         注意：最多8个rank，rank数可以通过配置rank_sel来选择 */
        unsigned int pstpnd_cnt              : 5;       /* [25:21] */
        unsigned int reserved                : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_func_stat3_u;

/* define the union ddrc_func_stat4_u */
typedef union {
    struct {
        /*
         * osc_fmain_oscmpc_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int osc_fmain_oscmpc_req    : 1;       /* [0] */
        /*
         * osc_fmain_oscmrr_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int osc_fmain_oscmrr_req    : 1;       /* [1] */
        /*
         * fmain_osc_oscmpc_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_osc_oscmpc_ack    : 1;       /* [2] */
        /* fmain_osc_oscmrr_ack的状态信息。注意：最多8个rank，rank数可以通过配置rank_sel来选择 */
        unsigned int fmain_osc_oscmrr_ack    : 1;       /* [3] */
        /*
         * dum_fmain_mrr_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int dum_fmain_mrr_req       : 1;       /* [4] */
        /*
         * dum_fmain_mpc_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int dum_fmain_mpc_req       : 1;       /* [5] */
        /*
         * fmain_dum_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_dum_ack           : 1;       /* [6] */
        /*
         * ret_fmain_mpc_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int ret_fmain_mpc_req       : 1;       /* [7] */
        /*
         * tmon_fmain_mrr_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int tmon_fmain_mrr_req      : 1;       /* [8] */
        /*
         * fmain_tmon_ack的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_tmon_ack          : 1;       /* [9] */
        /*
         * dum_fmain_pre_req的状态信息。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int dum_fmain_pre_req       : 1;       /* [10] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_func_stat4_u;

/* define the union ddrc_func_stat5_u */
typedef union {
    struct {
        /*
         * aref模块rank的状态机
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int aref_state              : 4;       /* [3:0] */
        /*
         * pd模块rank的状态机
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int pd_state                : 4;       /* [7:4] */
        /* rank的sref_state的状态信息。      注意：最多8个rank，rank数可以通过配置rank_sel来选择 */
        unsigned int sref_state              : 5;       /* [12:8] */
        /*
         * 两次自刷新之间有一次自动刷新有效指示。
         * 如果在软件自刷新之前要把aref关掉的话，要注意先退出自动自刷新，然后查询该位为1.为1
         * 后，再关掉自动刷新，以保证下一次可以正常进入软件自刷新。
         *     注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int fmain_sref_ref_vld      : 1;       /* [13] */
        /* 3ds 刷新时反压状态机的工作状态。注意：最多8个rank，rank数可以通过配置rank_sel来选择 */
        unsigned int aref_state_3ds          : 2;       /* [15:14] */
        /*
         * dumrd模块的状态机。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int dumrd_state             : 4;       /* [19:16] */
        /* rank0的rh模块状态机。                 注意：最多8个rank，rank数可以通过配置rank_sel来选择 */
        unsigned int rh_state                : 4;       /* [23:20] */
        /*
         * tmon模块的状态机。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int tmon_state              : 4;       /* [27:24] */
        /*
         * osc模块的状态机。
         * 注意：最多8个rank，rank数可以通过配置rank_sel来选择
         */
        unsigned int osc_state               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_func_stat5_u;

#endif /* __DMC_REG_OPE2_C_UNION_DEFINE3_H__ */