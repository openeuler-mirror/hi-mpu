// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE0_C_UNION_DEFINE3_H__
#define __DMC_REG_OPE0_C_UNION_DEFINE3_H__

/* define the union ddrc_cfg_dfi_clkgt_u */
typedef union {
    struct {
        /* 检测到写命令使能时，配置dmc_phy中wdata_en处理时钟还需要延时多少个周期。 */
        unsigned int wendly_clkgt            : 8;       /* [7:0] */
        /* 检测到写命令使能时，配置dmc_phy中写数据传输处理时钟还需要延时多少个周期。 */
        unsigned int wdly_clkgt              : 8;       /* [15:8] */
        /* 检测到读命令使能时，配置dmc_phy中dfi读信息传输处理时钟还需要延时多少个周期。 */
        unsigned int rdly_clkgt              : 8;       /* [23:16] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_dfi_clkgt_u;

/* define the union ddrc_cfg_aref_temp_u */
typedef union {
    struct {
        /* 【仅hihbm颗粒使用】                 第一档刷新率对应的温度范围上限。         （aref_rate=1） */
        unsigned int aref_rate_temp0         : 7;       /* [6:0] */
        /* 【仅hihbm颗粒使用】                 第二档刷新率对应的温度范围上限。      （aref_rate=2） */
        unsigned int aref_rate_temp1         : 7;       /* [13:7] */
        /* 【仅hihbm颗粒使用】                 第三档刷新率对应的温度范围上限。    （aref_rate=3） */
        unsigned int aref_rate_temp2         : 7;       /* [20:14] */
        /* 【仅hihbm颗粒使用】                 第四档刷新率对应的温度范围上限。（aref_rate=4） */
        unsigned int aref_rate_temp3         : 7;       /* [27:21] */
        /* 【仅hihbm颗粒使用】                  指示各刷新档位对应刷新周期值是否软件可配。
         * 1：各刷新档位对应刷新周期值通过软件配置； 0：各刷新档位对应刷新周期值通过trefi计算。 */
        unsigned int aref_rate_soft_ctrl     : 1;       /* [28] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_aref_temp_u;

/* define the union ddrc_cfg_aref_prd0_u */
typedef union {
    struct {
        /* 【仅hihbm颗粒使用】                  软件配置第一档刷新率对应的刷新率值。         （aref_rate=1） */
        unsigned int aref_prd0               : 16;      /* [15:0] */
        /* 【仅hihbm颗粒使用】                 软件配置第二档刷新率对应的刷新率值。         （aref_rate=2） */
        unsigned int aref_prd1               : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_aref_prd0_u;

/* define the union ddrc_cfg_aref_prd1_u */
typedef union {
    struct {
        /* 【仅hihbm颗粒使用】                 软件配置第三档刷新率对应的刷新率值。         （aref_rate=3） */
        unsigned int aref_prd2               : 16;      /* [15:0] */
        /* 【仅hihbm颗粒使用】                 软件配置第四档刷新率对应的刷新率值。         （aref_rate=4） */
        unsigned int aref_prd3               : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_aref_prd1_u;

/* define the union ddrc_cfg_phy_dly_u */
typedef union {
    struct {
        /*
         * ac线上额外插入的pipeline个数。当写数据通路流水太大，而wl很小的时候，需要通过配置该寄存器，调整ac线的流水。
         * 注意：
         * （1）配置该参数时，要保证dmc处于退出自刷新状态，dfi总线上还没发别的命令时配置。
         * （4）当发送ac_isi_pattern时，配置ac_pipe_num=0；
         */
        unsigned int ac_pipe_num             : 5;       /* [4:0] */
        /* dmc phy中，接收到来自core的写数据使能到接收到ws送出的写数据延时。此延时和sram读数据输出延时及是否ecc使能等有关。
         * 配置值就为延时拍数。 */
        unsigned int cmd_wait_wdata_lat      : 3;       /* [7:5] */
        /*
         * ddr4 cal功能使能时，配置的tcal延时参数。配置值就为延时值。
         * 注意：仅ddr4使用，且在clk_ratio为1:1下支持。
         */
        unsigned int tcal                    : 4;       /* [11:8] */
        /* dmc phy中，如果使能读crc时，如果配置的rden_lat为奇数时，是否需要扩展一拍dfi_rddata_en。 */
        unsigned int ddr5_bl32_rden_ext      : 1;       /* [12] */
        /*
         * dfi输出写数据使能信号一直有效。
         * 1--一直有效；
         * 0--写数据有效时才有效。
         */
        unsigned int wvld_always_on          : 1;       /* [13] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} ddrc_cfg_phy_dly_u;

/* define the union ddrc_cfg_aref_prd2_u */
typedef union {
    struct {
        /* 【仅hihbm颗粒使用】                 软件配置第五档刷新率对应的刷新率值。         （aref_rate=5） */
        unsigned int aref_prd4               : 16;      /* [15:0] */
        unsigned int asref_prd_level2        : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_aref_prd2_u;
typedef union {
    struct {
        unsigned int asref_prd_level0        : 16;      /* [15:0] */
        unsigned int asref_prd_level1        : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_asref_prd_level0_u;
/* define the union ddrc_cfg_odt_en_u */
typedef union {
    struct {
        /*
         * 当前rank发送写命令时，其他rank的odt配置。
         * 1：使能写odt；
         * 0：禁止写odt。
         */
        unsigned int wodt                    : 8;       /* [7:0] */
        unsigned int reserved0               : 8;       /* [15:8] */
        /*
         * 当前rank发送读命令时，其他rank的odt配置。
         * 1：使能读odt；
         * 0：禁止读odt。
         * 注意：rodt不能与asref功能并存。即如果打开了rodt功能，则要将asref功能关闭。
         */
        unsigned int rodt                    : 8;       /* [23:16] */
        unsigned int reserved1               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_odt_en_u;

/* define the union ddrc_cfg_odt_u */
typedef union {
    struct {
        /*
         * [lp4和ddrx中使用]
         * 该寄存器直接控制ca_odt管脚。
         * 注意：其位宽与当前dmc配置的rank个数相同，最大可以配置16个rank。
         */
        unsigned int ca_odt                  : 16;      /* [15:0] */
        /*
         * [ddr4中使用]
         * trodt_ext需与twodt配置相同。
         * 对ddr4而言，用于在读数据时，使能其它rank的odt。由于在打开crc_en时，odt的打开会提前一拍，
         * 而对于读odt来说本身并没有因为crc的使能打开而自动扩展，故需要在该寄存器进行扩展。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         */
        unsigned int trodt_ext               : 4;       /* [19:16] */
        /*
         * [ddr4中使用]
         * 在异步odt下需要展宽odt脚管的打开窗口。展宽的长度为(todton/off(max)-todton/off(min))/tck。
         * 0x0～0x1：1个时钟周期；
         * 0x2～0xf：n个时钟周期。
         */
        unsigned int twodt_ext               : 4;       /* [23:20] */
        /*
         * [仅ddr4支持]
         * func输出给sdram的odt信号为固定值。
         * 0：由ddrc自动控制；
         * 1：固定输出为rank0的wodt配置。
         */
        unsigned int func_odt_en             : 1;       /* [24] */
        unsigned int reserved                : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_cfg_odt_u;

/* define the union ddrc_cfg_wait_tim_u */
typedef union {
    struct {
        /*
         * 在执行完ddr的读命令以后，等待的时间。
         * 注意：这个wait的时间是对所有读命令都会有效，如果phy超出这个时间没有回数据，则dmc会上报rdtimeout_rint的中断。
         *      该配置值不会受wait_en的开关影响。
         */
        unsigned int wait_time               : 7;       /* [6:0] */
        /*
         * 当读数据在wait_time指定的时间没有返回，选择是否返回假数据。
         * 1：timeout后返回假数据；
         * 0：timeout不作任何处理。
         */
        unsigned int wait_en                 : 1;       /* [7] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_wait_tim_u;

/* define the union ddrc_cfg_par_errinj_u */
typedef union {
    struct {
        /*
         * par错误注入模式：
         * 0：正常功能模式；
         * 1：注错模式，写1触发一次注错脉冲，一个脉冲可以触发多个错误注入。
         */
        unsigned int par_err_inj             : 1;       /* [0] */
        /*
         * 是否过滤rec_mode下的注错功能
         * 0： 不过滤rec_mode下的据注错
         * 1： 过滤rec_mode下的注错。
         */
        unsigned int par_inject_mask         : 1;       /* [1] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * 注入错误个数
         * 1：1个错误
         * 2：2个错误
         * ...
         * n：n个错误
         * （0，31: 保留）。
         */
        unsigned int par_inject_num          : 4;       /* [7:4] */
        /* 选择命令进行注错，和ddr命令编码对应。 */
        unsigned int par_inject_cmd          : 8;       /* [15:8] */
        /*
         * 注错位置
         * ddr4:par_inj_pos[31:0]={5'b0,cid[2:0],act_n,bg[2:0],ba[1:0],ca[17:0]}
         * ddr5 rdimm:par_inj_pos[31:0]={4.b0,ca[1][13:0],ca[0][13:0]}（ca[0]第一拍，ca[1]第二拍）
         */
        unsigned int par_inject_pos          : 6;       /* [21:16] */
        unsigned int reserved1               : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_par_errinj_u;

/* define the union ddrc_cfg_cs_u */
typedef union {
    struct {
        /*
         * dmc检查到alert_n下降沿的时候，是否强制将dif_cs_n拉高，以满足ddr4协议中的tpar_alert_rsp，或者ddr5 rdimm中的tcsalt。
         * 0x0： 不使能这一功能。
         * 0x8~0x1023：alert_n拉低开始计算，配置周期数到达后释放cs的mask。配置按ddr时钟周期进行配置。
         * other：不合法，周期太小没有实际意义。
         */
        unsigned int alt_cs_mask_time        : 9;       /* [8:0] */
        unsigned int reserved                : 23;      /* [31:9] */
    } bits;

    unsigned int val;
} ddrc_cfg_cs_u;
typedef union {
    struct {
        unsigned int asref_prd1              : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_cfg_asref_prd1_u;
typedef union {
    struct {
        unsigned int asref_prd2              : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;
    unsigned int val;
} ddrc_cfg_asref_prd2_u;
typedef union {
    struct {
        unsigned int asref_prd3              : 23;      /* [22:0] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;
    unsigned int val;
} ddrc_cfg_asref_prd3_u;
typedef union {
    struct {
        unsigned int aref_cmd_stat_prd       : 12;      /* [11:0] */
        unsigned int asref_cmd_stat_prd      : 12;      /* [23:12] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;
    unsigned int val;
} ddrc_cfg_stat_cmd0_u;
/* define the union ddrc_cfg_ca_u */
typedef union {
    struct {
        /*
         * 写命令是否bypass加解密通路。只能安全访问可以写。
         * 'b0101：bypass掉加解密通路
         * 'bxxx0：开启加解密功能。
         * others：送出全0或全1值。
         */
        unsigned int ca_wr_en                : 4;       /* [3:0] */
        /*
         * 读命令是否bypass加解密通路。只能安全访问可以写。
         * 'b0101：bypass掉加解密通路
         * 'bxxx0：开启加解密功能。
         * others：送出全0或全1值。
         */
        unsigned int ca_rd_en                : 4;       /* [7:4] */
        /*
         * 复位中断的mask标记。只有安全访问可以写。
         * 0：使能中断；
         * 1：屏蔽中断。
         */
        unsigned int rst_int_mask            : 1;       /* [8] */
        unsigned int reserved                : 23;      /* [31:9] */
    } bits;

    unsigned int val;
} ddrc_cfg_ca_u;

/* define the union ddrc_ca_key0_u */
typedef union {
    struct {
        /*
         * 加解密秘钥的低32bit
         * 注意：此寄存器无复位端
         */
        unsigned int ca_key0                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_ca_key0_u;

/* define the union ddrc_ca_key1_u */
typedef union {
    struct {
        /*
         * 加解密秘钥的高32bit
         * 注意：此寄存器无复位端
         */
        unsigned int ca_key1                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_ca_key1_u;

/* define the union ddrc_rst_rint_u */
typedef union {
    struct {
        /* 复位释放中断，控制器的复位释放后产生此中断。写1中断清除。 */
        unsigned int rst_rint                : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_rst_rint_u;

/* define the union ddrc_rst_intsts_u */
typedef union {
    struct {
        /* 复位中断状态。 */
        unsigned int rst_intsts              : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_rst_intsts_u;

/* define the union ddrc_chg_ca_u */
typedef union {
    struct {
        /*
         * 是否使用硬件一键改写解密使能的功能，使用的话，不需要软件参与反压主通路，软件直接改写解密使能即可；不使用的话，
         * 需要软件先将主通路反压，然后再改写解密使能。
         * 1'b0: 不使用
         * 1'b1: 使用
         */
        unsigned int oneop_chg_ca            : 1;       /* [0] */
        unsigned int reserved0               : 7;       /* [7:1] */
        /* 改写ca解密使能成功。 */
        unsigned int oneop_chg_ca_ok         : 1;       /* [8] */
        /* 改写ca加密使能成功。 */
        unsigned int oneop_chg_cawr_ok       : 1;       /* [9] */
        unsigned int reserved1               : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} ddrc_chg_ca_u;

/* define the union ddrc_cfg_clkon_u */
typedef union {
    struct {
        /*
         * 系统时钟门控功能。
         * 0：不会产生ddr_lp_req和ddr_lp_ack握手；
         * 1：产生ddr_lp_req和ddr_lp_ack握手。
         */
        unsigned int sys_gt_en               : 1;       /* [0] */
        /*
         * 统计模块的门控开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int stat_clkon              : 1;       /* [1] */
        /*
         * 命令通道时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int cmd_clkon               : 1;       /* [2] */
        /*
         * 数据通道时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int data_clkon              : 1;       /* [3] */
        /*
         * 功能模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int func_clkon              : 1;       /* [4] */
        /*
         * 全局时钟门控。
         * 1：强制打开时钟；
         * 0：内部自动控制时钟。
         * 注意，当配置为0时，如果两个rank都进入lp，则会关掉dmc内的全局时钟；当两个rank都进入lp+asref后会请求关闭dmc的时钟。
         *      另外，在发起软件sfc/sref操作时，也需要将该开关先配置为1，以避免当前时刻没有时钟而无法响应。
         */
        unsigned int global_clkon            : 1;       /* [5] */
        /*
         * 寄存器模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟                       ddr初始化时需要配置此信号为1，初始化结束之后根据需要对此信号进行配置
         */
        unsigned int pclk_clkon              : 1;       /* [6] */
        /*
         * core中preque模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int preque_clkon            : 1;       /* [7] */
        /*
         * core中table模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int table_clkon             : 1;       /* [8] */
        /*
         * queue中slt模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int slt_clkon               : 1;       /* [9] */
        /*
         * queue中lvl1模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int lvl_clkon               : 1;       /* [10] */
        /*
         * dmc_phy模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int dmcphy_clkon            : 1;       /* [11] */
        /*
         * lc模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int lc_clkon                : 1;       /* [12] */
        /*
         * exec模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int exec_clkon              : 1;       /* [13] */
        /*
         * core中pstque模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int pstque_clkon            : 1;       /* [14] */
        /*
         * ca模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int ca_clkon                : 1;       /* [15] */
        /*
         * 给pack/phy提供门控的lpgate模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int dfi_gate_clkon          : 1;       /* [16] */
        /* pcfg模块时钟开关：                0：使用内部自动门控；                  1：使用常开时钟 */
        unsigned int pcfg_clkon              : 1;       /* [17] */
        /*
         * crcr模块时钟开关：
         * 0：使用内部自动门控；                  1：使用常开时钟
         */
        unsigned int crcr_clkon              : 1;       /* [18] */
        /*
         * crcw模块时钟开关：
         * 0：使用内部自动门控；                  1：使用常开时钟
         */
        unsigned int crcw_clkon              : 1;       /* [19] */
        /*
         * rec模块时钟开关：
         * 0：使用内部自动门控；                  1：使用常开时钟
         */
        unsigned int rec_clkon               : 1;       /* [20] */
        /* link ecc模块时钟开关：                0：使用内部自动门控；                  1：使用常开时钟 */
        unsigned int lecc_clkon              : 1;       /* [21] */
        /*
         * 1'b1：gt 模式下，不使用的逻辑时钟全部门控掉；
         * 1'b0：正常模式
         */
        unsigned int gt_mode                 : 1;       /* [22] */
        /*
         * queue中lvl2模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int lvl2_clkon              : 1;       /* [23] */
        unsigned int mat_stat_clkon          : 1;       /* [24] */
        unsigned int reserved                : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_cfg_clkon_u;

/* define the union ddrc_cfg_workmode_p_u */
typedef union {
    struct {
        /*
         * 用于控制ram的pd功能。注意，在打开该配置前，先要配置好ddrc_cfg_ram_pd寄存器
         * 0：禁止；
         * 1：使能。
         */
        unsigned int ram_pd_en               : 1;       /* [0] */
        /*
         * 由软件来配ram的sd信号。
         * 0：ram处于工作状态；
         * 1：ram处于低功耗状态。
         */
        unsigned int soft_ram_sd             : 1;       /* [1] */
        /*
         * 由软件来配ram的ds信号。
         * 0：ram处于工作状态；
         * 1：ram处于低功耗状态。
         */
        unsigned int soft_ram_ds             : 1;       /* [2] */
        unsigned int reserved0               : 1;       /* [3] */
        /*
         * dfi访问的门控条件是否使用。
         * 0：不使用；
         * 1：使用。
         */
        unsigned int dfi_gate_en             : 1;       /* [4] */
        /*
         * phy ac的门控条件是否使用。
         * 0：不使用；
         * 1：使用。
         */
        unsigned int ac_phy_gate_en          : 1;       /* [5] */
        /*
         * phy写数据的门控条件是否使用。
         * 0：不使用；
         * 1：使用。
         */
        unsigned int wdata_phy_gate_en       : 1;       /* [6] */
        unsigned int reserved1               : 1;       /* [7] */
        /*
         * 是否使用软件配的lc的门控计数值，使用的话每次load时序参数时都会扩展lc_gate_cnt个cycle后关lc的模块时钟。
         * 0：不使用
         * 1：使用
         */
        unsigned int lc_gate_cnt_en          : 1;       /* [8] */
        /* 软件配的lc的门控计数值。 */
        unsigned int lc_gate_cnt             : 10;      /* [18:9] */
        unsigned int reserved2               : 13;      /* [31:19] */
    } bits;

    unsigned int val;
} ddrc_cfg_workmode_p_u;

/* define the union ddrc_lpgate_cnt_u */
typedef union {
    struct {
        /*
         * 命令打拍扩展。
         * 4'h0: 不扩展
         * 4'hn: 扩展n拍
         */
        unsigned int dfi_gate_cmd_ext_cnt    : 5;       /* [4:0] */
        /*
         * 写数据打拍扩展。
         * 4'h0: 不扩展
         * 4'hn: 扩展n拍
         */
        unsigned int dfi_gate_wr_ext_cnt     : 5;       /* [9:5] */
        /*
         * 读数据打拍扩展。
         * 4'h0: 不扩展
         * 4'hn: 扩展n拍
         */
        unsigned int dfi_gate_rd_ext_cnt     : 5;       /* [14:10] */
        /*
         * phy ac分支打拍扩展。
         * 3'h0: 不扩展
         * 3'hn: 扩展n拍
         */
        unsigned int ac_phy_gate_ext_cnt     : 5;       /* [19:15] */
        /* 调试用。当前读数据扩展的实时计数值。 */
        unsigned int counter_rd_ext          : 5;       /* [24:20] */
        /* 调试用。当前写数据扩展的实时计数值。 */
        unsigned int counter_wr_ext          : 6;       /* [30:25] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_lpgate_cnt_u;

/* define the union ddrc_cfg_repair_addr_cfg_en_u */
typedef union {
    struct {
        /* rm-d mat的repiar地址配置写使能 */
        unsigned int repair_addr_wr_en       : 1;       /* [0] */
        unsigned int reserved0               : 9;       /* [9:1] */
        unsigned int repair_addr_ptr         : 9;       /* [18:10] */
        unsigned int repair_addr_ptr_dfx     : 9;       /* [27:19] */
        unsigned int reserved1               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_repair_addr_cfg_en_u;

/* define the union ddrc_cfg_sa_ctrl_u */
typedef union {
    struct {
        /* rm-d mat地址指针，指向当前配置哪个mat */
        unsigned int fg_wl_num               : 9;       /* [8:0] */
        /*
         * 对应rm-d协议 mat的group类型：
         * 0：一个mat group有15mat
         * 1:一个mat group有12mat
         * 2:一个mat group有10mat
         * 3:一个mat group有9mat
         * 其他：保留
         */
        unsigned int mat_arch_typ            : 2;       /* [10:9] */
        /*
         * fg rm-d mat的sa分组方式
         * 00:，每个bank作为一个subbarray
         * 01：每个mat group作为fg的subbarray
         * 02:每个mat作为一个fg的subbarray
         * 其他：保留
         */
        unsigned int fg_sa_grp_typ           : 2;       /* [12:11] */
        unsigned int dst_sa_grp_typ          : 2;       /* [14:13] */
        /* rm-d mat的word line个数 */
        unsigned int wl_num                  : 9;       /* [23:15] */
        /* rm-d mat的plate个数 */
        unsigned int pl_num                  : 4;       /* [27:24] */
        /* rm-d 一个mat group的mat个数 */
        unsigned int mat_num                 : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_sa_ctrl_u;

/* define the union ddrc_cfg_repair_addr_u */
typedef union {
    struct {
        /* rm-d 发生错误的地址：{bg, ba, row} */
        unsigned int repair_addr             : 28;      /* [27:0] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_repair_addr_u;

/* define the union ddrc_cfg_repair_remap_addr_u */
typedef union {
    struct {
        /* 'rm-d 发生错误的地址需要重映射到的自制：{bg, ba, row} */
        unsigned int repair_remap            : 28;      /* [27:0] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_repair_remap_addr_u;

/* define the union ddrc_cfg_dst_fg_cfg_u */
typedef union {
    struct {
        /* 平均trefi_dst -1 active个数能提dst刷新 */
        unsigned int trefi_dst               : 9;       /* [8:0] */
        /* dst刷新postpone的命令大于该水线强制提起dst刷新请求 */
        unsigned int dst_ref_full_lvl        : 4;       /* [12:9] */
        /* dst刷新在queue命令少于该水线可以提起dst刷新请求 */
        unsigned int dst_que_cmd_idle_lvl    : 6;       /* [18:13] */
        /* 平均trefi_fg active个数能提fg刷新 */
        unsigned int trefi_fg                : 9;       /* [27:19] */
        /*
         * fg 刷新每次刷的word line个数
         * 000:1
         * 001:2
         * 010:4
         * 011:8
         * 100:16
         * 101:32
         * 其他：保留
         */
        unsigned int fg_ref_wl_num           : 3;       /* [30:28] */
        unsigned int mem_24g                 : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_dst_fg_cfg_u;

/* define the union ddrc_cfg_ecc_u */
typedef union {
    struct {
        /*
         * 表示外部是否连接ecc器件。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int ecc_dev_en              : 1;       /* [0] */
        /* 表示poison功能是否使能：             1：使能；                            0：不使能。 */
        unsigned int poison_en               : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_ecc_u;

/* define the union ddrc_cfg_repair_addr_dfx_u */
typedef union {
    struct {
        /* rm-d 发生错误的地址：{bg, ba, row} */
        unsigned int repair_addr_dfx         : 28;      /* [27:0] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_repair_addr_dfx_u;

/* define the union ddrc_cfg_repair_remap_addr_dfx_u */
typedef union {
    struct {
        /* 'rm-d 发生错误的地址需要重映射到的自制：{bg, ba, row} */
        unsigned int repair_remap_dfx        : 28;      /* [27:0] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_repair_remap_addr_dfx_u;
typedef union {
    struct {
        unsigned int dst_sref_flush          : 1;       /* [0] */
        unsigned int dum_fg_pre_en           : 1;       /* [1] */
        unsigned int mat_stat_clk_en_lvl     : 4;       /* [5:2] */
        unsigned int rmd1_type               : 2;       /* [7:6] */
        unsigned int fg_force_preall         : 1;       /* [8] */
        unsigned int tras_max_fore_precharge_en : 1;       /* [9] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} ddrc_cfg_dst_fg_cfg2_u;
/* define the union ddrc_cfg_scramb_u */
typedef union {
    struct {
        /*
         * 数据加扰使能（使用地址作为种子产生扰码，然后与数据进行异或，以减少同步翻转）。
         * 1：使能；
         * 0：禁止。
         * [dynamic]：支持动态配置，需要在dmc控制器idle状态配置，动态配置后的访问能正常先写后读，动态配置前数据不能保证
         */
        unsigned int scramb_en               : 1;       /* [0] */
        unsigned int reserved0               : 3;       /* [3:1] */
        /*
         * 用于加扰的地址排列方式。
         * 000：cs_ba_col排列；
         * 001：cs_col_ba排列；
         * 010：col_cs_ba排列；
         * 011：col_ba_cs排列；
         * 100：ba_cs_col排列；
         * 101：ba_col_cs排列；
         * 其他：保留。
         */
        unsigned int scramb_seed_sort        : 3;       /* [6:4] */
        /*
         * 用于加扰的地址模式。目前支持配置成1
         * 0：用片选和ba加扰；
         * 1：用片选、ba、和低位列地址加扰。
         * 注意：
         * 在进行种子拼接的时候固定提供4bit cs信息，4bit bank信息。
         * （1）rank_num<=4
         * 如果rank_num<4且seed_type为1，那么就拼接col[5]的信息到cs信息内，否则补零。
         * （2）rank_num>4
         * cs信息中为二进制编码的cs信息。
         * （3）ba_width<4
         * 如果seed_type为1，那么在原始bank地址基础上拼接col[6]的信息作为bank信息，否则，拼接0。
         * （4）ba_width=4
         * 作为种子的bank信息为原始bank信息。
         */
        unsigned int scramb_seed_type        : 1;       /* [7] */
        unsigned int reserved1               : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_scramb_u;

/* define the union ddrc_cfg_dbi_u */
typedef union {
    struct {
        /* dbi和dm同时使能时，当mask有效时，dq上的pattern。该寄存器的[1:0]必须为0，其它6位1的个数不少于5。 */
        unsigned int dmi_pattern             : 8;       /* [7:0] */
        /*
         * dbi有效电平。
         * 0：高有效；
         * 1：低有效。
         */
        unsigned int dbi_low_act             : 1;       /* [8] */
        /*
         * 【仅ddr4支持】
         * 是否bypass读模式寄存器的dbi功能。
         * 1：bypass mrr的dbi功能；
         * 0：打开mrr的dbi功能。
         * 注意：lpddr4/5如果器件mrr不支持dbi，则返回的dbi为0，故无需要该功能。该功能只为ddr4设计。
         */
        unsigned int mrr_dbi_byp             : 1;       /* [9] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} ddrc_cfg_dbi_u;

/* define the union ddrc_cfg_mrr_map_u */
typedef union {
    struct {
        /*
         * 模式寄存器byte0对应器件的bit位置。
         * bit[2:0]对应phy dq[0]。
         * 000：phy连接的dq[0]对应ddr dq[0]
         * 001：phy连接的dq[0]对应ddr dq[1]
         * …
         * 111：phy连接的dq[0]对应ddr dq[7]
         * bit[5:3]对应phy dq[1]。
         * …
         * bit[23:21]对应phy dq[7]。
         */
        unsigned int mrr_map                 : 24;      /* [23:0] */
        /*
         * 模式寄存器byte0对应器件的byte位置。
         * 默认byte0是对应物理器件的byte0，当单板连接在byte间调序时，需要重新映射。
         */
        unsigned int mrr_byte                : 5;       /* [28:24] */
        /*
         * [仅ddr5支持]
         * 用于ddr5的read training发送连续mrr读，构造无间隙的读数据返回。
         */
        unsigned int mrr_training            : 1;       /* [29] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_mrr_map_u;

/* define the union ddrc_cfg_mrr_map1_u */
typedef union {
    struct {
        /*
         * 【仅lpddr4/5】
         * x8器件时高byte颗粒使用。
         * 模式寄存器byte0对应器件的bit位置。
         * bit[2:0]对应phy dq[0]。
         * 000：phy连接的dq[0]对应ddr dq[0]
         * 001：phy连接的dq[0]对应ddr dq[1]
         * …
         * 111：phy连接的dq[0]对应ddr dq[7]
         * bit[5:3]对应phy dq[1]。
         * …
         * bit[23:21]对应phy dq[7]。
         */
        unsigned int mrr_map1                : 24;      /* [23:0] */
        /*
         * 【仅lpddr4/5】
         * x8器件时高byte颗粒使用。
         * 模式寄存器byte0对应器件的byte位置。
         * 默认byte0是对应物理器件的byte0，当单板连接在byte间调序时，需要重新映射。
         */
        unsigned int mrr_byte1               : 5;       /* [28:24] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_mrr_map1_u;

/* define the union ddrc_cfg_crc_u */
typedef union {
    struct {
        /*
         * data format
         * [3] - reserved
         * [2] - 0: disable word swap by column[3:2]; 1:enable word swap by col[3:2]
         * [1:0] - ram format: 0- x4; 1- x8; 2- x16; 3- x32
         */
        unsigned int crc_format              : 5;       /* [4:0] */
        /*
         * 1: crc interface in sdr
         * 0: crc interface in hdr
         */
        unsigned int crc_sdr                 : 1;       /* [5] */
        /* crc generation enable */
        unsigned int crc_gen_en              : 1;       /* [6] */
        /* crc check enable */
        unsigned int crc_chk_en              : 1;       /* [7] */
        /* cause crcw to flip crc[0] making wrong crc (for debugging) */
        unsigned int crc_err_set             : 1;       /* [8] */
        /* bypass crcr module */
        unsigned int crc_chk_bypass          : 1;       /* [9] */
        /* disable rdata drop from crc check fail */
        unsigned int crc_drop_dis            : 1;       /* [10] */
        /* enable rdata back-to-back (used in intial training with bypass set) */
        unsigned int crc_chk_bktobk          : 1;       /* [11] */
        unsigned int reserved                : 20;      /* [31:12] */
    } bits;

    unsigned int val;
} ddrc_cfg_crc_u;

/* define the union ddrc_cfg_crc_errinj0_u */
typedef union {
    struct {
        /*
         * crc错误注入模式：
         * 0：正常功能模式；
         * 1：注错模式，写1触发一次注错脉冲，一个注错脉冲可以触发多个错误注入。
         */
        unsigned int crc_err_inj             : 1;       /* [0] */
        /*
         * crc(read)错误注入模式：
         * 0：正常功能模式；
         * 1：注错模式，写1触发一次注错脉冲，一个注错脉冲可以触发多个错误注入。
         */
        unsigned int crc_err_inj_rd          : 1;       /* [1] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * 错误注入到dm中。(ddr4 only)
         * for ddr5 only-  0: crc_inject_pat apply on lsb nibble (bit3-0) crc inputs when crc_inject_burst is 0-7
         *                 1: crc_inject_pat apply on msb nibble (bit7-4) crc inputs when crc_inject_burst is 0-7
         */
        unsigned int crc_inject_dm           : 1;       /* [4] */
        unsigned int reserved1               : 3;       /* [7:5] */
        /* 注入错误pattern，可以同时注入多bit错误，当为x4器件时，高4bit和低4bit分别注入到高低x4。 */
        unsigned int crc_inject_pat          : 8;       /* [15:8] */
        /*
         * 注入错误个数                      0：0个错误
         * 1：1个错误
         * 2：2个错误
         * ...
         * n：n个错误
         * （0，31: 保留）。
         */
        unsigned int crc_inject_num          : 5;       /* [20:16] */
        unsigned int reserved2               : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} ddrc_cfg_crc_errinj0_u;

/* define the union ddrc_cfg_crc_errinj1_u */
typedef union {
    struct {
        /*
         * 错误注入到burst中的位置
         * 0-7：burst的第1到7个字节
         * 8：bl16模式对crc校验码位置进行注错，bl32模式对前一个校验单元的crc校验码进行注错。
         * 9：bl32模式下，对后一个校验单元的crc校验码进行注错。
         * 10：bl32模式下，对所有crc校验码进行注错。
         * 11-15：保留。
         */
        unsigned int crc_inject_burst        : 4;       /* [3:0] */
        /*
         * 错误注入的bytelane，可以多个bytelane同时注错。
         * 注意，这里的bytelane是以8bit为单位的，如phy为64bit，那么有8个bytelane。
         */
        unsigned int crc_inject_bl           : 18;      /* [21:4] */
        unsigned int reserved                : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_crc_errinj1_u;

/* define the union ddrc_crc_edxn_dqmap_u */
typedef union {
    struct {
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq0_map            : 3;       /* [2:0] */
        unsigned int reserved0               : 1;       /* [3] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq1_map            : 3;       /* [6:4] */
        unsigned int reserved1               : 1;       /* [7] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq2_map            : 3;       /* [10:8] */
        unsigned int reserved2               : 1;       /* [11] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq3_map            : 3;       /* [14:12] */
        unsigned int reserved3               : 1;       /* [15] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq4_map            : 3;       /* [18:16] */
        unsigned int reserved4               : 1;       /* [19] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq5_map            : 3;       /* [22:20] */
        unsigned int reserved5               : 1;       /* [23] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq6_map            : 3;       /* [26:24] */
        unsigned int reserved6               : 1;       /* [27] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int edxn_dq7_map            : 3;       /* [30:28] */
        unsigned int reserved7               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_crc_edxn_dqmap_u;

/* define the union ddrc_crc_odxn_dqmap_u */
typedef union {
    struct {
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq0_map            : 3;       /* [2:0] */
        unsigned int reserved0               : 1;       /* [3] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq1_map            : 3;       /* [6:4] */
        unsigned int reserved1               : 1;       /* [7] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq2_map            : 3;       /* [10:8] */
        unsigned int reserved2               : 1;       /* [11] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq3_map            : 3;       /* [14:12] */
        unsigned int reserved3               : 1;       /* [15] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq4_map            : 3;       /* [18:16] */
        unsigned int reserved4               : 1;       /* [19] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq5_map            : 3;       /* [22:20] */
        unsigned int reserved5               : 1;       /* [23] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq6_map            : 3;       /* [26:24] */
        unsigned int reserved6               : 1;       /* [27] */
        /*
         * 器件dq对应控制器的位置，注意：使能crc时必须按照实际的映射关系配置，配置时以器件端为基准
         * 0： dq0；
         * 1： dq1；
         * 2:  dq2；
         * 3:  dq3；
         * 4:  dq4；
         * 5:  dq5；
         * 6： dq6；
         * 7： dq7。
         */
        unsigned int odxn_dq7_map            : 3;       /* [30:28] */
        unsigned int reserved7               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_crc_odxn_dqmap_u;

/* define the union ddrc_cfg_ddr5_tmp_u */
typedef union {
    struct {
        /*
         * ddr5 otf功能低有效还是高有效配置寄存器。
         * 0--低有效，比如对于x4器件，0代表bl32，1代表bl16；
         * 1--高有效，比如对于x4器件，1代表bl32，0代表bl16；
         */
        unsigned int ddr5_otf_act_mode       : 1;       /* [0] */
        /* ddr5 rdimm，进自刷新时，如果需要关闭时钟时，tckoff =n*4 时序参数配置。 */
        unsigned int tckoff                  : 4;       /* [7:4] */
        /* ddr5 rdimm，退自刷新时，如果需要打开时钟时，tckon =n*4 时序参数配置。 */
        unsigned int tckon                   : 4;       /* [11:8] */
        /* ddr5 rdimm，退自刷新时，打开n*1个时钟到发送nop的时间间隔。 */
        unsigned int tstab01                 : 15;      /* [23:9] */
        unsigned int tsrx2srx                : 6;       /* [29:24] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_ddr5_tmp_u;

/* define the union ddrc_cfg_lecc_ctrl0_u */
typedef union {
    struct {
        /*
         * link ecc注错pattern
         * 每一bit为1时代表注错有效，为0时代表不注错
         */
        unsigned int lecc_inj_pat            : 8;       /* [7:0] */
        /*
         * link ecc注错bytelane
         * 2'b01:低bytelane注错；
         * 2'b10:高bytelane注错；
         * 2'b11:高低bytelane同时注错。
         * 注意：为0时代表不注错
         */
        unsigned int inj_bt                  : 2;       /* [9:8] */
        /*
         * link ecc读注错使能：
         * 1'b1:读注错使能；
         * 1'b0:读注错不使能
         */
        unsigned int rdata_inj_en            : 1;       /* [10] */
        /*
         * link ecc写mask注错使能：
         * 1'b1:注错使能；
         * 1'b0:注错不使能
         */
        unsigned int wrmask_inj_en           : 1;       /* [11] */
        /*
         * link ecc写数据注错使能：
         * 1'b1:注错使能；
         * 1'b0:注错不使能
         */
        unsigned int wrdata_inj_en           : 1;       /* [12] */
        /*
         * link ecc读方向校验使能
         * 1'b1:读校验使能；
         * 1'b0:读校验不使能
         */
        unsigned int chk_rd_en               : 1;       /* [13] */
        /*
         * link ecc写方向是否产生ecc码
         * 1'b1:产生ecc码；
         * 1'b0:不产生ecc码
         */
        unsigned int chk_wr_en               : 1;       /* [14] */
        /*
         * 开link ecc的时候，所有b3=1的读命令要不要改成bl32
         * 1：需要，目前lp5和lp5x协议只支持在link ecc开启的时候b3=0，用bl32代替bl16
         * 软件约束为：（1）rd?lecc使能时，只能配置为bl32?fix或bl32?otf模式。
         *            （2）在rd?lecc使能且bl32?otf模式下，lecc_b3_bl32必须配置为1
         * 0：不需要
         */
        unsigned int lecc_b3_bl32            : 1;       /* [15] */
        /*
         * link ecc单bit计数阈值配置信号：
         * 当link ecc单bit计数器超过此阈值时，上报link ecc单bit错误中断
         */
        unsigned int lecc_obit_thres         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_lecc_ctrl0_u;

/* define the union ddrc_cfg_lecc_ctrl1_u */
typedef union {
    struct {
        /*
         * link ecc注错个数
         * 0：不注错；
         * 1：注错个数为1个；
         * 。。。
         * n：注错个数为n个
         */
        unsigned int lecc_inj_num            : 5;       /* [4:0] */
        /* link ecc注错拍数选择，此配置为多少，注错匹数就为多少，即从0到15范围内配置 */
        unsigned int lecc_burst              : 4;       /* [8:5] */
        unsigned int reserved0               : 1;       /* [9] */
        /*
         * link ecc注错模式选择：
         * 1'b0:lecc_inj_num个数内注错，当注错个数达到lecc_inj_num时，停止注错；
         * 1'b1:连续注错，直到注错使能关闭
         */
        unsigned int err_inj_mode            : 1;       /* [10] */
        /*
         * 写数据ecc码注错使能信号：
         * 1'b1:对写数据ecc码注错；
         * 1'b0:不对写数据ecc码进行注错
         */
        unsigned int wecc_inj_en             : 1;       /* [11] */
        /*
         * 写数据mask ecc码注错使能信号：
         * 1'b1:对写数据mask ecc码注错；
         * 1'b0:不对写数据mask ecc码进行注错
         */
        unsigned int wmsk_ecc_inj_en         : 1;       /* [12] */
        /*
         * 读数据ecc码注错使能信号：
         * 1'b1:对读数据ecc码注错；
         * 1'b0:不对读数据ecc码进行注错
         */
        unsigned int recc_inj_en             : 1;       /* [13] */
        /*
         * 读操作的数据均做ecc校验，包括mrr、rdc。
         * 1'b1:读操作均做校验
         * 1'b0:mrr/rdc不做校验，仅普通读做校验
         */
        unsigned int recc_all_chk            : 1;       /* [14] */
        unsigned int reserved1               : 17;      /* [31:15] */
    } bits;

    unsigned int val;
} ddrc_cfg_lecc_ctrl1_u;

/* define the union ddrc_cfg_lecc_dfx_clr_u */
typedef union {
    struct {
        /* link ecc dfx信息清除配置信号 */
        unsigned int err_inf_clr             : 1;       /* [0] */
        /*
         * link ecc单bit计数清除信号
         * 1'b1:清除单bit计数器的统计结果；
         * 1'b0:不清除单bit计数器统计结果
         */
        unsigned int lecc_obit_cnt_clr       : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_lecc_dfx_clr_u;

#endif /* __DMC_REG_OPE0_C_UNION_DEFINE3_H__ */