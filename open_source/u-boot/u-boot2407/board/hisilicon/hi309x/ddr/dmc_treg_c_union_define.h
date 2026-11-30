// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DMC_TREG_C_UNION_DEFINE_H__
#define __DMC_TREG_C_UNION_DEFINE_H__

#include "dmc_treg_c_union_define2.h"

/*
 * define register union
 */
/* define the union ddrc_cfg_topmode_u */
typedef union {
    struct {
        /*
         * 系统来的读命令提前发送act功能开关。
         * 0：不使能；
         * 1：使能。
         */
        unsigned int rcmd_pact_en            : 1;       /* [0] */
        unsigned int reserved                : 3;       /* [3:1] */
        /*
         * 存储数据总线位宽。
         * 00： 8bit；
         * 01： 16bit；
         * 10： 32bit；
         * 11： 64bit。
         */
        unsigned int mem_width               : 2;       /* [5:4] */
        /*
         * ddr4 tdm 双通道解决方案使能开关。
         * 注意，在dmc clk_ratio 1:1时才需要开。
         */
        unsigned int tdm_dual_ch             : 1;       /* [6] */
        /*
         * 控制器的频率比模式。
         * 00：1:1模式；
         * 01：1:2模式；
         * 10：1:4模式；
         * 11：reserved.
         */
        unsigned int clk_ratio               : 2;       /* [8:7] */
        /*
         * seer功能使能开关。
         * seer打开时，在读命令执行后开始在读数据通道返回seer，用于指示后续读数据返回的顺序。
         * 在seer关闭情况下，所有读数据都不返回seer，读数据type固定为0。
         * 【注意：当启用exmbist模块时，必须要关闭seer功能，即seer_en=0】
         */
        unsigned int seer_en                 : 1;       /* [9] */
        /*
         * 通道间读数据交织模式：
         * 0：最小以两拍为粒度交织；
         * 1：最小以一拍为粒度交织；
         * 注意，对接hha时并且使能数据压缩时，只能选0。
         */
        unsigned int rdata_ch_intlv_mode     : 1;       /* [10] */
        /*
         * pop功能使能开关。
         * pop 打开而且打开response时，在执行hha发出的带有pop标记的命令后会将
         * 写命令的id返回通过response id返回hha。
         * 0：response 返回对所有需要返回response的命令；
         * 1：response 仅返回所有带pop功能命令的response。
         */
        unsigned int pop_en                  : 1;       /* [11] */
        /* 单通道模式使能开关，配1表示单通道。 */
        unsigned int sin_ch                  : 1;       /* [12] */
        /*
         * [有gbuf的时候必须使能]
         * 命令拆分使能。使能该模式后。会按照cmd_sp_len的长力度对数据进行拆分。
         * 0：不使能；
         * 1：使能。
         */
        unsigned int cmd_sp_en               : 1;       /* [13] */
        /*
         * response功能使能开关。
         * response功能打开后，dmc执行过的命令会按照配置和命令的属性通过response通
         * 道将id和其他命令信息返回到hha。
         * 0：所有命令均不返回response；
         * 1：按照pop_en配置选择相应的需要response的命令进行返回。
         */
        unsigned int resp_en                 : 1;       /* [14] */
        /*
         * bk功能使能开关。
         * 1：给np返回bank_inc/dec指示信号
         * 0：不返回bank_inc/dec指示信号
         */
        unsigned int bk_en                   : 1;       /* [15] */
        /* 顶层的pre-active规格使能开关，当开关关闭时不产生pact_cmd_valid,opcode=6的命令将被丢弃。 */
        unsigned int preact_en               : 1;       /* [16] */
        /*
         * dispatch拆分写命令的粒度
         * 00：将dmc全部命令拆分为dmc_len=0的命令，1拍dmc数据长度。
         * 01：将dmc全部命令拆分为dmc_len=1的命令，2拍dmc数据长度。
         * 11：将dmc全部命令拆分为dmc_len=3的命令，4拍dmc数据长度。
         * 其他：保留。
         */
        unsigned int cmd_sp_len              : 3;       /* [19:17] */
        /*
         * dispatch拆分写命令的col步长配置（配置必须与cmd_sp_len匹配，例如ddr4下，
         cmd_sp_len配置为1，dmc宽度256，ddr宽度64，则需要按照8递增）
         * 00：col按4递增
         * 01：col按8递增
         * 10：col按16递增
         * 11：col按32递增
         */
        unsigned int cmd_sp_col_step         : 2;       /* [21:20] */
        /*
         * 但cha最大rank个数配置为8时，配置cha是否只使用4个rank。
         * 0--都8rank都使用；
         * 1--只使用4rank。
         * 注：对于当cha配置成8rank,chb配置成4rank时，如果chb需要工作在4rank时，
         * 需要配置为一，保证两个通道都工作在4rank。
         */
        unsigned int use4rnk_8rnk            : 1;       /* [22] */
        /*
         * 1:当ecc bypass时，当上游标志数据poison或者内部sram错误导致数据不可纠正，回error response
         * 0:当ecc bypass时,当上游标志数据poison或者内部sram错误导致数据不可纠正，不回error response
         * 注：仅在rasc ecc10算法功能打开时有效
         */
        unsigned int ecc_bypass_err_rsp_en   : 1;       /* [23] */
        /*
         * 当使能sin_ch的时候，这个配置代表启用了哪个子通道
         * 1：使用cha，默认
         * 0：使用chb
         */
        unsigned int sin_ch_a                : 1;       /* [24] */
        /*
         * rdata_resp_en: rdata  error response使能信号,当rdata是假数据或者读数据校验失败，
         rdata response 反馈错误信息
         * 1：使能rdata error response
         * 0：不使能rdata error response
         */
        unsigned int rdata_resp_en           : 1;       /* [25] */
        /*
         * 顶层的cim规格使能开关，当开关关闭时，opcode不为0的命令将被丢弃。
         * 1：使能
         * 0：关闭
         */
        unsigned int cim_en                  : 1;       /* [26] */
        /*
         * 顶层的系统response规格使能开关，
         * 1：返回系统写命令的response为最后一个ddr burst的response
         * 0：返回系统写命令的response为第一个ddr burst的response
         * 注意：在qice是一定是配置成1
         */
        unsigned int wr_resp_type            : 1;       /* [27] */
        /*
         * 顶层的系统response规格使能开关，
         * 1：返回系统读命令的最后一个response为ddr burst的response
         * 0：返回系统读命令的第一个response为ddr burst的response
         */
        unsigned int rd_resp_type            : 1;       /* [28] */
        /*
         * 用于tdm sdr模式mddrc_top顶层选择子通道的信号
         * 1：cha_ddr4_ch_grant为1的时候选择通道1进行输出，反过来选择通道0
         * 0：cha_ddr4_ch_grant为0的时候选择通道1进行输出，反过来选择通道0
         * ddrc_cfg_phy_dly.ac_pipe_num配置值为奇数则该寄存器需要配置为1，反之配置为0
         * 注意：非ddr4 sdr tdm模式下配置无效
         */
        unsigned int dfi_tdm_grant_sel       : 1;       /* [29] */
        /*
         * mddrc_top层需不需要对输入的cha_dmc_wdata_mask取反
         * 1:取反  qic/qice总线
         * 0：不取反 mata和hihbm总线
         */
        unsigned int wmsk_inv                : 1;       /* [30] */
        /*
         * mddrc_top层需不需要对输入的cha_dmc_cmd_qos取反
         * （该寄存器暂时不使用）
         */
        unsigned int qos_inv                 : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_topmode_u;

/* define the union ddrc_cfg_rnkvol_u */
typedef union {
    struct {
        /*
         * 单片sdram bank group数。
         * 0：1个bank group；
         * 1：2个bank group；
         * 2：4个bank group；
         * 3：8个bank group。
         */
        unsigned int t_mem_bankgroup         : 2;       /* [1:0] */
        /*
         * 单片sdram bank数。
         2'b0:8 bank；
         2'b1:16 bank；
         * 2'b2:32 bank；
         * 注意：这里是指所有bank group的bank的个数总和。
         */
        unsigned int mem_banknum             : 2;       /* [3:2] */
        unsigned int reserved                : 28;      /* [31:4] */
    } bits;

    unsigned int val;
} ddrc_top_cfg_rnkvol_u;

/* define the union ddrc_cfg_mddrc_vol_u */
typedef union {
    struct {
        /*
         * 配置为dha/hha可见的单通道ddr容量，提供给dha/hha使用。
         * dha使用时，配置单位为1mbyte，【12:0】bit有效。
         * hha使用时，配置单位为1gbyte，【9:0】bit有效。
         * 备注：两个dmc使用时，为两个dmc的总容量。
         */
        unsigned int ch_ddr_vol              : 13;      /* [12:0] */
        unsigned int reserved                : 19;      /* [31:13] */
    } bits;

    unsigned int val;
} ddrc_cfg_mddrc_vol_u;

/* define the union ddrc_ctrl_mtest_u */
typedef union {
    struct {
        /*
         * 控制器配置命令执行请求。
         * 1：请求执行命令；
         * 0：不执行命令。
         * 注意：如果选用exmbist模块，则该bit表示dmc的反压开始，exmbist是否真正运行取决于最后一条指令什么时候配置。
         * 当exmbist执行完后，该bit不会自动清零，需要软件将其配置为0来撤销反压。
         */
        unsigned int mtest_start             : 1;       /* [0] */
        /* 双通道模式，使用两个dmc模块。 */
        unsigned int dual_ch                 : 1;       /* [1] */
        /*
         * exmbist测试广播模式控制：
         * 00：非广播模式
         * 01：广播模式，只对cha进行数据校验。
         * 10：广播模式，只对chb进行数据校验。
         * 11：非法配置。
         * 注意：广播模式下必须吧dual_ch配成0.
         */
        unsigned int broadcast_mode          : 2;       /* [3:2] */
        /*
         * exmbist测试模式，默认为测试模式，测试完成之后可配置为0。
         * 在测试模式下根据online决定是否反压主通路命令。
         */
        unsigned int mbist_mode              : 1;       /* [4] */
        /*
         * 指示exmbist发送一个命令到下一个命令的col地址增加的bit位。
         * 00：bit3，一个命令对应1个bl8。
         * 01：bit4，一个命令对应2个bl8。
         * 10：bit5，一个命令对应4个bl8。
         * 11：bit6，一个命令对应8个bl8。
         */
        unsigned int col_shift               : 2;       /* [6:5] */
        /*
         * 对接的memory位宽。(仅供lpddrx使用)
         * 0：memory位宽为16。
         * 1：memory的位宽为32。
         * 注意：exmbist测试的时候，dq位宽为32的不使用。
         */
        unsigned int cfg_dram_width          : 1;       /* [7] */
        /*
         * exmbist模块的门控使能：
         0：门控使能关闭；
         * 1：门控使能打开。
         注意：exmbist模块的门控使能条件由mbist_clk_on控制，由于ip内部逻辑问题，上电时需配1，可初始化时关闭
         */
        unsigned int mbist_clk_on            : 1;       /* [8] */
        /* 三步法bank地址转移到colume地址时，需要额外减去的右移bit位，此配置和cfg_bank_bits配合使用 */
        unsigned int three_step_sht          : 3;       /* [11:9] */
        /*
         * exmbist通道号选择：
         * 2'b00:无效配置；
         * 2'b01:只测试通道0；
         * 2'b10:只测试通道1；
         * 2'b11:无效配置。
         * 注意：此项配置只能在pcls热复位回复功能时打开，非exmbist测试功能。
         */
        unsigned int exmb_ch_sel             : 2;       /* [13:12] */
        /*
         * exmbist和cpu可以同时测试：
         * 1：exmbist测试一个rank，cpu测试另外一个rank
         * 0：不支持同时访问
         */
        unsigned int exmbist_online_en       : 1;       /* [14] */
        /*
         * exmbist水线统计使能：
         * 1'b1：exmbist的命令下发到queue，当queue中实时的命令个数到达rw_ostd_line时，反压exmbist命令通路；
         * 1'b0：exmbist水线统计不使能。
         */
        unsigned int rw_ostd_en              : 1;       /* [15] */
        /* exmbist命令水线 */
        unsigned int rw_ostd_line            : 7;       /* [22:16] */
        /* exmbist通道间同步启动功能开关。1：各通道间同步启动exmbist。0：各通道根据命令配置，各自启动exmbist测试。 */
        unsigned int exmbist_ch_sync         : 1;       /* [23] */
        /*
         * 读数据的rdata_valid是否需交差观看exmbist或者主通路的ready（dts2022061103918引入）
         * 0：不需要交差确认，即根据读数据的id把valid给到相应的exmbist或者上游，单独开启bist测试的时候配置
         * 1：需要交差确认 即给exmbist的valid要看主通路的ready有效
         *                给主通路的valid要看bist的ready有效（dts2022060800615引入）
         */
        unsigned int exmbist_rdvalid_cross_chk : 1;       /* [24] */
        unsigned int reserved                : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_ctrl_mtest_u;

/* define the union ddrc_cfg_exmbist_cmd_u */
typedef union {
    struct {
        /* exmbist模块的命令配置寄存器。具体格式请见embist模块的寄存器说明。 */
        unsigned int exmbist_cmd             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_exmbist_cmd_u;

/* define the union ddrc_cfg_exmbist_dat_u */
typedef union {
    struct {
        /* exmbist模块的数据配置寄存器。具体格式请见embist模块的寄存器说明。 */
        unsigned int exmbist_din             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_exmbist_dat_u;

/* define the union ddrc_cfg_mbist_u */
typedef union {
    struct {
        /*
         * exmbist扫瞄的物理rank选择。
         * 0：物理rank0；
         * 1：物理rank1；
         * ...
         * 7：物理rank7。
         */
        unsigned int mbist_rank              : 3;       /* [2:0] */
        unsigned int reserved0               : 5;       /* [7:3] */
        /*
         * exmbist扫描的逻辑rank选择。注意，对于非ddr4 3ds类型，该寄存器值必须设置为0。
         * 另外，对于ddr4 3ds器件支持2h/4h/8h几种堆叠，需要根据具体物理rank对应的3ds器件堆叠进行设置。
         * 0：逻辑rank0；
         * 1：逻辑rank1；
         * ...
         * 15：逻辑rank15。
         */
        unsigned int mbist_lr                : 4;       /* [11:8] */
        unsigned int reserved1               : 2;       /* [13:12] */
        /*
         * 通道0的dmc_top clk1x时钟常开配置(关闭后dmc0时钟静态常闭)：
         * 1：时钟常开；
         * 0：时钟关闭。
         */
        unsigned int ch0_dmc_clk_on          : 1;       /* [14] */
        /*
         * 通道1的dmc_top clk1x时钟常开配置(关闭后dmc1时钟静态常闭)：
         * 1：时钟常开；
         * 0：时钟关闭。
         */
        unsigned int ch1_dmc_clk_on          : 1;       /* [15] */
        /*
         * exmbist rank切换设置。
         * 3'h0:不进行rank切换；
         * 3'h1:cs0和ba3互换；
         * 3'h2:cs2和ba1互换；
         * 3'h3:cs2和ba3互换；
         * 3'h4:cs2/cs0和ba2/ba1互换；
         * 3'h5:cs0和col5互换；
         * 3'h6:cs2和col5互换；
         * 3'h7:cs2/cs0和col6/col5互换；
         * 注意：
         * (1)对于x16器件，由于最多8个bank，不支持和ba3地址的互换模式。
         * (2)如果需要使用rank切换模式，需要保证两个rank group具有相同dram容量配置。
         * （3）只有4个rank的情况下，只能配0、1、5三种。
         */
        unsigned int mbist_rank_swp          : 3;       /* [18:16] */
        unsigned int reserved2               : 13;      /* [31:19] */
    } bits;

    unsigned int val;
} ddrc_cfg_mbist_u;

/* define the union ddrc_cfg_exmbist_clk_mode_u */
typedef union {
    struct {
        /*
         * 1'b0：exmbist clk1x时钟和clk2x时钟同频；
         * 1'b1：exmbist clk1x时钟为clk2x时钟频率的一半。
         * 注意：exmbist clk2x时钟和dmc clk1x时钟同频。
         */
        unsigned int two_clk_mode            : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_cfg_exmbist_clk_mode_u;

/* define the union ddrc_his_exmbist_dout_u */
typedef union {
    struct {
        /* exmbist的测试结果输出。 */
        unsigned int exmbist_dout            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_his_exmbist_dout_u;

/* define the union ddrc_his_exmbist_status_u */
typedef union {
    struct {
        /*
         * 表示exmbist的工作状态。
         * 1 : current execution finished,
         * 0 : current execution in progress。
         */
        unsigned int bist_done               : 1;       /* [0] */
        /*
         * bist操作是否正确。
         * 1 : test passes, no errors found,
         * 0 : found errors。
         */
        unsigned int bist_pass               : 1;       /* [1] */
        /* 当exmbist内部读返回数据出错个数达到了cfg_stop_on_err_cnt(exmbist命令)时，此信号拉高，
         * 并且exmbist不再向dmc下发测试读写命令。 */
        unsigned int stop_on_err_hit         : 1;       /* [2] */
        unsigned int reserved0               : 1;       /* [3] */
        /*
         * parity状态指示。
         * 1 : parity error detected on the internal fifos,
         * 0 : no parity error
         * note: for fifos that are implemented using flops, as in the cases of sd5883/5890/5815,
         *       no parity check logic is instantiated and this bit is tied to 0。
         */
        unsigned int parity_error            : 1;       /* [4] */
        /*
         * watchdog状态指示。
         * 1 : watchdog error fired,
         * 0 : not fired。
         */
        unsigned int watchdog_error          : 1;       /* [5] */
        /*
         * diag_fifo的状态指示。
         * 1 ： have reached the last element in the diag fifo,
         * 0 ： not yet。
         */
        unsigned int diag_fifo_last          : 1;       /* [6] */
        /*
         * bist测试模式指示。
         * 1'b0：非bist模式；
         * 1'b1：bist模式。
         */
        unsigned int bist_mode               : 1;       /* [7] */
        /* instruction # that catches the current fault (saved in the diag fifo)。 */
        unsigned int diag_ip                 : 3;       /* [10:8] */
        unsigned int reserved1               : 1;       /* [11] */
        /* tie to 4’b0101, used for sanity check。 */
        unsigned int fingerprint             : 4;       /* [15:12] */
        /* # of iterations that have been executed, meaningful when cfg_loop_en=1。 */
        unsigned int iter_cnt                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_his_exmbist_status_u;

/* define the union ddrc_exmbist_dfx_u */
typedef union {
    struct {
        /*
         * bist_wrap中grant_fifo的空状态。                           0：grt fifo为非空。
         * 1：grt fifo为空。
         */
        unsigned int grt_fifo_empty          : 1;       /* [0] */
        /*
         * bist_wrap中grant_fifo的满状态。                         0：grt fifo为非满。
         * 1：grt fifo为满。
         */
        unsigned int grt_fifo_full           : 1;       /* [1] */
        /*
         * mddrc_exmbist中cid_fifo的空状态。                             0：cid fifo为非空。
         * 1：cid fifo为空。
         */
        unsigned int cid_fifo_empty          : 1;       /* [2] */
        /*
         * mddrc_exmbist中cid_fifo的满状态。                             0：cid fifo为非满。
         * 1：cid fifo为满。
         */
        unsigned int cid_fifo_full           : 1;       /* [3] */
        /*
         * mddrc_exmbist中wid_fifo的空状态。                     0：wid fifo为非空。
         * 1：wid fifo为空。
         */
        unsigned int wid_fifo_empty          : 1;       /* [4] */
        /*
         * mddrc_exmbist中wid_fifo的满状态。                            0：wid fifo为非满。
         * 1：wid fifo为满。
         */
        unsigned int wid_fifo_full           : 1;       /* [5] */
        /*
         * exmbist_wrap中cmd fifo空状态。
         * 0：cmd fifo为非空。
         * 1：cmd fifo为空。
         */
        unsigned int cmd_fifo_empty          : 1;       /* [6] */
        /*
         * exmbist_wrap中cmd fifo满状态。
         * 0：cmd fifo为非满。
         * 1：cmd fifo为满。
         */
        unsigned int cmd_fifo_full           : 1;       /* [7] */
        /*
         * exmbist_wrap中wdata fifo空状态。
         * 0：wdata fifo为非空。
         * 1：wdata fifo为空。
         */
        unsigned int wdata_fifo_empty        : 1;       /* [8] */
        /*
         * exmbist_wrap中wdata fifo满状态。
         * 0：wdata fifo为非满。
         * 1：wdata fifo为满。
         */
        unsigned int wdata_fifo_full         : 1;       /* [9] */
        /*
         * exmbist_inf中cmd_fifo空状态。
         * 0：cmd fifo为非空。
         * 1：cmd fifo为空。
         */
        unsigned int cmd_fifo_inf_empty      : 1;       /* [10] */
        /*
         * exmbist_inf中cmd fifo满状态。
         * 0：cmd fifo为非满。
         * 1：cmd fifo为满。
         */
        unsigned int cmd_fifo_inf_full       : 1;       /* [11] */
        /*
         * exmbist_inf中comp_fifo空状态。
         * 0：cmd fifo为非空。
         * 1：cmd fifo为空。
         */
        unsigned int comp_fifo_empty         : 1;       /* [12] */
        /*
         * exmbist_inf中comp fifo满状态。
         * 0：cmd fifo为非满。
         * 1：cmd fifo为满。
         */
        unsigned int comp_fifo_full          : 1;       /* [13] */
        /*
         * exmbist_inf中diag_fifo空状态。
         * 0：cmd fifo为非空。
         * 1：cmd fifo为空。
         */
        unsigned int ex_diag_fifo_empty      : 1;       /* [14] */
        /*
         * exmbist_inf中diag fifo满状态。
         * 0：cmd fifo为非满。
         * 1：cmd fifo为满。
         */
        unsigned int ex_diag_fifo_full       : 1;       /* [15] */
        /* 当前还未返回resp的命令个数。 */
        unsigned int cmd_ostd_cnt            : 7;       /* [22:16] */
        unsigned int reserved                : 9;       /* [31:23] */
    } bits;

    unsigned int val;
} ddrc_exmbist_dfx_u;

/* define the union ddrc_cfg_exmbist_payload_u */
typedef union {
    struct {
        /* 读写mid配置。 */
        unsigned int rw_mid                  : 8;       /* [7:0] */
        /*
         * 写操作的qos值。
         * 0x0～0x7：qos对应为0~7，0为最高，7为最低。
         */
        unsigned int wr_qos                  : 3;       /* [10:8] */
        /*
         * 读操作的qos值。
         * 0x0～0x7：qos对应为0~7，0为最高，7为最低。
         */
        unsigned int rd_qos                  : 3;       /* [13:11] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} ddrc_cfg_exmbist_payload_u;

/* define the union ddrc_test_ram_tmod_u */
typedef union {
    struct {
        /*
         * 配置sram接口dft控制管脚，只写寄存器，寄存器值通过tpram_tmod_st读出.
         * 注：实际使用的有效位宽为define的tpram_tmod_width，如果不足16bit的补零。
         */
        unsigned int tpram_tmod              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_test_ram_tmod_u;

/* define the union ddrc_test_ram_tmod_st_u */
typedef union {
    struct {
        /* tpram_tmod状态信息，默认值(复位值）为宏定义（一般非零），配置ram_tmod后，其值为ram_tmod的配置值。 */
        unsigned int tpram_tmod_st           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_test_ram_tmod_st_u;

/* define the union ddrc_test_ram_tmod1_u */
typedef union {
    struct {
        /*
         * 配置单口sram接口dft控制管脚，只写寄存器，寄存器值通过spram_tmod_st读出.
         * 注：实际使用的有效位宽为define的spram_tmod_width，如果不足16bit的补零。
         */
        unsigned int spram_tmod              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_test_ram_tmod1_u;

/* define the union ddrc_test_ram_tmod_st1_u */
typedef union {
    struct {
        /* spram_tmod状态信息，默认值(复位值）为宏定义（一般非零），配置spram_tmod后，其值为spram_tmod的配置值。 */
        unsigned int spram_tmod_st           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_test_ram_tmod_st1_u;

/* define the union ddrc_exmbist_rint_u */
typedef union {
    struct {
        /*
         * exmbist原始中断寄存器:看门狗出错
         * 注意：此寄存器无复位端
         */
        unsigned int exmbist_ueu_rint        : 1;       /* [0] */
        /*
         * exmbist原始中断寄存器：读返回数据对比出错
         * 注意：此寄存器无复位端
         */
        unsigned int exmbist_ueo_rint        : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_exmbist_rint_u;

/* define the union ddrc_exmbist_mask_u */
typedef union {
    struct {
        /* exmbist中断mask寄存器：看门狗出错中断mask */
        unsigned int exmbist_ueu_rint_mask   : 1;       /* [0] */
        /* exmbist中断mask寄存器:读返回数据对比出错中断mask */
        unsigned int exmbist_ueo_rint_mask   : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_exmbist_mask_u;

/* define the union ddrc_exmbist_intsts_u */
typedef union {
    struct {
        /*
         * exmbist中断状态寄存器
         * 当exmbist看门狗出错时，上报此中断
         */
        unsigned int exmbist_ueu_intsts      : 1;       /* [0] */
        /*
         * exmbist中断状态寄存器
         * 当exmbist读返回数据对比出错时，上报此中断
         */
        unsigned int exmbist_ueo_intsts      : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_exmbist_intsts_u;

/* define the union ddrc_exmbist_addr_u */
typedef union {
    struct {
        /* rbc地址步进模式 */
        unsigned int rbc_addr_mode           : 1;       /* [0] */
        /* col地址步进模式 */
        unsigned int col_step_mode           : 1;       /* [1] */
        /* col地址步进长度 */
        unsigned int col_step                : 11;      /* [12:2] */
        unsigned int reserved                : 19;      /* [31:13] */
    } bits;

    unsigned int val;
} ddrc_exmbist_addr_u;

/* define the union ddrc_cfg_matrix_u */
typedef union {
    struct {
        /* rc_matrix_o读指针。 */
        unsigned int matrix_rptr             : 7;       /* [6:0] */
        unsigned int reserved0               : 1;       /* [7] */
        /* rc_matrix是否为独热码配置模式。 */
        unsigned int matrix_ohot             : 1;       /* [8] */
        /*
         * 地址译码矩阵配置选择寄存器
         * 0：matrix0
         * 1：matrix1
         */
        unsigned int matrix_sel              : 1;       /* [9] */
        /* 通过mid选择matrix功能使能 */
        unsigned int matrix_mid_en           : 1;       /* [10] */
        /* 通过系统地址选择matrix功能使能 */
        unsigned int matrix_dimm_en          : 1;       /* [11] */
        unsigned int reserved1               : 4;       /* [15:12] */
        /*
         * matrix_mid_en=1时，作为mid mask寄存器
         * 1'b0：代表对应的bit位被mask掉
         * 1'b1：代表对应的bit位不被mask掉，需要正常比较。
         * matrix_dimm_en=1时，作为系统地址mask，对应系统地址[39:30],配置值与dimm0的容量有关，关系如下：
         * 8gb：0x3f0
         * 16gb：0x3e0
         * 32gb：0x3c0
         * 64gb：0x380
         * 128gb：0x300
         */
        unsigned int matrix_mask             : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_matrix_u;

/* define the union ddrc_cfg_matrix_mid_window_0_u */
typedef union {
    struct {
        /* 第一段窗口的起始mid */
        unsigned int matrix_mid_min_0        : 16;      /* [15:0] */
        /* 第一段窗口的终止mid */
        unsigned int matrix_mid_max_0        : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_matrix_mid_window_0_u;

/* define the union ddrc_cfg_matrix_bit_u */
typedef union {
    struct {
        /*
         * row,col,logic rank, channel，rank ,bank的矩阵配置
         * 当配置为非one-hot模式时，每两次写合并成一个64bit，对应矩阵的一行。
         * 当配置为one-hot模式时，每次写分为5个6bit的二进制码，6bit独热码转成64bit二进制码后，一共对应译码矩阵的5个行。
         * 每次写此寄存器后写指针自动加1，写指针默认值为0，crb_wptr_reset可对指针清0。
         */
        unsigned int matrix                  : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_matrix_bit_u;

/* define the union ddrc_cfg_matrix_mid_window_1_u */
typedef union {
    struct {
        /* 第二段窗口的起始mid */
        unsigned int matrix_mid_min_1        : 16;      /* [15:0] */
        /* 第二段窗口的终止mid */
        unsigned int matrix_mid_max_1        : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_matrix_mid_window_1_u;

/* define the union ddrc_cfg_matrix_bit_o_u */
typedef union {
    struct {
        /*
         * row,col,logic rank, channel，rank ,bank的矩阵配置读寄存器。
         * 译码矩阵全部为二进制读出，读一行需要读两个32bit。
         * 读指针默认值为0，读指针可配。
         */
        unsigned int matrix_o                : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_matrix_bit_o_u;

/* define the union ddrc_cfg_fifo_status_u */
typedef union {
    struct {
        /* disp模块的grt fifo是否为空 */
        unsigned int disp_grt_fifo_full      : 1;       /* [0] */
        /* disp模块的grt fifo是否出现过满 */
        unsigned int disp_grt_fifo_empty     : 1;       /* [1] */
        /* disp模块的cha seer fifo是否为空 */
        unsigned int disp_cha_seer_fifo_full : 1;       /* [2] */
        /* disp模块的chb seer fifo是否为空 */
        unsigned int disp_chb_seer_fifo_full : 1;       /* [3] */
        /* disp模块的cha seer fifo是否出现过满 */
        unsigned int disp_cha_seer_fifo_empty : 1;       /* [4] */
        /* disp模块的chb seer fifo是否出现过满 */
        unsigned int disp_chb_seer_fifo_empty : 1;       /* [5] */
        /* disp模块的resp fifo是否出现过满 */
        unsigned int disp_rsp_fifo_full      : 1;       /* [6] */
        /* disp模块的resp fifo是否为空 */
        unsigned int disp_rsp_fifo_empty     : 1;       /* [7] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_fifo_status_u;

/* define the union ddrc_cfg_treg_clk_on_u */
typedef union {
    struct {
        /* dmc_treg_ctrl模块的时钟常开配置：                    1：时钟常开；                                          0：时钟关闭。 */
        unsigned int treg_clk_on             : 1;       /* [0] */
        /*
         * dmc通道a中断模块时钟常开配置；
         * 1：时钟常开；
         * 0：时钟可动态关闭。
         */
        unsigned int int_clkon_cha           : 1;       /* [1] */
        /*
         * dmc通道b中断模块时钟常开配置；
         * 1：时钟常开；
         * 0：时钟可动态关闭。
         */
        unsigned int int_clkon_chb           : 1;       /* [2] */
        /* mddrc_disptch模块的时钟常开配置：1：时钟常开；0：时钟随功能需要动态开关。 */
        unsigned int disp_clk_on             : 1;       /* [3] */
        /*
         * 顶层统计模块的时钟常开配置：
         * 1：时钟常开；                                          0：时钟关闭。
         */
        unsigned int stat_clk_on             : 1;       /* [4] */
        /*
         * iecc模块的时钟常开配置：
         * 1：时钟常开；                                          0：时钟关闭。
         */
        unsigned int iecc_clk_on             : 1;       /* [5] */
        /*
         * 在没有例化gbuf时候cresp模块的门控，如果例化了gbuf由icfg_gbuf_clkon控制
         * 1：时钟常开
         * 0：使用内部自动门控
         */
        unsigned int cresp_clk_on            : 1;       /* [6] */
        /*
         * ptrc(patterncollector)功能使能。
         * 0：关闭ptrc时钟；
         * 1：常开ptrc时钟。
         * 说明：
         * 1.使能ptrc功能前，需将ptrc时钟常开；
         * 2.关闭此时钟前，需查询寄存器ptrc_stat0.ptrc_running以确保ptrc功能已停止。
         */
        unsigned int ptrc_clk_on             : 1;       /* [7] */
        /*
         * ro_mng模块的时钟常开配置：(rm-d专用)
         * 1：时钟常开；                                          0：时钟关闭。
         */
        unsigned int ro_mng_clk_on           : 1;       /* [8] */
        unsigned int reserved                : 23;      /* [31:9] */
    } bits;

    unsigned int val;
} ddrc_cfg_treg_clk_on_u;

/* define the union ddrc_dmc_bw_cfg_u */
typedef union {
    struct {
        /*
         * ddr bandwith utilization statistic window size.
         * 0：512dmc cycles；
         * 1：1k dmc cycles；
         * 2：2k dmc cycles；
         * 3：4k dmc cycles；
         * …
         * 10：512k dmc cycles；
         * 11~15：resverd.
         */
        unsigned int dmc_bw_win              : 4;       /* [3:0] */
        /*
         * 1:2 hdr模式下，if写数据若出burst长度为奇数个ddr周期。
         * 当使能bw_wphase_mrg功能后phase0或者phase1出现写数据，都需要纳入统计。
         * 0：按照phase0的写使能来统计利用率。
         * 1：按照phase0|phase1 的写使能来统计利用率。
         */
        unsigned int dmc_bw_wphase_mrg       : 1;       /* [4] */
        /*
         * 1:2 hdr模式下，if读数据若出burst长度为奇数个ddr周期。
         * 当使能bw_wphase_mrg功能后phase0或者phase1出现读数据，都需要纳入统计。
         * 0：按照phase0的读使能来统计利用率。
         * 1：按照phase0|phase1 的读使能来统计利用率。
         */
        unsigned int dmc_bw_rphase_mrg       : 1;       /* [5] */
        /*
         * bw统计模块开关。
         * 0：关闭bw统计模块；
         * 1：打开bw统计模块。
         */
        unsigned int dmc_bw_en               : 1;       /* [6] */
        /*
         * bw统计模块时钟门控使能。
         * 0：时钟门控使能由bw模块管理；
         * 1：时钟门控使能常开。
         */
        unsigned int dmc_bw_clk_on           : 1;       /* [7] */
        /* 保留。 */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_cfg_u;

/* define the union ddrc_dmc_bw_lvl0_mod0_u */
typedef union {
    struct {
        /*
         * 模式0下，第一档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，输出第一档位的利用率反馈。
         * 例如：默认值为0x2000，此时窗口为0x8000。当计数值小于等于0x2000这反馈档位0的利用率。
         *      即当利用率小于等于25%的时候，反馈档位0的利用率。
         */
        unsigned int dmc_bw_lvl0_mod0        : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_lvl0_mod0_u;

/* define the union ddrc_dmc_bw_lvl1_mod0_u */
typedef union {
    struct {
        /*
         * 模式0下，第二档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，
         * 且大于dmc_bw_lvl0_mod0配置值，输出第二档位的利用率反馈。
         * 配置值不可以小于dmc_bw_lvl0_mod0
         */
        unsigned int dmc_bw_lvl1_mod0        : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_lvl1_mod0_u;

/* define the union ddrc_dmc_bw_lvl2_mod0_u */
typedef union {
    struct {
        /*
         * 模式0下，第三档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，输出第三档位的利用率反馈。
         * 配置值不可以小于dmc_bw_lvl1_mod0
         */
        unsigned int dmc_bw_lvl2_mod0        : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_lvl2_mod0_u;

/* define the union ddrc_dmc_bw_lvl0_mod1_u */
typedef union {
    struct {
        /* 模式1下，第一档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，输出第一档位的利用率反馈。 */
        unsigned int dmc_bw_lvl0_mod1        : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_lvl0_mod1_u;

/* define the union ddrc_dmc_bw_lvl1_mod1_u */
typedef union {
    struct {
        /*
         * 模式1下，第二档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，输出第二档位的利用率反馈。
         * 配置值不可以小于dmc_bw_lvl0_mod1
         */
        unsigned int dmc_bw_lvl1_mod1        : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_lvl1_mod1_u;

/* define the union ddrc_dmc_bw_lvl2_mod1_u */
typedef union {
    struct {
        /*
         * 模式1下，第三档位的利用率对应的窗口计数最大值。读写总计数小于或等于该配置，输出第三档位的利用率反馈。
         * 配置值不可以小于dmc_bw_lvl1_mod1
         */
        unsigned int dmc_bw_lvl2_mod1        : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_lvl2_mod1_u;

/* define the union ddrc_dmc_bw_mod_th_u */
typedef union {
    struct {
        /*
         * 利用率反馈模式选择的切换阈值。
         * 0： 不进行模式切换，固定选择mode0的配置进行覆盖率反馈。
         * others：当窗口内写计数小于该阈值时，将总利用率反馈值切换到mode1配置。
         */
        unsigned int dmc_bw_mod_th           : 20;      /* [19:0] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_dmc_bw_mod_th_u;

/* define the union ddrc_cfg_olmbist_u */
typedef union {
    struct {
        /*
         * 0：olmbist online mode。此时需要i_mode_bypass==0.
         * 1：olmbist offline mode。此时需要i_mode_bypass==0.
         * default：0
         */
        unsigned int offline_mode            : 1;       /* [0] */
        /*
         * 0：开启olmbist。
         * 1：业务流量bypass，olmbist不工作。
         * olmbist的offline/online mode需要i_mode_bypass =0的条件下工作。
         * default：1
         */
        unsigned int bypass_mode             : 1;       /* [1] */
        /*
         * 1:olmbist属于channel1.
         * 2:olmbist属于channel2.
         * default：1
         */
        unsigned int channel_id              : 2;       /* [3:2] */
        /*
         * olmbist模块时钟开关：
         * 1：强制打开时钟；
         * 0：强制关闭时钟。
         * default:1
         */
        unsigned int full_power_en           : 1;       /* [4] */
        /*
         * olmbist使能配置
         * 0:不使能olmbist
         * 1:使能olmbist
         * default:0
         */
        unsigned int olmbist_en              : 1;       /* [5] */
        /*
         * 每个bg中有几个bank
         * 0:2banks
         * 1:4banks
         * 2:8banks
         * 3:16banks
         * default:1.
         * 注意：软件配置时需要跟dmc内该寄存器保持一致
         */
        unsigned int banks                   : 2;       /* [7:6] */
        /*
         * olmbist clk gating
         * 0:关闭clk
         * 1:打开clk
         * default:1
         */
        unsigned int clk_on                  : 1;       /* [8] */
        /*
         * olmbist用于识别当前需要需要olmbist测试的rank。
         * 0:rank0
         * 1:rank1
         * default:0
         */
        unsigned int cmd_addr_rnk            : 1;       /* [9] */
        /*
         * dmc_rsp屏蔽使能信号
         * 1：屏蔽dmc_rsp_vld
         * 0：不屏蔽dmc_rsp_vld
         * （olmbist一定需要rsp,但是它复用的dmc_rsp_vld，dmc_rsp_vld只有在hha使能pop功能时才需要返回dmc_rsp_vld,
         * 当由于某种原因不能使能hha pop功能时，olmbist 又需要使能，dmc_rsp_mask就需要配置为1）
         */
        unsigned int dmc_rsp_mask            : 1;       /* [10] */
        /*
         * 0：olmbist经过iecc，ecc校验
         * 1：olmbist不经过iecc
         * default：1
         */
        unsigned int olmbist_iecc_bypass_mode : 1;       /* [11] */
        /*
         * 0：olmbist copy/recopy row的所有column
         * 1：olmbist  copy/recopy row的0~{copy_col_bypass_cfg，4’b0}
         * default：0
         */
        unsigned int copy_col_bypass_en      : 1;       /* [12] */
        /* copy_col_bypass_en=1, copy、recopy的row上边界的bit4~bit11 */
        unsigned int copy_col_bypass_cfg     : 7;       /* [19:13] */
        unsigned int reserved                : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} ddrc_cfg_olmbist_u;

/* define the union ddrc_cfg_olmbist_dout_u */
typedef union {
    struct {
        /*
         * olmbist内部寄存器的读取数据。和olmbist_cmd搭配使用。
         * default:0
         */
        unsigned int olmbist_dout            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_olmbist_dout_u;

/* define the union ddrc_cfg_olmbist_cmd_u */
typedef union {
    struct {
        /* olmbist模块的命令配置寄存器。具体格式请见embist模块的寄存器说明。 */
        unsigned int olmbist_cmd             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_olmbist_cmd_u;

/* define the union ddrc_cfg_olmbist_dat_u */
typedef union {
    struct {
        /* olmbist模块的数据配置寄存器。具体格式请见embist模块的寄存器说明。 */
        unsigned int olmbist_din             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_olmbist_dat_u;

/* define the union ddrc_his_olmbist_status_u */
typedef union {
    struct {
        /*
         * (for offline mode only)
         * 1 – current execution (all the stages loaded) finished,
         * 0 – current execution in progress;
         * if bank bit is greater than interleave bit , bist_all_done is asserted after all banks are tested with all
         * the loaded stages(multiple iteration). in offline mode, this bit indicates all test done. in online mode,
         * all done is indicated by bit 11
         */
        unsigned int bist_all_done           : 1;       /* [0] */
        /*
         * 1 – test passes, no errors found,
         * 0 – found errors；
         * in online mode, this bit will be auto reset when a new iteration of test starts (e.g., one row),
         * in offline mode, to start a new round of test, a full rest needs to be sent to reset this bit.
         */
        unsigned int ol_bist_pass            : 1;       /* [1] */
        /* 1 – online test: copy in progress */
        unsigned int ol_copying              : 1;       /* [2] */
        /* 1 – online test: reverse copy in progress */
        unsigned int ol_reverse_copying      : 1;       /* [3] */
        /*
         * 1 – parity error detected on the internal fifos,
         * 0 – no parity error
         * note: for fifos that are implemented using flops, as in the cases of sd5883/5890/5815/5816,
         * no parity check logic is instantiated and this bit is tied to 0.
         */
        unsigned int ol_parity_error         : 1;       /* [4] */
        /*
         * 1 – watchdog error fired,
         * 0 – not fired.
         */
        unsigned int ol_watchdog_error       : 1;       /* [5] */
        /*
         * 1 – have reached the last element in the diag fifo,
         * 0 – not yet.
         */
        unsigned int ol_diag_fifo_last       : 1;       /* [6] */
        /* 1 – online test: ready to perform test (will be 1 for both rsv test or test area test.
         * to differentiate, bit 23 can be used) */
        unsigned int ol_can_test             : 1;       /* [7] */
        /* instruction # that catches the current fault (saved in the diag fifo) */
        unsigned int ol_diag_ip              : 3;       /* [10:8] */
        /*
         * (for online mode only)
         * 1 – online test done (the whole test area, not only one iteration),
         * 0 – online test is in progress
         */
        unsigned int ol_all_done             : 1;       /* [11] */
        /* tie to 4’b0101, used for sanity check */
        unsigned int ol_fingerprint          : 4;       /* [15:12] */
        /*
         * 1: test will continuous repeats, until soft full reset(cmd 0x0) sent,
         *    for signal quality test or stress test purpose.
         * 0: normal test, test done when all loaded algo finished.
         * note: this is configuration only available in offline mode.
         */
        unsigned int cfg_loop_en             : 1;       /* [16] */
        /*
         * 1: test area and reserve area have overlap. configuration error, test will not start.
         * 0: normal no error
         */
        unsigned int ol_addr_cfg_err         : 1;       /* [17] */
        /*
         * configure signal, default 0: non-stop mode, if error occurs during testing;
         * 1: stop-on-error mode, for diagnosis purpose, test will halt, if diag fifo is full;
         * test resume when diag fifo is empty.
         */
        unsigned int stop_on_err             : 1;       /* [18] */
        /*
         * 1: reserve area test fail. in the beginning of online test, if reserve area error is detected,
         *    this signal is asserted. olmbist will finish reserve area test, then directly switch to done.
         *    reserve areas need to be reassigned.
         * 0: reserve are is normal, nothing needs to be done.
         * once it asserted to 1, it can be clear be ol_full rst or hardware n_rst.
         */
        unsigned int ol_rsv_area_fail        : 1;       /* [19] */
        /*
         * 1: no error is detected.
         * 0: error is detected.
         * this signal can be used to determine if diag fifo can be read as well, to avoid underflow.
         */
        unsigned int diag_fifo_empty         : 1;       /* [20] */
        /*
         * 1: online process has been paused.
         * 0: normal flow, no pause
         */
        unsigned int ol_half_rst             : 1;       /* [21] */
        /* 1: error detected from test area, olmbist is in repair state. need to set repair mapping and restart test */
        unsigned int ol_repairing            : 1;       /* [22] */
        /*
         * 1: olmbist is testing reserve area;
         * 0: not in reserve area test state.
         */
        unsigned int ol_rsv_testing          : 1;       /* [23] */
        /*
         * 1: functional traffic does not exceed threshold, olmbist can test
         * 0: functional traffic busy, olmbist cannot test (note that watchdog will be disabled when olmbist is
         *    running and ol_trff_grant == 0 to avoid unintentional timeout)
         */
        unsigned int ol_trff_grant           : 1;       /* [24] */
        /* 1 – current stage finished, 0 – current stage in progress */
        unsigned int stage_done              : 1;       /* [25] */
        /* stage # that catches current fault */
        unsigned int stage_ip                : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} ddrc_his_olmbist_status_u;

#endif /* __DMC_TREG_C_UNION_DEFINE_H__ */
