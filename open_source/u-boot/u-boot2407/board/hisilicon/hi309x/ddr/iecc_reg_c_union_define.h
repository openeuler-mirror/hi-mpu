// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __IECC_REG_C_UNION_DEFINE_H__
#define __IECC_REG_C_UNION_DEFINE_H__

/*
 * define register union
 */
/* define the union iecc_cfg_addr_exp0_u */
typedef union {
    struct {
        /* bank per rank的指数2^bpra_n = bank per rank， 这个寄存器是ut验证使用，实际上没有用 */
        unsigned int bpra_n                  : 3;       /* [2:0] */
        /*
         * iecc模块触发把wbuffer的ecc写到下游的模式选择：
         * 0：选择当整个pdu的ecc都收齐后发送ecc写命令
         * 1：写命令命中同一个pdu到达阈值pdu_buf_thrd后发送ecc写命令
         */
        unsigned int pdu_push_mod            : 1;       /* [3] */
        /* ecc空间的上边界，非iecc bypass命令超出这个边界，会上报边界中断 */
        unsigned int iecc_row_bdry           : 18;      /* [21:4] */
        /*
         * 每个bank group/rank的ba个数（当分bg时，表示的是每个bg的ba个数，
         与bpra_n配合计算得到bg个数，否者是rank的ba个数），这个寄存器是ut验证使用，实际上没有用
         * 2'b0: 2bank
         * 2'b1: 4bank
         * 2'b10 8bank
         * 2'b11:16bank
         */
        unsigned int mem_ba                  : 2;       /* [23:22] */
        /*
         * 单片sdram列地址位宽配置。这个寄存器是ut验证使用，实际上没有用
         * 000：8 bit；
         * 001：9 bit；
         * 010：10 bit；
         * 011：11 bit；
         * 100：12 bit。
         * 其它保留。
         * 注意：ddrc不支持col地址小于8的器件（即32bit位宽，总容量64mbit的lpddr2器件）。
         */
        unsigned int mem_col                 : 3;       /* [26:24] */
        /*
         * pud的大小，及其对应的bl数：
         * 3'b000 ：pdu为256bit,对应bl8，适用ddr4 ddr接口位宽为32
         * 3'b001 ：pdu为256bit,对应bl16，适用ddr5/lpddr4 /lpddr5 ddr接口位宽为16
         * 3'b010 ：pdu为256bit,对应bl32,适用于ddr5/lpddr5 ddr接口位宽为8
         * 3'b100 ：pdu为512bit,对应bl8,适用ddr4 ddr接口位宽为64
         * 3'b101 ：pdu为512bit,对应bl16，适用ddr5/lpddr4/ lpddr5 ddr接口位宽为32
         * 3'b110 ：pdu为512bit,对应bl32，适用ddr5/lpddr5 ddr接口位宽为16
         * 其他   ：reserved
         */
        unsigned int pdu_bl_map              : 3;       /* [29:27] */
        /*
         * ddr颗粒的类型，这个寄存器是ut验证使用，实际上没有用
         * 0：lpddrx；
         * 1：ddrx
         */
        unsigned int dram_type               : 1;       /* [30] */
        unsigned int reserved                : 1;       /* [31] */
    } bits;

    unsigned int val;
} iecc_cfg_addr_exp0_u;

/* define the union iecc_cfg_mode_u */
typedef union {
    struct {
        unsigned int reserved0               : 1;       /* [0] */
        unsigned int reserved1               : 1;       /* [1] */
        /*
         * iecc模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int icfg_iecc_clkon         : 1;       /* [2] */
        /*
         * 寄存器模块时钟开关：
         * 0：使用内部自动门控；
         * 1：使用常开时钟
         */
        unsigned int icfg_pclkon             : 1;       /* [3] */
        /*
         * iecc ds开关使能0：关闭ds功能，1：使能ds功能。
         * 要使能完整的ds功能，需要同时打开rasc的ds开关
         */
        unsigned int ds_en                   : 1;       /* [4] */
        /* iecc功能 bypass */
        unsigned int iecc_bypass_en          : 1;       /* [5] */
        /* poison功能是否使能，1：使能 */
        unsigned int poison_en               : 1;       /* [6] */
        /* rbuf/wbuf初始化 */
        unsigned int iecc_buf_init           : 1;       /* [7] */
        /* iecc buf初始化完成 */
        unsigned int iecc_buf_init_done      : 1;       /* [8] */
        /* 0: sr流程，1：dfs流程 */
        unsigned int icfg_clk_switch         : 1;       /* [9] */
        /* 1:软件flush流程有效，0：关闭软件flush流程，解除反压 */
        unsigned int icfg_flush_req          : 1;       /* [10] */
        /* 1:iecc完成flush流程 */
        unsigned int flush_done              : 1;       /* [11] */
        /* iecc命令优先级，默认为1. */
        unsigned int iecc_pri                : 3;       /* [14:12] */
        /* iecc命令mdi */
        unsigned int iecc_mid                : 16;      /* [30:15] */
        unsigned int reserved2               : 1;       /* [31] */
    } bits;

    unsigned int val;
} iecc_cfg_mode_u;

/* define the union iecc_intsts_u */
typedef union {
    struct {
        /* 地址膨胀后越界中断 */
        unsigned int exp_ob_intsts           : 1;       /* [0] */
        /* sbram 1bit错误中断 */
        unsigned int sbram_serr_intsts       : 1;       /* [1] */
        /* sbram 2bit错误中断 */
        unsigned int sbram_derr_intsts       : 1;       /* [2] */
        /* iecc_rbuf 1bit错误中断 */
        unsigned int rbuf_serr_intsts        : 1;       /* [3] */
        /* iecc_rbuf 2bit错误中断 */
        unsigned int rbuf_derr_intsts        : 1;       /* [4] */
        /* iecc_wbuf 1bit错误中断 */
        unsigned int wbuf_serr_intsts        : 1;       /* [5] */
        /* iecc_wbuf 2bit错误中断 */
        unsigned int wbuf_derr_intsts        : 1;       /* [6] */
        /* iecc 1bit错误中断 */
        unsigned int iecc_serr_intsts        : 1;       /* [7] */
        /* 使能poison时iecc 2bit错误中断 */
        unsigned int iecc_derr_intsts        : 1;       /* [8] */
        /* iecc patrol 1bit错误中断 */
        unsigned int iecc_ptrserr_intsts     : 1;       /* [9] */
        /* iecc patrol 2bit错误中断 */
        unsigned int iecc_ptrderr_intsts     : 1;       /* [10] */
        /* iecc online bist 2bit错误中断 */
        unsigned int iecc_olmderr_intsts     : 1;       /* [11] */
        /* iecc rmw 2bit错误中断 */
        unsigned int iecc_rmwderr_intsts     : 1;       /* [12] */
        /* iecc ds 2bit错误中断 */
        unsigned int iecc_dsderr_intsts      : 1;       /* [13] */
        /* 使能poison时iecc 2bit错误中断 */
        unsigned int iecc_pois_derr_intsts   : 1;       /* [14] */
        unsigned int reserved                : 17;      /* [31:15] */
    } bits;

    unsigned int val;
} iecc_intsts_u;

/* define the union iecc_intmsk_u */
typedef union {
    struct {
        /*
         * 地址膨胀后越界中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int exp_ob_intmsk           : 1;       /* [0] */
        /*
         * sbram 1bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int sbram_serr_intmsk       : 1;       /* [1] */
        /*
         * sbram 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int sbram_derr_intmsk       : 1;       /* [2] */
        /*
         * iecc_rbuf 1bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int rbuf_serr_intmsk        : 1;       /* [3] */
        /*
         * iecc_rbuf 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int rbuf_derr_intmsk        : 1;       /* [4] */
        /*
         * iecc_wbuf 1bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int wbuf_serr_intmsk        : 1;       /* [5] */
        /*
         * iecc_wbuf 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int wbuf_derr_intmsk        : 1;       /* [6] */
        /*
         * iecc 1bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_serr_intmsk        : 1;       /* [7] */
        /*
         * 不使能posioniecc 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_derr_intmsk        : 1;       /* [8] */
        /*
         * iecc patrol 1bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_ptrserr_intmsk     : 1;       /* [9] */
        /*
         * iecc patrol 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_ptrderr_intmsk     : 1;       /* [10] */
        /*
         * iecc online bist 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_olmderr_intmsk     : 1;       /* [11] */
        /*
         * iecc rmw 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_rmwderr_intmsk     : 1;       /* [12] */
        /*
         * iecc ds 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_dsderr_intmsk      : 1;       /* [13] */
        /*
         * 使能posioniecc 2bit错误中断屏蔽：
         * 0：使能，1：屏蔽
         */
        unsigned int iecc_pois_derr_intmsk   : 1;       /* [14] */
        unsigned int reserved                : 17;      /* [31:15] */
    } bits;

    unsigned int val;
} iecc_intmsk_u;

/* define the union iecc_rint_u */
typedef union {
    struct {
        /* 地址膨胀后越界中断 */
        unsigned int exp_ob_rint             : 1;       /* [0] */
        /* sbram 1bit错误中断 */
        unsigned int sbram_serr_rint         : 1;       /* [1] */
        /* sbram 2bit错误中断 */
        unsigned int sbram_derr_rint         : 1;       /* [2] */
        /* iecc_rbuf 1bit错误中断 */
        unsigned int rbuf_serr_rint          : 1;       /* [3] */
        /* iecc_rbuf 2bit错误中断 */
        unsigned int rbuf_derr_rint          : 1;       /* [4] */
        /* iecc_wbuf 1bit错误中断 */
        unsigned int wbuf_serr_rint          : 1;       /* [5] */
        /* iecc_wbuf 2bit错误中断 */
        unsigned int wbuf_derr_rint          : 1;       /* [6] */
        /* iecc 1bit错误中断 */
        unsigned int iecc_serr_rint          : 1;       /* [7] */
        /* 使能posioniecc 2bit错误中断 */
        unsigned int iecc_derr_rint          : 1;       /* [8] */
        /* iecc patrol 1bit错误中断 */
        unsigned int iecc_ptrserr_rint       : 1;       /* [9] */
        /* iecc patrol 2bit错误中断 */
        unsigned int iecc_ptrderr_rint       : 1;       /* [10] */
        /* iecc online bist 2bit错误中断 */
        unsigned int iecc_olmderr_rint       : 1;       /* [11] */
        /* iecc rmw 2bit错误中断 */
        unsigned int iecc_rmwderr_rint       : 1;       /* [12] */
        /* iecc ds 2bit错误中断 */
        unsigned int iecc_dsderr_rint        : 1;       /* [13] */
        /* 使能posion后iecc 2bit错误中断 */
        unsigned int iecc_pois_derr_rint     : 1;       /* [14] */
        unsigned int reserved                : 17;      /* [31:15] */
    } bits;

    unsigned int val;
} iecc_rint_u;

/* define the union iecc_cfg_sram_ce_err_thdes_u */
typedef union {
    struct {
        /* ecc sram single bit error统计阈值，超过此阈值时锁定对应ram的中断状态，并上报中断。 */
        unsigned int ecc_serr_thd            : 16;      /* [15:0] */
        /* 非ecc sram single bit error统计阈值，超过此阈值时锁定对应中断状态，并上报中断，此处特指iecc单bit错误中断。 */
        unsigned int necc_serr_thd           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_cfg_sram_ce_err_thdes_u;

/* define the union iecc_sram_ce_cnt_clr_u */
typedef union {
    struct {
        /* iecc sbram single bit error统计中断清除，1有效 */
        unsigned int sbram_serr_cnt_clr      : 1;       /* [0] */
        /* iecc rbuf single bit error统计中断清除，1有效 */
        unsigned int rbuf_serr_cnt_clr       : 1;       /* [1] */
        /* iecc wbuf single bit error统计中断清除，1有效 */
        unsigned int wbuf_serr_cnt_clr       : 1;       /* [2] */
        /* iecc single bit error统计计数ha_serr_cnt清除，1有效 */
        unsigned int iecc_serr_cnt_clr       : 1;       /* [3] */
        /* patrol single bit error统计计数ptr_serr_cnt清除，1有效 */
        unsigned int ptr_serr_cnt_clr        : 1;       /* [4] */
        /* rmw single bit error统计计数rmw_serr_cnt清除，1有效 */
        unsigned int rmw_serr_cnt_clr        : 1;       /* [5] */
        /* online mbist single bit error统计计数olm_serr_cnt清除，1有效 */
        unsigned int olm_serr_cnt_clr        : 1;       /* [6] */
        /* ds single bit error统计计数ds_serr_cnt清除，1有效 */
        unsigned int ds_serr_cnt_clr         : 1;       /* [7] */
        /* iecc multi bit error统计计数ha_derr_cnt清除，1有效 */
        unsigned int iecc_derr_cnt_clr       : 1;       /* [8] */
        /* patrol multi bit error统计计数ptr_derr_cnt清除，1有效 */
        unsigned int ptr_derr_cnt_clr        : 1;       /* [9] */
        /* rmw multi bit error统计计数rmw_derr_cnt清除，1有效 */
        unsigned int rmw_derr_cnt_clr        : 1;       /* [10] */
        /* online mbist multi bit error统计计数olm_derr_cnt清除，1有效 */
        unsigned int olm_derr_cnt_clr        : 1;       /* [11] */
        /* ds multi bit error统计计数ds_derr_cnt清除，1有效 */
        unsigned int ds_derr_cnt_clr         : 1;       /* [12] */
        unsigned int reserved0               : 11;      /* [23:13] */
        /*
         * [dynamic]动态使能。
         * sram错误地址清除信号。
         * 此寄存器清除iecc各个sram出错地址
         */
        unsigned int sram_err_addr_clr       : 1;       /* [24] */
        unsigned int reserved1               : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} iecc_sram_ce_cnt_clr_u;

/* define the union iecc_dfx_st0_u */
typedef union {
    struct {
        /* iecc命令状态机状态 */
        unsigned int cur_cmd_st              : 4;       /* [3:0] */
        /* iecc_sbfifo空状态 */
        unsigned int sbfifo_empty            : 1;       /* [4] */
        /* iecc_sbfifo满状态 */
        unsigned int sbfifo_full             : 1;       /* [5] */
        /* ecc_w/rbuf满状态 */
        unsigned int ecc_buf_full            : 1;       /* [6] */
        /* iecc_grtfifo空状态 */
        unsigned int grtfifo_empty           : 1;       /* [7] */
        /* iecc_grtfifo 将满（almost full）状态 */
        unsigned int grtfifo_full            : 1;       /* [8] */
        /* 地址膨胀越界，膨胀前的column地址 */
        unsigned int expob_co_org            : 11;      /* [19:9] */
        /* bypass使能的情况下，记录非0的写数据psb信息 */
        unsigned int byp_psb                 : 6;       /* [25:20] */
        unsigned int reserved                : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} iecc_dfx_st0_u;

/* define the union iecc_dfx_st1_u */
typedef union {
    struct {
        /* 地址膨胀越界，膨胀前{rank,ba,bg,row}地址 */
        unsigned int expob_rbr_org           : 29;      /* [28:0] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st1_u;

/* define the union iecc_dfx_st2_u */
typedef union {
    struct {
        /* 地址膨胀越界，膨胀后column地址 */
        unsigned int expob_co                : 11;      /* [10:0] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} iecc_dfx_st2_u;

/* define the union iecc_dfx_st3_u */
typedef union {
    struct {
        /* 地址膨胀越界，膨胀后{rank,ba,bg,row}地址 */
        unsigned int expob_rbr               : 29;      /* [28:0] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st3_u;

/* define the union iecc_dfx_st4_u */
typedef union {
    struct {
        /* 第1次单比特iecc错误，column地址 */
        unsigned int serr_co_fst             : 11;      /* [10:0] */
        /* sbfifo单比特错误地址 */
        unsigned int sbfifo_serr_addr        : 7;       /* [17:11] */
        /* rbuf单比特错误地址 */
        unsigned int rbuf_serr_addr          : 6;       /* [23:18] */
        /* wbuf单比特错误地址 */
        unsigned int wbuf_serr_addr          : 6;       /* [29:24] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} iecc_dfx_st4_u;

/* define the union iecc_dfx_st5_u */
typedef union {
    struct {
        /* 第1次单比特iecc错误，{rank,ba,bg,row}地址 */
        unsigned int serr_rbr_fst            : 29;      /* [28:0] */
        /* 第1次单比特iecc错误类型，0：dha/命令，1：patrol命令,：dha/命令，
        2：online bist命令,3：rmw 命令, 4:ds命令； */
        unsigned int serr_type_fst           : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st5_u;

/* define the union iecc_dfx_st6_u */
typedef union {
    struct {
        /* 第1次多比特iecc错误，column地址 */
        unsigned int derr_co_fst             : 11;      /* [10:0] */
        /* sbfifo多比特错误地址 */
        unsigned int sbfifo_derr_addr        : 7;       /* [17:11] */
        /* rbuf多比特错误地址 */
        unsigned int rbuf_derr_addr          : 6;       /* [23:18] */
        /* wbuf多比特错误地址 */
        unsigned int wbuf_derr_addr          : 6;       /* [29:24] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} iecc_dfx_st6_u;

/* define the union iecc_dfx_st7_u */
typedef union {
    struct {
        /* 第1次多比特iecc错误，{rank,ba,bg,row}地址 */
        unsigned int derr_rbr_fst            : 29;      /* [28:0] */
        /* 第1次多比特iecc错误类型，0：dha/命令，1：patrol命令,：dha/命令，
        2：online bist命令,3：rmw 命令, 4:ds命令； */
        unsigned int derr_type_fst           : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st7_u;

/* define the union iecc_dfx_st8_u */
typedef union {
    struct {
        /* 最近1次单比特iecc错误，column地址 */
        unsigned int serr_co_last            : 11;      /* [10:0] */
        /* 最近1次单比特iecc错误类型，0：dha命令，1：patrol命令 */
        unsigned int serr_type_last          : 3;       /* [13:11] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} iecc_dfx_st8_u;

/* define the union iecc_dfx_st9_u */
typedef union {
    struct {
        /* 最近1次单比特iecc错误，{rank,ba,bg,row}地址 */
        unsigned int serr_rbr_last           : 29;      /* [28:0] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st9_u;

/* define the union iecc_dfx_st10_u */
typedef union {
    struct {
        /* 最近1次多比特iecc错误，column地址 */
        unsigned int derr_co_last            : 11;      /* [10:0] */
        /* 第1次多比特iecc错误类型，0：dha/命令，1：patrol命令,：dha/命令，
        2：online bist命令,3：rmw 命令, 4:ds命令； */
        unsigned int derr_type_last          : 3;       /* [13:11] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} iecc_dfx_st10_u;

/* define the union iecc_dfx_st11_u */
typedef union {
    struct {
        /* 最近1次多比特iecc错误，{rank,ba,bg,row}地址 */
        unsigned int derr_rbr_last           : 29;      /* [28:0] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st11_u;

/* define the union iecc_dfx_wc_u */
typedef union {
    struct {
        /* 清除地址膨胀越界地址、清除需要时间，清除后，需要间隔一个时钟周期再查看清除是否成功 */
        unsigned int expob_clr               : 1;       /* [0] */
        /* 清除第一次单比特iecc错误地址、数据 */
        unsigned int serr_clr                : 1;       /* [1] */
        /* 清除第一次多比特iecc错误地址、数据 */
        unsigned int derr_clr                : 1;       /* [2] */
        /* 清除byp_psb */
        unsigned int byp_psb_clr             : 1;       /* [3] */
        /*
         * iecc rbuf ecc注错
         * 2'b00:不注错
         * 2'b01:注1bit错误
         * 2'b11: 注2bit错误
         */
        unsigned int rbuf_err_inj            : 2;       /* [5:4] */
        /*
         * iecc wbuf ecc注错
         * 2'b00:不注错
         * 2'b01:注1bit错误
         * 2'b11: 注2bit错误
         */
        unsigned int wbuf_err_inj            : 2;       /* [7:6] */
        /*
         * iecc sbram ecc注错
         * 2'b00:不注错
         * 2'b01:注1bit错误
         * 2'b11: 注2bit错误
         */
        unsigned int sbram_err_inj           : 2;       /* [9:8] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} iecc_dfx_wc_u;

/* define the union iecc_dfx_st12_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据，0-7从低32位到高32位 */
        unsigned int serr_dat_fst_org0       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st12_u;

/* define the union iecc_dfx_st13_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据 */
        unsigned int serr_dat_fst_org1       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st13_u;

/* define the union iecc_dfx_st14_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据 */
        unsigned int serr_dat_fst_org2       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st14_u;

/* define the union iecc_dfx_st15_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据 */
        unsigned int serr_dat_fst_org3       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st15_u;

/* define the union iecc_dfx_st16_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据 */
        unsigned int serr_dat_fst_org4       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st16_u;

/* define the union iecc_dfx_st17_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据 */
        unsigned int serr_dat_fst_org5       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st17_u;

/* define the union iecc_dfx_st18_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据 */
        unsigned int serr_dat_fst_org6       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st18_u;

/* define the union iecc_dfx_st19_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据 */
        unsigned int serr_dat_fst_org7       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st19_u;

/* define the union iecc_dfx_st20_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的原数据（sideband） */
        unsigned int serr_psb_fst_org        : 6;       /* [5:0] */
        /* iecc第一次单比特错误的校验码 */
        unsigned int serr_chkin_fst          : 10;      /* [15:6] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} iecc_dfx_st20_u;

/* define the union iecc_dfx_st21_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据，0-7从低32位到高32位 */
        unsigned int serr_dat_fst0           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st21_u;

/* define the union iecc_dfx_st22_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_dat_fst1           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st22_u;

/* define the union iecc_dfx_st23_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_dat_fst2           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st23_u;

/* define the union iecc_dfx_st24_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_dat_fst3           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st24_u;

/* define the union iecc_dfx_st25_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_dat_fst4           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st25_u;

/* define the union iecc_dfx_st26_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_dat_fst5           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st26_u;

/* define the union iecc_dfx_st27_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_dat_fst6           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st27_u;

/* define the union iecc_dfx_st28_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_dat_fst7           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st28_u;

/* define the union iecc_dfx_st29_u */
typedef union {
    struct {
        /* iecc第一次单比特错误的校验后数据 */
        unsigned int serr_psb_fst            : 6;       /* [5:0] */
        /* iecc第一次单比特错误的数据id */
        unsigned int serr_id_fst             : 13;      /* [18:6] */
        /* iecc第一次单比特错误的校验后的校验码 */
        unsigned int serr_chkout_fst         : 10;      /* [28:19] */
        unsigned int reserved                : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} iecc_dfx_st29_u;

/* define the union iecc_dfx_st30_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org0      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st30_u;

/* define the union iecc_dfx_st31_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org1      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st31_u;

/* define the union iecc_dfx_st32_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org2      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st32_u;

/* define the union iecc_dfx_st33_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org3      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st33_u;

/* define the union iecc_dfx_st34_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org4      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st34_u;

/* define the union iecc_dfx_st35_u */
typedef union {
    struct {
        unsigned int serr_dat_last_org5      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} iecc_dfx_st35_u;


#endif /* __IECC_REG_C_UNION_DEFINE_H__ */
