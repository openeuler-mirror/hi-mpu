// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __RASC_REG_C_UNION_DEFINE_H__
#define __RASC_REG_C_UNION_DEFINE_H__

/*
 * define register union
 */
/* define the union rasc_ctrl_mode_u */
typedef union {
    struct {
        /*
         * ras校验使能。
         * 0：禁止；
         * 1：使能。
         * 注意：此配置为静态配置，不能在运行时动态切换。
         */
        unsigned int ras_en                  : 1;       /* [0] */
        /*
         * ecc8（64bit数据为一校验单元）校验算法使能。
         * 0：不支持ecc校验算法
         * 1：支持ecc校验算法
         */
        unsigned int ecc8_en                 : 1;       /* [1] */
        /*
         * 使用rs算法进行sddc校验算法使能。
         * 0：不使用sddc校验算法；
         * 1：使用sddc校验算法。
         */
        unsigned int rs_en                   : 1;       /* [2] */
        /*
         * ecc7（32bit数据为一校验单元）校验算法使能。
         * 0：不支持ecc校验算法
         * 1：支持ecc校验算法
         */
        unsigned int ecc7_en                 : 1;       /* [3] */
        /*
         * poison功能使能。
         * 0：不支持poison功能；
         * 1：支持poison。
         */
        unsigned int poison_en               : 1;       /* [4] */
        /*
         * ecc10（256bit数据为一校验单元）校验算法使能。
         * 0：不支持ecc校验算法
         * 1：支持ecc校验算法
         */
        unsigned int ecc10_en                : 1;       /* [5] */
        /*
         * 使能ecc后，是否纠正数据。
         * 0：数据不纠正。
         * 1：发现错误数据进行纠正。
         */
        unsigned int ecc_corr_en             : 1;       /* [6] */
        /*
         * ras_en=0时，ecc颗粒的数据来源
         * 1:来自于上游的attr
         * 0:来自于上游的wdata_ecc
         */
        unsigned int rasc_wdata_ecc_frm      : 1;       /* [7] */
        /*
         * ras_en=1时，选择在iecc/rasc模块中做数据ecc校验
         * 1:数据在iecc中做ecc校验
         * 0:数据在rasc中做ecc校验
         */
        unsigned int iecc_mode               : 1;       /* [8] */
        /*
         * 32bit数据对应4bitecc码配置使能，使用64bit数据加8bit ecc算法，分成两个沿传输。
         * 0：不使能；
         * 1：使能。
         */
        unsigned int data32_ecc4_en          : 1;       /* [9] */
        /*
         * sddc校验算法选择rs16。
         * 0：使用rs8纠错。（ddr4选择）
         * 1：使用rs16纠错。（ddr5选择）
         */
        unsigned int rs16_en                 : 1;       /* [10] */
        /*
         * rs算法时，meta data bit数据配置。
         * 0:不存储 meta data和其他额外信息 ，此时poison_en与ci_en都必须配置为0；
         * 1~16:存储 1~4bit meata data.此时poison_e必须配置为1；
         * 注：目前只支持配置为0,1,2,3,16。对于ddr4不支持配置为2,3,16.
         */
        unsigned int meta_data_num           : 5;       /* [15:11] */
        /*
         * adaptive device data correction使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int virtual_lockstep_en     : 1;       /* [16] */
        /*
         * 主通路访问vls空间的拆分命令乱序功能开关。
         * 0：使用乱序功能；
         * 1：关闭乱序功能。
         * 在开是vls重组前配置。
         */
        unsigned int reord_byp               : 1;       /* [17] */
        /*
         * 是否根据mata的sb标记决定是否mirror空间，并且忽略不可纠正的中断。和dfx信息。poison不影响。
         * 0：mirror空间不记录错误中断和dfx；
         * 1：mirror空间正常记录错误中断和dfx。
         */
        unsigned int mirr_err_rpt            : 1;       /* [18] */
        /*
         * [dynamic]rs16纠检错算法模式选择信号，动态可配
         * 0：均衡模式
         * 1：dsc模式（增强纠错模式）
         * 仅在非降级模式下，且meta_data_len小于等于1时有效
         */
        unsigned int dsc_mode                : 1;       /* [19] */
        /*
         * 对接的是否为ddr5 8+1的dimm
         * 0：非ddr5 8+1的dimm
         * 1：ddr5 8+1的dimm
         */
        unsigned int dimm_9_x4               : 1;       /* [20] */
        /*
         * patrol固定id模式使能
         * 0：禁止；
         * 1：使能。
         */
        unsigned int ps_fix_id_mode          : 1;       /* [21] */
        unsigned int reserved                : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} rasc_ctrl_mode_u;

/* define the union rasc_ctrl_adddc_u */
typedef union {
    struct {
        /*
         * [dynamic]软件做好vlsp基础配置后动态启动。
         * adaptive device data correction,第一个区域出错启动虚拟lockstep。
         * 0：停止。
         * 1：软件配置启动，完成后自动清零。
         */
        unsigned int adddc_region0_start     : 1;       /* [0] */
        /*
         * [dynamic]软件做好vlsp基础配置后动态启动。
         * adaptive device data correction,第二个区域出错启动虚拟lockstep。
         * 0：停止。
         * 1：软件配置启动，完成后自动清零。
         */
        unsigned int adddc_region1_start     : 1;       /* [1] */
        unsigned int reserved0               : 1;       /* [2] */
        /*
         * [dynamic]软件做好vls基础配置后动态启动。
         * 第一个区域出错已做过虚拟lockstep，需要启动升级流程，升级为tddc算法。
         * 0：停止。
         * 1：软件配置启动，完成后自动清零。
         */
        unsigned int adddc_region0_tddc_start : 1;       /* [3] */
        /*
         * [dynamic]软件做好vls基础配置后动态启动。
         * 第二个区域出错已做过虚拟lockstep，需要启动升级流程，升级为tddc算法。
         * 0：停止。
         * 1：软件配置启动，完成后自动清零。
         */
        unsigned int adddc_region1_tddc_start : 1;       /* [4] */
        unsigned int reserved1               : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_ctrl_adddc_u;

/* define the union rasc_ctrl_pascrub_u */
typedef union {
    struct {
        /*
         * [dynamic]软件做好ps基础配置后动态启动。和动态关闭。
         * patrol scrubling使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int pascrub_en              : 1;       /* [0] */
        /*
         * 第一轮巡检完成标志。通过关闭pascrub_en恢复为0.
         * 0：未完成第一轮巡检；
         * 1：已完成第一轮巡检。
         */
        unsigned int pascrub_done            : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rasc_ctrl_pascrub_u;

/* define the union rasc_ctrl_sparing_u */
typedef union {
    struct {
        /*
         * [dynamic]软件完成rank sp基础配置后动态启动。
         * rank sparing启动。
         * 0：停止。
         * 1：软件配置启动。完成后自动清零。
         */
        unsigned int rnksp_start             : 1;       /* [0] */
        /*
         * [dynamic]软件完成dev sp基础配置后动态启动。暂不支持
         * device sparing启动。
         * 0：停止。
         * 1：软件配置启动。完成后自动清零。
         */
        unsigned int devsp_start             : 1;       /* [1] */
        /*
         * [dynamic]软件完成pcls基础配置后动态启动。
         * 启动某个地址的pcls备份。
         * 0：完成；
         * 1：进行中。
         */
        unsigned int pcls_lock_start         : 1;       /* [2] */
        /*
         * [dynamic]软件流程详细见sppr操作流程。
         * 启动某个row的sppr备份开始硬件流程。启动sppr_copy_start时sppr_start也必须写1。
         * 0：停止。
         * 1：软件配置启动。整个sppr流程完成后自动清零。
         */
        unsigned int sppr_start              : 1;       /* [3] */
        /*
         * [dynamic]软件流程详细见sppr操作流程。
         * 启动sppr rasc硬件流程第二步。
         * 0：停止。
         * 1：软件配置启动。完成后自动清零。
         */
        unsigned int sppr_copy_start         : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_ctrl_sparing_u;

/* define the union rasc_ctrl_flush_u */
typedef union {
    struct {
        /*
         * [dynamic]软件在没有启动rasc的其他软件流程时，可以动态打开。查询到fulsh_ack后可动态关闭。
         * flush请求，当发起flush请求时，排空rasc，hpc和dmc的命令和数据。
         * 0：不启动；(启动后，flush_ack未置1时禁止配置为0)
         * 1：启动。
         */
        unsigned int flush_en                : 1;       /* [0] */
        /*
         * flush状态查询。完成flush后拉起flush ack。清除flush_en后自动清除。
         * 0：未完成或未开始flush。
         * 1：已完成flush。
         */
        unsigned int flush_ack               : 1;       /* [1] */
        unsigned int reserved0               : 6;       /* [7:2] */
        /* rasc cmd flush后等待n个cycle才返回flush ack。 */
        unsigned int flush_wait_cnt          : 8;       /* [15:8] */
        unsigned int reserved1               : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_ctrl_flush_u;

/* define the union rasc_ctrl_funnel_u */
typedef union {
    struct {
        /*
         * 错误统计漏斗功能使能。
         * 0:禁止；
         * 1:使能。
         * 错误统计漏斗功能，是在某个时间段内如果没有发现可纠正错误，则可纠正错误数递减。
         */
        unsigned int funnel_en               : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rasc_ctrl_funnel_u;

/* define the union rasc_cfg_mode_u */
typedef union {
    struct {
        /*
         * 选择是否是x8的sdram颗粒。对于rs8算法，需要区分，其他不影响。
         * 0：非x8颗粒；
         * 1：x8颗粒。
         */
        unsigned int x8_dev                  : 1;       /* [0] */
        /*
         * 对接的器件是否是3ds的器件。
         * 1: 3ds dram器件；
         * 0: 非3ds dram器件。
         */
        unsigned int dev_3ds                 : 1;       /* [1] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * [dynamic]可动态开关。
         * 时钟强制打开使能
         * 1: rasc 内部时钟门控时钟强制打开
         * 0: rasc 内部时钟自动打开
         */
        unsigned int ras_clkon               : 1;       /* [4] */
        /*
         * 外部存储器类型。
         * 0100：ddr4；
         * 0101：ddr5；
         * 1000：lpddr4；
         * 1001：lpddr5；
         * 其他：保留。
         */
        unsigned int dram_type               : 4;       /* [8:5] */
        /*
         * 存储数据总线位宽。
         * 00： 8bit；
         * 01： 16bit；
         * 10： 32bit；
         * 11： 64bit。
         */
        unsigned int mem_width               : 2;       /* [10:9] */
        /*
         * 强制对写命令打上pcls标记使能。（用于热复位后恢复groupbuffer中的数据）
         * 1:强制命令属性为pcls。
         * 0:不使能pcls强制。
         */
        unsigned int pcls_force_en           : 1;       /* [11] */
        unsigned int reserved1               : 20;      /* [31:12] */
    } bits;

    unsigned int val;
} rasc_cfg_mode_u;

/* define the union rasc_cfg_rankmap_u */
typedef union {
    struct {
        /*
         * 单片sdram列地址位宽配置。
         * 000：8 bit；
         * 001：9 bit；
         * 010：10 bit；
         * 011：11 bit；
         * 其它保留。
         * 注意：ddrc不支持col地址小于8的器件（即32bit位宽，总容量64mbit的lpddr2器件）。
         */
        unsigned int mem_col                 : 3;       /* [2:0] */
        /*
         * 单片sdram行地址位宽配置。
         * 0000：11 bit；
         * 0001：12 bit；
         * 0010：13 bit；
         * 0011：14 bit；
         * 0100：15 bit；
         * 0101：16 bit；
         * 0110：17 bit；
         * 0111：18 bit；
         * 1000：19 bit；
         * 1001：20 bit；
         * 1010：21 bit；
         * 其它保留。
         */
        unsigned int mem_row                 : 4;       /* [6:3] */
        /*
         * 对接sdram单颗容量24gb。
         * 0：非24gb颗粒
         * 1：24gb颗粒
         */
        unsigned int mem_24g                 : 1;       /* [7] */
        /*
         * 单片sdram bank数。
         * 00：4 bank；
         * 01：8 bank；
         * 10：16 bank；
         * 11：32 bank；
         * 注意：这里是指所有bank group的bank的个数。
         */
        unsigned int mem_bank                : 2;       /* [9:8] */
        unsigned int reserved0               : 2;       /* [11:10] */
        /*
         * 单片3ds sdram logic rank数。
         * 000：1 logic rank；
         * 001：2 logic rank；
         * 010：4 logic rank；
         * 011：8 logic rank；
         * 100：16logic rank。
         * 其它保留。
         */
        unsigned int mem_logic_rank          : 3;       /* [14:12] */
        unsigned int reserved1               : 1;       /* [15] */
        /*
         * 一个rank group中包含的rank个数：
         * 00--1个rank；
         * 01--2个rank；
         * 10--4个rank；
         * 11--保留。
         */
        unsigned int mem_rank                : 2;       /* [17:16] */
        unsigned int reserved2               : 2;       /* [19:18] */
        /*
         * 单片sdram bank group数。
         * 0：1个bank group；
         * 1：2个bank group；
         * 2：4个bank group；
         * 3：8个bank group；
         * 注意：只有在ddr4模式下有效。
         */
        unsigned int mem_bg                  : 2;       /* [21:20] */
        unsigned int reserved3               : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} rasc_cfg_rankmap_u;

/* define the union rasc_cfg_clr_u */
typedef union {
    struct {
        /*
         * [dynamic]可动态配置。
         * 总错误统计清零。
         * 0：计数；
         * 1：清楚所有错误统计计数。完成后自动归零。
         */
        unsigned int all_errcnt_clr          : 1;       /* [0] */
        /*
         * [dynamic]可动态配置。
         * ha错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零。
         */
        unsigned int ha_errcnt_clr           : 1;       /* [1] */
        /*
         * [dynamic]可动态配置。
         * adddc进行虚拟locksteo数据重组过程中错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零。
         */
        unsigned int vls_errcnt_clr          : 1;       /* [2] */
        /*
         * [dynamic]可动态配置。
         * adddc进行逆虚拟locksteo数据还原过程中错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零。
         */
        unsigned int rvls_errcnt_clr         : 1;       /* [3] */
        /*
         * [dynamic]可动态配置。
         * patrol scrubling错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零。
         */
        unsigned int pa_errcnt_clr           : 1;       /* [4] */
        /*
         * [dynamic]可动态配置。
         * sparing错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零。
         */
        unsigned int sp_errcnt_clr           : 1;       /* [5] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /*
         * [dynamic]可动态配置。
         * 可纠正错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零
         */
        unsigned int corr_errcnt_clr         : 1;       /* [8] */
        /*
         * [dynamic]可动态配置。
         * 不可纠正错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零
         */
        unsigned int uncorr_errcnt_clr       : 1;       /* [9] */
        /*
         * [dynamic]可动态配置。
         * ce错误通过预设device或者ce pattern检查变成uce状态清零。
         * 0：计数；
         * 1：清零。完成后自动归零
         */
        unsigned int ce_pre_st_clr           : 1;       /* [10] */
        /*
         * [dynamic]可动态配置。
         * rmw读数据错误统计清零。
         * 0：计数；
         * 1：清零。完成后自动归零。
         */
        unsigned int rmw_errcnt_clr          : 1;       /* [11] */
        unsigned int reserved1               : 20;      /* [31:12] */
    } bits;

    unsigned int val;
} rasc_cfg_clr_u;

/* define the union rasc_cfg_info_rnk_u */
typedef union {
    struct {
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 错误统计选择查询的rank号。
         */
        unsigned int idx_rnk                 : 4;       /* [3:0] */
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 读取按rank统计的ha可纠正错误时，有两种方式选择rank。
         * 0--选择配置的错误统计选择查询的rank号查询可纠正错误统计值。推荐配置，
         * 可根据rasc_his_rank_err[rnk_corr_vld]指示，读取对应rank的错误统计值；
         * 1--达到设定的可纠正错误阈值时，自动读取此时的可纠正错误统计值送入中断的misc信息中；
         * 若有多个rank存在超过阈值错误，此时读取的是index最大的rank的错误统计值；
         * 注：ecc算法时需配置为0.sddc算法可配置为0/1
         */
        unsigned int rnk_sel_mode            : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_cfg_info_rnk_u;

/* define the union rasc_cfg_info_devidx_u */
typedef union {
    struct {
        unsigned int reserved0               : 1;       /* [0] */
        /*
         * v620不支持此域功能，无需配置。
         * [dynamic]动态使能。
         * 查询具体device的错误统计数的鉴沿使能。
         * 0--不使能；
         * 1--使能。
         * 软件需对该en写0再写1，才能触发对应search功能。
         */
        unsigned int dev_search_offset_en    : 1;       /* [1] */
        unsigned int reserved1               : 2;       /* [3:2] */
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 基于device的错误统计选择查询rank号。
         */
        unsigned int dev_idx_rank            : 4;       /* [7:4] */
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 基于device的错误统计选择查询具体device号。在dev_search_offset_en使能有效时，查询具体的device的错误统计数。
         */
        unsigned int dev_idx_device          : 5;       /* [12:8] */
        unsigned int reserved2               : 19;      /* [31:13] */
    } bits;

    unsigned int val;
} rasc_cfg_info_devidx_u;

/* define the union rasc_cfg_info_bnkidx_u */
typedef union {
    struct {
        unsigned int reserved0               : 1;       /* [0] */
        /*
         * v620不支持此域功能，无需配置。
         * [dynamic]动态使能。
         * 查询具体bank的错误统计数使能。
         * 0--不使能；
         * 1--软件配置使能，完成后自动清零。
         * 软件需对该en写0再写1，才能触发对应search功能。
         */
        unsigned int bnk_search_offset_en    : 1;       /* [1] */
        unsigned int reserved1               : 2;       /* [3:2] */
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 基于bank的错误统计选择查询rank号。
         */
        unsigned int bnkidx_rnk              : 4;       /* [7:4] */
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 基于bank的错误统计选择查询device号。
         */
        unsigned int bnkidx_dev              : 5;       /* [12:8] */
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 基于bank的错误统计选择查询具体bank号。在bnk_search_offset_en使能有效时，查询具体的device的错误统计数。
         */
        unsigned int bnkidx_ba               : 4;       /* [16:13] */
        /*
         * [dynamic]查询错误统计硬件search前可以动态改配。
         * 基于bank的错误统计选择查询具体bg号。在bnk_search_offset_en使能有效时，查询具体的device的错误统计数。
         */
        unsigned int bnkidx_bg               : 4;       /* [20:17] */
        unsigned int reserved2               : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} rasc_cfg_info_bnkidx_u;

/* define the union rasc_cfg_ps_min_addr_rc_u */
typedef union {
    struct {
        /*
         * [dynamic]ps开始前可动态改配。
         * 列地址最大访问地址。
         */
        unsigned int min_col                 : 11;      /* [10:0] */
        /* 行地址最大访问地址。 */
        unsigned int min_row                 : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_min_addr_rc_u;

/* define the union rasc_cfg_ps_min_addr_rb_u */
typedef union {
    struct {
        /*
         * [dynamic]ps开始前可动态改配。
         * 最小访问bank地址。
         */
        unsigned int min_ba                  : 4;       /* [3:0] */
        /*
         * [dynamic]ps开始前可动态改配。
         * 最小访问地址bankgroup地址。
         */
        unsigned int min_bg                  : 4;       /* [7:4] */
        /*
         * [dynamic]ps开始前可动态改配。
         * 最小访问3ds器件logic rank地址
         */
        unsigned int min_lgrnk               : 4;       /* [11:8] */
        /*
         * [dynamic]ps开始前可动态改配。
         * 最小访问rank地址
         */
        unsigned int min_ra                  : 4;       /* [15:12] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_min_addr_rb_u;

/* define the union rasc_cfg_ps_max_addr_rc_u */
typedef union {
    struct {
        /*
         * [dynamic]ps开始前可动态改配。
         * 列地址最大访问地址。
         * 注意：配置值必须对齐一次ps访问的长度，如发送bl8的ddr访问则低3bit必须为零，bl16的ddr访问低4bit必须为零。
         */
        unsigned int max_col                 : 11;      /* [10:0] */
        /*
         * [dynamic]ps开始前可动态改配。
         * 行地址最大访问地址。
         */
        unsigned int max_row                 : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_max_addr_rc_u;

/* define the union rasc_cfg_ps_max_addr_rb_u */
typedef union {
    struct {
        /*
         * [dynamic]ps开始前可动态改配。
         * 最大访问bank地址。
         */
        unsigned int max_ba                  : 4;       /* [3:0] */
        /*
         * [dynamic]ps开始前可动态改配。
         * 最大访问地址bankgroup地址。
         */
        unsigned int max_bg                  : 4;       /* [7:4] */
        /*
         * [dynamic]ps开始前可动态改配。
         * 最大访问3ds器件logic rank地址
         */
        unsigned int max_lgrnk               : 4;       /* [11:8] */
        /*
         * [dynamic]ps开始前可动态改配。
         * 最大访问rank地址
         */
        unsigned int max_ra                  : 4;       /* [15:12] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_max_addr_rb_u;

/* define the union rasc_cfg_ps_0_u */
typedef union {
    struct {
        /*
         * [dynamic]ps开始前可动态改配。
         * patrol scrubling每次发送的读命令个数。即隔interval_time发送(rcmd_num+1)*64b的读数据量。
         */
        unsigned int rcmd_num                : 8;       /* [7:0] */
        /*
         * patrol scrubling每次下发的命令长度，和col_step有关系，保证配置的cmd_len刚好对应一次ddr burst的长度。
         * 配置值就为命令长度。1表示2个dmc数据，依此类推。
         */
        unsigned int ps_cmd_len              : 4;       /* [11:8] */
        /*
         * ps巡检ddr访问burstlenth长度
         * 00--bl4;
         * 01--bl8;
         * 10--bl16;
         * 11--bl32。
         */
        unsigned int col_step                : 2;       /* [13:12] */
        /*
         * 判断是否是2个rankgruop配置，在总共只有两个rank，一种方式是认为是两个rankgruop，
         每个rankgruop包含1个rank，另一种方式是一个rankgruop里面包含2个rank。
         * 1--两个rankgruop
         * 0--一个rankgruop
         */
        unsigned int two_rg_en               : 1;       /* [14] */
        unsigned int reserved                : 17;      /* [31:15] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_0_u;

/* define the union rasc_cfg_ps_1_u */
typedef union {
    struct {
        /*
         * patrol scrubling的间隔时间。按照t=5150*f*n/v的时间间隔配置，可保证在24h内将所有的ddr空间遍历一次。
         * f：rasc的运行频率，单位mhz；
         * n：每次运行发送n*64b的数据(即rcmd_num+1)；
         * v：本rasc对接的ddr总容量。
         * 注意：配置值为公式计算出来的结果除16。
         */
        unsigned int interval_time           : 24;      /* [23:0] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_cfg_ps_1_u;

/* define the union rasc_cfg_adddc_region0_u */
typedef union {
    struct {
        /*
         * [dynamic]可动态使能。
         * 指示该adddc region被使用。在adddc 进行数据重组前由软件设置。
         */
        unsigned int region0_enable          : 1;       /* [0] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 支持此次进行adddc处理的区域范围。
         * 00=bank bank级别的adddc；
         * 01=rank rank级别的adddc；
         * 1x=reserve。
         */
        unsigned int region0_size            : 2;       /* [2:1] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 指示出错的device，需要进行重映射。
         */
        unsigned int region0_fail_dev        : 5;       /* [7:3] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 指示region0处理的错误rank编号。
         */
        unsigned int region0_fail_rnk        : 4;       /* [11:8] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 指示region0处理的错误bank编号。
         */
        unsigned int region0_fail_ba         : 4;       /* [15:12] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 指示region0处理的错误bankgroup编号。
         */
        unsigned int region0_fail_bg         : 4;       /* [19:16] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 指示region0进行vls处理时没有错误的buddy rank编号。
         */
        unsigned int region0_buddy_rnk       : 4;       /* [23:20] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 指示region0进行vls处理时没有错误的buddy bank编号。
         */
        unsigned int region0_buddy_ba        : 4;       /* [27:24] */
        /*
         * [dynamic]region0 vls开始前可动态改配。
         * 指示region0进行vls处理时没有错误的buddy bank group编号。
         */
        unsigned int region0_buddy_bg        : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} rasc_cfg_adddc_region0_u;

/* define the union rasc_cfg_adddc_region1_0_u */
typedef union {
    struct {
        /*
         * [dynamic]动态使能。
         * 指示该adddc region被使用。在adddc 进行数据重组前由软件设置。
         */
        unsigned int region1_enable          : 1;       /* [0] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 支持此次进行adddc处理的区域范围。
         * 00=bank bank级别的adddc；
         * 01=rank rank级别的adddc；
         * 1x=reserve。
         */
        unsigned int region1_size            : 2;       /* [2:1] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示出错的device，需要进行重映射。
         */
        unsigned int region1_fail_dev        : 5;       /* [7:3] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示region1处理的错误rank编号。
         */
        unsigned int region1_fail_rnk        : 4;       /* [11:8] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示region1处理的错误bank编号。
         */
        unsigned int region1_fail_ba         : 4;       /* [15:12] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示region1进行vls处理时没有错误的buddy rank编号。
         */
        unsigned int region1_fail_bg         : 4;       /* [19:16] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示region1进行vls处理时没有错误的buddy bank编号。
         */
        unsigned int region1_buddy_rnk       : 4;       /* [23:20] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示region1进行vls处理时没有错误的buddy bank编号。
         */
        unsigned int region1_buddy_ba        : 4;       /* [27:24] */
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示region1进行vls处理时没有错误的buddy bank group编号。
         */
        unsigned int region1_buddy_bg        : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} rasc_cfg_adddc_region1_0_u;

/* define the union rasc_cfg_adddc_region1_1_u */
typedef union {
    struct {
        /*
         * [dynamic]region1 vls开始前可动态改配。
         * 指示region1处理的方法：
         * 00--重组（vls）；
         * 01--还原(rvls)；
         * 10--先还原再成重组（rvls->vls->vls）。
         * 11--保留。
         */
        unsigned int region1_vls_type        : 2;       /* [1:0] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rasc_cfg_adddc_region1_1_u;

/* define the union rasc_cfg_adddc_rvls_u */
typedef union {
    struct {
        /*
         * [dynamic]region0 rvls开始前可动态改配。
         * adddc还原后，对region0原错误进行vls处理时对应的buddy rank编号。
         */
        unsigned int region1_buddy0_rnk      : 4;       /* [3:0] */
        /*
         * [dynamic]region0 rvls开始前可动态改配。
         * adddc还原后，对region0原错误进行vls处理时对应的buddy bank编号。
         */
        unsigned int region1_buddy0_ba       : 4;       /* [7:4] */
        /*
         * [dynamic]region0 rvls开始前可动态改配。
         * adddc还原后，对region0原错误进行vls处理时对应的buddy bankgroup编号。
         */
        unsigned int region1_buddy0_bg       : 4;       /* [11:8] */
        /*
         * [dynamic]region0 rvls开始前可动态改配。
         * adddc还原后，对region1原错误进行vls处理时对应的buddy rank编号。
         */
        unsigned int region1_buddy1_rnk      : 4;       /* [15:12] */
        /*
         * [dynamic]region0 rvls开始前可动态改配。
         * adddc还原后，对region1原错误进行vls处理时对应的buddy bank编号。
         */
        unsigned int region1_buddy1_ba       : 4;       /* [19:16] */
        /*
         * [dynamic]region0 rvls开始前可动态改配。
         * adddc还原后，对region1原错误进行vls处理时对应的buddy bankgroup编号。
         */
        unsigned int region1_buddy1_bg       : 4;       /* [23:20] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_cfg_adddc_rvls_u;

/* define the union rasc_cfg_vls_plush_u */
typedef union {
    struct {
        /*
         * [dynamic]动态使能。
         * 标记region0是否开启tddc/tbdc。
         * 0：region0不开启。
         * 1：region0开启。
         */
        unsigned int region0_tddc_en         : 1;       /* [0] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * region0 tddc/tbdc 升级时处理的fail device编号。
         */
        unsigned int region0_tddc_fail_dev   : 5;       /* [5:1] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * tddc/tbdc 升级时处理的region0 fail device处于buddy还是dirt上。
         * 0： fail device 在dirty part。
         * 1： fail device 在buddy part。
         */
        unsigned int region0_tddc_part       : 1;       /* [6] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * region0只做bank范围的升级（tbdc）。
         */
        unsigned int region0_tbdc_en         : 1;       /* [7] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * tbdc升级的bank号。region0原来进行的是dbdc处理。该寄存器无须配置。
         */
        unsigned int region0_tbdc_ba         : 4;       /* [11:8] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * tbdc升级的bankgroup号。region0原来进行的是dbdc处理。该寄存器无须配置。
         */
        unsigned int region0_tbdc_bg         : 4;       /* [15:12] */
        /*
         * [dynamic]动态使能。
         * 标记region1是否开启tddc。
         * 0：region1不开启。
         * 1：region1开启。
         */
        unsigned int region1_tddc_en         : 1;       /* [16] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * region1 tddc 升级时处理的fail device编号。
         */
        unsigned int region1_tddc_fail_dev   : 5;       /* [21:17] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * region1 tddc 升级时处理的region1 fail device处于buddy还是dirt上。
         * 0： fail device 在dirty part。
         * 1： fail device 在buddy part。
         */
        unsigned int region1_tddc_part       : 1;       /* [22] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * region1 只做bank范围的升级（tbdc）。
         */
        unsigned int region1_tbdc_en         : 1;       /* [23] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * tbdc升级的bank号。region1原来进行的是dbdc处理。该寄存器无须配置。
         */
        unsigned int region1_tbdc_ba         : 4;       /* [27:24] */
        /*
         * [dynamic]启动 vlsp前可动态改配。
         * tbdc升级的bankgroup号。region1原来进行的是dbdc处理。该寄存器无须配置。
         */
        unsigned int region1_tbdc_bg         : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} rasc_cfg_vls_plush_u;

/* define the union rasc_cfg_vls_interval_u */
typedef union {
    struct {
        /*
         * [dynamic]启动vls rvls vlsp前可动态改配。
         * 进行vls重组/还原操作时，每次操作的地址窗配置，一次vls重组/还原操作的地址大小，如配置为4，则为4*row的地址大小。
         * 配置值需要配置成可被一个bank的row总数整除的值。
         */
        unsigned int vls_addr_window         : 8;       /* [7:0] */
        /*
         * [dynamic]启动vls rvls vlsp前可动态改配。
         * 一次vls重组/还原地址窗操作完成后，距离下一次vls重组/还原操作的时间间隔。此段时间不进行vls重组/还原操作，
         * 总线可以访问。配置值为n的话，时间间隔为1024*n个时钟周期。
         */
        unsigned int vls_interval_time       : 8;       /* [15:8] */
        /*
         * [dynamic]启动vls rvls vlsp前可动态改配。
         * 一次vls重组/还原操作，连续发送的命令个数。
         * 配置值0~0xf
         * 实际生效的并发命令数为 2*(vls_cmd_num+1）。
         */
        unsigned int vls_cmd_num             : 5;       /* [20:16] */
        unsigned int reserved                : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} rasc_cfg_vls_interval_u;

/* define the union rasc_cfg_sp_u */
typedef union {
    struct {
        /*
         * [dynamic]启动sparing 前可动态改配。
         * 用作备份的rank编号。双通道时，两个通道的备份rank编号应该一致。
         * [3:2]为rank group编号，[1:0]为group内rank编号。
         * 注意：当device sparing时，则backup_rnk严禁配置。
         * 当rank sparing时，则backup_rnk允许配置，且上电复位后只允许做一次rnksp，即backup_rnk上电复位后只会被配置一次。
         */
        unsigned int backup_rnk              : 4;       /* [3:0] */
        /*
         * [dynamic]启动sparing 前可动态改配。
         * 在软件启动sparing模式中，指定需要备份的源rank。[3:2]为rank group编号，[1:0]为group内rank编号。
         */
        unsigned int source_rnk              : 4;       /* [7:4] */
        /*
         * [dynamic]启动sparing 前可动态改配。
         * 软件启动sparing模式中，告知是device sparing还是rank sparing。
         * 0--rank sparing；
         * 1--device sparing。(v630不支持)
         */
        unsigned int sp_region_sel           : 1;       /* [8] */
        unsigned int reserved0               : 3;       /* [11:9] */
        /*
         * [dynamic]启动sparing 前可动态改配。
         * 软件启动device sparing模式中，指定需要执行备份操作的源device序号。
         */
        unsigned int source_dev              : 5;       /* [16:12] */
        unsigned int reserved1               : 15;      /* [31:17] */
    } bits;

    unsigned int val;
} rasc_cfg_sp_u;

/* define the union rasc_cfg_spr_interval_u */
typedef union {
    struct {
        /*
         * [dynamic]启动sparing pcls_lock online_sppr 前可动态改配。
         * 进行sparing操作时，每次操作的地址窗配置，一次sparing操作的地址大小，如配置为4，则为4kb的地址大小。
         */
        unsigned int sp_addr_window          : 8;       /* [7:0] */
        /*
         * [dynamic]启动sparing pcls_lock online_sppr 前可动态改配。
         * 一次sparing地址窗操作完成后，距离下一次sparing操作的时间间隔。此段时间不进行sparing操作，
         * 总线可以访问。配置值为n的话，时间间隔为1024*n个时钟周期。
         */
        unsigned int sp_interval_time        : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_spr_interval_u;

/* define the union rasc_cfg_spr_outstanding_u */
typedef union {
    struct {
        /*
         * [dynamic]启动sparing pcls_lock online_sppr 前可动态改配。
         * sparing的命令outstanding深度配置。
         * 配置值0~0xf
         * 实际生效的sp命令数为（sp_cmd_outstanding + 1）。
         */
        unsigned int sp_cmd_outstanding      : 5;       /* [4:0] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_cfg_spr_outstanding_u;

/* define the union rasc_cfg_sp_addr_step_u */
typedef union {
    struct {
        /*
         * sp 模块每次命令对应ddr地址偏移配置寄存器。
         * ddr5配置为0x10，ddr4 tdm模式配置为0x10，ddr4 其他模式配置为0x08
         */
        unsigned int sp_cmd_addr_step        : 6;       /* [5:0] */
        unsigned int reserved                : 26;      /* [31:6] */
    } bits;

    unsigned int val;
} rasc_cfg_sp_addr_step_u;


#endif /* __RASC_REG_C_UNION_DEFINE_H__ */
