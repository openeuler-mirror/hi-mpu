// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DMC_REG_OPE0_C_UNION_DEFINE_H__
#define __DMC_REG_OPE0_C_UNION_DEFINE_H__

#include "dmc_reg_ope0_c_union_define2.h"
#include "dmc_reg_ope0_c_union_define3.h"


/*
 * define register union
 */
/* define the union ddrc_ctrl_sref_u */
typedef union {
    struct {
        /*
         * sdram自刷新请求。
         * 1：进入自刷新状态；
         * 0：退出自刷新状态。
         * （注：ddr4除初始化以外的退出自刷新操作后，软件需要补发一个zqcl）
         * hihbm项目在软件自刷新期间不能发cim命令，因为这样命令不会丢掉，会导致退软件自刷新
         */
        unsigned int sref_req                : 1;       /* [0] */
        /*
         * ddrphy自刷新操作完成。
         * 1:配置从0到1的跳变表示ddrphy完成所有自刷新退出后必须的操作，dmc可以接受新的请求；
         */
        unsigned int sref_done               : 1;       /* [1] */
        /*
         * 注：sref_req的只读信号
         * sdram自刷新请求。
         * 1：进入自刷新状态；
         * 0：退出自刷新状态。
         */
        unsigned int sref_req_o              : 1;       /* [2] */
        /*
         * 送出处于dfs状态信号的起点选择。
         * 0：提起sref_req请求时送出
         * 1：两个rank进入自刷新后送出
         */
        unsigned int dfs_start_sel           : 1;       /* [3] */
        /*
         * 送出处于dfs状态信号的结束点选择。
         * 0：撤销sref_req请求时结束
         * 1：退出自刷新后结束
         */
        unsigned int dfs_end_sel             : 1;       /* [4] */
        /*
         * uce配置是否在退自刷新时需要补发zqcl操作，如果需要配置为一。当zqcl操作执行完成后拉低，表示uce期望的此次操作已经执行。
         * 注：对应ddr4的zqcl操作和ddr5的zq start+zq latch操作
         */
        unsigned int sref_zqcl_op            : 1;       /* [5] */
        /*
         * uce配置是否在退自刷新时需要补发zqcs操作，如果需要配置为一。当zqcs操作执行完成后拉低，表示uce期望的此次操作已经执行。
         * 注：对应ddr4的zqcs操作。
         */
        unsigned int sref_zqcs_op            : 1;       /* [6] */
        /*
         * 软件退自刷新请求，仅用于初始化阶段。
         * 1：退出自刷新状态；
         * 0：不触发退出自刷新
         */
        unsigned int soft_srx_req            : 1;       /* [7] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_ctrl_sref_u;

/* define the union ddrc_ctrl_sfbp_u */
typedef union {
    struct {
        /*
         * 软件排空使能。
         * 1：使能；
         * 0：禁止。
         * 当反压完成是，soft_bp_start拉低
         */
        unsigned int soft_bp_start           : 1;       /* [0] */
        /*
         * 软件排空成功指示信号。
         * 1：排空成功；
         * 0：未使能软件排空或者处于排空过程中。
         */
        unsigned int soft_bp_ok              : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_ctrl_sfbp_u;

/* define the union ddrc_ctrl_ddrrst_u */
typedef union {
    struct {
        /*
         * sdram复位。
         * 1：复位无效；
         * 0：复位有效。
         */
        unsigned int ddr_rst_n               : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_ctrl_ddrrst_u;

/* define the union ddrc_cfg_workmode_func3_u */
typedef union {
    struct {
        /*
         * 注：pd_en的只读信号
         * pd功能使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int reserved0               : 8;       /* [7:0] */
        /*
         * pd功能使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int pd_en                   : 8;       /* [15:8] */
        /*
         * 【仅lpddr使用】
         * 从pd/lp退出时，使用少打拍分支。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int pd_exit_opt             : 1;       /* [16] */
        unsigned int reserved1               : 1;       /* [17] */
        /*
         * 【仅lpddr使用】
         * 从pd/lp退出时，是否提前2拍将clkoff送到dfi接口上。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int pdx_clkoff_opt          : 1;       /* [18] */
        /*
         * 通道间同步刷新功能的使能：
         * 1：使能同步刷新
         * 0：关闭同步刷新
         */
        unsigned int syn_aref_en             : 1;       /* [19] */
        /*
         * 自适应pd功能使能。
         * 0：关闭自适应pd功能
         * 1：打开自适应pd功能
         */
        unsigned int pd_adpt_en              : 1;       /* [20] */
        /*
         * 强制进入precharge pd的使能
         * 1：每次pd都强制进入precharge pd
         * 0：不强制进入precharge pd
         * 注意：cke_share_map!=00时，不能同时打开fast_pd_en和force_pre_pd_en
         */
        unsigned int force_pre_pd_en         : 1;       /* [21] */
        /*
         * [性能调优配置]rank之间的刷新触发增加offset，使rank间sbr错开启动，尽量避免rank之间同时刷新导致局部性能大幅下降。
         * 0：aref_cnt计数器计到0触发刷新请求。
         * 1：aref_cnt计数器计到aref_prd的一半触发刷新请求。
         */
        unsigned int aref_offset_en          : 8;       /* [29:22] */
        unsigned int reserved2               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_workmode_func3_u;

/* define the union ddrc_cfg_workmode_func0_u */
typedef union {
    struct {
        /*
         * zqc功能使能，每bit对应一个rank。
         * 0：禁止；
         * 1：使能。
         * （注：ddr4模式下，如果要配置进退自刷新必须使能zq）
         */
        unsigned int zqc_en                  : 8;       /* [7:0] */
        /*
         * refresh功能使能，每bit对应一个rank。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int aref_en                 : 8;       /* [15:8] */
        /*
         * [仅ddr5、lpddr支持]
         * ddr5的row hammar功能使能，每bit对应一个rank。
         * 0：禁止；
         * 1：使能
         */
        unsigned int rh_en                   : 8;       /* [23:16] */
        /*
         * [rm-d2支持]
         * bank open时间达到配置水线后提起table是否提起 per bank precharge请求
         * 0：禁止；
         * 1：使能
         */
        unsigned int tras_max_pre_en         : 1;       /* [24] */
        /*
         * [仅lpddrx支持]
         * pd状态下是否使能bhs功能。
         * 0：禁止；
         * 1：使能
         */
        unsigned int pd_bhs_en               : 1;       /* [25] */
        /*
         * [仅lpddrx支持]
         * srpd状态下是否使能bhs功能。
         * 0：禁止；
         * 1：使能
         */
        unsigned int srpd_bhs_en             : 1;       /* [26] */
        /*
         * [仅mr-d2支持]
         * bank open时间达到配置强制水线后func提起precharge all请求
         * 0：发一轮perbank precharge 代替precharge；
         * 1：func直接发precharge all
         */
        unsigned int tras_max_preall_en      : 1;       /* [27] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_workmode_func0_u;

/* define the union ddrc_cfg_workmode_func1_u */
typedef union {
    struct {
        /*
         * [仅lp支持]
         * tmon功能使能，每bit对应一个rank。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int tmon_en                 : 8;       /* [7:0] */
        /*
         * dummy rd功能使能，每bit对应一个rank。复用为ddr5 ecs使能信号
         * 0：禁止；
         * 1：使能。
         */
        unsigned int dummy_rd_en             : 8;       /* [15:8] */
        /*
         * [仅lp5支持]
         * wck2dqi oscillator功能使能，每bit对应一个rank。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int osc_i_en                : 8;       /* [23:16] */
        /*
         * [仅ddr4不支持]
         * oscillator功能使能，每bit对应一个rank。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int osc_o_en                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_workmode_func1_u;

/* define the union ddrc_cfg_workmode_func2_u */
typedef union {
    struct {
        /*
         * rank禁止开关：
         * 1：禁止某个rank的auto refresh/selfrefresh/tmon/dummy rd等功能
         * 0：正常工作模式。
         * 注意：该寄存器只允许在初始化时配置，不允许动态配置。在cke_share_map配置不为零，时配置有约束，
         * 具体见《himddrcv620 ip 配置流程说明.docx》
         */
        unsigned int rank_disable            : 8;       /* [7:0] */
        /*
         * 硬件使能dfi的lp接口。
         * 1：使能硬件自动控制lp接口；
         * 0：由软件控制lp接口
         * 注意：只有在先打开pd_en或asref_en之后，lp_en才会有意义。即lp_en要有pd_en或asref_en为前提，
         * 否则，当pd_en=0并且asref_en=0时，lp_en配置为1也是无效的。
         */
        unsigned int lp_en                   : 1;       /* [8] */
        /*
         * aref刷新命令完成以后经tcmdcke时间进power down，而不是等trfc以后再进power down。
         * 0：禁止；
         * 1：使能。
         * 注意：cke_share_map!=00时，不能同时打开fast_pd_en和force_pre_pd_en；
         * ddrx_3ds_en=1时，不能打开fast_pd_en
         * rec_on=1时需要配置fast_pd_en=0；
         */
        unsigned int fast_pd_en              : 1;       /* [9] */
        /*
         * 硬件使能dfi的slp接口。
         * 1：使能硬件控制slp接口；
         * 0：不使能硬件控制slp接口
         * 注意：只有在先打开pd_en及asref_en及lp_en之后，slp_en才会有意义。否则，当pd_en=0或asref_en=0或lp_en=0时，slp_en配置为1也是无效的。
         */
        unsigned int slp_en                  : 1;       /* [10] */
        /*
         * [仅lpddr5支持]                      退pd时是否走快速退pd分支。
         * 0：禁止；
         * 1：使能。
         * 注意：该功能生效时，pdx_clkoff_opt功能失效。
         */
        unsigned int fast_pdx_en             : 1;       /* [11] */
        /*
         * [仅lpddr5支持]
         * lp5用来标记rank对应的是否为master die，每个bit对应一个rank。非master die或非lp5时要配为0。
         * 0：非master die
         * 1：为master die
         */
        unsigned int zq_master               : 4;       /* [15:12] */
        /*
         * dram自动进入selfrefresh使能。
         * 1：使能；
         * 0：禁止。
         * 注意，当软件要求退出自刷新时，可能由于dmc queue中没有命令，而仍然处于自动自刷新状态。
         * 所以要强行退出自刷新，需要将asref_en和sref_req同时配置为0.
         */
        unsigned int asref_en                : 8;       /* [23:16] */
        /*
         * ddr5自动ecs模式使能开关。
         * 1：使能自动ecs模式，控制器通过周期发送refab命令解决ecs问题。
         * 0：禁止自动ecs模式，控制器通过周期发送mpc(ecs)命令解决ecs问题。
         * 注意：打开auto_ecs_mode功能时，对应rank的dummy_rd_en需要配置为1
         */
        unsigned int auto_ecs_mode           : 1;       /* [24] */
        /*
         * rm-d disturbace refresh使能
         * 0：关闭
         * 1：使能
         */
        unsigned int dst_ref_en              : 1;       /* [25] */
        /*
         * rm-d fg refresh使能
         * 0：关闭
         * 1：使能
         */
        unsigned int fg_ref_en               : 1;       /* [26] */
        /*
         * idle aref优化使能
         * 0：关闭
         * 1：使能
         */
        unsigned int idle_aref_opt           : 1;       /* [27] */
        /*
         * 自适应aref优化使能
         * 0：关闭
         * 1：使能
         */
        unsigned int aref_type_adpt          : 1;       /* [28] */
        /*
         * 自适应自刷新周期功能使能
         * 0：关闭
         * 1：使能
         */
        unsigned int asref_prd_adpt_en       : 1;       /* [29] */
        /*
         * pre命令是否需要打断pd_prd计数
         * 0：需要
         * 1：不需要
         */
        unsigned int pdx_sw                  : 1;       /* [30] */
        /*
         * 快速退pd是否采用优化路径。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int pdx_opt_en              : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_workmode_func2_u;

/* define the union ddrc_cfg_pbr1_u */
typedef union {
    struct {
        /* 用于控制每档刷新率下是否可以发送pbr。每一bit代表一个刷新档位。           1：可以发pbr。                          0：不可以发pbr。 */
        unsigned int pbr_rate_ctrl           : 16;      /* [15:0] */
        unsigned int ref_sw_level            : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_pbr1_u;

/* define the union ddrc_cfg_lp0_u */
typedef union {
    struct {
        /*
         * bhs接口的ack状态。
         * 1：表示dx_aphy处于下电状态；
         * 0：表示dx_aphy处于上电状态。
         */
        unsigned int bhs_ack                 : 1;       /* [0] */
        /*
         * lp接口的ack状态。
         * 1：表示phy处于power down状态；
         * 0：表示phy处于非power down状态。
         */
        unsigned int lp_ack                  : 1;       /* [1] */
        /*
         * 配置ddr_lp_req模式，如果配置为一表示全局时钟门控的lp握手只考虑mddrc_top，提了请求就给ack，不选择来自顶层输入的ddr_lp_ack。
         * 00--ddr_lp_ack选择顶层输入；
         * 01--ddr_lp_ack不选择顶层输入。
         * 10--选择顶层的dfi_slp_ack输入。
         */
        unsigned int ddr_lp_mode             : 2;       /* [3:2] */
        /*
         * lp接口的tlp_wake时间,其档位与dfi协议一一对应。
         * 'b0000: 16cycles
         * 'b0001: 32cycles
         * 'b0010: 64cycles
         * 'b0011: 128cycles
         * 'b0100: 256cycles
         * 'b0101: 512cycles
         * 'b0110: 1024cycles
         * 'b0111: 2048cycles
         * 'b1000: 4096cycles
         * 'b1001: 8192cycles
         * 'b1010: 16384cycles
         * 'b1011: 32768cycles
         * 'b1100: 65536cycles
         * 'b1101: 131072cycles
         * 'b1110: 262144cycles
         * 'b1111: is unlimited
         * 注意：phy不一定支持所有的阀值，需要根据phy的要求进行配置。
         */
        unsigned int tlp_wakeup              : 4;       /* [7:4] */
        /*
         * lp接口的tlp_resp时间
         * 0x0：0个时钟周期；
         * 0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。                     注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int tlp_resp                : 4;       /* [11:8] */
        /*
         * 从cke拉低到phy进入低功耗所需等待时间。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         * 因为在dmc侧将cke拉低后，cke需要穿过pub和phy，
         * 最终才能到达ddr。故在最终到达ddr之前，不能将iopowerdown或clk gating掉。
         * 该参数根据不同的phy会有所不同，针对g2 multiphy,在control sdr模式下该值需要使用0xa；
         * 如果pd_prd配置的值大于(bl/2+tcl+2)，则该值可以配置成0xa-(pd_prd-(bl/2+tcl+2)).
         * 对于control hdr模式，上述值配置可减半。
         */
        unsigned int t_wcke                  : 4;       /* [15:12] */
        /* 表示系统在进入lp后到提起ddr_lp_req的时间间隔。
        注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int sys_lp_prd              : 12;      /* [27:16] */
        /*
         * 表示进入pd时也不提起dfi_lp_req。
         * 1：dram进入pd不会提起dfi_lp_req；
         * 0：dram进入pd后，会提起dfi_lp_req。
         */
        unsigned int pd_lp_forbit            : 1;       /* [28] */
        /*
         * 表示进入自动自刷新时也不提起dfi_lp_req。
         * 1：dram进入asref不会提起dfi_lp_req；
         * 0：dram进入asref后，会提起dfi_lp_req。
         */
        unsigned int asref_lp_forbit         : 1;       /* [29] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_lp0_u;

/* define the union ddrc_cfg_lp1_u */
typedef union {
    struct {
        /*
         * 动态设置dfi_lp_wakeup功能使能控制。
         * 1：使能
         * 0：禁止
         */
        unsigned int dyn_lp_wakeup_en        : 1;       /* [0] */
        unsigned int reserved0               : 7;       /* [7:1] */
        /* 进入level3 phy低功耗的wakeup值。需要参考pack内相应的门限设置来配置。 */
        unsigned int tlp_wakeup_l3           : 4;       /* [11:8] */
        unsigned int reserved1               : 4;       /* [15:12] */
        /* 进入level2 phy低功耗的wakeup值。需要参考pack内相应的门限设置来配置。 */
        unsigned int tlp_wakeup_l2           : 4;       /* [19:16] */
        /*
         * 所有rank都进到pd或自动自刷新，到提起lp请求的周期数（以dmc时钟计）。
         * 0:1拍
         * n:n拍
         */
        unsigned int lp_prd                  : 7;       /* [26:20] */
        /*
         * 所有rank进到pd或自动自刷新以后是否等待一段时间再提lp请求。
         * 0：不等
         * 1：等一段时间
         */
        unsigned int pdlp_sep                : 1;       /* [27] */
        unsigned int reserved2               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_lp1_u;

/* define the union ddrc_cfg_lp2_u */
typedef union {
    struct {
        /*
         * 进入level2 phy低功耗模式的idle时间设置。该idle时间从dfi_lp_req&dfi_lp_ack握手成功并且进自刷新后开始计数。
         * 注意：这里是以低频clk_free时钟来计数，而不是dmc的主时钟。使能动态dfi wakeup功能时，该寄存器的值必须为非0值，
         * 且该寄存器的值需要比lp_l3_idle的值小。每一个周期代表16个低频clk_free时钟周期。
         */
        unsigned int lp_l2_idle              : 23;      /* [22:0] */
        /*
         * 为了保证器件关闭时间中后，才可以进入lp模式，增加的时序间隔配置。
         * 0 ：没有要求器件关闭时钟才能进lp模式；
         * 其他：等待的周期数。
         */
        unsigned int tlp_waitcc              : 8;       /* [30:23] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_lp2_u;

/* define the union ddrc_cfg_lp3_u */
typedef union {
    struct {
        /*
         * 进入level3 phy低功耗模式的idle时间设置。该idle时间从dfi_lp_req&dfi_lp_ack握手成功并进自刷新后开始计数。
         * 注意：这里是以低频clk_free时钟来计数，而不是dmc的主时钟。使能动态dfi wakeup功能时，该寄存器的值必须为非0值，
         * 且该寄存器的值需要比lp_l2_idle的值大。每一个周期代表16个低频clk_free时钟周期。
         */
        unsigned int lp_l3_idle              : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_lp3_u;

/* define the union ddrc_cfg_sref_u */
typedef union {
    struct {
        unsigned int reserved0               : 1;       /* [0] */
        /* lpddr4模式下，是否允许在软件自刷新下进入powerdown */
        unsigned int sref_pd                 : 1;       /* [1] */
        /*
         * 软件进自刷新时，tmon/dumrd/osc/zq/phyupd等是否自动停止。
         * 1:表示自动停止使能；
         * 0:表示自动停止禁止。
         * 注意，该位使用能，在进入自刷新前，硬件会自动将tmon/dumrd/osc/zq/phyupd等停止，
         * 以防止在自刷新当中发出这些命令以扰乱training.
         * 注意：该寄存器不允许在自刷新进入后动态配置。
         */
        unsigned int sref_flush_en           : 1;       /* [2] */
        /*
         * ddrc低功耗时钟切换控制。ddrc进入低功耗状态（ddr self refresh）状态是否反压axi接口命令。
         * 1：切频，不反压接口命令，时钟切换完成后，继续执行原有命令；
         * 0：在进入sr过程中反压命令，进入到sr状态以后不反压命令，直接返回ok响应，但数据是错误的。
         * 注：由于mddrc采用fast resp的方式。即对于写命令，在axi端口完成多路仲裁后就会返回resp，
         * 对于dmc侧的error无法识别。所以设计时这里无法采用返回err的方式。
         * ddrx中只存在clk_switch=0的场景。
         */
        unsigned int clk_switch              : 1;       /* [3] */
        /*
         * 同时反压主通路和func通路所有命令标志信号。
         * 1：反压；
         * 0：不反压。
         * 该信号使用场景：
         * 1、在ddr5的retraining流程中配置为1；
         * 2、在lpddrx的cas fs流程中配置为1.
         */
        unsigned int all_bp_en               : 1;       /* [4] */
        /*
         * 在dfs切频过程中是否反压命令入口，反压时在dfs过程中也不允许命令进queue，不反压时允许命令进queue。
         * 1'b0: 不反压命令入口
         * 1'b1: 反压命令入口
         */
        unsigned int dfs_bp_cmdin            : 1;       /* [5] */
        /*
         * [仅lpddr5支持]
         * 是否进入深度睡眠dsm模式，和sref_req配合使用。
         * 1：进入；
         * 0：不进入。
         */
        unsigned int sref_dsm                : 1;       /* [6] */
        /* 控制器发送进入自刷新命令到返回csys_ack的等待时间。延时值为配置值*16个dmc周期. */
        unsigned int csysack_lat             : 4;       /* [10:7] */
        /*
         * 是否响应硬件异常而发起的进自刷新的请求。
         * 1'b0: 不响应
         * 1'b1: 响应
         */
        unsigned int allow_csysreq           : 1;       /* [11] */
        /*
         * 自刷新广播模式使能。自刷新操作时，所有rank进退时序都同rank0的。同时进退。
         * 对于ddrx和hihbm只支持广播模式，要求所有rank同时进退，且其他时序也要求一致，必须配置。
         * 0--各自进退；
         * 1--所有rank同rank0同时进退，期间时序也一样。
         */
        unsigned int sref_fix_r0             : 1;       /* [12] */
        /*
         * 【仅ddr5使用】
         * 对于ddr5，自刷新退出需要三个nop命令，或者至少连续3拍片选拉低。通过此配置来控制退自刷新时是否需要toggle cs的控制使能。
         * 如果使能则连续cs拉低期间会toggle，否则连续为低。
         * 0：不使能；
         * 1：使能。
         */
        unsigned int nop_togg_en             : 1;       /* [13] */
        /*
         * ddr5进入自刷新命令ca9命令线的值。
         * 0：ca9为0；
         * 1：ca9为1。
         */
        unsigned int sref_ca9                : 1;       /* [14] */
        /*
         * ddr4/ddr5退出自刷新强制发送zq操作使能。
         * 0--不强制发送，软件配置是否要发送。
         * 1--强制发送。
         */
        unsigned int force_zq_en             : 1;       /* [15] */
        /*
         * 软件请求或系统请求进自刷新时，是否先排空aref的pstpnd之后再响应自刷新请求。
         * 1:表示先排空pstpnd之后再响应；
         * 0:表示不需要排空pstpnd直接响应。
         * 注意，该功能和sref_flush_en功能相互独立，可分别进行配置。
         */
        unsigned int aref_flush_en           : 1;       /* [16] */
        /*
         * 【仅ddr5使用】
         * ddr5如果使用两个sub-ch时，使能sref_ch_sync后，将会两个sub-ch同时进入刷新和同时退出刷新。
         * 0--两个子通道各自进退自刷新；
         * 1--两个自通道同时进退自刷新。
         * 注意：ddr5 dimm场景必须配置为1，非dimm场景可根据需求配置
         */
        unsigned int sref_ch_sync            : 1;       /* [17] */
        /*
         * 自刷新是否会因为刷新pstpnd大于pstpnd_level产生的请求退出自刷新状态。
         * 1：表示自刷新会响应刷新的请求退出
         * 0：表示自刷新不会响应刷新的请求退出
         * 注意：ddrx、hihbm必须配置aref_force_srx=0。lpddrx配置为1.
         */
        unsigned int aref_force_srx          : 1;       /* [18] */
        /*
         * 自动自刷新状态下接到软件自刷新请求时，切换到软件自刷新的模式。
         * 0：表示不退出自刷新状态，直接将状态标志切换到软件自刷新状态。
         * 1：表示退出自刷新，再重新进入软件自刷新状态。
         * 注意：ddrx、hihbm必须配置为1。lpddrx必须配置为0
         */
        unsigned int sref_switch_mode        : 1;       /* [19] */
        /*
         * 只有刷新pstpnd个数小于asref_aref_level时才能提起自动自刷新请求。
         * 4'h0：表示只有刷新都排空后才可以提起自动自刷新请求；
         * 4'h1~4'hf：表示刷新pstpnd小于等于水线时才可以提起自动自刷新请求；
         *
         * 注意：ddr5非3ds场景下asref_aref_level必须大于syn_pstpnd_level;
         * 3ds场景下固定配置为1；
         * 建议配置为协议规定最大pstpnd数量的一半：
         * ddr5 1x刷新率时配置为2；2x刷新率时配置为4；
         * ddr4 1x刷新率时配置为4；2x刷新率时配置为8；
         * 若pstpnd_level配置大于协议规定最大pstpnd数量的一半时，asref_aref_level必须小于等于建议值。
         * 若不使用该功能，配置为大于等于pstpnd_level的值即可。
         */
        unsigned int asref_aref_level        : 4;       /* [23:20] */
        /* 【仅hihbm颗粒使用】                   用以指示颗粒进入sref状态还是直接进入srpd状态。
         * 0：表示只能进入sref状态。                     1：表示只能进入srpd状态。 */
        unsigned int srpd_en                 : 1;       /* [24] */
        /*
         * 只有刷新pstpnd个数小于sref_aref_level时才能提起软件自刷新/rec请求。
         * 5'h0：表示只有刷新都排空后才可以提起软件自刷新/rec请求；
         * 5'h1~'h1f：表示刷新pstpnd小于等于水线时才可以提起软件自刷新/rec请求；
         * 注意：ddrx颗粒2x刷新模式时配置值会变为两倍。
         * 例如：配置为1实际pstpnd增加2.
         */
        unsigned int sref_aref_level         : 5;       /* [29:25] */
        unsigned int reserved1               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_sref_u;

/* define the union ddrc_cfg_asref_u */
typedef union {
    struct {
        /*
         * sdram低功耗（auto selfrefresh）周期配置。当ddrc在连续的asref_prd个周期内没有接受到命令，则控制sdram进入到自刷新状态，
         * 当新命令到来，则控制sdram退出低功耗状态。（使能自动自刷新时不支持配为0。）
         * 0x1～0xfff：nx16个时钟周期。
         * 注意：该参数仅在asref_en为1时有效。
         * 这里是以低频clk_free时钟来计数，而不是dmc的主时钟。每一个周期代表16个低频clk_free时钟周期。
         * 静态配置，仅初始化配置，不允许在func使能之后改配。
         * 注意：aref_comp配置为1时，asref_prd时间长度需要配置大于1x trefi的时间长度.
         */
        unsigned int asref_prd               : 23;      /* [22:0] */
        unsigned int reserved0               : 5;       /* [27:23] */
        /*
         * sdram低功耗（auto selfrefresh）周期计算模式选择；
         * 0：patrol scrubbing 发出的命令不重置asref_pd计时。
         * 1：所有命令进入dmc后都重新进行asref_prd计时。
         */
        unsigned int asref_prd_mode          : 1;       /* [28] */
        unsigned int asref_rw_cmd_stat_en    : 1;       /* [29] */
        unsigned int reserved1               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_asref_u;

/* define the union ddrc_cfg_pd_u */
typedef union {
    struct {
        /*
         * 低功耗模式（powerdown），sdram时钟控制。
         * 1：关断sdram时钟；
         * 0：不关断sdram时钟。
         */
        unsigned int pd_cc                   : 1;       /* [0] */
        /*
         * sdram低功耗（power down）周期配置。当ddrc在连续的pd_prd个周期内没有接受到命令，则控制sdram进入到低功耗状态，
         * 当新命令到来，则控制sdram退出低功耗状态。
         * 0x00～0x7fff：n个时钟周期。
         * 注意：该参数仅在pd_en为1时有效。      注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int pd_prd                  : 15;      /* [15:1] */
        /*
         * clk与cke关系设置。
         * 0x0~0x7：phy关闭时钟相对cke的延时，跟具体的ddrphy相关。
         * 例如snps g2 multiphy配置为5；
         * snps 32phy配置为0。
         */
        unsigned int t_clk_cke               : 4;       /* [19:16] */
        /*
         * [仅ddr5/rm-d支持]
         * 但进行power down操作时，是否打开odt功能。每个rank单独配置。
         * 0-打开
         * 1--不打开
         * （注：单rank模式下可以配置开或关，多rank模式下需要配置为全1）
         */
        unsigned int pd_odt_ddr5             : 8;       /* [27:20] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_pd_u;
typedef union {
    struct {
        /*
         * bhs是否握手成功。
         * 1：握手成功或未使能bhs功能；
         * 0：未握手成功。
         */
        unsigned int bhs_done                : 1;       /* [0] */
        /* slp接口的ack状态。 */
        unsigned int slp_ack                 : 1;       /* [1] */
        unsigned int reserved                : 24;      /* [25:2] */
        /*
         * dmc顶层输出的同步刷新请求信号的脉冲是否进行扩展：
         * 0：不扩展，默认一拍宽度
         * n：扩展n拍，脉宽共为n+1拍
         */
        unsigned int syn_aref_req_exd        : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_cfg_slp_u;
/* define the union ddrc_cfg_aref0_u */
typedef union {
    struct {
        /*
         * auto refresh优化使能。
         * 1：使能自动刷新优化；
         * 0：禁止自动刷新优化。
         * dmc会在每次auto refresh时动态检测ddr是否空闲，如果空闲，则发送aref命令，否则将等待，直到aref周期累积到9个aref周期时，
         * 强行终止ddr访问，插入aref命令。
         */
        unsigned int aref_opt                : 1;       /* [0] */
        /*
         * ddr5刷新refresh interval rate功能有效开关。
         * 1：使能rir功能。
         * 0：禁止rir功能。
         */
        unsigned int aref_rir_en             : 1;       /* [1] */
        /*
         * 两次自刷新之间是否要额外增加一个refresh命令。
         * 注：ddrx初始化结束之后配置。
         */
        unsigned int aref_comp               : 1;       /* [2] */
        /*
         * lpddr4模式下postponed计数是使用modified mode还是legacy mode.
         * 1: modified mode；
         * 0:legacy mode。
         */
        unsigned int modified_mode           : 1;       /* [3] */
        /*
         * 优化自动刷新模式的水线配置。
         * 4'b0000：表示水线为1；
         * 4'b0001：表示水线为1；
         *   ~
         * 4'b0111：表示水线为7；
         *   ~
         * 4'b1111：表示水线为15；
         * 注意：如果在lpddr2/lpddr3模式下，如果trefi<7.8us，由于trefbw参数的限制，postponed必须小于等于4。
         * 在ddr4中，1x刷新率下最多pstpnd8个，2x和4x刷新率下最多pstpnd16个。
         * 3ds场景下由于刷新时间较长，为防止丢刷新，需配置pstpnd_level=1
         */
        unsigned int pstpnd_level            : 4;       /* [7:4] */
        /*
         * 配置当无法发若干个auto refresh命令后，则会上报中断。
         * 0x0~0x1f：n个auto refresh。
         * aref_alarm_num应大于pstpnd_level
         */
        unsigned int aref_alarm_num          : 5;       /* [12:8] */
        /*
         * aref_comp配置为1时退出软件自刷新时需要补发刷新的个数，aref_comp配置为0时无效，保持复位值即可。
         * 0：1x刷新模式补发1个刷新，2x刷新模式补发2个刷新
         * 1：1x刷新模式补发2个刷新，2x刷新模式补发4个刷新。
         * 注意：当aref_force_srx配置为0时，必须配置aref_comp_num=1。
         */
        unsigned int aref_comp_num           : 1;       /* [13] */
        unsigned int aref_rw_cmd_stat_en     : 1;       /* [14] */
        unsigned int reserved0               : 1;       /* [15] */
        /*
         * 当发起phyupd时，如果postponed的水线超过该寄存器配置的范围，则要将其排空到小于等于该水线。
         * 0:表示水线为1；
         * 1:表示水线为1；
         * …
         * n:表示水线为n.
         */
        unsigned int phyupd_level            : 4;       /* [19:16] */
        /*
         * [dynamic]：支持动态配置。
         * 对于ddrx：
         * 5'h01：trefi*4
         * 5'h02：trefi*2
         * 5'h03：trefi*1
         * 5'h04：trefi*0.5
         * 5'h05：trefi*0.25
         * 5'h06：trefi*0.25
         * 其余：保留。
         * 注意：对于ddr4的fix 2x模式和ddr5的fgr模式下默认配置为5'h04。
         * 对于lpddrx/hihbm：
         * lpddr4/hihbm档位对应关系与ddrx一致。
         * lpddr5对应关系如下：
         * 5'h01：trefi*8
         * 5'h02：trefi*6
         * 5'h03：trefi*4
         * 5'h04：trefi*3.3
         * 5'h05：trefi*2.5
         * 5'h06：trefi*2.0
         * 5'h07：trefi*1.7
         * 5'h08：trefi*1.3
         * 5'h09：trefi*1
         * 5'h0a：trefi*0.7
         * 5'h0b：trefi*0.5
         * 5'h0c：trefi*0.25
         * 5'h0d：trefi*0.25 de-rating
         * 5'h0e：trefi*0.125
         * 5'h0f：trefi*0.125 de-rating
         * 根据温度，配置为协议规定的档位，或者配置为比当前温度要求更快的档位。
         */
        unsigned int aref_rate               : 5;       /* [24:20] */
        /*
         * 同步刷新模式的水线配置。
         * 4'b0000：表示水线为0；
         *   ~
         * 4'b0111：表示水线为7；
         *   ~
         * 4'b1111：表示水线为15；
         * 注意：syn_pstpnd_level必须不大于pstpnd_level
         */
        unsigned int syn_pstpnd_level        : 4;       /* [28:25] */
        /*
         * dmc顶层输出的同步刷新请求信号的脉冲是否进行扩展：
         * 0：不扩展，默认一拍宽度
         * n：扩展n拍，脉宽共为n+1拍
         */
        unsigned int reserved1               : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_aref0_u;

/* define the union ddrc_cfg_aref1_u */
typedef union {
    struct {
        unsigned int reserved                : 16;      /* [15:0] */
        /*
         * 每bit对应一个refresh rate的档位。
         * 1：表示使能该档位；
         * 0：表示关闭该档位。
         * 【仅lpddrx使用】
         */
        unsigned int rf_rate_ctrl            : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_aref1_u;

/* define the union ddrc_cfg_pbr_u */
typedef union {
    struct {
        /*
         * 在rank空闲的时候是否允许发perbank刷新。
         * 注意，perbank刷新需要唤醒power down状态，所以考虑到功耗在rankidle时应该禁止发perbank刷新。
         * 考虑到性能和延时，空闲状态允许发perbank。
         */
        unsigned int sbr_idle_en             : 1;       /* [0] */
        /*
         * 计算sbr优先发送哪个bank的刷新的权重模式，值越大优先级越低：
         * 00：只看open的bank个数。
         * 01：只看有命令的bank个数。
         * 10：open的和有命令的个数相加。
         * 11：有命令的bank个数乘2在和open的相加。
         */
        unsigned int sbr_weight_mode         : 2;       /* [2:1] */
        unsigned int reserved0               : 1;       /* [3] */
        /* 当sbr_req_mode配置为01，如果有命令的bank达到该配置值，则强行发送pbr命令。 */
        unsigned int sbr_frcst_num           : 5;       /* [8:4] */
        /*
         * [仅ddr5支持]
         * samebank刷新时是否支持samebank precharge。
         */
        unsigned int sbr_sbpre_en            : 1;       /* [9] */
        /*
         * [ddr5/lpddrx支持]
         * 0：提perbank/samebank刷新请求时，不要求对应bank是关闭的，但是关闭的bank会优先发送。
         * 1：只有对应所有bank都关闭，或者还剩未刷新的bank数量少于3时，才能提perbank/samebank刷新请求。
         * 2，3：保留。
         */
        unsigned int sbr_req_mode            : 2;       /* [11:10] */
        /*
         * [ddr5/lpddrx/hihbm支持]
         * perbank/samebank刷新时每个rank需要发送刷新的bank组数量减1。
         * 注意，ddr5的配置与每个bg的bank数量对应。hihbm在10h模式下，需要两个sid分别刷新，需要将bank数配置为0xf，5h下配置为0x7。
         */
        unsigned int sbr_bank_num            : 4;       /* [15:12] */
        /*
         * 最多有几个rank同时处于sbr状态
         * n：最多n+1个rank同时处于sbr状态
         * 注意：4rank场景下需要配置大于0的值
         */
        unsigned int sbr_max_rank_num        : 3;       /* [18:16] */
        /* sbr命令是否计算到tfaw时序约束中。 */
        unsigned int sbr_faw_constr          : 1;       /* [19] */
        /*
         * 每个rank内的pbr结束后到下一个pbr开始要增加的间隔要求，以减少刷新对load latency的影响。
         * ddr5在低温模式下建议配置为75ns，高温模式下配置为0。
         */
        unsigned int sbr_gap_cnt             : 8;       /* [27:20] */
        /* pbr触发某个bank操作前bp que的rw请求需要的响应时间（dmc周期数）。（备份配置，当前架构下保持默认值即可） */
        unsigned int sbr_rw_hold_gap         : 3;       /* [30:28] */
        unsigned int reserved1               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_pbr_u;

/* define the union ddrc_cfg_aref2_u */
typedef union {
    struct {
        /*
         * 配置多rank刷新模式。
         * 0：1个物理rank刷新；
         * 1：dual-rank刷新模式，rank0/rank2，rank1/rank3，rank4/rank6，rank5/rank7一起刷新；
         * 2：dual-rank刷新模式，rank0/rank4，rank1/rank5，rank2/rank6，rank3/rank7一起刷新；
         * 3：保留。
         * 注意：使用dual_rank刷新模式时pbr_en需要配置为0。
         * 通道0在以下场景必须打开dual-rank刷新模式：
         * 1：非3ds 1x模式中未被disable的rank数大于5个的场景
         * 2：非3ds 2x模式中未被disable的rank数大于4个的场景
         * 3：3ds 2个物理rank未被disable时，lg_rank>4的场景
         * 4：3ds 大于2个物理rank未被disable时，lg_rank>=4的场景
         * 通道1在以下场景必须打开dual-rank刷新模式：
         * 1：3ds 2个物理rank未被disable时，lg_rank>4的场景
         * 2：3ds 大于2个物理rank未被disable时，lg_rank>=4的场景
         */
        unsigned int multi_rank_aref_mode    : 2;       /* [1:0] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_aref2_u;

/* define the union ddrc_cfg_zq_u */
typedef union {
    struct {
        /*
         * zq命令周期。
         * 0x000：16个25mhz时钟周期；
         * 0x001～0x7fffffff：每nx16个周期发起一次zq校准。
         * 另外，需要注意，这里是以25mhz时钟来计数，而不是dmc的主时钟。每一个周期代表16个25mhz时钟周期。
         * [注：ddrx模式下，实际测试中该值配置为128ms]
         */
        unsigned int tzq_prd                 : 28;      /* [27:0] */
        /*
         * 注：仅lp支持。
         * zq通道间错开功能使能控制。
         * 1：使能
         * 0：禁止。
         * 注意：不支持动态配置该寄存器，如果使能该功能，需要打开寄存器zqc_en。
         */
        unsigned int zq_ch_mode              : 1;       /* [28] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_zq_u;

/* define the union ddrc_cfg_rh_u */
typedef union {
    struct {
        /* ddr5 row hammar统计act命令水线。 */
        unsigned int raaimt                  : 8;       /* [7:0] */
        /* ddr5 row hammar统计act命令最大阈值。 */
        unsigned int raammt                  : 12;      /* [19:8] */
        /*
         * ddr5 row hammar发ref命令减小raa cnt值模式。(不支持该功能)
         * 2'b00：减去raaimt；
         * 2'b01：减去raaimt的一半；
         * 2'b10：保留；
         * 2'b11：不加不减；
         */
        unsigned int raa_dec_mode            : 2;       /* [21:20] */
        /* 查询raa计数器配置的对应bank地址，其中高3bit未bg地址，低2bit为ba地址；
         * 注意：使用该功能前需要软件将func_clkon配置为1。 */
        unsigned int raainq_babg             : 5;       /* [26:22] */
        /* ddr5 3ds场景下查询raa计数器配置的对应cid地址；
         * 注意：使用该功能前需要软件将func_clkon配置为1。 */
        unsigned int raainq_cid              : 4;       /* [30:27] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_rh_u;

/* define the union ddrc_cfg_rh1_u */
typedef union {
    struct {
        /* 发送ref命令时减去累积的act的个数。 */
        unsigned int raaimt_ref_dec          : 7;       /* [6:0] */
        unsigned int reserved0               : 3;       /* [9:7] */
        /* 发送rfm命令时减去累积的act的个数。 */
        unsigned int raaimt_rfm_dec          : 10;      /* [19:10] */
        unsigned int reserved1               : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_cfg_rh1_u;

/* define the union ddrc_cfg_rh2_u */
typedef union {
    struct {
        /*
         * 【仅lpddr5】
         * 是否控制在某些刷新档位不发送rfm命令。
         * 0：所有刷新档位都发rfm
         * 1：由rh_rate_ctrl置为1的档位发送rfm
         */
        unsigned int rh_rate_en              : 1;       /* [0] */
        /*
         * 【仅lpddr5】
         * 配置在哪些刷新档位需要发送rfm命令，从低位到高位每个bit对应一个刷新档位。
         */
        unsigned int rh_rate_ctrl            : 16;      /* [16:1] */
        /*
         * 配置当存在某个bank的raa计数器记到超过该水线时，则会上报中断。
         * 0x0~0xfff：计数大于n时上报中断。
         * raa_alarm_num应大于raammt。
         */
        unsigned int raa_alarm_num           : 12;      /* [28:17] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_rh2_u;

/* define the union ddrc_cfg_osc0_u */
typedef union {
    struct {
        /*
         * oscillator的读取间隔配置寄存器。
         * 0x0: 和0x1相同。
         * 0x1~0xfffffff:每nx16个周期启动一次osc操作。
         * 注意：由于该寄存器为非0其实是使能oscillator读取功能，故在配置该寄存器之前需要先配置osc_threshold/osc_run_time寄存器。
         * 另外需要注意，这里是以低频clk_free时钟来计数，而不是dmc的主时钟。每一个周期代表16个低频clk_free时钟周期。
         */
        unsigned int osc_prd                 : 28;      /* [27:0] */
        /*
         * osc retrain触发中断使能。
         * 1：表示当osc超出阈值后需要通知pack做retrain。
         * 0：表示dmc只上报中断，不通知pack做retrain。
         */
        unsigned int osc_retrain_en          : 1;       /* [28] */
        /*
         * 【仅lpddr4/5】
         * 是否为x8器件场景。
         * 1：表示osc支持x8器件场景。
         * 0：表示osc不支持x8器件场景。
         */
        unsigned int osc_for_x8              : 2;       /* [30:29] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_osc0_u;

/* define the union ddrc_cfg_osc1_u */
typedef union {
    struct {
        unsigned int reserved                : 16;      /* [15:0] */
        /* oscillator的阀值。即将读回的oscillator的值与base count的值进行比较，如果超出该寄存器设定的范围，则上报中断，
         * 同时通知pack进行retraining.    注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int osc_o_threshold         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_osc1_u;

/* define the union ddrc_cfg_osc2_u */
typedef union {
    struct {
        unsigned int reserved                : 16;      /* [15:0] */
        /* oscillator的阀值。即将读回的oscillator的值与base count的值进行比较，如果超出该寄存器设定的范围，则上报中断，
         * 同时通知pack进行retraining.   注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int osc_i_threshold         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_osc2_u;

/* define the union ddrc_cfg_dum_rd0_u */
typedef union {
    struct {
        /*
         * trfc retrain命令类型设置。
         * 1'b0; mpc[wr fifo]&mpc[rd fifo]
         * 1'b1: mpc[rd dq cal.]
         */
        unsigned int ret_cmd_type            : 1;       /* [0] */
        unsigned int reserved0               : 3;       /* [3:1] */
        /*
         * trfc retrain期间发送的mpc命令个数。
         * 0x0~0xf: n+1个mpc命令
         * 注意：当ret_mpc_type设置为0时，这里的命令个数为mpc[wr fifo]&mpc[rd fifo]命令对的个数
         */
        unsigned int ret_mpc_cnt             : 4;       /* [7:4] */
        unsigned int reserved1               : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_dum_rd0_u;

/* define the union ddrc_cfg_dum_rd1_u */
typedef union {
    struct {
        /*
         * dummy read的读取间隔计数器。
         * 0x0：和0x1相同。
         * 0x1~0xfffffff:每nx16个周期如果没有读命令（包括mrr/mpc read命令），发起一次dummy read命令。
         * 注意，使能dummy read功能时，需要设置为非0值。
         * 另外，需要注意，这里是以低频clk_free时钟来计数，而不是dmc的主时钟。每一个周期代表16个低频clk_free时钟周期。
         * 复用给ddr5 ecs功能，表示2次ecs操作间隔
         */
        unsigned int dummy_rd_prd            : 28;      /* [27:0] */
        /*
         * dummy read读取模式控制。
         * 00：mpc的读；
         * 01：mrr的读取；
         * 10,11：reserve.
         * 复用给ddr5 ecs功能时需要配置为0
         */
        unsigned int dummy_rd_mode           : 2;       /* [29:28] */
        /*
         * ddr5 颗粒ecs计数模式。
         * 需要与颗粒mr14[5]配置一致
         */
        unsigned int ecs_count_mode          : 1;       /* [30] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_dum_rd1_u;
typedef union {
    struct {
        unsigned int tmon_temp_bdy_l         : 7;       /* [6:0] */
        unsigned int tmon_temp_bdy_h         : 7;       /* [13:7] */
        unsigned int reserved0               : 2;       /* [15:14] */
        unsigned int tmon_addr               : 8;       /* [23:16] */
        unsigned int reserved1               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_tmon_soft_u;
/* define the union ddrc_cfg_tmon_u */
typedef union {
    struct {
        /*
         * 读取器件温度的周期。
         * 0x0：和0x1相同；
         * 0x1~0xfffffff：每nx16个周期读取器件温度，每次读取一个rank。
         * 注意：这里是以低频clk_free时钟来计数，而不是dmc的主时钟。每一个周期代表16个低频clk_free时钟周期。
         */
        unsigned int tmon_prd                : 28;      /* [27:0] */
        /*
         * 报温询错误时是否同时看mr4的tuf标记。
         * 1'b0: 不使用tuf标记
         * 1'b1: 使用tuf标记
         */
        unsigned int use_tuf                 : 1;       /* [28] */
        /*
         * 【仅lpddr4/5】
         * 使用x8器件时，是否同时考虑两颗粒的温询结果，使用更严格结果。分rank配置。
         * 1'b0: 不使用
         * 1'b1: 使用
         */
        unsigned int tmon_for_x8             : 2;       /* [30:29] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_tmon_u;

#endif /* __DMC_REG_OPE0_C_UNION_DEFINE_H__ */
