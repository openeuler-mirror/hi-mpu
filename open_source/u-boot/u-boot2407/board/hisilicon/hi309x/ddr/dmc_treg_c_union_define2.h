// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_TREG_C_UNION_DEFINE2_H__
#define __DMC_TREG_C_UNION_DEFINE2_H__

/* define the union ddrc_olmbist_intmsk_u */
typedef union {
    struct {
        /*
         * olmbist中断屏蔽使能
         * 0：使能中断
         * 1：屏蔽中断
         * default：1
         */
        unsigned int olmbist_int_mask        : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_olmbist_intmsk_u;

/* define the union ddrc_olmbist_rint_u */
typedef union {
    struct {
        /*
         * olmbist原始中断状态寄存器，写1清除
         * 注意：此寄存器无复位端
         */
        unsigned int olmbist_rint            : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_olmbist_rint_u;

/* define the union ddrc_olmbist_int_status_u */
typedef union {
    struct {
        /* olmbist中断状态寄存器 */
        unsigned int olmbist_intsts          : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_olmbist_int_status_u;

/* define the union ddrc_cfg_ini_inf_u */
typedef union {
    struct {
        /* 表示初始化是否完成状态：1：初始化完成；0：初始化过程中。 */
        unsigned int ini_cpl                 : 1;       /* [0] */
        /* 初始化过程中是否有系统访问命令到来：1：有系统访问命令；0：无系统访问命令。
         * 注意：此寄存器不带复位端，上电复位后需要使用ini_acc_clr写1清零 */
        unsigned int ini_cmd_vld             : 1;       /* [1] */
        /* 初始化过程中是否有系统访问有效写数据到来：1：有系统访问有效写数据；0：无系统访问有效写数据。
         * 注意：此寄存器不带复位端，上电复位后需要使用ini_acc_clr写1清零 */
        unsigned int ini_wdata_vld           : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_cfg_ini_inf_u;

/* define the union ddrc_idmc_bw_lvl2_mod0_u */
typedef union {
    struct {
        /*
         * 模式0下，第三档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，输出第三档位的利用率反馈。
         * 配置值不可以小于dmc_bw_lvl1_mod1
         * 备注，此水线用于生产给内部gbuf模块的带宽信息
         */
        unsigned int idmc_bw_lvl2_mod0       : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_idmc_bw_lvl2_mod0_u;

/* define the union ddrc_idmc_bw_lvl2_mod1_u */
typedef union {
    struct {
        /*
         * 模式1下，第三档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，输出第三档位的利用率反馈。
         * 配置值不可以小于dmc_bw_lvl1_mod1
         * 备注，此水线用于生产给内部gbuf模块的带宽信息
         */
        unsigned int idmc_bw_lvl2_mod1       : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_idmc_bw_lvl2_mod1_u;

/* define the union ddrc_dmc_bw_info0_u */
typedef union {
    struct {
        /*
         * bw模块dfx寄存器
         * [4:0]: 累计统计次数。0~16循环计数
         * [31:5]: 通道0当前统计次数内累计的读写周期计数总数。
         */
        unsigned int dmc_bw_info0            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_info0_u;

/* define the union ddrc_dmc_bw_info1_u */
typedef union {
    struct {
        /*
         * bw模块dfx寄存器
         * [4:0]: 累计统计次数。0~16循环计数
         * [31:5]: 通道0当前统计次数内累计的写周期计数总数。
         */
        unsigned int dmc_bw_info1            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_info1_u;

/* define the union ddrc_dmc_bw_info2_u */
typedef union {
    struct {
        /*
         * bw模块dfx寄存器
         * [4:0]: 累计统计次数。0~16循环计数
         * [31:5]: 通道1当前统计次数内累计的读写周期计数总数。
         */
        unsigned int dmc_bw_info2            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_info2_u;

/* define the union ddrc_dmc_bw_info3_u */
typedef union {
    struct {
        /*
         * bw模块dfx寄存器
         * [4:0]: 累计统计次数。0~16循环计数
         * [31:5]: 通道1当前统计次数内累计的写周期计数总数。
         */
        unsigned int dmc_bw_info3            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_info3_u;

/* define the union ddrc_dmc_bw_info4_u */
typedef union {
    struct {
        /*
         * bw模块dfx寄存器
         * [1:0]: 当前反馈的带宽利用率。
         * [31:2]: reserved。
         */
        unsigned int dmc_bw_info4            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_info4_u;

/* define the union ddrc_intsts_sta_u */
typedef union {
    struct {
        /*
         * 表示通道a中是否有normal类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int cha_ddrc_normal_int     : 1;       /* [0] */
        /*
         * 表示通道a中是否有fatal类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int cha_ddrc_fatal_int      : 1;       /* [1] */
        /*
         * 表示通道a中是否有error类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int cha_ddrc_err_int        : 1;       /* [2] */
        /*
         * 表示通道b中是否有normal类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int chb_ddrc_normal_int     : 1;       /* [3] */
        /*
         * 表示通道b中是否有fatal类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int chb_ddrc_fatal_int      : 1;       /* [4] */
        /*
         * 表示通道b中是否有error类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int chb_ddrc_err_int        : 1;       /* [5] */
        /*
         * 表示通道a中是否有arm中断的eri类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int cha_ddrc_arer_eri       : 1;       /* [6] */
        /*
         * 表示通道a中是否有arm中断的fhi类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int cha_ddrc_arer_fhi       : 1;       /* [7] */
        /*
         * 表示通道b中是否有arm中断的eri类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int chb_ddrc_arer_eri       : 1;       /* [8] */
        /*
         * 表示通道b中是否有arm中断的fhi类型的有效中断状态：
         * 1：有；
         * 0：无。
         */
        unsigned int chb_ddrc_arer_fhi       : 1;       /* [9] */
        /*
         * 表示是否有online mbist中断；
         * 1：有；
         * 0：无。
         */
        unsigned int olmbist_intsts          : 1;       /* [10] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_intsts_sta_u;

/* define the union ddrc_dmc_w1_pulse_u */
typedef union {
    struct {
        /*
         * emphol_err_clr为地址空洞状态信息的清除信号。访问被disable的rank时，也记录其dfx信息到地址空洞的dfx信息中。
         * 注意：因为地址空洞相关dfx信息无复位值，因此需要上电之前首先写1清除相关地址空洞信息
         */
        unsigned int emphol_clr              : 1;       /* [0] */
        /* rc_matrix配置写指针复位清零。 */
        unsigned int matrix_wptr_rst         : 1;       /* [1] */
        /* ini_wdata_vld和ini_cmd_vld的清除信号。 */
        unsigned int ini_acc_clr             : 1;       /* [2] */
        /*
         * 第一次地址记录状态清除
         * 配置后可以重新记录之后的第一次mddrc的访问命令信息
         */
        unsigned int first_addr_clr          : 1;       /* [3] */
        /* 配置的地址寻找状态清除 */
        unsigned int dmc_cmd_addr_find_clr   : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} ddrc_dmc_w1_pulse_u;

/* define the union ddrc_cfg_addr_empty_u */
typedef union {
    struct {
        /* addr_low_ran为地址空洞范围配置的最小配置，地址以16mbyte对齐，即系统地址的低24bit不作比较。 */
        unsigned int addr_low_ran            : 16;      /* [15:0] */
        /* addr_high_ran为地址空洞范围配置，地址以16mbyte对齐，即系统地址的低24bit不作比较。
         * 注意：其实地址空洞的范围是不会到addr_high_ran，地址空洞的范围实际为[addr_low_ran，addr_high_ran）。 */
        unsigned int addr_high_ran           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_addr_empty_u;

/* define the union ddrc_his_empty_haddr_u */
typedef union {
    struct {
        /*
         * emphol_sys_haddr为地址空洞时的超过32bit地址部分，此处有位段预留，为了以后版本系统地址位宽增加预留使用。
         * 注意：访问被disable的rank时，也记录其dfx信息到地址空洞的dfx信息中。
         * 注意：此寄存器无复位端，可通过配置emphol_clr来清零。
         */
        unsigned int emphol_sys_haddr        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_empty_haddr_u;

/* define the union ddrc_his_empty_laddr_u */
typedef union {
    struct {
        /*
         * emphol_sys_addr为发生地址空洞时，记录的系统地址低32bit。
         * 注意：访问被disable的rank时，也记录其dfx信息到地址空洞的dfx信息中。
         * 注意：此寄存器无复位端，可通过配置emphol_clr来清零。
         */
        unsigned int emphol_sys_addr         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_empty_laddr_u;

/* define the union ddrc_his_empty_inf0_u */
typedef union {
    struct {
        /*
         * emphol_cmd_type为地址空洞时命令类型：                                1：写命令；
         * 0：读命令。
         * 注意：访问被disable的rank时，也记录其dfx信息到地址空洞的dfx信息中。
         */
        unsigned int emphol_cmd_type         : 1;       /* [0] */
        /*
         * emphol_cmd_id为地址空洞时的id（此处不包含mid）。
         * 注意：1、此处有位段预留，为了以后版本id位宽增加预留使用；如果iecc打开，此id位iecc模块重映射之后的id。
         *       2、访问被disable的rank时，也记录其dfx信息到地址空洞的dfx信息中。
         * 注意：此寄存器无复位端，可通过配置emphol_clr来清零。
         */
        unsigned int emphol_cmd_id           : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_his_empty_inf0_u;

/* define the union ddrc_his_empty_inf1_u */
typedef union {
    struct {
        /*
         * emphol_cmd_mid为地址空洞时的mid（此处不包含id）。
         * 注意：1、此处有位段预留，为了以后版本mid位宽增加预留使用
         *       2、访问被disable的rank时，也记录其dfx信息到地址空洞的dfx信息中。
         * 注意：此寄存器无复位端，可通过配置emphol_clr来清零。
         */
        unsigned int emphol_cmd_mid          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_empty_inf1_u;

/* define the union ddrc_dmc_dis_rank_inf_u */
typedef union {
    struct {
        /*
         * rank禁止开关：
         * 1：禁止某个rank的auto refresh/selfrefresh/tmon/dummy rd等功能
         * 0：正常工作模式。
         * 注意：该寄存器只允许在初始化时配置，不允许动态配置。
         * 每一bit位对应一个rank，在此最多对应16个rank
         */
        unsigned int rank_disable            : 16;      /* [15:0] */
        /*
         * 访问disable的rank的次数，即错误访问次数。
         * 注意：此寄存器无复位端，可通过配置emphol_clr来清零。
         */
        unsigned int rerr_cnt                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_dmc_dis_rank_inf_u;

/* define the union ddrc_dmc_wrdata_info_dxf_u */
typedef union {
    struct {
        /*
         * 写数据收全标志。当此信号递减为0时，则代表写数据收全。
         * 注意：此寄存器没有单独的门控，需要打开treg_clk_on软件门控才能工作
         */
        unsigned int all_write_cmd_len       : 12;      /* [11:0] */
        /*
         * 写数据last收全标志。当此信号递减为0时，则代表写数据last收全。
         * 注意：此寄存器没有单独的门控，需要打开treg_clk_on软件门控才能工作
         */
        unsigned int all_write_cmd_last      : 10;      /* [21:12] */
        unsigned int reserved                : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_dmc_wrdata_info_dxf_u;

/* define the union ddrc_his_find_add_h_u */
typedef union {
    struct {
        /*
         * 待寻找地址的系统地址高位
         * 找到的结果存在dmc_cmd_addr_find
         * 注意：此寄存器没有单独的门控，需要打开treg_clk_on软件门控才能工作
         */
        unsigned int dmc_cmd_find_addr_h     : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_find_add_h_u;

/* define the union ddrc_his_find_add_l_u */
typedef union {
    struct {
        /*
         * 待寻找地址的系统地址低位
         * 找到的结果存在dmc_cmd_addr_find
         * 注意：此寄存器没有单独的门控，需要打开treg_clk_on软件门控才能工作
         */
        unsigned int dmc_cmd_find_addr_l     : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_find_add_l_u;

/* define the union ddrc_his_ifcmd_inf0_u */
typedef union {
    struct {
        /* dmc命令地址的低32bit。 */
        unsigned int dmc_cmd_laddr           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ifcmd_inf0_u;

/* define the union ddrc_his_ifcmd_inf1_u */
typedef union {
    struct {
        /*
         * dmc命令地址的超过32bit部分。
         * 注意：此处dmc命令地址以后版本可能会继续增加，此处多出的bit部分为以后版本中dmc_cmd_addr位宽增加预留使用
         */
        unsigned int dmc_cmd_haddr           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ifcmd_inf1_u;

/* define the union ddrc_his_ifcmd_inf2_u */
typedef union {
    struct {
        /*
         * dmc接口命令mid。
         * 注意：实际位宽由按照mid_width决定，此处和dmc_cmd_id一样，统一定义为32bit，为了以后id和mid位宽增加预留使用。
         */
        unsigned int dmc_cmd_mid             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ifcmd_inf2_u;

/* define the union ddrc_his_ifcmd_inf3_u */
typedef union {
    struct {
        /*
         * dmc接口命令id。
         * 注意：实际位宽由按照id_width决定，此处和dmc_cmd_mid一样，统一定义为32bit，为了以后id和mid位宽增加预留使用。
         */
        unsigned int dmc_cmd_id              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_ifcmd_inf3_u;

/* define the union ddrc_his_ifcmd_inf4_u */
typedef union {
    struct {
        /* dmc接口命令wrap类型，只有读命令有wrap类型。 */
        unsigned int dmc_cmd_wrap            : 1;       /* [0] */
        /* dmc接口命令类型。1表示写，0表示读 */
        unsigned int dmc_cmd_type            : 1;       /* [1] */
        /* dmc接口数据资源已满，不再接收写数据。 */
        unsigned int dmc_wdata_full          : 1;       /* [2] */
        /* dmc接口写数据有效 */
        unsigned int dmc_wdata_valid         : 1;       /* [3] */
        /* dmc接口读数据有效 */
        unsigned int dmc_rdata_valid         : 1;       /* [4] */
        /* dmc接口读数据ready */
        unsigned int dmc_rdata_accept        : 1;       /* [5] */
        /* dmc接口命令有效 */
        unsigned int dmc_cmd_valid           : 1;       /* [6] */
        /* dmc接口命令资源已满，不再接收命令。 */
        unsigned int dmc_cmd_full            : 1;       /* [7] */
        /*
         * dmc_cmd_find_addr有没有找到，可以用dmc_cmd_addr_find_clr清除寻找结果
         * 1：此地址出现在mddrc过
         * 0：此地址没有出现在mddrc过
         */
        unsigned int dmc_cmd_addr_find       : 1;       /* [8] */
        unsigned int reserved                : 23;      /* [31:9] */
    } bits;

    unsigned int val;
} ddrc_his_ifcmd_inf4_u;

/* define the union ddrc_arer_top_int_clr_u */
typedef union {
    struct {
        /*
         * 原始中断地址为0xd8的清除有效信号
         * 注意：此寄存器非功能寄存器，仅仅为arer清除原始中断和中断状态所使用。此处固定接为0.
         */
        unsigned int int_clr_hd8             : 1;       /* [0] */
        /*
         * 原始中断地址为0x50的清除有效信号
         * 注意：此寄存器非功能寄存器，仅仅为arer清除原始中断和中断状态所使用。此处固定接为0.
         */
        unsigned int int_clr_h50             : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_arer_top_int_clr_u;

/* define the union ddrc_rmw_buf_ctrl_u */
typedef union {
    struct {
        /*
         * rmw_buf模块的bypass使能信号
         * 1：bypass使能
         * 0：bypass不使能
         */
        unsigned int reg2rmw_bypass_en       : 1;       /* [0] */
        /*
         * rmw_buf模块的统计使能信号
         * 1：使能
         * 0：不使能
         */
        unsigned int reg2rmw_stat_en         : 1;       /* [1] */
        /* rmw_buf模块wsram可纠正错误上报阈值 */
        unsigned int rmw_wsram_ce_err_thres  : 16;      /* [17:2] */
        /* rmw wsram ecc注错 */
        unsigned int rmw_wsram_err_inj       : 2;       /* [19:18] */
        /*
         * rmw的工作模式
         * 1：rmw与iecc配合，非对齐命令需要32byte对齐处理，任意byte mask回引起读改写操作
         * 0：与rasc配合，非rasc的 ecc校验粒度的都会发起读改写操作，命令不需要32byte对齐处理
         */
        unsigned int rmw_iecc_mode           : 1;       /* [20] */
        /*
         * 在非rmw_iecc_mode模式下rasc的算法
         * 1：使能32+7的ecc算法
         */
        unsigned int rmw_ecc7_en             : 1;       /* [21] */
        /*
         * 在非rmw_iecc_mode模式下rasc的算法
         * 1：使能64+8的ecc算法
         */
        unsigned int rmw_ecc8_en             : 1;       /* [22] */
        /*
         * 总线下发的命令对齐粒度：
         * 4‘b0000：rmw输入的命令最大len=16
         * 4’h1000: rmw输入的命令最大len=8
         * 4’h1100: rmw输入的命令最大len=4
         * 4’h1110: rmw输入的命令最大len=2
         * 其他reserved
         */
        unsigned int rmw_len_msk             : 4;       /* [26:23] */
        /*
         * wrap命令的读数据返回模式选择
         * 0：wrap命令的读数据返回顺序需要按照关键词优先返回
         * 1：rmw有可能对wrap读命令进行对齐，下游读数据返回的顺序变成对齐后的顺序，rmw不会再对对数据的顺序做调整，
         *    总线需要根据index区分，读数据属于哪一拍
         */
        unsigned int rmw_rdata_intl_mode     : 1;       /* [27] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_rmw_buf_ctrl_u;

/* define the union ddrc_rmw_buf_que_stat_u */
typedef union {
    struct {
        /* rmw_buf命令状态信息 */
        unsigned int rmw_buf_que_stat        : 16;      /* [15:0] */
        /*
         * rmw fifo的信息
         * [16] wptr fifo full
         * [17] wptr fifo empty
         * [18] rdat fifo full
         * [19] rdat fifo empty
         * [20] wcmd fifo full
         * [21] wcmd fifo empty
         * [22] wdata fifo full
         * [23] wdata fifo empty
         * [24] wdata fifo cnt full
         * [25] wdata fifo cnt empty
         */
        unsigned int rmw_fifo_st             : 10;      /* [25:16] */
        unsigned int reserved                : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_rmw_buf_que_stat_u;

/* define the union ddrc_rmw2dmc_rd_stat_u */
typedef union {
    struct {
        /* rmw_buf上游读命令计数器 */
        unsigned int rmw2dmc_rd_stat         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_rmw2dmc_rd_stat_u;

/* define the union ddrc_rmw2dmc_wr_stat_u */
typedef union {
    struct {
        /* rmw_buf上游写命令计数器 */
        unsigned int rmw2dmc_wr_stat         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_rmw2dmc_wr_stat_u;

/* define the union ddrc_rmw2dmc_mrw_stat_u */
typedef union {
    struct {
        /* rmw_buf读改写命令计数器 */
        unsigned int rmw2dmc_mrd_stat        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_rmw2dmc_mrw_stat_u;

/* define the union ddrc_rmw_sram_err_addr_u */
typedef union {
    struct {
        /*
         * rmw_buf wsram 发生错误的第一个地址
         * 注意：此寄存器无复位端
         */
        unsigned int rmw_wsram_err_addr      : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_rmw_sram_err_addr_u;

/* define the union ddrc_rmw_buf_err_clr_u */
typedef union {
    struct {
        /*
         * rmw_buf wsram错误地址清除寄存器
         * 1：使能
         * 0：不使能
         */
        unsigned int rmw_wsram_err_addr_clr  : 1;       /* [0] */
        /*
         * rmw_buf wsram的可纠正错误计数器清除寄存器
         * 1：使能
         * 0：不使能
         */
        unsigned int rmw_wsram_err_cnt_clr   : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_rmw_buf_err_clr_u;

/* define the union iecc_cfg_addr_exp_u */
typedef union {
    struct {
        /*
         * 单片sdram列地址位宽配置。
         * 000：8 bit；
         * 001：9 bit；
         * 010：10 bit；
         * 011：11 bit；
         * 100：12 bit。
         * 其它保留。
         * 注意：ddrc不支持col地址小于8的器件（即32bit位宽，总容量64mbit的lpddr2器件）。
         */
        unsigned int mem_col                 : 3;       /* [2:0] */
        /*
         * ddr颗粒的类型
         * 0：lpddrx；
         * 1：ddrx
         */
        unsigned int dram_type               : 1;       /* [3] */
        /*
         * ddr颗粒的类型
         * 0：iecc地址膨胀模块不使能；
         * 1：iecc地址膨胀模块使能
         */
        unsigned int addr_exp_en             : 1;       /* [4] */
        /*
         * iecc的ecc空间的划分选择
         * 0：由外部的命令的user[6]决定该命令是否是落在iecc的ecc空间
         * 1：由内部的通过判断命令地址是否落在iecc空间上下边界范围内决定该命令是否是落在iecc的ecc空间
         */
        unsigned int iecc_space_inner_div    : 1;       /* [5] */
        unsigned int reserved                : 26;      /* [31:6] */
    } bits;

    unsigned int val;
} iecc_cfg_addr_exp_u;

/* define the union ddrc_zq_intlv_prd_u */
typedef union {
    struct {
        /*
         * zq_intlv触发周期。
         * 这里是以clk_dmc_free进行计数的，而不是dmc的主时钟。
         * 从通道可以不配置该计数器。
         */
        unsigned int zq_intlv_prd            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_zq_intlv_prd_u;

/* define the union ddrc_func_itf_stat_u */
typedef union {
    struct {
        /*
         * 表示当前通道zq状态。
         * 1是表示完成zq校准也就说不在zq校准过程中。
         * 0表示当前正在zq校准，也就是zq_req正在进行。
         */
        unsigned int zq_intlv_done           : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_func_itf_stat_u;

/* define the union ddrc_func_itf_ctrl_u */
typedef union {
    struct {
        /*
         * zq_intlv的使能开关。
         * 1表示使能
         * 0表示禁止
         */
        unsigned int zq_intlv_en             : 1;       /* [0] */
        /*
         * zq_intlv自动门控使能开关
         * 1表示zq_intlv模块门控常开
         * 0表示zq_intlv模块自动门控
         */
        unsigned int zq_intlv_gt             : 1;       /* [1] */
        /*
         * 1表示该通道是主通道，也就是起始通道。主通道会有计数器(zq_prd)倒计数到0，每当计数到0触发一轮zq请求。
         *  主通道传递token out给后面从通道。主通道不care上个通道传递过来的token；
         * 0表示从通道，接受token in并且输出token out
         */
        unsigned int zq_intlv_mode           : 1;       /* [2] */
        /*
         * 给dmc的fast wake up信号是否脉冲扩展：
         * 2'b00：不扩展；
         * 2'b01：扩展16个时钟周期（dmc的clk_db2）；
         * 其它：扩展32个时钟周期（dmc的clk_db2）。
         */
        unsigned int fast_wakeup_exd         : 2;       /* [4:3] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} ddrc_func_itf_ctrl_u;

/* define the union iecc_space_end_boundary_u */
typedef union {
    struct {
        /*
         * iecc空间的row上边界；dmc的物理地址dmc_phy_addr落在iecc空间的上下边界范围内的为ecc空间，只有在ecc空间内的数据，
         * iecc才会对数据进行校验,落在ecc空间的判断标准如下：
         * dmc_phy_addr rank >= iecc_reg_strt_rnk &&
         * dmc_phy_addr row  >= iecc_reg_strt_row &&
         * dmc_phy_addr rank <= iecc_reg_end_rnk  &&
         * dmc_phy_addr row  <= iecc_reg_end_row
         */
        unsigned int iecc_reg_end_row        : 18;      /* [17:0] */
        /*
         * iecc空间的rank上边界；dmc的物理地址dmc_phy_addr落在iecc空间的上下边界范围内的为ecc空间，只有在ecc空间内的数据，
         * iecc才会对数据进行校验,落在ecc空间的判断标准如下：
         * dmc_phy_addr rank >= iecc_reg_strt_rnk &&
         * dmc_phy_addr row  >= iecc_reg_strt_row &&
         * dmc_phy_addr rank <= iecc_reg_end_rnk  &&
         * dmc_phy_addr row  <= iecc_reg_end_row
         */
        unsigned int iecc_reg_end_rnk        : 3;       /* [20:18] */
        unsigned int reserved                : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} iecc_space_end_boundary_u;

/* define the union iecc_space_start_boundary_u */
typedef union {
    struct {
        /*
         * iecc空间的row下边界；dmc的物理地址dmc_phy_addr落在iecc空间的上下边界范围内的为ecc空间，只有在ecc空间内的数据，
         * iecc才会对数据进行校验,落在ecc空间的判断标准如下：
         * dmc_phy_addr rank >= iecc_reg_strt_rnk &&
         * dmc_phy_addr row  >= iecc_reg_strt_row &&
         * dmc_phy_addr rank <= iecc_reg_end_rnk  &&
         * dmc_phy_addr row  <= iecc_reg_end_row
         */
        unsigned int iecc_reg_strt_row       : 18;      /* [17:0] */
        /*
         * iecc空间的rank的下边界；dmc的物理地址dmc_phy_addr落在iecc空间的上下边界范围内的为ecc空间，只有在ecc空间内的数据，
         * iecc才会对数据进行校验,落在ecc空间的判断标准如下：
         * dmc_phy_addr rank >= iecc_reg_strt_rnk &&
         * dmc_phy_addr row  >= iecc_reg_strt_row &&
         * dmc_phy_addr rank <= iecc_reg_end_rnk  &&
         * dmc_phy_addr row  <= iecc_reg_end_row
         */
        unsigned int iecc_reg_strt_rnk       : 3;       /* [20:18] */
        unsigned int reserved                : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} iecc_space_start_boundary_u;

/* define the union dmc_int_lvl_cfg0_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表dmc中断编号0~31对应的命令上报系统的int等级设置。(中断编号具体对应中断见《中断信息表》)
         * 0：上报ddrc_err_int
         * 1：上报ddrc_fatal_int
         */
        unsigned int dmc_int_lvl_cfg0        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} dmc_int_lvl_cfg0_u;

/* define the union dmc_int_lvl_cfg1_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表dmc中断编号32~63对应的命令上报系统的int等级设置。(中断编号具体对应中断见《中断信息表》)
         * 0：上报ddrc_err_int
         * 1：上报ddrc_fatal_int
         */
        unsigned int dmc_int_lvl_cfg1        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} dmc_int_lvl_cfg1_u;

/* define the union rasc_int_lvl_cfg_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表该rasc中断编号0~31对应的命令上报系统的int等级设置。(中断编号具体对应中断见《中断信息表》)
         * 0：上报ddrc_err_int
         * 1：上报ddrc_fatal_int
         */
        unsigned int rasc_int_lvl_cfg        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_int_lvl_cfg_u;

/* define the union iecc_int_lvl_cfg_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表iecc中断编号0~31对应的命令上报系统的int等级设置。(中断编号具体对应中断见《中断信息表》)
         * 0：上报ddrc_err_int
         * 1：上报ddrc_fatal_int
         */
        unsigned int iecc_int_lvl_cfg        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_int_lvl_cfg_u;

/* define the union top_int_lvl_cfg_u */
typedef union {
    struct {
        /*
         * 0~11bit每一bit代表top中断编号0~11对应的命令上报系统的int等级设置。(中断编号具体对应中断见《中断信息表》)
         * 0：上报ddrc_err_int
         * 1：上报ddrc_fatal_int
         */
        unsigned int top_int_lvl_cfg         : 12;      /* [11:0] */
        unsigned int reserved                : 20;      /* [31:12] */
    } bits;

    unsigned int val;
} top_int_lvl_cfg_u;

/* define the union dmc_int_lvl_cfg0_h_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表dmc中断编号0~31对应的命令上报系统的normal_int设置。(中断编号具体对应中断见《中断信息表》)
         * 0：不上报ddrc_normal_int
         * 1：上报ddrc_normal_int
         */
        unsigned int dmc_int_lvl_cfg0_h      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} dmc_int_lvl_cfg0_h_u;

/* define the union dmc_int_lvl_cfg1_h_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表dmc中断编号32~63对应的命令上报系统的normal_int设置。(中断编号具体对应中断见《中断信息表》)
         * 0：不上报ddrc_normal_int
         * 1：上报ddrc_normal_int
         */
        unsigned int dmc_int_lvl_cfg1_h      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} dmc_int_lvl_cfg1_h_u;

/* define the union rasc_int_lvl_cfg_h_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表该rasc中断编号0~31对应的命令上报系统的normal_int设置。(中断编号具体对应中断见《中断信息表》)
         * 0：不上报ddrc_normal_int
         * 1：上报ddrc_normal_int
         */
        unsigned int rasc_int_lvl_cfg_h      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_int_lvl_cfg_h_u;

/* define the union iecc_int_lvl_cfg_h_u */
typedef union {
    struct {
        /*
         * 0~31bit每一bit代表iecc中断编号0~31对应的命令上报系统的normal_int设置。(中断编号具体对应中断见《中断信息表》)
         * 0：不上报ddrc_normal_int
         * 1：上报ddrc_normal_int
         */
        unsigned int iecc_int_lvl_cfg_h      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_int_lvl_cfg_h_u;

/* define the union top_int_lvl_cfg_h_u */
typedef union {
    struct {
        /*
         * 0~11bit每一bit代表top中断编号0~11对应的命令上报系统的int等级设置。(中断编号具体对应中断见《中断信息表》)
         * 0：不上报ddrc_normal_int
         * 1：上报ddrc_normal_int
         */
        unsigned int top_int_lvl_cfg_h       : 12;      /* [11:0] */
        unsigned int reserved                : 20;      /* [31:12] */
    } bits;

    unsigned int val;
} top_int_lvl_cfg_h_u;

/* define the union ddrc_his_top_mid_sta_msk_u */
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
        unsigned int mid_sta_mask            : 16;      /* [15:0] */
        /*
         * mid流量/latency统计的id mask寄存器，通过配置mid_ran_sel选择配置对应组的mask。
         * 1'b0:代表对应的bit位被mask掉；
         * 1'b1:代表对应的bit位不被mask掉，需要正常比较。
         * 注意：系统需要通过mask区分mpam id，mid，命令id和qos。在mpam id统计时，
         * 需要mask掉其他id的bit位；其余id统计时同理。
         */
        unsigned int id_sta_mask             : 13;      /* [28:16] */
        /*
         * mid流量/latency统计的qos mask寄存器，通过配置mid_ran_sel选择配置对应组的mask
         * 1'b0:代表对应的bit位被mask掉；
         * 1'b1:代表对应的bit位不被mask掉，需要正常比较。
         * 注意：系统需要通过mask区分mpam id，mid，命令id和qos。在mpam id统计时，
         * 需要mask掉其他id的bit位；其余id统计时同理。
         */
        unsigned int qos_sta_mask            : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_sta_msk_u;

/* define the union ddrc_his_top_mid_ran_max_u */
typedef union {
    struct {
        /* mid范围的最大值配置，详情请参考mid_ran_sel。 */
        unsigned int mid_ran_max             : 16;      /* [15:0] */
        /* id范围的最大值配置，详情请参考mid_ran_sel。 */
        unsigned int id_ran_max              : 13;      /* [28:16] */
        /* qos范围的最大值配置，详情请参考mid_ran_sel。 */
        unsigned int qos_ran_max             : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_ran_max_u;

/* define the union ddrc_his_top_mid_ran_min_u */
typedef union {
    struct {
        /* mid范围的最小值配置，详情请参考mid_ran_sel。 */
        unsigned int mid_ran_min             : 16;      /* [15:0] */
        /* id范围的最小值配置，详情请参考mid_ran_sel。 */
        unsigned int id_ran_min              : 13;      /* [28:16] */
        /* qos范围的最小值配置，详情请参考mid_ran_sel。 */
        unsigned int qos_ran_min             : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_ran_min_u;

/* define the union ddrc_his_top_mid_ran_sel_u */
typedef union {
    struct {
        /*
         * mid_ran_sel为n组mid范围配置的选择信号，例如：
         * 4'h11：对第11组mid寄存器进行配置；
         * 4'h10：对第10组mid寄存器进行配置；                    4'h9：对第9组mid寄存器进行配置；
         * 4'h8：对第8组mid寄存器进行配置；
         * 4'h7：对第7组mid寄存器进行配置；
         * 4'h6：对第6组mid寄存器进行配置；
         * 4'h5：对第5组mid寄存器进行配置；
         * 4'h4：对第4组mid寄存器进行配置；
         * 4'h3：对第3组mid寄存器进行配置；
         * 4'h2：对第2组mid寄存器进行配置；
         * 4'h1：对第1组mid寄存器进行配置；                                         4'h0：对第0组mid寄存器进行配置；
         * 其它：依次类推。
         */
        unsigned int mid_ran_sel             : 5;       /* [4:0] */
        /*
         * 12组mid流量/latency计数的命令类型，通过mid_ran_sel依次配置
         * 11：默认，读写命令都统计
         * 10：只统计写命令
         * 01：只统计读命令
         */
        unsigned int mid_stat_cmd_mode       : 2;       /* [6:5] */
        /*
         * 12组mid流量/latency统计的统计类型，通过mid_ran_sel依次配置
         * 0:流量统计
         * 1:latency统计（注：gbuf的joint/forward功能打开时，不支持latency统计）
         */
        unsigned int mid_stat_type_sel       : 1;       /* [7] */
        /*
         * mid流量/latency统计结果来源选择
         * 0：dmc模块内部统计结果
         * 1：dmc_top外部stat模块统计结果
         */
        unsigned int monitor_data_mode       : 1;       /* [8] */
        /*
         * 12组流量统计的最后一组可作为指定组的补集的流量统计
         * 1:最后一组流量统计做补集统计时考虑该组
         * 0:最后一组流量统计做补集统计时不考虑该组
         */
        unsigned int stadat_incl             : 12;      /* [20:9] */
        unsigned int reserved                : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_ran_sel_u;

/* define the union ddrc_his_top_mid_en_clr_u */
typedef union {
    struct {
        /*
         * 第0组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en0             : 1;       /* [0] */
        /*
         * 第1组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en1             : 1;       /* [1] */
        /*
         * 第2组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en2             : 1;       /* [2] */
        /*
         * 第3组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en3             : 1;       /* [3] */
        /*
         * 第4组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en4             : 1;       /* [4] */
        /*
         * 第5组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en5             : 1;       /* [5] */
        /*
         * 第6组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en6             : 1;       /* [6] */
        /*
         * 第7组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en7             : 1;       /* [7] */
        /*
         * 第8组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en8             : 1;       /* [8] */
        /*
         * 第9组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en9             : 1;       /* [9] */
        /*
         * 第10组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en10            : 1;       /* [10] */
        /*
         * 第11组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en11            : 1;       /* [11] */
        /*
         * 第12组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en12            : 1;       /* [12] */
        /*
         * 第13组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en13            : 1;       /* [13] */
        /*
         * 第14组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en14            : 1;       /* [14] */
        /*
         * 第15组mid流量统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en15            : 1;       /* [15] */
        /*
         * 第0组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en16            : 1;       /* [16] */
        /*
         * 第1组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en17            : 1;       /* [17] */
        /*
         * 第2组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en18            : 1;       /* [18] */
        /*
         * 第3组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en19            : 1;       /* [19] */
        /*
         * 第4组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en20            : 1;       /* [20] */
        /*
         * 第5组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en21            : 1;       /* [21] */
        /*
         * 第6组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en22            : 1;       /* [22] */
        /*
         * 第7组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en23            : 1;       /* [23] */
        /*
         * 第8组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en24            : 1;       /* [24] */
        /*
         * 第9组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en25            : 1;       /* [25] */
        /*
         * 第10组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en26            : 1;       /* [26] */
        /*
         * 第11组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en27            : 1;       /* [27] */
        /*
         * 第12组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en28            : 1;       /* [28] */
        /*
         * 第13组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en29            : 1;       /* [29] */
        /*
         * 第14组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en30            : 1;       /* [30] */
        /*
         * 第15组mid latency统计使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int mid_sta_en31            : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_his_top_mid_en_clr_u;

#endif /* __DMC_TREG_C_UNION_DEFINE2_H__ */