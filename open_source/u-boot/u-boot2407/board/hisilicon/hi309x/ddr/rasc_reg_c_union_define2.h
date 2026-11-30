// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __RASC_REG_C_UNION_DEFINE2_H__
#define __RASC_REG_C_UNION_DEFINE2_H__

/* define the union rasc_cfg_ce_lvl_u */
typedef union {
    struct {
        /*
         * [dynamic]启动sparing pcls_lock online_sppr 前可动态改配。
         * sparing备份/虚拟lockstep重组或还原过程中出现可纠正错误次数阈值寄存器，当可纠正错误达到此阈值时，触发可纠错中断。
         * 0:非法配置，严禁配置；
         * n:代表出现n次错误阈值；(n>0)
         * 当需要更改ce_err_lvl前，需要配置rasc_cfg_clr[all_errcnt_clr]；
         */
        unsigned int ce_err_lvl              : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_ce_lvl_u;

/* define the union rasc_cfg_funnel_base_u */
typedef union {
    struct {
        /*
         * 漏斗阈值刻度配置寄存器。
         * 0:非法配置，严禁配置；
         */
        unsigned int funnel_cntr_base        : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_funnel_base_u;

/* define the union rasc_cfg_funnel_th_u */
typedef union {
    struct {
        /*
         * 漏斗阈值阈值寄存器。如funnel_cntr_base配置为1024，funnel_cntr_th配置值为n，
         则漏斗阈值为1024*n，当达到1024*n个周期后还未有可纠正错误增加，则可纠正错误个数减一。
         * 0:非法配置，严禁配置；
         * 注：当配置为0时，不具有漏斗功能。
         * 当需要更改funnel_cntr_th前，需要配置rasc_cfg_clr[all_errcnt_clr]；
         */
        unsigned int funnel_cntr_th          : 24;      /* [23:0] */
        /*
         * 漏斗计数器模式。
         * 0：表示检测到新的可纠正错误时不清零funnel_th_cnt；
         * 1：表示检测到新的可纠正错误时清零funnel_th_cnt。
         */
        unsigned int funnel_th_cnt_mode      : 1;       /* [24] */
        /*
         * patrol scrubbing发现的可纠正错误是否计入漏斗模式选择。
         * 0：ps发现的可纠正错误不计入漏斗；
         * 1：ps发现的可纠正错误计入漏斗。
         */
        unsigned int ps_corr_funnel          : 1;       /* [25] */
        unsigned int reserved                : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} rasc_cfg_funnel_th_u;

/* define the union rasc_cfg_err_buf_sel_u */
typedef union {
    struct {
        /*
         * [dynamic]可动态改配。
         * 软件控制错误信息读取寄存器：
         * 0：读取第一次错误信息；
         * 1：读取最后一次错误信息。
         * 2：dfx fifo的不可纠正信息
         */
        unsigned int err_buf_sel             : 2;       /* [1:0] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rasc_cfg_err_buf_sel_u;

/* define the union rasc_cfg_ds_u */
typedef union {
    struct {
        /*
         * 当ras读数据error时，支持demand scurbbing功能使能。
         * 0：不使能；
         * 1：使能。
         */
        unsigned int ds_en                   : 1;       /* [0] */
        /*
         * eccwb回读出现错误时，是否需要再读一次，判断是否是硬失效。
         * 0：不使能；
         * 1：使能。
         */
        unsigned int ce_rdbk_en              : 1;       /* [1] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * demand scrumb冲突比较放大倍数。
         * 'b0000：每拍dmc数据对应ddr的1个col；
         * 'b0001：每拍dmc数据对应ddr的2个col；
         * 'b0010：每拍dmc数据对应ddr的4个col；
         * 'b0011：每拍dmc数据对应ddr的8个col；
         * 'b0100：每拍dmc数据对应ddr的16个col；
         * 其他依次类推。
         * 该值表示dmc数据位宽与ddr数据位宽比，用于ds冲突计算。例如位宽为比为64:64=1时，配0；位宽比为256:64=4时，配2。
         */
        unsigned int ds_conf_step            : 4;       /* [7:4] */
        /*
         * eccwb模块暂停。
         * 0：正常进行eccwb。
         * 1：不再接收新出现的错误进行eccwb。
         */
        unsigned int ds_stop                 : 1;       /* [8] */
        unsigned int reserved1               : 23;      /* [31:9] */
    } bits;

    unsigned int val;
} rasc_cfg_ds_u;

/* define the union rasc_cfg_ram_errinj_u */
typedef union {
    struct {
        /*
         * [dynamic]动态使能。
         * reord ram ecc注入模式：
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int reordram_errinj         : 2;       /* [1:0] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * [dynamic]动态使能。
         * bank eram ecc注入模式：
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int bram_errinj             : 2;       /* [5:4] */
        unsigned int reserved1               : 26;      /* [31:6] */
    } bits;

    unsigned int val;
} rasc_cfg_ram_errinj_u;

/* define the union rasc_cfg_ram_tmod_u */
typedef union {
    struct {
        /*
         * [2:0] emaa;
         * [3]   emasa;
         * [6:4] emab;
         * [7]   ret1n;
         * [8]   rdt;
         * [9]   colldisn.
         */
        unsigned int ram_tmod                : 10;      /* [9:0] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} rasc_cfg_ram_tmod_u;

/* define the union rasc_cfg_corr_th_u */
typedef union {
    struct {
        /*
         * 可纠正错误个数阈值寄存器。但ha读数据可纠错错误次数达到此阈值时，可以上报可纠错错误告警中断。
         * 当需要更改ha_corr_th前，需要配置rasc_cfg_clr[all_errcnt_clr]；
         */
        unsigned int ha_corr_th              : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_corr_th_u;

/* define the union rasc_sw_op_code_u */
typedef union {
    struct {
        /*
         * 提供软件可配置的rasc流程状态编码。软件触发流程类的操作前配置一个独立的编码到该寄存器，
         当触发操作完成后软件可以由该寄存器获取该流程结束中断的操作信息。
         * 该寄存器信息会随流程中断上报arer的misc信息。
         * 上报该misc信息的中断包括：vls_int，sp_rnk_int，sp_dev_int
         */
        unsigned int sw_op_code              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_sw_op_code_u;

/* define the union rasc_cfg_ps_insert_min_addr_rc_u */
typedef union {
    struct {
        /*
         * [dynamic]
         * 插入巡检操作时，列地址最大访问地址。
         */
        unsigned int ps_insert_min_col       : 11;      /* [10:0] */
        /* [dynamic]插入巡检操作时，行地址最大访问地址。 */
        unsigned int ps_insert_min_row       : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_insert_min_addr_rc_u;

/* define the union rasc_cfg_ps_insert_min_addr_rb_u */
typedef union {
    struct {
        /*
         * [dynamic]
         * 插入巡检操作时，bank地址最小访问地址
         */
        unsigned int ps_insert_min_ba        : 4;       /* [3:0] */
        /*
         * [dynamic]
         * 插入巡检操作时，bg地址最小访问地址
         */
        unsigned int ps_insert_min_bg        : 4;       /* [7:4] */
        /*
         * [dynamic]
         * 插入巡检操作时，最小访问3ds器件logic rank地址
         */
        unsigned int ps_insert_min_lgrnk     : 4;       /* [11:8] */
        /*
         * [dynamic]
         * 插入巡检操作时，最小访问rank地址，仅支持单rank，需要与ps_insert_max_ra保持一致
         */
        unsigned int ps_insert_min_ra        : 4;       /* [15:12] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_insert_min_addr_rb_u;

/* define the union rasc_cfg_ps_insert_max_addr_rc_u */
typedef union {
    struct {
        /*
         * [dynamic]
         * 插入巡检操作时，列地址最大访问地址。
         * 注意：配置值必须对齐一次ps访问的长度，如发送bl8的ddr访问则低3bit必须为零，bl16的ddr访问低4bit必须为零。
         */
        unsigned int ps_insert_max_col       : 11;      /* [10:0] */
        /*
         * [dynamic]
         * 插入巡检操作时，行地址最大访问地址。
         */
        unsigned int ps_insert_max_row       : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_insert_max_addr_rc_u;

/* define the union rasc_cfg_ps_insert_max_addr_rb_u */
typedef union {
    struct {
        /*
         * [dynamic]可动态改配。
         * 插入巡检操作时，bank地址最大访问地址
         */
        unsigned int ps_insert_max_ba        : 4;       /* [3:0] */
        /*
         * [dynamic]可动态改配。
         * 插入巡检操作时，bg地址最大访问地址
         */
        unsigned int ps_insert_max_bg        : 4;       /* [7:4] */
        /*
         * [dynamic]可动态改配。
         * 插入巡检操作时，最大访问3ds器件logic rank地址
         */
        unsigned int ps_insert_max_lgrnk     : 4;       /* [11:8] */
        /*
         * [dynamic]可动态改配。
         * 插入巡检操作时，最大访问rank地址
         */
        unsigned int ps_insert_max_ra        : 4;       /* [15:12] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_insert_max_addr_rb_u;

/* define the union rasc_ps_pause_u */
typedef union {
    struct {
        /*
         * [dynamic]软件做好插入巡检基础配置后动态启动。和动态关闭。
         * 插入巡检使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int insert_pascrub_en       : 1;       /* [0] */
        /*
         * 第一轮插入巡检完成标志。通过关闭insert_pascrub_en恢复为0.
         * 0：未完成第一轮插入巡检；
         * 1：已完成第一轮插入巡检。
         */
        unsigned int insert_pascrub_done     : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rasc_ps_pause_u;

/* define the union rasc_cfg_res0_u */
typedef union {
    struct {
        /* rasc保留配置寄存器0。 */
        unsigned int cfg_res0                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_cfg_res0_u;

/* define the union rasc_cfg_res1_u */
typedef union {
    struct {
        /* rasc保留配置寄存器1。 */
        unsigned int cfg_res1                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_cfg_res1_u;

/* define the union rasc_cfg_res2_u */
typedef union {
    struct {
        /* rasc保留配置寄存器2。 */
        unsigned int cfg_res2                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_cfg_res2_u;

/* define the union rasc_cfg_res3_u */
typedef union {
    struct {
        /* rasc保留配置寄存器3。 */
        unsigned int cfg_res3                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_cfg_res3_u;

/* define the union rasc_intmsk_u */
typedef union {
    struct {
        /*
         * ha接口数据可纠正的错误中断屏蔽使能。在使用ha_corr_alarm_int时，配置为1，不需要中断处理。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int ha_corr_int_mask        : 1;       /* [0] */
        /*
         * 不使能poison，ha接口数据不可纠正的错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int ha_uncorr_int_mask      : 1;       /* [1] */
        /*
         * ha接口数据可纠正错误告警中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         * 该域中断屏蔽有效，则rasc自动关闭出错后的addr+data记录功能；
         */
        unsigned int ha_corr_alarm_int_mask  : 1;       /* [2] */
        /*
         * 使能poison功能时，ha接口数据不可纠正的错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int ha_uncorr_pois_int_mask : 1;       /* [3] */
        /*
         * patrol scrub数据可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         * 该域中断屏蔽有效，则rasc自动关闭出错后的addr+data记录功能；
         */
        unsigned int pa_corr_int_mask        : 1;       /* [4] */
        /*
         * patrol scrub数据不可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int pa_uncorr_int_mask      : 1;       /* [5] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /*
         * device sparing请求中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int sp_dev_int_mask         : 1;       /* [8] */
        /*
         * rank sparing请求中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int sp_rnk_int_mask         : 1;       /* [9] */
        /*
         * sparing过程中的不可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int sp_uncorr_int_mask      : 1;       /* [10] */
        unsigned int reserved1               : 1;       /* [11] */
        /*
         * virtual locksetp操作请求中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int vls_int_mask            : 1;       /* [12] */
        /*
         * virtual locksetp重组操作过程中的不可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int vls_uncorr_int_mask     : 1;       /* [13] */
        /*
         * virtual locksetp还原操作过程中的不可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int rvls_uncorr_int_mask    : 1;       /* [14] */
        unsigned int reserved2               : 1;       /* [15] */
        /*
         * error bank sram ecc校验单比特错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int ebram_serr_int_mask     : 1;       /* [16] */
        /*
         * error bank sram ecc校验多比特错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int ebram_merr_int_mask     : 1;       /* [17] */
        /*
         * reorder sram ecc校验单比特错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int reordram_serr_int_mask  : 1;       /* [18] */
        /*
         * reorder  sram ecc校验多比特错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int reordram_merr_int_mask  : 1;       /* [19] */
        /*
         * demand scrumb过程中检查发现有硬失效中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int ds_corr_int_mask        : 1;       /* [20] */
        /*
         * demand scrumb过程中出现不可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int ds_uncorr_int_mask      : 1;       /* [21] */
        /*
         * rmw命令出现可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int rmw_uncorr_int_mask     : 1;       /* [22] */
        /*
         * rmw命令出现不可纠正错误中断屏蔽使能。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int rmw_corr_int_mask       : 1;       /* [23] */
        unsigned int reserved3               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_intmsk_u;

/* define the union rasc_rint_u */
typedef union {
    struct {
        /*
         * ha接口数据可纠正的错误状态。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ha_corr_rint            : 1;       /* [0] */
        /*
         * 不使能poison时，ha接口数据不可纠正的错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ha_uncorr_rint          : 1;       /* [1] */
        /*
         * ha接口数据可纠正错误告警中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ha_corr_alarm_rint      : 1;       /* [2] */
        /*
         * 使能poison功能时，ha接口数据不可纠正的错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ha_uncorr_pois_rint     : 1;       /* [3] */
        /*
         * patrol scrub数据可纠正错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int pa_corr_rint            : 1;       /* [4] */
        /*
         * patrol scrub数据不可纠正错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int pa_uncorr_rint          : 1;       /* [5] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /* device sparing请求完成中断。写1中断清除。 */
        unsigned int sp_dev_rint             : 1;       /* [8] */
        /* rank sparing请求完成中断。写1中断清除。 */
        unsigned int sp_rnk_rint             : 1;       /* [9] */
        /*
         * sparing过程中的不可纠正错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int sp_uncorr_rint          : 1;       /* [10] */
        unsigned int reserved1               : 1;       /* [11] */
        /* virtual locksetp操作请求完成中断。写1中断清除。 */
        unsigned int vls_int_rint            : 1;       /* [12] */
        /*
         * virtual locksetp重组操作过程中的不可纠正错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int vls_uncorr_rint         : 1;       /* [13] */
        /*
         * virtual locksetp还原操作过程中的不可纠正错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int rvls_uncorr_rint        : 1;       /* [14] */
        unsigned int reserved2               : 1;       /* [15] */
        /*
         * error bank sram eccc校验单比特错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ebram_serr_rint         : 1;       /* [16] */
        /*
         * error bank sram eccc校验多比特错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ebram_merr_rint         : 1;       /* [17] */
        /*
         * reorder  sram eccc校验单比特错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int reordram_serr_rint      : 1;       /* [18] */
        /*
         * reorder sram eccc校验多比特错误中断。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int reordram_merr_rint      : 1;       /* [19] */
        /*
         * demand scrumb过程中检查发现有硬失效中断清除。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ds_corr_rint            : 1;       /* [20] */
        /*
         * demand scrumb过程中出现不可纠正错误中断清除。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int ds_uncorr_rint          : 1;       /* [21] */
        /*
         * rmw读命令过程中出现可纠正错误中断清除。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int rmw_corr_rint           : 1;       /* [22] */
        /*
         * rmw读命令出现不可纠正错误中断清除。写1中断清除。
         * 注意，中断源寄存器都不带复位，在上电后需要先清0，以保证处于正确状态。
         */
        unsigned int rmw_uncorr_rint         : 1;       /* [23] */
        unsigned int reserved3               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_rint_u;

/* define the union rasc_intsts_u */
typedef union {
    struct {
        /* ha接口数据可纠正的错误中断。 */
        unsigned int ha_corr_intsts          : 1;       /* [0] */
        /* 不使能poison时，ha接口数据不可纠正的错误中断。 */
        unsigned int ha_uncorr_intsts        : 1;       /* [1] */
        /* ha接口数据可纠正的错误告警中断。当可纠错错误次数达到配置的阈值时，触发中断。 */
        unsigned int ha_corr_alarm_intsts    : 1;       /* [2] */
        /* 使能poison时，ha接口数据不可纠正的错误中断。 */
        unsigned int ha_uncorr_pois_intsts   : 1;       /* [3] */
        /* patrol scrub数据可纠正错误中断。 */
        unsigned int pa_corr_intsts          : 1;       /* [4] */
        /* patrol scrub数据不可纠正错误中断。 */
        unsigned int pa_uncorr_intsts        : 1;       /* [5] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /* device sparing请求完成中断。 */
        unsigned int sp_dev_intsts           : 1;       /* [8] */
        /* rank sparing请求完成中断。 */
        unsigned int sp_rnk_intsts           : 1;       /* [9] */
        /* sparing过程中的不可纠正错误中断。 */
        unsigned int sp_uncorr_intsts        : 1;       /* [10] */
        unsigned int reserved1               : 1;       /* [11] */
        /* virtual locksetp操作完成中断。 */
        unsigned int vls_int_intsts          : 1;       /* [12] */
        /* virtual locksetp重组操作过程中的不可纠正错误中断。 */
        unsigned int vls_uncorr_int_intsts   : 1;       /* [13] */
        /* virtual locksetp还原操作过程中的不可纠正错误中断。 */
        unsigned int rvls_uncorr_int_intsts  : 1;       /* [14] */
        unsigned int reserved2               : 1;       /* [15] */
        /* error bank sram eccc校验单比特错误中断。 */
        unsigned int ebram_serr_intsts       : 1;       /* [16] */
        /* error bank sram eccc校验多比特错误中断。 */
        unsigned int ebram_merr_intsts       : 1;       /* [17] */
        /* reorder sram eccc校验单比特错误中断。 */
        unsigned int reordram_serr_intsts    : 1;       /* [18] */
        /* reorder sram eccc校验多比特错误中断。 */
        unsigned int reordram_merr_intsts    : 1;       /* [19] */
        /* demand scrumb过程中检查发现有硬失效中断。 */
        unsigned int ds_corr_intsts          : 1;       /* [20] */
        /* demand scrumb过程中出现不可纠正错误中断。 */
        unsigned int ds_uncorr_intsts        : 1;       /* [21] */
        /* rmw命令中出现可纠正错误中断。 */
        unsigned int rmw_corr_intsts         : 1;       /* [22] */
        /* rmw命令中出现不可纠正错误中断。 */
        unsigned int rmw_uncorr_intsts       : 1;       /* [23] */
        unsigned int reserved3               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_intsts_u;

/* define the union rasc_sram_err_addr_u */
typedef union {
    struct {
        /*
         * error bank sram ecc错误地址
         * 注意：此寄存器无复位端，上电复位后需要配置sram_err_addr_clr为1清零此地址
         */
        unsigned int ebram_err_addr          : 16;      /* [15:0] */
        /*
         * reorder sram ecc错误地址
         * 注意：此寄存器无复位端，上电复位后需要配置sram_err_addr_clr为1清零此地址
         */
        unsigned int reordram_err_addr       : 8;       /* [23:16] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_sram_err_addr_u;

/* define the union rasc_curr_status_u */
typedef union {
    struct {
        /*
         * ha接口忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int ha_busy                 : 1;       /* [0] */
        unsigned int reserved0               : 3;       /* [3:1] */
        /* adddc数据重组忙标志。 */
        unsigned int vls_busy                : 1;       /* [4] */
        /* adddc数据还原忙标志。 */
        unsigned int rvls_busy               : 1;       /* [5] */
        /* adddc数据还原后重组，第一个区域重组忙标志。 */
        unsigned int rvls_vls0_busy          : 1;       /* [6] */
        /* adddc数据还原后重组，第二个区域重组忙标志。 */
        unsigned int rvls_vls1_busy          : 1;       /* [7] */
        unsigned int reserved1               : 4;       /* [11:8] */
        /*
         * patrol scrubbing忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int pa_busy                 : 1;       /* [12] */
        /*
         * mini patrol scrubbing忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int mini_pa_busy            : 1;       /* [13] */
        unsigned int reserved2               : 2;       /* [15:14] */
        /*
         * device sparing接口忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int sp_dev_busy             : 1;       /* [16] */
        /*
         * rank sparing接口忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int sp_rnk_busy             : 1;       /* [17] */
        unsigned int reserved3               : 2;       /* [19:18] */
        /*
         * rasc写数据处理忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int wdata_busy              : 1;       /* [20] */
        unsigned int reserved4               : 3;       /* [23:21] */
        /*
         * rasc读数据处理忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int rdata_busy              : 1;       /* [24] */
        /*
         * rasc命令处理忙标志：
         * 0：idle；
         * 1：busy。
         */
        unsigned int cmd_busy                : 1;       /* [25] */
        /* 虚拟lockstep的tddc重组忙标记。 */
        unsigned int vlsp_busy               : 1;       /* [26] */
        /*
         * online_sppr流程完成初始flush。软件可以配置gbuf后开始第二阶段sppr流程。
         * 0：未完成或未开始。
         * 1：已完成。
         */
        unsigned int sppr_pre_flush_finish   : 1;       /* [27] */
        /*
         * oline_sppr rasc完成row读回写，进入硬件flush流程。软件可以开始下一阶段操作。
         * 0：未完成或未开始。
         * 1：已完成。
         */
        unsigned int sppr_pst_flush_finish   : 1;       /* [28] */
        unsigned int reserved5               : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} rasc_curr_status_u;

/* define the union rasc_curr_errstatus_u */
typedef union {
    struct {
        /*
         * rasc读数据出现可纠正错误状态。
         * 0：正常；
         * 1：有可纠正错误。
         * 注意：该寄存器不带复位端。当rasc_cfg_clr控制各自的寄存器清空时，此状态清空。
         */
        unsigned int corr_err                : 1;       /* [0] */
        unsigned int reserved0               : 3;       /* [3:1] */
        /*
         * rasc读数据出现不可纠正错误状态。
         * 0：正常；
         * 1：有不可纠正错误。
         * 注意：该寄存器不带复位端。当rasc_cfg_clr控制各自的寄存器清空时，此状态清空。
         */
        unsigned int uncorr_err              : 1;       /* [4] */
        unsigned int reserved1               : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_curr_errstatus_u;

/* define the union rasc_curr_sprnk_sta_u */
typedef union {
    struct {
        /*
         * 做过rank sparing的rank状态寄存器。
         * rank编号。
         */
        unsigned int sprnk                   : 4;       /* [3:0] */
        /*
         * 是否做过rank sparing。
         * 0：无rank sparing；
         * 1：有rank执行过rank sparing流程。
         */
        unsigned int sprnk_vld               : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_curr_sprnk_sta_u;

/* define the union rasc_curr_spdev_sta_u */
typedef union {
    struct {
        /* 做过device sparing的rank标志寄存器。 */
        unsigned int spdev_vld               : 8;       /* [7:0] */
        unsigned int reserved0               : 8;       /* [15:8] */
        /*
         * 对应rank0和rank1做过device tagging的device编号。
         * 【4:0】：rank0做过device tagging的device编号。
         * 【9:5】：rank1做过device tagging的device编号。
         */
        unsigned int spdev_dev0              : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} rasc_curr_spdev_sta_u;

/* define the union rasc_curr_spdev_dev1_u */
typedef union {
    struct {
        /*
         * 除rank0和rank1外做过device tagging的device编号。
         * 【4:0】：rank2做过device tagging的device编号。
         * 【9:5】：rank3做过device tagging的device编号。
         * 【14:10】：rank4做过device tagging的device编号。
         * 【19:15】：rank5做过device tagging的device编号。
         * 【24:20】：rank6做过device tagging的device编号。
         * 【29:25】：rank7做过device tagging的device编号。
         */
        unsigned int spdev_dev1              : 30;      /* [29:0] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} rasc_curr_spdev_dev1_u;

/* define the union rasc_curr_cmd_cnt_u */
typedef union {
    struct {
        /* rasc输出的命令状态寄存器。发送的写命令被执行或者读命令返回时计数器会减少，发送命令时会增加。 */
        unsigned int cmd_cnt                 : 10;      /* [9:0] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} rasc_curr_cmd_cnt_u;

/* define the union rasc_curr_adddc_sta_u */
typedef union {
    struct {
        /* region0启动的虚拟lockstep重组操作完成指示。 */
        unsigned int region0_done            : 1;       /* [0] */
        /* region0启动的虚拟lockstep plush (tddc/tbdc)重组操作完成指示。 */
        unsigned int region0_vlsp_done       : 1;       /* [1] */
        unsigned int reserved0               : 14;      /* [15:2] */
        /* region1启动的虚拟lockstep重组操作完成指示。 */
        unsigned int region1_vls_done        : 1;       /* [16] */
        /* region1启动的逆虚拟lockstep操作完成指示。 */
        unsigned int region1_rvls_done       : 1;       /* [17] */
        /* region1启动的虚拟lockstep还原再重组操作完成指示。 */
        unsigned int region1_rvls_vls_done   : 1;       /* [18] */
        /* region1启动的虚拟lockstep plush (tddc/tbdc)重组操作完成指示。 */
        unsigned int region1_vlsp_done       : 1;       /* [19] */
        unsigned int reserved1               : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} rasc_curr_adddc_sta_u;

/* define the union rasc_his_uncorr_cnt_u */
typedef union {
    struct {
        /*
         * 所有不可纠正错误统计计数。计满维持。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。
         */
        unsigned int uncorr_cnt              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_cnt_u;

/* define the union rasc_his_corr_dimm0_cnt_u */
typedef union {
    struct {
        /*
         * 所有可纠正错误统计计数。计满维持。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。
         */
        unsigned int corr_dimm0_cnt          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_corr_dimm0_cnt_u;

/* define the union rasc_his_corr_dimm1_cnt_u */
typedef union {
    struct {
        /*
         * 所有可纠正错误统计计数。计满维持。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。
         */
        unsigned int corr_dimm1_cnt          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_corr_dimm1_cnt_u;

/* define the union rasc_his_haerr_cnt_u */
typedef union {
    struct {
        /*
         * ha可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int ha_corr_cnt             : 16;      /* [15:0] */
        /*
         * ha不可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int ha_uncorr_cnt           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_haerr_cnt_u;

/* define the union rasc_his_paerr_cnt_u */
typedef union {
    struct {
        /*
         * patrol scrubling可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int pa_corr_cnt             : 16;      /* [15:0] */
        /*
         * patrol scrubling不可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int pa_uncorr_cnt           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_paerr_cnt_u;

/* define the union rasc_his_sperr_cnt_u */
typedef union {
    struct {
        /*
         * sparing可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int sp_corr_cnt             : 16;      /* [15:0] */
        /*
         * sparing不可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int sp_uncorr_cnt           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_sperr_cnt_u;

/* define the union rasc_his_vlserr_cnt_u */
typedef union {
    struct {
        /*
         * virtual lockstep数据重组可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int vls_corr_cnt            : 16;      /* [15:0] */
        /*
         * virtual lockstep数据重组不可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int vls_uncorr_cnt          : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_vlserr_cnt_u;

/* define the union rasc_his_rvlserr_cnt_u */
typedef union {
    struct {
        /*
         * virtual lockstep数据还原可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int rvls_corr_cnt           : 16;      /* [15:0] */
        /*
         * virtual lockstep数据还原不可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。
         */
        unsigned int rvls_uncorr_cnt         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_rvlserr_cnt_u;

/* define the union rasc_his_rmwerr_cnt_u */
typedef union {
    struct {
        /*
         * rmw读数据可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int rmw_corr_cnt            : 16;      /* [15:0] */
        /*
         * rmw读数据不可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int rmw_uncorr_cnt          : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_rmwerr_cnt_u;

/* define the union rasc_his_rankcnt_inf_u */
typedef union {
    struct {
        /*
         * 不考虑漏斗功能，由rasc_cfg_info_rnk指定rank可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int rnk_corr_cnt            : 16;      /* [15:0] */
        /*
         * 由rasc_cfg_info_rnk指定rank的所有不可纠正错误统计。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int rnk_uncorr_cnt          : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_rankcnt_inf_u;

/* define the union rasc_his_ha_rankcnt_inf_u */
typedef union {
    struct {
        /*
         * 在漏斗功能下，由rasc_cfg_info_rnk指定rank的所有可纠正错误统计或者当ha访问可纠正错误数达到触发告警阈值时，
         错误个数无意义，此时该寄存器的值为0。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int ha_rnk_funnel_corr_cnt  : 16;      /* [15:0] */
        /*
         * 不考虑漏斗功能，由rasc_cfg_info_rnk指定rank的ha可纠正错误统计或者当ha访问可纠正错误数达到阈值时，记录的错误数据。
         * 注意：该寄存器不带复位端，在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态。计数到最大值后保持。
         */
        unsigned int ha_rnk_corr_cnt         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_ha_rankcnt_inf_u;


#endif /* __RASC_REG_C_UNION_DEFINE2_H__ */