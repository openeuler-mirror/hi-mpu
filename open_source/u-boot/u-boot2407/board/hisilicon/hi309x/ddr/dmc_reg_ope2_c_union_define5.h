// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE2_C_UNION_DEFINE5_H__
#define __DMC_REG_OPE2_C_UNION_DEFINE5_H__

/* define the union ddrc_his_sref_err_cmd2_u */
typedef union {
    struct {
        /* sref出错命令的id(包含mid)。       该寄存器不带复位端。 */
        unsigned int sref_err_id             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sref_err_cmd2_u;

/* define the union ddrc_his_sref_err_cmd1_u */
typedef union {
    struct {
        /* sref出错命令的超过32bit地址部分。      该寄存器不带复位端。 */
        unsigned int sref_err_haddr          : 20;      /* [19:0] */
        /* sref出错命令的类型。 */
        unsigned int sref_err_type           : 1;       /* [20] */
        unsigned int reserved                : 11;      /* [31:21] */
    } bits;

    unsigned int val;
} ddrc_his_sref_err_cmd1_u;

/* define the union ddrc_his_sref_err_cmd0_u */
typedef union {
    struct {
        /* sref出错命令的0-31bit地址。      该寄存器不带复位端。 */
        unsigned int sref_err_addr           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_sref_err_cmd0_u;

/* define the union ddrc_his_cas_sync_u */
typedef union {
    struct {
        /* [仅lpddr支持]                                cas的同步状态结果。
                     bit1对应rank1，bit0对应rank0。  高2bit预留。 */
        unsigned int cas_wck2ck_sync_vld     : 4;       /* [3:0] */
        /* wck2ck同步计数值(rank0)。 */
        unsigned int cas_wck2ck_sync_cnt0    : 6;       /* [9:4] */
        /* wck2ck同步计数值(rank1)。 */
        unsigned int cas_wck2ck_sync_cnt1    : 6;       /* [15:10] */
        /* wck always on模式下的同步。 */
        unsigned int cas_wck_on              : 4;       /* [19:16] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_his_cas_sync_u;

/* define the union ddrc_perf_stat_mode_u */
typedef union {
    struct {
        /* perf_event_mode为perf_event中断的表现形式：1为电平中断，0为脉冲中断(可以维持1-16个时钟周期) */
        unsigned int perf_event_mode         : 1;       /* [0] */
        /* perf_int_len为perf_event_mode为0时，perf_event表现出来的中断长度，支持1-16个时钟周期长度。 */
        unsigned int perf_int_len            : 5;       /* [5:1] */
        unsigned int reserved                : 26;      /* [31:6] */
    } bits;

    unsigned int val;
} ddrc_perf_stat_mode_u;

/* define the union ddrc_perf_event_ini_value_u */
typedef union {
    struct {
        /* ddrc_rw_chg_ini_value为读写命令切换次数统计初值，默认值为0。 */
        unsigned int perf_event_ini          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_perf_event_ini_value_u;

/* define the union ddrc_cfg_pri_u */
typedef union {
    struct {
        /* 选择配置读写命令优先级相关的timeout/adapt值：
         0：优先级为0的timeout/adapt配置
         1：优先级为1的timeout/adapt配置；
         2：优先级为2的timeout/adapt配置；
         3：优先级为3的timeout/adapt配置；
         4：优先级为4的timeout/adapt配置；
         5：优先级为5的timeout/adapt配置；
         6：优先级为6的timeout/adapt配置；
         7：优先级为7的timeout/adapt配置；
         8：优先级为8的timeout/adapt配置；
         9：优先级为9的timeout/adapt配置；
         10：优先级为10的timeout/adapt配置；
         11：优先级为11的timeout/adapt配置；
         12：优先级为12的timeout/adapt配置；
         13：优先级为13的timeout/adapt配置；
         14：优先级为14的timeout/adapt配置；
         15：优先级为15的timeout/adapt配置； */
        unsigned int pri_sel                 : 4;       /* [3:0] */
        /* 选择读还是写命令的timeout/adpt配置：
         1：写命令；
         0：读命令。 */
        unsigned int type_sel                : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} ddrc_cfg_pri_u;

/* define the union ddrc_cfg_to_adpt_u */
typedef union {
    struct {
        /* 优先级为n(0-15)的dmc读写命令自适应周期配置：
        0x0：禁止优先级自适应功能；
        0x1-0xf：n*zoom个时钟周期(zoom是放大倍数，请参考dmc寄存器)。
        其它：无效值。
        说明：命令被阻塞时，每当自适应周期到达后，命令优先级自动提升一级，直到提升至次最高优先级(优先级1)； */
        unsigned int adpt_pri                : 16;      /* [15:0] */
        /* 优先级为n(0-15)的读写命令timeout配置：
        0x0：禁止timeout功能；
        0x1-0x3f：timeout配置系数；
        其它：无效值。
        说明：qosbuf/dmc的timeout配置系数，实际timeout时钟周期需要结合timeout放大倍数计算得到 ；                           n的配置请参考timeout_sel。 */
        unsigned int timeout_pri             : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_to_adpt_u;

/* define the union ddrc_to_adpt_mux_u */
typedef union {
    struct {
        /* 选择基于qos还是mpam id的读写命令timeout/adpt配置：
        1：选择qos的timeout/adpt配置；       0：选择mpam id的timeout/adpt配置。 */
        unsigned int qos_mpam_mux            : 1;       /* [0] */
        /* 选择从顶层过来的adpt值还是软件配置的值：
        1：读映射来源于top，写映射来源于dmc软件配置；
        0：写读映射均来源于dmc软件配置。 */
        unsigned int adpt_dir_sel            : 1;       /* [1] */
        /* 选择从顶层过来的timeout值还是软件配置的值：
        1：读映射来源于top，写映射来源于dmc软件配置；
        0：写读映射均来源于dmc软件配置。 */
        unsigned int timeout_dir_sel         : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_to_adpt_mux_u;

/* define the union ddrc_cfg_to_adpt_o_u */
typedef union {
    struct {
        /* 优先级为n(0-15)的dmc读写命令自适应周期配置： n为pri_sel */
        unsigned int adpt_pri_o              : 16;      /* [15:0] */
        /* 优先级为n(0-15)的读写命令timeout配置： n为pri_sel */
        unsigned int timeout_pri_o           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_to_adpt_o_u;

/* define the union ddrc_cfg_version_u */
typedef union {
    struct {
        unsigned int reserved0               : 12;      /* [11:0] */
        /* 小版本号，如ec版本 */
        unsigned int sub_ver                 : 4;       /* [15:12] */
        /* 大版本号，totemv3(li) */
        unsigned int main_ver                : 12;      /* [27:16] */
        unsigned int reserved1               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_version_u;

/* define the union ddrc_cfg_version1_u */
typedef union {
    struct {
        unsigned int reserved0               : 12;      /* [11:0] */
        /* sub_ver状态信息，默认值为宏定义(一般为非0)，配置sub_ver之后。其值为sub_ver的配置值。 */
        unsigned int sub_ver_st              : 4;       /* [15:12] */
        /* main_ver状态信息，默认值为宏定义(一般为非0)，配置main_ver之后。其值为main_ver的配置值。 */
        unsigned int main_ver_st             : 12;      /* [27:16] */
        unsigned int reserved1               : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_version1_u;

/* define the union ddrc_magic_word_u */
typedef union {
    struct {
        /* magic word，为了保护dmc版本寄存器而设置的寄存器，
        只有当此寄存器位特定值的时候，才允许向版本寄存器写入其它的值 */
        unsigned int magic_word              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_magic_word_u;

/* define the union ddrc_cfg_res0_u */
typedef union {
    struct {
        /* dmc保留寄存器0。 */
        unsigned int cfg_res0                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res0_u;

/* define the union ddrc_cfg_res1_u */
typedef union {
    struct {
        /* dmc保留寄存器1。 */
        unsigned int cfg_res1                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res1_u;

/* define the union ddrc_cfg_res2_u */
typedef union {
    struct {
        /* dmc保留寄存器2。 */
        unsigned int cfg_res2                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res2_u;

/* define the union ddrc_cfg_res3_u */
typedef union {
    struct {
        /* dmc保留寄存器3。 */
        unsigned int cfg_res3                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res3_u;

/* define the union ddrc_cfg_res4_u */
typedef union {
    struct {
        /* dmc保留寄存器4。 */
        unsigned int cfg_res4                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res4_u;

/* define the union ddrc_cfg_res5_u */
typedef union {
    struct {
        /* dmc保留寄存器5。 */
        unsigned int cfg_res5                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res5_u;

/* define the union ddrc_cfg_res6_u */
typedef union {
    struct {
        /* dmc保留寄存器6。 */
        unsigned int cfg_res6                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res6_u;

/* define the union ddrc_cfg_res7_u */
typedef union {
    struct {
        /* dmc保留寄存器7。 */
        unsigned int cfg_res7                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_res7_u;

/* define the union ddrc_his_tbl_open_u */
typedef union {
    struct {
        /* 32bit对应32个bank table：
        0：table不处于open状态；
        1：table处于open状态 */
        unsigned int tbl_open                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_tbl_open_u;

/* define the union ddrc_his_tbl_rbb_u */
typedef union {
    struct {
        /*
         * 第tbl组的bank table的rbb信息，总共分8个32bit的寄存器，
         每一个寄存器分为4组，每一组按照{rank,bank,bg}地址进行排列，组成8bit。
         注意：bank table总共有32个，每个table的dfx信息为8bit，因此需要8个寄存器。
         * 注意：此寄存器无复位端
         */
        unsigned int tbl_rbb                 : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_tbl_rbb_u;

/* define the union ddrc_his_lecc_state_u */
typedef union {
    struct {
        /*
         * 低x16器件link ecc单bit错误统计个数
         * 注意1：此寄存器不带复位端，上电时需要使用lecc_obit_cnt_clr配置为1来清零处理；
         * 注意2：如果只有一个x16器件，则此位段表示此x16器件的单bit错误个数；如果有2个x16器件，
         * 则此位段代表低x16器件的单bit错误个数
         */
        unsigned int lecc_obit_cnt           : 16;      /* [15:0] */
        /*
         * link ecc错误注入结束信号:
         * 2'b1:写方向错误注入结束；
         * 2'b10:读方向错误注入结束；
         * 注意：此2bit，无论哪一bit为1，就表示上面描述的含义成立，即此2bit可以同时为1
         */
        unsigned int err_inj_done            : 2;       /* [17:16] */
        /*
         * link ecc校验读返回数据，第一次出错时的校验结果
         * 注意：此寄存器不带复位端，上电时需要使用err_inf_clr配置为1来清零处理
         */
        unsigned int lecc_res                : 9;       /* [26:18] */
        /*
         * link ecc读返回数据第一次出错bytelane信息
         * 1'b1:错误在高bytelane上；
         * 1'b0:错误在低bytelane或者未发生错误
         * 注意：此寄存器不带复位端，上电时需要使用err_inf_clr配置为1来清零处理
         */
        unsigned int bytelane                : 1;       /* [27] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_his_lecc_state_u;

/* define the union ddrc_his_lecc_err_haddr_u */
typedef union {
    struct {
        /*
         * link ecc读返回数据第一次出错地址的高7bit。
         * 注意：此寄存器不带复位端，上电时需要使用err_inf_clr配置为1来清零处理。另外，此地址不记录sfc相关的出错地址
         */
        unsigned int lecc_err_haddr          : 7;       /* [6:0] */
        /*
         * 高x16器件是否出错信息。
         * 1'b1：如果高x16器件和低x16器件同时出错，那么只输出高x16器件的出错信息；
         * 如果只有高x16器件出错，也输出高x16器件的出错信息。
         * 1'b0：低x16器件出错或者高低x16器件都不出错。
         * 注意：如果只有一个x16器件，此位段永远为0。
         */
        unsigned int lecc_hx16_err_vld       : 1;       /* [7] */
        unsigned int reserved                : 8;       /* [15:8] */
        /*
         * 高x16器件单bit错误统计个数。
         * 注意1：此寄存器不带复位端，上电时需要使用lecc_obit_cnt_clr配置为1来清零处理；
         * 注意2：如果只有一个x16器件，此位段永远为0；如果有2个x16器件，则此位段表示高x16器件的单bit错误个数。
         */
        unsigned int lecc_obit_hcnt          : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_lecc_err_haddr_u;

/* define the union ddrc_his_lecc_err_addr_u */
typedef union {
    struct {
        /*
         * link ecc读返回数据第一次出错地址的低32bit。
         * 注意：此寄存器不带复位端，上电时需要使用err_inf_clr配置为1来清零处理。另外，此地址不记录sfc相关的出错地址
         */
        unsigned int lecc_err_addr           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_lecc_err_addr_u;

/* define the union ddrc_his_slt_hdvalid_u */
typedef union {
    struct {
        /* slot中写数据是否收全高32bit */
        unsigned int h_slt_dvalid            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_slt_hdvalid_u;

/* define the union ddrc_his_slt_ldvalid_u */
typedef union {
    struct {
        /* slot中写数据是否收全低32bit */
        unsigned int l_slt_dvalid            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_slt_ldvalid_u;

/* define the union ddrc_his_cmd_hevalid_u */
typedef union {
    struct {
        /* slot中加解扰命令是否有效高32bit */
        unsigned int h_cmd_evalid            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_cmd_hevalid_u;

/* define the union ddrc_his_cmd_levalid_u */
typedef union {
    struct {
        /* slot中加解扰命令是否有效低32bit */
        unsigned int l_cmd_evalid            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_cmd_levalid_u;

/* define the union ddrc_perf_event_cnt_l_u */
typedef union {
    struct {
        /*
         * 性能事件计数器低位部分；
         * 注：写此机制可以对事件计数器进行赋初值。
         */
        unsigned int event_cnt_l             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_perf_event_cnt_l_u;

/* define the union ddrc_perf_event_cnt_h_u */
typedef union {
    struct {
        /*
         * 性能事件计数器高位部分
         * 注：写此机制可以对事件计数器进行赋初值。
         */
        unsigned int event_cnt_h             : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_perf_event_cnt_h_u;

/* define the union ddrc_perf_event_enable_u */
typedef union {
    struct {
        /* 各性能事件计数器的独立开关 */
        unsigned int per_event_enable        : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_perf_event_enable_u;

/* define the union ddrc_perf_event_type_u */
typedef union {
    struct {
        /*
         * 性能事件编码号
         * 注：详见pmu事件标签页描述
         */
        unsigned int event_type              : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_perf_event_type_u;

/* define the union ddrc_perf_all_event_enable_u */
typedef union {
    struct {
        /* 全部性能实际计数器的总开关 */
        unsigned int all_event_enable        : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_perf_all_event_enable_u;

/* define the union ddrc_his_rvld_nhit_u */
typedef union {
    struct {
        /*
         * 解扰时，指示读返回数据未hit信息：
         * 1'b1：读返回数据到了，但是enc hit信息未到解密模块；
         * 1'b0：读返回数据到了，enc hit信息已经到解密模块；
         */
        unsigned int rdata_no_hit            : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_his_rvld_nhit_u;

/* define the union ddrc_his_par_err_rdata_u */
typedef union {
    struct {
        /*
         * read parity的出错数据；（仅pl配置为0的时候该寄存器有效）
         * 注：0~255   :读数据
         *     256~287 :ecc数据
         *     288~319 :读dbi数据
         */
        unsigned int par_rd_err_data         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_par_err_rdata_u;

/* define the union ddrc_his_par_err_par_u */
typedef union {
    struct {
        /*
         * read parity的读par；
         * 注：0~7   :读数据par，lisbon是[1:0]
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作。
         */
        unsigned int par_rd_err_par          : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_par_err_par_u;

/* define the union ddrc_ctrl_par_errinj_u */
typedef union {
    struct {
        /*
         * par错误注入使能：
         * 0：正常功能模式；
         * 1：注错使能
         * 等待期望的注错次数达到后自动置零。
         */
        unsigned int rdq_par_err_inj         : 8;       /* [7:0] */
        /*
         * par错误注入模式，每个bit对应一个dword数据，注意此处的dword是指dfi接口数据格式，非hbm器件输入口的dword：
         * 0：正常功能模式；
         * 1：注错使能
         * 等待期望的注错次数达到后自动置零。
         */
        unsigned int wdq_par_err_inj         : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_ctrl_par_errinj_u;

/* define the union ddrc_his_derr_cnt_u */
typedef union {
    struct {
        /*
         * 写dq parity校验错误次数统计。
         * 注：不带复位端，通过配置par_wr_clr来清cnt。
         */
        unsigned int wdq_par_err_cnt         : 16;      /* [15:0] */
        /*
         * 读dq parity校验错误次数统计。
         * 注：不带复位端，通过配置par_rd_err_clr来清除count
         */
        unsigned int rdq_par_err_cnt         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_derr_cnt_u;

/* define the union ddrc_lc_debug_info_u */
typedef union {
    struct {
        /*
         * rw_timing模块的状态定位寄存器。
         * 从低位到高位依次是：
         * 计数器出现用满场景时，下个加载计数器当前水线到达情况。
         * 计数器出现用满场景时，下个加载计数器前一轮加载的otf类型。
         * 计数器出现用满场景时，下个加载计数器前一轮加载的读写类型。
         * 计数器出现用满场景时，下下个加载计数器当前水线到达情况。
         * 计数器出现用满场景时，下下个加载计数器前一轮加载的otf类型。
         * 计数器出现用满场景时，下下个加载计数器前一轮加载的读写类型。
         * 下一个加载计数器闲忙状态。
         * 下下个加载计数器闲忙状态。
         * 计数器发生过被用满的场景。
         */
        unsigned int rw_timing_debug         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_lc_debug_info_u;

/* define the union ddrc_sram_err_addr3_u */
typedef union {
    struct {
        /*
         * dstrowram_err_addr为rpram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int dstrowram_err_addr      : 9;       /* [8:0] */
        unsigned int reserved0               : 7;       /* [15:9] */
        /*
         * dstcntram_err_addr为rpram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int dstcntram_err_addr      : 9;       /* [24:16] */
        unsigned int reserved1               : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_sram_err_addr3_u;

/* define the union ddrc_sram_err_addr4_u */
typedef union {
    struct {
        /*
         * fgrowram_err_addr为rpram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int fgrowram_err_addr       : 9;       /* [8:0] */
        unsigned int reserved0               : 7;       /* [15:9] */
        /*
         * fgcntram_err_addr为rpram出现单bit或者多bit错误时的sram地址
         * 注意：此寄存器无复位端，上电复位需要配置sram_err_addr_clr为1清零操作。
         */
        unsigned int fgcntram_err_addr       : 9;       /* [24:16] */
        unsigned int reserved1               : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_sram_err_addr4_u;

/* define the union ddrc_cfg_snapshot_u */
typedef union {
    struct {
        /*
         * 统计快照使能。
         * 0x0：不使能。
         * 0x1：使能。
         */
        unsigned int stat_snap_en            : 1;       /* [0] */
        /*
         * 统计快照功能选择信号。
         * 0x0：正常统计模式。
         * 0x1：快照统计模式。
         */
        unsigned int stat_snap_sel           : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_snapshot_u;

#endif /* __DMC_REG_OPE2_C_UNION_DEFINE5_H__ */