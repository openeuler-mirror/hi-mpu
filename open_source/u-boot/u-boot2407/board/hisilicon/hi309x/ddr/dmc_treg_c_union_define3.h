// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_TREG_C_UNION_DEFINE3_H__
#define __DMC_TREG_C_UNION_DEFINE3_H__

/* define the union ddrc_his_top_mid_flux_mode_prd_u */
typedef union {
    struct {
        /*
         * 第n组mid范围统计周期。
         * 0x0~0x1：无效配置。
         * 0x2～0xfffffff：统计周期。
         * 实际流量统计周期为mid_fluxstat_prd*16*tclk（tclk为ddrc总线时钟周期）。
         * 注意：此配置只在mid_fluxstat_mode=2'b01或2'b10时有效。
         * 注意：n参考mid_ran_sel
         */
        unsigned int mid_fluxstat_prd        : 28;      /* [27:0] */
        /*
         * 第n组mid范围流量统计模式。
         * 2'b00：连续触发模式。流量统计相关计数器连续计数。此模式下，可保证连续统计模式下，1s内统计不溢出(1ghzmhz)。
         * 2'b01：单次触发模式。统计时间计满mid_fluxstat_prd后，统计结果保持，并停止统计，并上报中断。
         * 2'b10：基于阀值触发。当统计周期到达后，如果在规定的阀值范围内，则不上报中断，同时重新启动一次统计，
         * 直到超出规定的阀值范围，并上报中断。超出阀值范围后停止计数。
         * 注意：在dat_stat_mode为2'b01和2'b10时，当统计值溢出后保持；在mid_fluxstat_mode为2'b00时，
         * 统计值溢出后会回绕。
         * 若进行latency统计，逻辑将统计模式固定为单次触发模式，下一次统计需要软件干预。不包括动态映射模式。
         * 注意：n参考mid_ran_sel
         */
        unsigned int mid_fluxstat_mode       : 2;       /* [29:28] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_mode_prd_u;

/* define the union ddrc_his_top_mid_flux_cnt_min_u */
typedef union {
    struct {
        /*
         * 第n组mid范围流量/平均latency统计阀值寄存器，当统计的流量值小于或等于该阀值时，上报中断。
         * 注意：流量阀值以128为单位，即如果配置为n，则最终阀值为n*128.latency阈值为配置值n.
         * 注意：n参考mid_ran_sel
         */
        unsigned int mid_fluxstat_min        : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_cnt_min_u;

/* define the union ddrc_his_top_mid_flux_cnt_max_u */
typedef union {
    struct {
        /*
         * 第n组mid范围流量/平均latency统计阀值寄存器，当统计的流量值大于或等于该阀值时，上报中断。
         * 注意：流量阀值以128为单位，即如果配置为n，则最终阀值为n*128.latency阈值为配置值n.
         * 注意：n参考mid_ran_sel
         */
        unsigned int mid_fluxstat_max        : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_cnt_max_u;

/* define the union ddrc_his_top_mid_flux_th_u */
typedef union {
    struct {
        /* 阀值触发模式下，向下调频计数的次数。其中每次为mid_fluxstat_prd0所配置的周期数。 */
        unsigned int mid_flux_minth          : 8;       /* [7:0] */
        /* 阀值触发模式下，向上调频计数的次数。其中每次为mid_fluxstat_prd0所配置的周期数。 */
        unsigned int mid_flux_maxth          : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_th_u;

/* define the union ddrc_his_top_mid_flux_scmax_u */
typedef union {
    struct {
        /*
         * 当在mid_fluxstat_minth次计数中的数值低于设定的阀值，并且任何一次没有高于mid_flux_scmax的，则向下调频。
         * 注意：这里阀值以128为单位，即如果配置为n，则最终阀值为n*128.
         */
        unsigned int mid_flux_scmax          : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_scmax_u;

/* define the union ddrc_his_top_mpam_mapping_cfg_u */
typedef union {
    struct {
        /*
         * mpam_ran_sel为16组mpamid/命令优先级相关配置的选择信号，依次如下：
         * 4'hf：对mpam id=15/qos=15的寄存器进行配置；
         * 4'he：对mpam id=14/qos=14的寄存器进行配置；
         * 4'hd：对mpam id=13/qos=13的寄存器进行配置；
         * 4'hc：对mpam id=12/qos=12的寄存器进行配置；
         * 4'hb：对mpam id=11/qos=11的寄存器进行配置；
         * 4'ha：对mpam id=10/qos=10的寄存器进行配置；
         * 4'h9：对mpam id=9/qos=9的寄存器进行配置；
         * 4'h8：对mpam id=8/qos=8的寄存器进行配置；
         * 4'h7：对mpam id=7/qos=7的寄存器进行配置；
         * 4'h6：对mpam id=6/qos=6的寄存器进行配置；
         * 4'h5：对mpam id=5/qos=5的寄存器进行配置；
         * 4'h4：对mpam id=4/qos=4的寄存器进行配置；
         * 4'h3：对mpam id=3/qos=3的寄存器进行配置；
         * 4'h2：对mpam id=2/qos=2的寄存器进行配置；
         * 4'h1：对mpam id=1/qos=1的寄存器进行配置；
         * 4'h0：对mpam id=0/qos=0的寄存器进行配置；
         */
        unsigned int mpam_ran_sel            : 4;       /* [3:0] */
        /*
         * 16个mpam id的映射方式，通过mpam_ran_sel依次配置
         * 11：默认，不映射
         * 10：静态映射
         * 01：动态映射（平均latency统计是一次统计完成之后自动进行下一次统计，自适应过程结束后，结束统计）
         * 其他：不映射
         * 注：qos映射时需要配置系统指定的mpam id为不映射方式。
         */
        unsigned int mpam_mapping_type       : 2;       /* [5:4] */
        /*
         * 16个mpam id/oqs的读写命令的映射方式，通过mpam_ran_sel依次配置
         * 11：读写均映射
         * 10：只映射写
         * 01：只映射读
         * 注意：对于qos映射，只能选择只读/只写，其他配置无效
         */
        unsigned int mpam_mapping_cmd_mode   : 2;       /* [7:6] */
        /*
         * 动态映射方式下，统计周期内的命令个数阈值配置：
         * 达到该阈值，才进行动态调节qos/adpt/to
         * 8'h0:无限制
         * 其他:命令个数阈值
         */
        unsigned int mpam_dynamic_cmd_th     : 8;       /* [15:8] */
        /*
         * 0：选择mpam id进行映射配置（根据mpam id映射qos、to、adpt）
         * 1：选择qos/mid进行映射配置（根据qos/mid映射to、adpt）
         */
        unsigned int qos_mpam_mux            : 1;       /* [16] */
        /*
         * 对于不需要mpam映射的读写命令，to/adpt的映射方式
         * （写命令的to、adpt映射暂不支持，需由dmc内部寄存器进行映射配置）
         * 0：qos映射方式
         * 1：mid映射方式
         */
        unsigned int qos_mid_mux             : 1;       /* [17] */
        /*
         * 动态映射时，保留系统qos前提下，选择qos是否进行动态调整
         * 0：进行动态调整，在系统qos基础上调整，每次调节步长为1
         * 1：不进行动态调整，完全跟随系统
         * 注：仅在mpam_mapping_type=2'b01，mpam id在动态映射范围内时配置生效
         */
        unsigned int sys_qos_keep            : 1;       /* [18] */
        /*
         * 动态映射时，选择是否保留系统qos
         * 0：不保留系统qos
         * 1：保留系统qos
         * 注：仅在mpam_mapping_type=2'b01，mpam id在动态映射时配置生效
         */
        unsigned int sys_qos_remap           : 1;       /* [19] */
        /*
         * 静态映射时选择qos、to、adpt来源
         * 0：通过寄存器配置
         * 1：保留系统下发的qos、to、adpt
         * 注：仅在mpam_mapping_type=2'b10，静态映射时配置生效
         */
        unsigned int static_map_type         : 1;       /* [20] */
        unsigned int reserved                : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} ddrc_his_top_mpam_mapping_cfg_u;

/* define the union ddrc_his_top_mpam_map_cfg1_u */
typedef union {
    struct {
        /* 指定mpam id映射出的读写命令初始qos配置 */
        unsigned int mpam_map_qos            : 4;       /* [3:0] */
        /*
         * 指定mpam id/qos映射出的读写命令初始自适应周期配置：
         * 实际自适应时钟周期需要结合zoom放大倍数计算
         */
        unsigned int mpam_map_adpt           : 12;      /* [15:4] */
        /*
         * 指定mpam id/qos映射出的读写命令初始timeout配置：
         * 实际timeout时钟周期需要结合timeout放大倍数计算
         */
        unsigned int mpam_map_to             : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_top_mpam_map_cfg1_u;

/* define the union ddrc_his_top_mpam_map_cfg2_u */
typedef union {
    struct {
        /* 动态映射下，指定mpam id映射出的读写命令qos的单次调节量配置 */
        unsigned int mpam_map_qos_step       : 4;       /* [3:0] */
        /*
         * 动态映射下，指定mpam id映射出的读写命令自适应周期的单次调节量配置：
         * 实际单次调节的adpt时钟周期需要结合zoom放大倍数计算
         */
        unsigned int mpam_map_adpt_step      : 12;      /* [15:4] */
        /*
         * 动态映射下，指定mpam id映射出的读写命令自适应周期的单次调节量配置：
         * 实际单次调节的timeout时钟周期需要结合timeout放大倍数计算
         */
        unsigned int mpam_map_to_step        : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_top_mpam_map_cfg2_u;

/* define the union ddrc_his_top_mid_stat_inf_clr_u */
typedef union {
    struct {
        /*
         * 32组mid流量/latency计数的清零信号
         * 1：清零；
         * 0：不清零。
         */
        unsigned int mid_sta_clr             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_stat_inf_clr_u;

/* define the union ddrc_his_top_mid_stat_res_u */
typedef union {
    struct {
        /* 第n组mid流量/latency统计结果。n为mid_ran_sel。 */
        unsigned int mid_flux_cnt            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_stat_res_u;

/* define the union ddrc_his_top_mid_stat_latcmd_u */
typedef union {
    struct {
        /* 第n组latency命令个数统计结果。n为mid_ran_sel。 */
        unsigned int mid_latcmd_cnt          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_stat_latcmd_u;

/* define the union ddrc_his_top_mid_stat_latall_u */
typedef union {
    struct {
        /* 第n组总latency统计结果。n为mid_ran_sel。 */
        unsigned int mid_latall_cnt          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_stat_latall_u;

/* define the union ddrc_his_top_mid_sta_msk_o_u */
typedef union {
    struct {
        /*
         * mid流量/latency统计的mid mask寄存器，通过配置mid_ran_sel选择配置对应组的mask，
         组成为{cmd_mpamid,cmd_mid}:
         * 1'b0:代表对应的bit位被mask掉；
         * 1'b1:代表对应的bit位不被mask掉，需要正常比较。
         * 注意：系统需要通过mask区分mpam id，mid，命令id和qos。在mpam id统计时，
         * 需要mask掉其他id的bit位；其余id统计时同理。
         */
        unsigned int mid_sta_mask_o          : 16;      /* [15:0] */
        /*
         * mid流量/latency统计的id mask寄存器，通过配置mid_ran_sel选择配置对应组的mask。
         * 1'b0:代表对应的bit位被mask掉；
         * 1'b1:代表对应的bit位不被mask掉，需要正常比较。
         * 注意：系统需要通过mask区分mpam id，mid，命令id和qos。在mpam id统计时，
         * 需要mask掉其他id的bit位；其余id统计时同理。
         */
        unsigned int id_sta_mask_o           : 13;      /* [28:16] */
        /*
         * mid流量/latency统计的qos mask寄存器，通过配置mid_ran_sel选择配置对应组的mask
         * 1'b0:代表对应的bit位被mask掉；
         * 1'b1:代表对应的bit位不被mask掉，需要正常比较。
         * 注意：系统需要通过mask区分mpam id，mid，命令id和qos。在mpam id统计时，
         * 需要mask掉其他id的bit位；其余id统计时同理。
         */
        unsigned int qos_sta_mask_o          : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_sta_msk_o_u;

/* define the union ddrc_his_top_mid_ran_max_o_u */
typedef union {
    struct {
        /* mid范围的最大值配置，详情请参考mid_ran_sel_o */
        unsigned int mid_ran_max_o           : 16;      /* [15:0] */
        /* id范围的最大值配置，详情请参考mid_ran_sel_o */
        unsigned int id_ran_max_o            : 13;      /* [28:16] */
        /* qos范围的最大值配置，详情请参考mid_ran_sel_o */
        unsigned int qos_ran_max_o           : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_ran_max_o_u;

/* define the union ddrc_his_top_mid_ran_min_o_u */
typedef union {
    struct {
        /* mid范围的最小值配置，详情请参考mid_ran_sel_o */
        unsigned int mid_ran_min_o           : 16;      /* [15:0] */
        /* id范围的最小值配置，详情请参考mid_ran_sel_o */
        unsigned int id_ran_min_o            : 13;      /* [28:16] */
        /* qos范围的最小值配置，详情请参考mid_ran_sel_o */
        unsigned int qos_ran_min_o           : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_ran_min_o_u;

/* define the union ddrc_his_top_mid_ran_sel_o_u */
typedef union {
    struct {
        unsigned int reserved0               : 4;       /* [3:0] */
        /* 第n组mid流量/latency计数的命令类型，n为mid_ran_sel_o */
        unsigned int mid_stat_cmd_mode_o     : 2;       /* [5:4] */
        /* 第n组mid流量/latency计数的统计类型，n为mid_ran_sel_o */
        unsigned int mid_stat_type_sel_o     : 1;       /* [6] */
        unsigned int reserved1               : 25;      /* [31:7] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_ran_sel_o_u;

/* define the union ddrc_his_top_mid_flux_mode_prd_o_u */
typedef union {
    struct {
        /* 第n组mid范围统计周期。n参考mid_ran_sel_o */
        unsigned int mid_fluxstat_prd_o      : 28;      /* [27:0] */
        /* 第n组mid范围流量统计模式,，n为mid_ran_sel_o */
        unsigned int mid_fluxstat_mode_o     : 2;       /* [29:28] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_mode_prd_o_u;

/* define the union ddrc_his_top_mid_flux_cnt_min_o_u */
typedef union {
    struct {
        /* 第n组mid范围流量/平均latency统计最小阀值,n为mid_ran_sel_o */
        unsigned int mid_fluxstat_min_o      : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_cnt_min_o_u;

/* define the union ddrc_his_top_mid_flux_cnt_max_o_u */
typedef union {
    struct {
        /* 第n组mid范围流量/平均latency统计最大阀值,n为mid_ran_sel_o */
        unsigned int mid_fluxstat_max_o      : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_cnt_max_o_u;

/* define the union ddrc_his_top_mid_flux_th_o_u */
typedef union {
    struct {
        /* 阀值触发模式下，向下调频计数的次数。n为mid_ran_sel_o */
        unsigned int mid_flux_minth_o        : 8;       /* [7:0] */
        /* 阀值触发模式下，向上调频计数的次数。n为mid_ran_sel_o */
        unsigned int mid_flux_maxth_o        : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_th_o_u;

/* define the union ddrc_his_top_mid_flux_scmax_o_u */
typedef union {
    struct {
        /* mid_fluxstat_minth次计数中设定的阀值,n为mid_ran_sel_o */
        unsigned int mid_flux_scmax_o        : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_flux_scmax_o_u;

/* define the union ddrc_his_top_mpam_mapping_cfg_o_u */
typedef union {
    struct {
        unsigned int reserved0               : 4;       /* [3:0] */
        /*
         * 16个mpam id的映射方式，通过mpam_ran_sel_o依次配置
         * 11：默认，不映射
         * 10：静态映射
         * 01：动态映射（平均latency统计是一次统计完成之后自动进行下一次统计，自适应过程结束后，结束统计）
         * 其他：不映射
         * 注：qos映射时需要配置系统指定的mpam id为不映射方式。
         */
        unsigned int mpam_mapping_type_o     : 2;       /* [5:4] */
        /*
         * 16个mpam id/oqs的读写命令的映射方式，通过mpam_ran_sel_o依次配置
         * 11：读写均映射
         * 10：只映射写
         * 01：只映射读
         * 注意：对于qos映射，只能选择只读/只写，其他配置无效
         */
        unsigned int mpam_mapping_cmd_mode_o : 2;       /* [7:6] */
        unsigned int reserved1               : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_his_top_mpam_mapping_cfg_o_u;

/* define the union ddrc_his_top_mpam_map_cfg1_o_u */
typedef union {
    struct {
        /*
         * 第n组mpam id映射出的读写命令初始qos配置，n为mpam_ran_sel_o
         * 通过mpam_ran_sel_o选择组序号
         */
        unsigned int mpam_map_qos_o          : 4;       /* [3:0] */
        /*
         * 第n组mpam id/qos映射出的读写命令初始自适应周期配置：n为mpam_ran_sel_o
         * 注：通过mpam_ran_sel_o选择组序号，qos_mpam_mux_o选择mpam_id/qos映射，通过rw_type_o选择qos映射的读/写
         */
        unsigned int mpam_map_adpt_o         : 12;      /* [15:4] */
        /*
         * 第n组mpam id/qos映射出的读写命令初始timeout配置，n为mpam_ran_sel_o：
         * 注：通过mpam_ran_sel_o选择组序号，qos_mpam_mux_o选择mpam_id/qos映射，通过rw_type_o选择qos映射的读/写
         */
        unsigned int mpam_map_to_o           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_top_mpam_map_cfg1_o_u;

/* define the union ddrc_his_top_mpam_map_cfg2_o_u */
typedef union {
    struct {
        /* 动态映射下，第n组mpam id映射出的读写命令qos的单次调节量配置，n为mpam_ran_sel_o */
        unsigned int mpam_map_qos_step_o     : 4;       /* [3:0] */
        /*
         * 动态映射下，第n组mpam id映射出的读写命令自适应周期的单次调节量配置：n为mpam_ran_sel_o
         * 实际单次调节的adpt时钟周期需要结合zoom放大倍数计算
         */
        unsigned int mpam_map_adpt_step_o    : 12;      /* [15:4] */
        /* 动态映射下，第n组mpam id映射出的读写命令自适应周期的单次调节量配置：n为mpam_ran_sel */
        unsigned int mpam_map_to_step_o      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_top_mpam_map_cfg2_o_u;

/* define the union ddrc_his_top_stat_dfx_sel_u */
typedef union {
    struct {
        /* mpam_ran_sel_o为16组mpamid/命令优先级相关配置的读寄存器选择信号 */
        unsigned int mpam_ran_sel_o          : 4;       /* [3:0] */
        /* mid_ran_sel_o为n组mid范围读寄存器的选择信号 */
        unsigned int mid_ran_sel_o           : 5;       /* [8:4] */
        /*
         * 0：选择mpam id进行读取相关配置（根据mpam id映射qos、to、adpt）
         * 1：选择qos/mid进行读取相关配置（根据qos/mid映射to、adpt）
         */
        unsigned int qos_mpam_mux_o          : 1;       /* [9] */
        /*
         * 0：选择读映射方向进行相关配置的读取
         * 1：选择写映射方向进行相关配置的读取
         */
        unsigned int rw_type_o               : 1;       /* [10] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_his_top_stat_dfx_sel_u;

/* define the union ddrc_his_top_mpam_map_cfg3_u */
typedef union {
    struct {
        /* 动态映射出的读写命令qos最小值 */
        unsigned int mpam_qos_min            : 1;       /* [0] */
        /*
         * 动态映射出的读写命令初始自适应周期配置的最小值：
         * 实际自适应时钟周期需要结合zoom放大倍数计算
         */
        unsigned int mpam_adpt_min           : 1;       /* [1] */
        /*
         * 动态映射出的读写命令timeout最小值
         * 实际timeout时钟周期需要结合timeout放大倍数计算
         */
        unsigned int mpam_to_min             : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_his_top_mpam_map_cfg3_u;

/* define the union ptrc_start_u */
typedef union {
    struct {
        /*
         * ptrc功能启动。
         * 置1启动ptrc功能，等待ptrc模块自动停止或通过ptrc_stop.ptrc_stop强制停止后再次置1可重新启动。
         * 注意：
         * 1.使能ptrc功能前，需先常开ptrc时钟，'ddrc_cfg_treg_clk_on.ptrc_clk_on
         * 说明：
         * ptrc功能的运行状态，可查询ptrc_stat*相关寄存器。
         */
        unsigned int ptrc_start              : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ptrc_start_u;

/* define the union ptrc_stop_u */
typedef union {
    struct {
        /*
         * ptrc功能强制关闭。
         * 置1强制关闭ptrc功能。
         * 说明：
         * 1.ptrc功能的运行状态，可查询ptrc_stat*相关寄存器；
         * 2.非循环记录模式下，ptrc功能也可自动关闭。
         */
        unsigned int ptrc_stop               : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ptrc_stop_u;

/* define the union ptrc_ctrl0_u */
typedef union {
    struct {
        /*
         * 命令pattern的最大记录个数。
         * 0：不对记录的命令pattern个数进行限制；
         * n：记录了n*16个命令pattern后，自动停止ptrc功能；
         * 注意：
         * 当达到了ptrc时间，或在非卷绕模式下ptrc空间已被写满，则ptrc功能也会自动停止。
         */
        unsigned int max_pattern_num         : 28;      /* [27:0] */
        /* time_offset计时系数模式选择：
        0：不配置计数系数 time_offset在1.6ghz下计满总时间为为0.64us
        1：配置计时系数为8，time_offset在1.6ghz下计满总时间为为5.12us（暂未支持为1的新模式） */
        unsigned int timeoffset_mode         : 1;       /* [28] */
        /* timeoffset记录时间选择：
        0：抓取mata与ptrc握手时的timeoffset时间；
        1：抓取上游命令到达ptrc时timeoffset时间； */
        unsigned int timeoffset_sel          : 1;       /* [29] */
        unsigned int reserved                : 1;       /* [30] */
        /*
         * 卷绕记录使能：
         * 0：非卷绕记录模式：
         * 当ptrc空间被写满时，ptrc功能将自动停止；
         * 1：卷绕记录模式：
         * 当ptrc空间写满后，卷绕到起始地址继续记录ptrc数据，之前信息将被覆盖。
         */
        unsigned int roll_en                 : 1;       /* [31] */
    } bits;

    unsigned int val;
} ptrc_ctrl0_u;

/* define the union ptrc_ctrl1_u */
typedef union {
    struct {
        /*
         * ptrc功能的最长工作时间。
         * 0：不对记录的ptrc时间进行限制；
         * n：记录了n*64个cycle后，自动停止ptrc功能；
         * 注意：
         * 1.当达到了命令pattern的最大记录个数，或在非卷绕模式下ptrc空间已被写满，则ptrc功能也会自动停止；
         * 2.在1ghz下，最大设置时间约为4.58分钟，分辨率为64ns。
         */
        unsigned int ptrc_prd                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ptrc_ctrl1_u;

/* define the union ptrc_rec0_u */
typedef union {
    struct {
        /*
         * ptrc空间的结束地址（地址高位部分）：
         * 说明：
         * 1.此地址是系统地址；
         * 2.配置地址以mb为单位，即此处配置的是从地址[20]为起点的高位部分，低20bits地址默认全1；
         */
        unsigned int rec_top_addr            : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ptrc_rec0_u;

/* define the union ptrc_rec1_u */
typedef union {
    struct {
        /*
         * ptrc空间的起始地址（地址高位部分）：
         * 说明：
         * 1.此地址是系统地址；
         * 2.配置地址以mb为单位，即此处配置的是从地址[20]为起点的高位部分，低20bits地址默认全0。
         */
        unsigned int rec_base_addr           : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ptrc_rec1_u;

/* define the union ptrc_rec2_u */
typedef union {
    struct {
        /* ptrc命令的qos配置,qos=3'b111时优先级最低。 */
        unsigned int rec_qos                 : 3;       /* [2:0] */
        unsigned int reserved0               : 20;      /* [22:3] */
        /* 0：ptrc抓取cmd_len                         1：ptrc抓取sb信息 */
        unsigned int rec_sb_cfg              : 1;       /* [23] */
        /*
         * ptrc数据中timestamp的最大间隔：
         * 0：不强制插入timestamp；
         * n：若连续记录(2^n)*16个命令pattern都没有产生timestamp，则强制插入一个timestamp。（
         * 插入timestamp的间隔可能略大于配置值1到2个）
         */
        unsigned int rec_ts_max_intrvl       : 4;       /* [27:24] */
        unsigned int reserved1               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ptrc_rec2_u;

/* define the union ptrc_rec3_u */
typedef union {
    struct {
        /* ptrc命令的mid配置，低16位有效。 */
        unsigned int rec_mid                 : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ptrc_rec3_u;

/* define the union ptrc_filter0_u */
typedef union {
    struct {
        /*
         * 被ptrc命令的下限地址过滤（地址高位部分）：
         * 说明：
         * 1.配置地址以mb为单位，即此处配置的是从地址[20]为起点的高位部分，低位20bits地址默认全1；
         * 2.在地址范围内命令的pattern，可能被ptrc功能记录（需同时满足其它过滤条件）。
         */
        unsigned int filter_base_addr        : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ptrc_filter0_u;

/* define the union ptrc_filter1_u */
typedef union {
    struct {
        /*
         * 被ptrc命令的上限地址过滤（地址高位部分）：
         * 说明：
         * 1.配置地址以mb为单位，即此处配置的是从地址[20]为起点的高位部分，低位20bits地址默认全1；
         * 2.在地址范围内命令的pattern，可能被ptrc功能记录（需同时满足其它过滤条件）。
         */
        unsigned int filter_top_addr         : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ptrc_filter1_u;

/* define the union ptrc_filter2_u */
typedef union {
    struct {
        /*
         * 被ptrc命令的读类型过滤：
         * 0：读命令的pattern不会被ptrc功能记录；
         * 1：读命令的pattern可能被ptrc功能记录（需同时满足其它过滤条件）。
         */
        unsigned int filter_type_rd          : 1;       /* [0] */
        /*
         * 被ptrc命令的写类型过滤：
         * 0：写命令的pattern不会被ptrc功能记录；
         * 1：写命令的pattern可能被ptrc功能记录（需同时满足其它过滤条件）。
         */
        unsigned int filter_type_wr          : 1;       /* [1] */
        /*
         * 被ptrc命令的pmg过滤：
         * filter_pmg0[n]=0:命令mid中的pmg为n时，此命令pattern不会被ptrc功能记录；
         * filter_pmg0[n]=1：命令mid的pmg为n时，此命令的pattern可能被ptrc功能记录（需同时满足其它过滤条件）。
         */
        unsigned int filter_pmg              : 4;       /* [5:2] */
        /*
         * 被ptrc命令的ns过滤：
         * filter_ns0[n]=0:命令mid中的ns为n时，此命令pattern不会被ptrc功能记录；
         * filter_ns0[n]=1：命令mid的ns为n时，此命令的pattern可能被ptrc功能记录（需同时满足其它过滤条件）。
         */
        unsigned int filter_ns               : 2;       /* [7:6] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ptrc_filter2_u;

/* define the union ptrc_filter3_u */
typedef union {
    struct {
        /*
         * 被ptrc命令的part_id过滤：
         * filter_part_id0[n]=0：命令mid的为n时，此命令的pattern不会被ptrc功能记录；
         * filter_part_id0[n]=1：命令mid的为n时，此命令的pattern可能被ptrc功能记录（需同时满足其它过滤条件）。
         */
        unsigned int filter_part_id          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ptrc_filter3_u;

/* define the union ptrc_freq_u */
typedef union {
    struct {
        /*
         * 当前时钟频率信息记录：
         * 说明：
         * 1.ptrc功能使能期间，每写此寄存器一次，ptrc数据中将插入一个timestamp，记录被更新前后的cur_freq；
         * 2.此配置的具体数值所代表的时钟频率，由软件方案约定。
         */
        unsigned int cur_freq                : 4;       /* [3:0] */
        unsigned int reserved                : 28;      /* [31:4] */
    } bits;

    unsigned int val;
} ptrc_freq_u;

/* define the union ptrc_intr_ctrl_u */
typedef union {
    struct {
        /*
         * ptrc功能的中断输出使能：
         * 0：禁止；
         * 1：使能。
         * 说明：
         * 中断触发条件：
         * 1.ptrc功能自动停止时（达到最大pattern记录个数或记录时间，或非卷绕模式下ptrc空间被写满）；
         * 2.使能中断trigger功能，且达到中断触发条件时。
         * 。
         */
        unsigned int ptrc_intr_en            : 1;       /* [0] */
        unsigned int reserved                : 15;      /* [15:1] */
        /*
         * 中断的trigger功能：
         * 0：禁止trigger功能；
         * n：当记录了n*1024个ptrc命令时，主动触发中断。
         * 说明：
         * 1.当ptrc记录命令个数达到trigger条件时，触发中断(ptrc_intr_status.ptrc_info_intr)；
         * 2.一个ptrc命令对应128b的ptrc数据，包含16个cmd pattern或timestamp信息；
         * 3.此功能可配合统计信息ptrc_stat0.stat_cur_addr等，由cpu间歇性的对ptrc数据进行搬移，实现长时间的连续ptrc。
         */
        unsigned int intr_trigger            : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ptrc_intr_ctrl_u;

/* define the union ptrc_intr_clr_u */
typedef union {
    struct {
        /*
         * ptrc功能的中断clear，写1会引起中断状态寄存器清除。
         * 说明：
         * ptrc_intr_status所有域段清除；
         */
        unsigned int ptrc_intr_clr           : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ptrc_intr_clr_u;

/* define the union ptrc_intr_status_u */
typedef union {
    struct {
        /*
         * ptrc停止中断：
         * ptrc_stop_intr=1：ptrc上报stop中断。
         * 说明：
         * ptrc功能已自动关闭
         * (达到最大pattern记录个数或记录时间，或非卷绕模式下ptrc空间被写满)。
         */
        unsigned int ptrc_stop_intr          : 1;       /* [0] */
        /*
         * ptrc信息中断：
         * ptrc_info_intr=1：ptrc上报info中断。
         * 说明：
         * ptrc已记录了一定的数据量，上报中断以提示cpu可以进行数据搬移。
         * 可参考相关寄存器ptrc_intr_ctrl.intr_trigger。
         */
        unsigned int ptrc_info_intr          : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ptrc_intr_status_u;

/* define the union ptrc_stat0_u */
typedef union {
    struct {
        /*
         * 统计ptrc空间的当前ptrc命令写入地址（不包含低7bits地址）：
         * 说明：
         * 1.ptrc命令是128b对齐的，故地址不包含低7bits的全零地址,故40-7=33bits。
         * 2.此地址为最高位；
         */
        unsigned int stat_cur_addr_h         : 1;       /* [0] */
        /*
         * 统计ptrc空间的卷绕记录次数：
         * 说明：
         * 1.绕记录模式下(ptrc_ctrl0.roll_en=1)，发生ptrc空间记录卷绕的次数；
         * 2.重新使能ptrc功能时自动清零，溢出后保持最大值。
         */
        unsigned int stat_roll_cnt           : 12;      /* [12:1] */
        /*
         * ptrc模块中wgrt_fifo满状态
         * 0：wgrt_fifo为非空。
         * 1：wgrt_fifo为空。
         */
        unsigned int ptrc_wgrt_fifo_empty    : 1;       /* [13] */
        /*
         * ptrc模块中wgrt_fifo满状态
         * 0：wgrt_fifo为非满。
         * 1：wgrt_fifo为满。
         */
        unsigned int ptrc_wgrt_fifo_full     : 1;       /* [14] */
        /*
         * ptrc模块中wd_fifo空状态
         * 0：wd_fifo为非空。
         * 1：wd_fifo为空。
         */
        unsigned int ptrc_wd_fifo_empty      : 1;       /* [15] */
        /*
         * ptrc模块中wd_fifo满状态
         * 0：wd_fifo为非满。
         * 1：wd_fifo为满。
         */
        unsigned int ptrc_wd_fifo_full       : 1;       /* [16] */
        unsigned int reserved                : 14;      /* [30:17] */
        /*
         * ptrc功能运行状态：
         * ptrc_running=0：ptrc功能未运行或已结束；
         * ptrc_running=1：ptrc功能在运行中；
         * 说明：
         * 通过寄存器ptrc_start.ptrc_start启动ptrc功能。
         */
        unsigned int ptrc_running            : 1;       /* [31] */
    } bits;

    unsigned int val;
} ptrc_stat0_u;

/* define the union ptrc_stat1_u */
typedef union {
    struct {
        /*
         * 统计ptrc空间的当前ptrc命令写入地址（不包含低7bits地址）：
         * 说明：
         * ptrc命令是128b对齐的，故此处不包含低7bits的全零地址，mddrc_top的地址位宽为40，
         * 故40-7=33bits，最高位地址在ptrc_stat0.stat_cur_addr_h。
         */
        unsigned int stat_cur_addr_l         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ptrc_stat1_u;

/* define the union ptrc_stat2_u */
typedef union {
    struct {
        /*
         * 统计被ptrc的命令pattern个数：
         * 说明：
         * 1.此处记录的是ptrc功能使能后，所有被ptrc的命令pattern个数。若发生记录卷绕，
         * 则此统计值会大于ptrc空间中实际记录的命令pattern个数；
         * 2.重新使能ptrc功能时自动清零，溢出后保持最大值。
         */
        unsigned int stat_pattern_cnt        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ptrc_stat2_u;

/* define the union ddrc_his_top_cps_len_rng0_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range0的最小值，lpddr使用 */
        unsigned int cps_len_rng0_low        : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /* 压缩后读数据长度处于range0的最大值，lpddr使用 */
        unsigned int cps_len_rng0_high       : 6;       /* [13:8] */
        unsigned int reserved1               : 2;       /* [15:14] */
        /* 压缩后读数据长度处于range1的最小值，lpddr使用 */
        unsigned int cps_len_rng1_low        : 6;       /* [21:16] */
        unsigned int reserved2               : 2;       /* [23:22] */
        /* 压缩后读数据长度处于range1的最大值，lpddr使用 */
        unsigned int cps_len_rng1_high       : 6;       /* [29:24] */
        unsigned int reserved3               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_len_rng0_u;

/* define the union ddrc_his_top_cps_len_rng1_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range2的最小值，lpddr使用 */
        unsigned int cps_len_rng2_low        : 6;       /* [5:0] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /* 压缩后读数据长度处于range2的最大值，lpddr使用 */
        unsigned int cps_len_rng2_high       : 6;       /* [13:8] */
        unsigned int reserved1               : 2;       /* [15:14] */
        /* 压缩后读数据长度处于range3的最小值，lpddr使用 */
        unsigned int cps_len_rng3_low        : 6;       /* [21:16] */
        unsigned int reserved2               : 2;       /* [23:22] */
        /* 压缩后读数据长度处于range3的最大值，lpddr使用 */
        unsigned int cps_len_rng3_high       : 6;       /* [29:24] */
        unsigned int reserved3               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_len_rng1_u;

/* define the union ddrc_his_top_cps_mem_len_rng0_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range0的最小值，ddr使用 */
        unsigned int cps_mem_len_rng0_low    : 10;      /* [9:0] */
        unsigned int reserved0               : 6;       /* [15:10] */
        /* 压缩后读数据长度处于range0的最大值，ddr使用 */
        unsigned int cps_mem_len_rng0_high   : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_mem_len_rng0_u;

/* define the union ddrc_his_top_cps_mem_len_rng1_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range1的最小值，ddr使用 */
        unsigned int cps_mem_len_rng1_low    : 10;      /* [9:0] */
        unsigned int reserved0               : 6;       /* [15:10] */
        /* 压缩后读数据长度处于range1的最大值，ddr使用 */
        unsigned int cps_mem_len_rng1_high   : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_mem_len_rng1_u;

/* define the union ddrc_his_top_cps_mem_len_rng2_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range2的最小值，ddr使用 */
        unsigned int cps_mem_len_rng2_low    : 10;      /* [9:0] */
        unsigned int reserved0               : 6;       /* [15:10] */
        /* 压缩后读数据长度处于range2的最大值，ddr使用 */
        unsigned int cps_mem_len_rng2_high   : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_mem_len_rng2_u;

/* define the union ddrc_his_top_cps_mem_len_rng3_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range3的最小值，ddr使用 */
        unsigned int cps_mem_len_rng3_low    : 10;      /* [9:0] */
        unsigned int reserved0               : 6;       /* [15:10] */
        /* 压缩后读数据长度处于range3的最大值，ddr使用 */
        unsigned int cps_mem_len_rng3_high   : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_mem_len_rng3_u;

/* define the union ddrc_his_top_cps_mem_len_rng4_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range4的最小值，ddr使用 */
        unsigned int cps_mem_len_rng4_low    : 10;      /* [9:0] */
        unsigned int reserved0               : 6;       /* [15:10] */
        /* 压缩后读数据长度处于range4的最大值，ddr使用 */
        unsigned int cps_mem_len_rng4_high   : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_mem_len_rng4_u;

/* define the union ddrc_his_top_cps_mem_len_rng5_u */
typedef union {
    struct {
        /* 压缩后读数据长度处于range5的最小值，ddr使用 */
        unsigned int cps_mem_len_rng5_low    : 10;      /* [9:0] */
        unsigned int reserved0               : 6;       /* [15:10] */
        /* 压缩后读数据长度处于range5的最大值，ddr使用 */
        unsigned int cps_mem_len_rng5_high   : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_mem_len_rng5_u;

/* define the union ddrc_his_top_cps_ctrl_u */
typedef union {
    struct {
        /* 压缩dfx时钟门控 */
        unsigned int cps_gt_en               : 1;       /* [0] */
        /* 压缩dfx按照mid统计 */
        unsigned int cps_mid_en              : 1;       /* [1] */
        /* 压缩使能 */
        unsigned int cps_en                  : 1;       /* [2] */
        /*
         * 压缩算法统计选择，
         * 2'b00：统计bdi和lz中最优算法的压缩个数
         * 2'b01：统计lz算法的压缩个数
         * 2'b10：统计bdi算法的压缩个数
         * 2'b11：不统计
         */
        unsigned int cps_algo                : 2;       /* [4:3] */
        /* 压缩模块ready的标记 */
        unsigned int cps_rdy                 : 1;       /* [5] */
        unsigned int reserved                : 26;      /* [31:6] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_ctrl_u;

/* define the union ddrc_his_top_cps_mid_rng_u */
typedef union {
    struct {
        /* 压缩dfx按照mid统计的最小值 */
        unsigned int cps_mid_low             : 16;      /* [15:0] */
        /* 压缩dfx按照mid统计的最大值 */
        unsigned int cps_mid_high            : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_top_cps_mid_rng_u;

#endif /* __DMC_TREG_C_UNION_DEFINE3_H__ */