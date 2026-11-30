// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE1_C_UNION_DEFINE4_H__
#define __DMC_REG_OPE1_C_UNION_DEFINE4_H__

/* define the union ddrc_his_sfc_que_cur_ptr_u */
typedef union {
    struct {
        /* sfc命令队列当前指针。 */
        unsigned int sfc_que_cur_ptr         : 17;      /* [16:0] */
        /* 当sfc命令序列执行完成后，让命令队列指针回到命令队列中有效命令的top。下次执行相同序列的时候，可以直接启动执行。 */
        unsigned int sfc_que_ptr_back        : 1;       /* [17] */
        unsigned int reserved                : 14;      /* [31:18] */
    } bits;

    unsigned int val;
} ddrc_his_sfc_que_cur_ptr_u;

/* define the union ddrc_ctrl_errinj_u */
typedef union {
    struct {
        /*
         * 数据错误注入使能，必须在errinj_en为一时注错。
         * 0:禁止；
         * 1:使能。
         * 等待期望的注错次数达到后自动置零。
         */
        unsigned int errinj_start            : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_ctrl_errinj_u;

/* define the union ddrc_cfg_errinjmode_u */
typedef union {
    struct {
        /*
         * 错误注入使能，配置后不能动态切换。
         * 0--不注错。
         * 1--注错。
         */
        unsigned int errinj_en               : 1;       /* [0] */
        /*
         * 错误注入模式：
         * 1：持续注入模式，凡是错误注入地址匹配的写输入，一直进行错误注入，直至errinj_start=0；
         * 0：根据配置的errinj_cnt控制错误注入的次数。
         */
        unsigned int errinj_mode             : 1;       /* [1] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * 错误注入次数，但配置值为n时，表示期望进行n+1次错误注入。
         * （0xffff为非法值）
         */
        unsigned int errinj_cnt              : 16;      /* [19:4] */
        unsigned int reserved1               : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinjmode_u;

/* define the union ddrc_cfg_errinj_addr_l_u */
typedef union {
    struct {
        /*
         * 数据错误注入列地址选择。col地址配置的最小精度精确到dmc数据位宽对应的dram col地址上。
         * n=log2（dmc接口数据位宽/ddr接口数据位宽）该域的bit0到bitn-1必须固定为0。
         * 例如dmc接口数据位宽是32byte。ddr接口数据位宽是4byte。则对齐到8个col。即该域的低3bit保持为0。
         */
        unsigned int errinj_addr_col         : 11;      /* [10:0] */
        /* 数据错误注入行地址选择。 */
        unsigned int errinj_addr_row         : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinj_addr_l_u;

/* define the union ddrc_cfg_errinj_addr_h_u */
typedef union {
    struct {
        /*
         * 数据错误注入bank地址选择。
         * 注意：该域格式
         * ddr4/5模式下{bg[2:0]，ba[1:0]};
         * lpddr4模式下{1'b0，ba[2:0]};
         * lpddr5 bg模式下{1'b0,bg[1:0],1'b0，ba[1:0]};
         * lpddr5 16bank 模式下,dmc内部将颗粒的bank号高两位复用在bg上，因此配置如下：{1'b0,ba[3:2],1'b0，ba[1:0]};
         */
        unsigned int errinj_addr_bank        : 5;       /* [4:0] */
        unsigned int reserved0               : 3;       /* [7:5] */
        /* 数据错误注入logic rank地址选择。 */
        unsigned int errinj_addr_lgrnk       : 4;       /* [11:8] */
        /* 数据错误注入rank地址选择。 */
        unsigned int errinj_addr_rank        : 4;       /* [15:12] */
        unsigned int reserved1               : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinj_addr_h_u;

/* define the union ddrc_cfg_errinj_addrmsk_l_u */
typedef union {
    struct {
        /*
         * 数据错误注入列地址屏蔽信号。
         * 0：屏蔽；
         * 1：不屏蔽。
         */
        unsigned int errinj_addr_col_msk     : 11;      /* [10:0] */
        /*
         * 数据错误注入行地址屏蔽信号。
         * 0：屏蔽；
         * 1：不屏蔽。
         * 凡是addr&errinj_addrmsk = errinj_addr的数据进行错误注入。
         */
        unsigned int errinj_addr_row_msk     : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinj_addrmsk_l_u;

/* define the union ddrc_cfg_errinj_addrmsk_h_u */
typedef union {
    struct {
        /*
         * 数据错误注入bank地址屏蔽信号。
         * 0：屏蔽；
         * 1：不屏蔽。
         */
        unsigned int errinj_addr_bank_msk    : 5;       /* [4:0] */
        unsigned int reserved0               : 3;       /* [7:5] */
        /*
         * 数据错误注入logic rank地址屏蔽信号。
         * 0：屏蔽；
         * 1：不屏蔽。
         */
        unsigned int errinj_addr_lgrnk_msk   : 4;       /* [11:8] */
        /*
         * 数据错误注入rank地址屏蔽信号。
         * 0：屏蔽；
         * 1：不屏蔽。
         */
        unsigned int errinj_addr_rank_msk    : 4;       /* [15:12] */
        unsigned int reserved1               : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinj_addrmsk_h_u;

/* define the union ddrc_cfg_errinj_secure_ctrl_u */
typedef union {
    struct {
        /*
         * 禁止注错使能。软件配置为1后无法清零。
         * 0：允许注错；
         * 1：禁止注错。
         */
        unsigned int errinj_forbd            : 1;       /* [0] */
        /* 禁止注错使能状态可视寄存器。 */
        unsigned int errinj_forbd_st         : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinj_secure_ctrl_u;

/* define the union ddrc_cfg_errinj_dmsk_u */
typedef union {
    struct {
        /* 错误注入数据位，对为1位的取反。 */
        unsigned int errinj_dmsk             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinj_dmsk_u;

/* define the union ddrc_his_errinj_cnt_u */
typedef union {
    struct {
        /* 错误注入数据统计。每对1个32b数据执行完错误注入，则加1。如计数满则维持。errinj_start从0配置为1时，自动清0。 */
        unsigned int errinj_done_cnt         : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_errinj_cnt_u;

/* define the union ddrc_cfg_errinj_sram_u */
typedef union {
    struct {
        /*
         * rcmdre对应ram:crc_reram错误注入模式：(属于rec的另外一个ram)
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int rcmdre_err_inj          : 2;       /* [1:0] */
        /*
         * recram对应ram:rec_wdff_ram错误注入模式：(属于rec的一个ram)
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int recram_err_inj          : 2;       /* [3:2] */
        /*
         * wsram错误注入模式：
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int wsram_err_inj           : 2;       /* [5:4] */
        /*
         * sbram错误注入模式：
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int sbram_err_inj           : 2;       /* [7:6] */
        /*
         * rpram错误注入模式：
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int rpram_err_inj           : 2;       /* [9:8] */
        /*
         * phyram错误注入模式：
         * 00：正常模式；
         * 01：1bit错误注入；
         * 10：1bit错误注入；
         * 11：2bit错误注入。
         * 此寄存器配置后会连续注入错误，需要软件清零。
         */
        unsigned int phyram_err_inj          : 2;       /* [11:10] */
        unsigned int fgrowram_err_inj        : 2;       /* [13:12] */
        unsigned int fgcntram_err_inj        : 2;       /* [15:14] */
        unsigned int dstrowram_err_inj       : 2;       /* [17:16] */
        unsigned int dstcntram_err_inj       : 2;       /* [19:18] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_cfg_errinj_sram_u;

/* define the union ddrc_bwc_cfg_u */
typedef union {
    struct {
        /*
         * 带宽容限：
         * 配置值=带宽容限(b)/16；
         * 说明：
         * 可以将本带宽控制方式等效成基于滑动窗口的流量控制，带宽容限决定了滑窗宽度以及滑窗内的允许流量：
         *      带宽容限(b)/允许平均带宽(b/hz)=滑窗宽度（cycle）。即在配置的允许平均带宽固定的情况下，带宽容限越大，滑窗越宽，
         *      对控制前的瞬时带宽变化越不敏感，长时间控制后的平均带宽也越接近配置的允许平均带宽，但控制后的瞬时带宽的变化也可能
         *      会越剧烈。
         * 例如，当允许带宽为理论带宽的1/3时（为便于说明，假设一个命令对应一拍数据，数据总线位宽16b。
         *      带宽控制实际是控制命令而非数据）：若带宽容限配置值为1，则任意连续的3拍内最多允许1拍数据通过；
         *      若带宽容限配置值为2，则任意连续的6拍内最多允许2拍数据通过，而这2拍数据就可能连续通过；以此类推。
         *     （由于硬件延迟等因素，建议带宽容限的有效配置值至少为2）
         * 注意：带宽限流使能时，不可以配置为0。
         */
        unsigned int bwc_saturation          : 14;      /* [13:0] */
        unsigned int reserved                : 1;       /* [14] */
        /*
         * 允许平均带宽：
         * 配置值=允许平均带宽(b/hz)*256=允许带宽(mb/s)/工作频率（mhz）*256
         * 例如：工作频率为400mhz，当前端口的允许带宽为1400mb/s，则带宽配置值为1400/400*256=896=0x380
         * 说明：
         * 1.乘256的目的是保留允许平均带宽的高8位小数；
         * 2.控制后的瞬时带宽可能会超过允许带宽，超过的范围取决于带宽容限的配置；
         * 3.控制后的长时间平均带宽小于等于允许平均带宽。
         */
        unsigned int bwc_bandwidth           : 14;      /* [28:15] */
        /* 硬件限流使能。 */
        unsigned int temp_ctrl_en            : 1;       /* [29] */
        /* 限流模式选择：             0：硬件限流；              1：软件限流。 */
        unsigned int sftbwc_en               : 1;       /* [30] */
        /* limiter使能：              0：禁止；                  1：使能。 */
        unsigned int bwc_en                  : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_bwc_cfg_u;

/* define the union ddrc_bwc_bw1_u */
typedef union {
    struct {
        /* 硬件限流带宽默认档位。 */
        unsigned int temp_bandwidth1         : 14;      /* [13:0] */
        /* 配置温度默认档和第二档的临界温度值。 */
        unsigned int temp_bsd1               : 8;       /* [21:14] */
        unsigned int reserved                : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_bwc_bw1_u;

/* define the union ddrc_bwc_bw2_u */
typedef union {
    struct {
        /* 硬件限流带宽第二档位。 */
        unsigned int temp_bandwidth2         : 14;      /* [13:0] */
        /* 配置温度第二档和第三档的临界温度值。 */
        unsigned int temp_bsd2               : 8;       /* [21:14] */
        unsigned int reserved                : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_bwc_bw2_u;

/* define the union ddrc_bwc_bw3_u */
typedef union {
    struct {
        /* 硬件限流带宽第三档位。 */
        unsigned int temp_bandwidth3         : 14;      /* [13:0] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} ddrc_bwc_bw3_u;

/* define the union ddrc_bwc_state1_u */
typedef union {
    struct {
        /* 限流模块工作状态。 */
        unsigned int bwc_busy                : 1;       /* [0] */
        unsigned int reserved                : 29;      /* [29:1] */
        /*
         * ddrc 当前温度状态。
         * 00：温度为默认档位；
         * 01：温度为temp1档位；  10：温度为temp2档位；        11：无效。
         * （这里的档位根据bsd可配）
         */
        unsigned int temp_state              : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_bwc_state1_u;

/* define the union ddrc_bwc_state2_u */
typedef union {
    struct {
        /* ddr温度超过temp3时长。 */
        unsigned int temp_prd                : 30;      /* [29:0] */
        /* 高温时长清除信号，写1清。 */
        unsigned int temp_prd_clr            : 1;       /* [30] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_bwc_state2_u;

/* define the union ddrc_cfg_sram_ce_err_thres_u */
typedef union {
    struct {
        /* sram one bit error统计阈值，超过此阈值时，锁定对应ram的中断状态，并上报中断 */
        unsigned int sram_ce_thres           : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_sram_ce_err_thres_u;

/* define the union ddrc_cfg_sram_ce_err_clr_u */
typedef union {
    struct {
        /* dmc内部phy sram one bit error统计结果的清除信号：1：清除有效，0：清除无效
        * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。 */
        unsigned int phyram_err_cnt_clr      : 1;       /* [0] */
        /* dmc内部rec sram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。 */
        unsigned int rcmdre_err_cnt_clr      : 1;       /* [1] */
        /* grp buffer内部sram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。 */
        unsigned int gbram_err_cnt_clr       : 1;       /* [2] */
        /* dmc内部rp sram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。 */
        unsigned int rpram_err_cnt_clr       : 1;       /* [3] */
        /* dmc内部rec sram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。 */
        unsigned int recram_err_cnt_clr      : 1;       /* [4] */
        /* dmc内部sb sram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。 */
        unsigned int sbram_err_cnt_clr       : 1;       /* [5] */
        /* dmc内部ws sram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。 */
        unsigned int wsram_err_cnt_clr       : 1;       /* [6] */
        unsigned int fgrowram_err_cnt_clr    : 1;       /* [7] */
        unsigned int fgcntram_err_cnt_clr    : 1;       /* [8] */
        unsigned int dstrowram_err_cnt_clr   : 1;       /* [9] */
        unsigned int dstcntram_err_cnt_clr   : 1;       /* [10] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_cfg_sram_ce_err_clr_u;

/* define the union ddrc_cfg_tmon_rint_mux_u */
typedef union {
    struct {
        /*
         * 控制tmon_upd_rint中断是否需要通过arer来上报：
         * 1：通过arer上报；
         * 0：通过中断线ddrc_tmon_int上报。
         */
        unsigned int tmon_upd_sel            : 1;       /* [0] */
        /*
         * 控制tmon_err_rint中断是否需要通过arer来上报：
         * 1：通过arer上报；
         * 0：通过中断线ddrc_tmon_int上报。
         */
        unsigned int tmon_err_sel            : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_tmon_rint_mux_u;

/* define the union ddrc_arer_dmc_int_clr_u */
typedef union {
    struct {
        /*
         * 原始中断地址为0x508的清除有效信号
         * 注意：此寄存器非功能寄存器，仅仅为arer清除原始中断和中断状态所使用。
         */
        unsigned int int_clr_h508            : 1;       /* [0] */
        /*
         * 原始中断地址为0x50c的清除有效信号
         * 注意：此寄存器非功能寄存器，仅仅为arer清除原始中断和中断状态所使用。
         */
        unsigned int int_clr_h50c            : 1;       /* [1] */
        /*
         * 原始中断地址为0x51c的清除有效信号
         * 注意：此寄存器非功能寄存器，仅仅为arer清除原始中断和中断状态所使用。
         */
        unsigned int int_clr_h51c            : 1;       /* [2] */
        unsigned int int_clr_h528            : 1;       /* [3] */
        unsigned int reserved                : 28;      /* [31:4] */
    } bits;

    unsigned int val;
} ddrc_arer_dmc_int_clr_u;

/* define the union ddrc_cim_func_u */
typedef union {
    struct {
        /*
         * cim功能软件开关
         * 1：打开
         * 0：关闭
         */
        unsigned int cim_en                  : 1;       /* [0] */
        /*
         * 当active数量达到一定水线后出发一次hmr操作，
         * 0：关闭hmr功能
         * 其他，例如
         * 10：当active命令达到10次后出发一次hmr操作
         */
        unsigned int hmr_thre                : 15;      /* [15:1] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cim_func_u;

/* define the union ddrc_cim_cmd_seq1_u */
typedef union {
    struct {
        /*
         * hmr-cim命令序列配置。举例
         * [4:0]  第一次发送的命令 eg 00001 precharge命令
         * [9:5]  第二次发送的命令 eg 00010 hmr命令
         * [14:10]第三次发送的命令 eg 00100 active 2wl命令
         * [19:15]第四次发送的命令 eg 01000 active 3wl命令
         * [23:20]命令序列的个数，独热码 eg 1000:4次 0100:3次
         */
        unsigned int cim_cmd_seq1            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cim_cmd_seq1_u;

/* define the union ddrc_cim_cmd_seq2_u */
typedef union {
    struct {
        /*
         * copy-cim命令序列配置。举例
         * [4:0]  第一次发送的命令 eg 00001 precharge命令
         * [9:5]  第二次发送的命令 eg 00010 hmr命令
         * [14:10]第三次发送的命令 eg 00100 active 2wl命令
         * [19:15]第四次发送的命令 eg 01000 active 3wl命令
         * [23:20]命令序列的个数，独热码 eg 1000:4次 0100:3次
         */
        unsigned int cim_cmd_seq2            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cim_cmd_seq2_u;

/* define the union ddrc_cim_cmd_seq3_u */
typedef union {
    struct {
        /*
         * matrix_write-cim命令序列配置。举例
         * [4:0]  第一次发送的命令 eg 00001 precharge命令
         * [9:5]  第二次发送的命令 eg 00010 hmr命令
         * [14:10]第三次发送的命令 eg 00100 active 2wl命令
         * [19:15]第四次发送的命令 eg 01000 active 3wl命令
         * [23:20]命令序列的个数，独热码 eg 1000:4次 0100:3次
         */
        unsigned int cim_cmd_seq3            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cim_cmd_seq3_u;

/* define the union ddrc_cim_cmd_gap1_u */
typedef union {
    struct {
        /*
         * hmr-cim命令序列间隔配置。举例
         * [7:0]   命令1到命令2之前的间隔    eg trp
         * [15:8]  命令2到命令3之间的间隔    eg trfcsb
         * [23:16] 命令3到命令4之间的间隔    eg trfcsb
         * [31:24] 命令4到其他命令之间的间隔  eg trfcsb
         */
        unsigned int cim_cmd_gap1            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cim_cmd_gap1_u;

/* define the union ddrc_cim_cmd_gap2_u */
typedef union {
    struct {
        /*
         * copy-cim命令序列间隔配置。举例
         * 见上一个寄存器描述
         */
        unsigned int cim_cmd_gap2            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cim_cmd_gap2_u;

/* define the union ddrc_cim_cmd_gap3_u */
typedef union {
    struct {
        /*
         * matrix_write-cim命令序列间隔配置。举例
         * 见上一个寄存器描述
         */
        unsigned int cim_cmd_gap3            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cim_cmd_gap3_u;

#endif /* __DMC_REG_OPE1_C_UNION_DEFINE4_H__ */