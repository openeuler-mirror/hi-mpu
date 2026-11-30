// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __RASC_REG_C_UNION_DEFINE3_H__
#define __RASC_REG_C_UNION_DEFINE3_H__

/* define the union rasc_his_rank_err_u */
typedef union {
    struct {
        /*
         * 当错误统计数达到配置的触发ha_corr_alarm_rint中断阈值的rank号。
         * rnk_corr_vld仅在ha_corr_alarm_rint中断上报后有效。
         * 该寄存器在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态
         */
        unsigned int rnk_corr_vld            : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} rasc_his_rank_err_u;

/* define the union rasc_his_offset_err_u */
typedef union {
    struct {
        /*
         * rasc_cfg_info_devidx中所配置中的指定device的可纠正错误统计。
         * 该寄存器在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态
         */
        unsigned int dev_offset_errcnt       : 16;      /* [15:0] */
        /*
         * rasc_cfg_info_bnkidx中所配置中的指定bank的可纠正错误统计。
         * 该寄存器在上电时需软件通过rasc_cfg_clr寄存器清0，以保证处于正确状态
         */
        unsigned int bank_offset_errcnt      : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_offset_err_u;

/* define the union rasc_his_seg_err_u */
typedef union {
    struct {
        /*
         * rasc_cfg_info_devidx中所配置的rank中所有device的可纠正错误统计或者rasc_cfg_info_bnkidx
         中所配置的某个rank的某个device中所有bank的可纠正错误统计。
         * 统计偶数偏移位置的错误统计。
         * 当统计的是dev时：dev=0/2/4/6/8/10/12/14/16（对应erroffnum=0~8)；
         * 当统计的是bnk时：bnk=0/2/4/6/8/10/12/14（对应erroffnum=0~7, 此时8空闲)；
         */
        unsigned int search_errcnt_l         : 16;      /* [15:0] */
        /*
         * rasc_cfg_info_devidx中所配置的rank中所有device的可纠正错误统计或者rasc_cfg_info_bnkidx
         中所配置的某个rank的某个device中所有bank的可纠正错误统计。
         * 统计奇数偏移位置的错误统计。
         * 当统计的是dev时：dev=1/3/5/7/9/11/13/15/17（对应erroffnum=0~8)；
         * 当统计的是bnk时：bnk=1/3/5/7/9/11/13/15（对应erroffnum=0~7, 此时8空闲)；
         */
        unsigned int search_errcnt_h         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_his_seg_err_u;

/* define the union rasc_his_worst_dev_u */
typedef union {
    struct {
        /* 错误最多的device的数据错误统计，可纠正错误。（不可纠正错误无法定位到device）
        可被rasc_cfg_clr[all_errcnt_clr]或[corr_errcnt_clr]清零。 */
        unsigned int wst_dev_cnt             : 16;      /* [15:0] */
        /* 错误最多的device所属的rank。可被rasc_cfg_clr[all_errcnt_clr]或[corr_errcnt_clr]清零。 */
        unsigned int wst_dev_rnk             : 4;       /* [19:16] */
        /* 错误最多的device编号。可被rasc_cfg_clr[all_errcnt_clr]或[corr_errcnt_clr]清零。 */
        unsigned int wst_dev_idx             : 5;       /* [24:20] */
        unsigned int reserved                : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} rasc_his_worst_dev_u;

/* define the union rasc_his_worst_bnk_u */
typedef union {
    struct {
        /*
         * 错误最多的bank统计，可纠正错误。（不可纠正错误不统计）
         * 可被rasc_cfg_clr[all_errcnt_clr]或[corr_errcnt_clr]清零。
         */
        unsigned int wst_bnk_cnt             : 16;      /* [15:0] */
        /*
         * 错误最多的bank所处的device号。
         * 0-17：表示错误在rank0，0-17依次表示出错的device号。
         * 18-35：表示错误在rank1，18表示rank1的device0出错，其他类推。
         * …：其他按一个rank对应18个device类推。
         * 可被rasc_cfg_clr[all_errcnt_clr]或[corr_errcnt_clr]清零。
         */
        unsigned int wst_bnk_dev             : 8;       /* [23:16] */
        /*
         * 错误最多的bank号。
         * 可被rasc_cfg_clr[all_errcnt_clr]或[corr_errcnt_clr]清零。
         */
        unsigned int wst_bnk_ba              : 4;       /* [27:24] */
        /*
         * 错误最多的bank对应的bg号。
         * 可被rasc_cfg_clr[all_errcnt_clr]或[corr_errcnt_clr]清零。
         */
        unsigned int wst_bnk_bg              : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} rasc_his_worst_bnk_u;

/* define the union rasc_his_rcdtyp_u */
typedef union {
    struct {
        /*
         * 记录第一个可恢复中断的错误地址和数据信息，通过rasc_his_corr_addr，rasc_his_corr_datan和rasc_his_corr_expdatan
         可得到此中断类型第一次出错的地址和数据。与中断配置信号一致（来自中断屏蔽使能的中断源不统计）。
         * 00：正常；
         * 01：代表来自ha可纠正错误信息；
         * 10：代表来自patrol scrub纠错成功的信息；
         * 100：代表来自rmw纠错成功的信息；
         * 注：当相应的中断清除后，此寄存器可重新记录下一次错误。
         * sparing的可纠正错误包含可纠正回读错误，可以通过中断屏蔽信号选择需要的触发源。
         * 注意：该寄存器不带复位端，在上电时需配置rasc_rint中任一成员进行清0，以保证处于正确状态。
         */
        unsigned int corr_int_record         : 3;       /* [2:0] */
        unsigned int reserved0               : 5;       /* [7:3] */
        /*
         * 记录第一个不可恢复异常中断的错误地址和数据信息，通过rasc_his_uncorr_addr和rasc_his_uncorr_datan
         可得到此中断类型第一次出错的地址和数据。与中断信号一致（来自中断屏蔽使能的中断源不统计）。
         * 0000000：正常；
         * 0000001：代表来自ha不可纠正错误信息；
         * 0000010：代表来自patrol scrub纠错失败的信息；
         * 0000100：代表来自adddc重组过程中的不可纠正错误信息；
         * 0001000：代表来自adddc还原过程中的不可纠正错误信息；
         * 0010000：代表来自sparing过程中的不可纠正错误信息。
         * 0100000：代表来自demand scrubbing过程中的不可纠正错误信息。
         * 1000000：代表来自rmw过程中的不可纠正错误信息。
         * 注：当相应的中断清除后，此寄存器可重新记录下一次错误。
         * sparing的可纠正错误包含可纠正回读错误，可以通过中断屏蔽信号选择需要的触发源。
         * 注意：该寄存器不带复位端，在上电时需配置rasc_rint中任一成员进行清0，以保证处于正确状态。
         */
        unsigned int uncorr_int_record       : 7;       /* [14:8] */
        unsigned int reserved1               : 17;      /* [31:15] */
    } bits;

    unsigned int val;
} rasc_his_rcdtyp_u;

/* define the union rasc_his_uncorr_addr_l_u */
typedef union {
    struct {
        /*
         * 记录不可纠正错误地址的col地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_addr_col         : 11;      /* [10:0] */
        /*
         * 记录不可纠正错误地址的row地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_addr_row         : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_addr_l_u;

/* define the union rasc_his_uncorr_addr_h_u */
typedef union {
    struct {
        /*
         * 记录不可纠正错误地址的bankgruop地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_addr_bg          : 4;       /* [3:0] */
        /*
         * 记录不可纠正错误地址的bank地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_addr_ba          : 4;       /* [7:4] */
        /*
         * 记录不可纠错的logic rank地址信息。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_addr_lgrnk       : 4;       /* [11:8] */
        /*
         * 记录不可纠错的rank信息。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_addr_rnk         : 4;       /* [15:12] */
        /*
         * 记录不可纠正错误地址对应ddr burst前32byte还是后32byte。
         * 0：ddr burst后32byte；
         * 1：ddr burst前32byte。
         * 注意：该寄存器不带复位端。
         * 当一个4拍的dmc读命令，第23拍被gbuf命中，第01拍未命中，gbuf和dmc共同返回addr pos为0101组合，和全部由dmc返回的2301场
         * 景做法不一致。考虑v620新增addr_index信息可以完全替代该功能，建议软件无需读取addr_pos。
         */
        unsigned int uncorr_addr_pos         : 4;       /* [19:16] */
        /*
         * 记录不可纠正错误地址对应dmc最大len对齐地址的偏移。
         * 00：错误地址对齐最大dmc len的第0拍；
         * 01：：错误地址对齐最大dmc len的第1拍。
         * ……
         * 15：：错误地址对齐最大dmc len的第15拍。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_addr_index       : 4;       /* [23:20] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_addr_h_u;

/* define the union rasc_his_uncorr_rdata_u */
typedef union {
    struct {
        /*
         * 原始读数据。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_rdata            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_rdata_u;

/* define the union rasc_his_uncorr_rdata_cwh_u */
typedef union {
    struct {
        /*
         * 对于经过vls处理过的原始读数据高一半原始读数据。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_rdata_cwh        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_rdata_cwh_u;

/* define the union rasc_his_corr_addr_l_u */
typedef union {
    struct {
        /*
         * 记录可纠正错误地址的col地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr_col           : 11;      /* [10:0] */
        /*
         * 记录可纠正错误地址的row地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr_row           : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} rasc_his_corr_addr_l_u;

/* define the union rasc_his_corr_addr_h_u */
typedef union {
    struct {
        /*
         * 记录可纠正错误地址的bankgruop地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr_bg            : 4;       /* [3:0] */
        /*
         * 记录可纠正错误地址的bank地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr_ba            : 4;       /* [7:4] */
        /*
         * 记录可纠正错误地址的logic rank信息。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr_lgrnk         : 4;       /* [11:8] */
        /*
         * 记录可纠正错误地址的rank地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr_rnk           : 4;       /* [15:12] */
        /*
         * 记录可纠正错误地址对应ddr burst前32byte还是后32byte。
         * 0：ddr burst后32byte；
         * 1：ddr burst前32byte。
         * 注意：该寄存器不带复位端。
         * 当一个4拍的dmc读命令，第23拍被gbuf命中，第01拍未命中，gbuf和dmc共同返回addr pos为0101组合，
         * 和全部由dmc返回的2301场景做法不一致。考虑v620新增addr_index信息可以完全替代该功能，建议软件无需读取addr_pos。
         */
        unsigned int corr_addr_pos           : 4;       /* [19:16] */
        /*
         * 记录可纠正错误地址对应128byte对齐地址的偏移。
         * 00：错误地址对齐128byte；
         * 01：错误地址对齐128byte地址后偏移32byte。
         * 10：错误地址对齐128byte地址后偏移64byte；
         * 11：错误地址对齐128byte地址后偏移96byte。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr_index         : 4;       /* [23:20] */
        unsigned int reserved                : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} rasc_his_corr_addr_h_u;

/* define the union rasc_his_corr_addr2_l_u */
typedef union {
    struct {
        /*
         * 记录可纠正错误地址的col地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr2_col          : 11;      /* [10:0] */
        /*
         * 记录可纠正错误地址的row地址。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr2_row          : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} rasc_his_corr_addr2_l_u;

/* define the union rasc_his_corr_addr2_h_u */
typedef union {
    struct {
        /*
         * 记录可纠正错误地址的bankgruop地址。（rand_2bit_flag为1，2bit随机错误的时候该寄存器才有效）
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr2_bg           : 4;       /* [3:0] */
        /*
         * 记录可纠正错误地址的bank地址。（rand_2bit_flag为1，2bit随机错误的时候该寄存器才有效）
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr2_ba           : 4;       /* [7:4] */
        /*
         * 记录可纠正错误地址的logic rank信息。（rand_2bit_flag为1，2bit随机错误的时候该寄存器才有效）
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr2_lgrnk        : 4;       /* [11:8] */
        /*
         * 记录可纠正错误地址的rank地址。
         * （rand_2bit_flag为1，2bit随机错误的时候该寄存器才有效）
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_addr2_rnk          : 4;       /* [15:12] */
        unsigned int reserved                : 15;      /* [30:16] */
        /* 触发记录错误地址信息时，发生的是非chip kill的随机2bit可纠正错误。 */
        unsigned int rand_2bit_flag          : 1;       /* [31] */
    } bits;

    unsigned int val;
} rasc_his_corr_addr2_h_u;

/* define the union rasc_his_corr_rdata_u */
typedef union {
    struct {
        /*
         * 原始读数据。
         * 【255：0】：数据
         * 其中不同算法下数据排布如下
         * rs算法：【symn，symn-1，…，sym0】
         * ecc算法：【bln，bln-1，…，bl0】
         * 【319：256】：校验码
         * 其中不同算法下校验码排布如下
         * rs16/33+7ecc：【319：256】为校验码
         * rs8：【287：256】为校验码
         * 64+8/65+7 ecc：【256+16*i+:8】为校验码（i=0~3）
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_rdata              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_corr_rdata_u;

/* define the union rasc_his_corr_rdata_cwh_u */
typedef union {
    struct {
        /*
         * 原始一个cacheline的读数据的高一半数据，只对进行vls处理过的读数据有用。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_rdata_cwh          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_corr_rdata_cwh_u;

/* define the union rasc_his_corr_expdata_u */
typedef union {
    struct {
        /*
         * 纠错后的期望数据。
         * 【255：0】：数据
         * 其中不同算法下数据排布如下
         * rs算法：【symn，symn-1，…，sym0】
         * ecc算法：【bln，bln-1，…，bl0】
         * 【319：256】：校验码
         * 其中不同算法下校验码排布如下
         * rs16/33+7ecc：【319：256】为校验码
         * rs8：【287：256】为校验码
         * 64+8/65+7 ecc：【256+16*i+:8】为校验码（i=0~3）
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_expdata            : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_corr_expdata_u;

/* define the union rasc_his_corr_expdata_cwh_u */
typedef union {
    struct {
        /*
         * 纠错后的期望数据的一个cacheline的数据高一半数据。只对进行vls处理过的读数据有用。
         * 注意：该寄存器不带复位端。
         */
        unsigned int corr_expdata_cwh        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_corr_expdata_cwh_u;

/* define the union rasc_cfg_sram_ce_err_thres_u */
typedef union {
    struct {
        /* sram one bit error统计阈值，超过此阈值时，锁定对应ram的中断状态，并上报中断 */
        unsigned int sram_ce_thres           : 16;      /* [15:0] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} rasc_cfg_sram_ce_err_thres_u;

/* define the union rasc_ds_errinf_of_u */
typedef union {
    struct {
        /* 指示出现demand scrumb不能处理的的错误，此可纠正不能回刷。 */
        unsigned int ds_errinf_of            : 1;       /* [0] */
        unsigned int reserved0               : 3;       /* [3:1] */
        /* 指示出现过多少次demand scrumb不能处理的情况。 */
        unsigned int ds_errinf_of_cnt        : 16;      /* [19:4] */
        unsigned int reserved1               : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} rasc_ds_errinf_of_u;

/* define the union rasc_ds_sts_u */
typedef union {
    struct {
        /* ds还在工作中 */
        unsigned int in_ds                   : 1;       /* [0] */
        /* ds状态机 */
        unsigned int ds_state                : 3;       /* [3:1] */
        /* ds模块中errinfo fifo是否空 */
        unsigned int errinfo_fifo_empty      : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_ds_sts_u;

/* define the union rasc_ds_err_data_u */
typedef union {
    struct {
        /* 当demand scrumb判断为硬失效时，记录出错的dq信息。当sddc算法时记录判断成硬失效的device号，
        ecc算法时给出两次可纠正错误的比较结果。其中为1的dq线为两次都出现可纠正错误的bit。 */
        unsigned int ds_err_data             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_ds_err_data_u;

/* define the union rasc_his_corr_sb_info_u */
typedef union {
    struct {
        /* 可纠正数据对应的读数据sideban信息rdata_sb[32*(n+1)-1:32*n] */
        unsigned int corr_data_sb_info       : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_corr_sb_info_u;

/* define the union rasc_his_uncorr_sb_info_u */
typedef union {
    struct {
        /* 不可纠正数据对应的读数据sideban信息rdata_sb[32*(n+1)-1:32*n] */
        unsigned int uncorr_data_sb_info     : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_sb_info_u;

/* define the union rasc_rs8_uce_pattern_u */
typedef union {
    struct {
        /* rs8算法时，一定上报uce的pattern配置。使用其替换poison信息存取。 */
        unsigned int rs8_uce_pattern         : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_rs8_uce_pattern_u;

/* define the union rasc_ctrl_ce_tran_uce_u */
typedef union {
    struct {
        /*
         * 启动了ce风险device预判机制使能。
         * 1：使能，根据rasc_cfg_pre_dev进行判断；
         * 0：不使能，同时也不影响算法输出结果。
         */
        unsigned int ce_dev_pre_en           : 1;       /* [0] */
        /*
         * 使能所有ce都判断成uce功能。
         * 1：使能；
         * 0：不使能。
         */
        unsigned int ce_all_tran_uce         : 1;       /* [1] */
        unsigned int reserved0               : 2;       /* [3:2] */
        /*
         * 使能根据ce pattern情况判断是否应该上报ce。
         * 1：使能；
         * 0：不使能。
         */
        unsigned int ce_pattern_chk          : 1;       /* [4] */
        /*
         * 使能根据ce pattern情况判断是否应该上报ce功能后。选择的ce错误类型高配置寄存器。
         * 1：单symbol错误认为是ce；
         * 2：连续2symbol错误认为是ce；
         * 4：随机2bit错误认为是ce；
         * 5：单symbok或者随机2bit错误认为是ce；
         * 6：连续2symbol错误或者随机2bit错误认为是ce；
         * 其他：保留。
         */
        unsigned int ce_pattern_chk_type     : 3;       /* [7:5] */
        unsigned int reserved1               : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} rasc_ctrl_ce_tran_uce_u;

/* define the union rasc_cfg_pre_dev_u */
typedef union {
    struct {
        /* rank0启动了ce风险device预判机制。配置有效后ce错误只有发生在对应的预设device才认为是可纠正错误。 */
        unsigned int ce_dev_pre_vld_0        : 1;       /* [0] */
        /* rank0启动了ce风险device预判机制，配置预设device号。 */
        unsigned int ce_dev_pre_0            : 5;       /* [5:1] */
        unsigned int reserved0               : 2;       /* [7:6] */
        /* rank1启动了ce风险device预判机制。配置有效后ce错误只有发生在对应的预设device才认为是可纠正错误。 */
        unsigned int ce_dev_pre_vld_1        : 1;       /* [8] */
        /* rank1启动了ce风险device预判机制，配置预设device号。 */
        unsigned int ce_dev_pre_1            : 5;       /* [13:9] */
        unsigned int reserved1               : 2;       /* [15:14] */
        /* rank2启动了ce风险device预判机制。配置有效后ce错误只有发生在对应的预设device才认为是可纠正错误。 */
        unsigned int ce_dev_pre_vld_2        : 1;       /* [16] */
        /* rank2启动了ce风险device预判机制，配置预设device号。 */
        unsigned int ce_dev_pre_2            : 5;       /* [21:17] */
        unsigned int reserved2               : 2;       /* [23:22] */
        /* rank3启动了ce风险device预判机制。配置有效后ce错误只有发生在对应的预设device才认为是可纠正错误。 */
        unsigned int ce_dev_pre_vld_3        : 1;       /* [24] */
        /* rank3启动了ce风险device预判机制，配置预设device号。 */
        unsigned int ce_dev_pre_3            : 5;       /* [29:25] */
        unsigned int reserved3               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} rasc_cfg_pre_dev_u;

/* define the union rasc_ce_tran_uce_st_u */
typedef union {
    struct {
        /*
         * ce风险device预判，判断出来为uce的状态。
         * 注意：不带复位端。
         */
        unsigned int ce_pre_dev_st           : 1;       /* [0] */
        /*
         * 根据ce错误pattern判断为不可纠正错误状态。
         * 注意：不带复位端。
         */
        unsigned int ce_pattern_pre_st       : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rasc_ce_tran_uce_st_u;

/* define the union rasc_his_uncorr_expdata_u */
typedef union {
    struct {
        /*
         * ce错误当成uce后，纠错后的期望数据。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_expdata          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_expdata_u;

/* define the union rasc_his_uncorr_expdata_cwh_u */
typedef union {
    struct {
        /*
         * ce错误当成uce后，纠错后的高32byte期望数据。
         * 注意：该寄存器不带复位端。
         */
        unsigned int uncorr_expdata_cwh      : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} rasc_his_uncorr_expdata_cwh_u;

/* define the union pcls_ctrl_u */
typedef union {
    struct {
        /*
         * [dynamic]启动pcls前可动态改配。
         * pcls控制选择寄存器。
         * 0~31：选择0~31个pcls位置中得某一个进行地址更新,数据初始化或查看信息。
         * 其他：保留。
         */
        unsigned int pcls_ctrl_indx          : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} pcls_ctrl_u;

/* define the union pcls_addrl_u */
typedef union {
    struct {
        /*
         * [dynamic]启动pcls前可动态改配。
         * 当前需要进行pcls初始化操作的dram位置的col地址。（col地址配置需要保证cacheline大小对齐）
         */
        unsigned int pcls_col                : 11;      /* [10:0] */
        /*
         * [dynamic]启动pcls前可动态改配。
         * 当前需要进行pcls初始化操作的dram位置的row地址。
         */
        unsigned int pcls_ro                 : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} pcls_addrl_u;

/* define the union pcls_addrh_u */
typedef union {
    struct {
        /*
         * [dynamic]启动pcls前可动态改配。
         * 当前需要进行pcls初始化操作的dram位置的bank地址。
         */
        unsigned int pcls_ba                 : 4;       /* [3:0] */
        /*
         * [dynamic]启动pcls前可动态改配。
         * 当前需要进行pcls初始化操作的dram位置的bankgrp地址。
         */
        unsigned int pcls_bg                 : 4;       /* [7:4] */
        /*
         * [dynamic]启动pcls前可动态改配。
         * 当前需要进行pcls初始化操作的dram位置的logic rank地址。
         */
        unsigned int pcls_lg_ra              : 4;       /* [11:8] */
        /*
         * [dynamic]启动pcls前可动态改配。
         * 当前需要进行pcls初始化操作的dram位置的rank地址。
         */
        unsigned int pcls_ra                 : 4;       /* [15:12] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} pcls_addrh_u;

/* define the union pcls_image_addr_state_l_u */
typedef union {
    struct {
        /*
         * 当前选择的pcls位置vls重组后对应的镜像地址的的col地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_image_st_col       : 11;      /* [10:0] */
        /*
         * 当前选择的pcls位置vls重组后对应的镜像地址的的row地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_image_st_ro        : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} pcls_image_addr_state_l_u;

/* define the union pcls_image_addrh_state_h_u */
typedef union {
    struct {
        /*
         * 当前选择的pcls位置vls重组后对应的镜像地址的的bank地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_image_st_ba        : 4;       /* [3:0] */
        /*
         * 当前选择的pcls位置vls重组后对应的镜像地址的的bankgrp地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_image_st_bg        : 4;       /* [7:4] */
        /*
         * 当前选择的pcls位置vls重组后对应的镜像地址的的logic rank地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_image_st_lg_ra     : 4;       /* [11:8] */
        /*
         * 当前选择的pcls位置vls重组后对应的镜像地址的rank地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_image_st_ra        : 4;       /* [15:12] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} pcls_image_addrh_state_h_u;

/* define the union pcls_addr_state_l_u */
typedef union {
    struct {
        /*
         * 当前选择的pcls位置的col地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_st_col             : 11;      /* [10:0] */
        /*
         * 当前选择的pcls位置的row地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_st_ro              : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} pcls_addr_state_l_u;

/* define the union pcls_addrh_state_h_u */
typedef union {
    struct {
        /*
         * 当前选择的pcls位置的bank地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_st_ba              : 4;       /* [3:0] */
        /*
         * 当前选择的pcls位置的bankgrp地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_st_bg              : 4;       /* [7:4] */
        /*
         * 当前选择的pcls位置的logic rank地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_st_lg_ra           : 4;       /* [11:8] */
        /*
         * 当前选择的pcls位置的rank地址信息。
         * 注意：此寄存器无复位端。
         */
        unsigned int pcls_st_ra              : 4;       /* [15:12] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} pcls_addrh_state_h_u;

/* define the union pcls_en_state_u */
typedef union {
    struct {
        /* bit map方式表示pcls是否已经使用。 */
        unsigned int pcls_state              : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} pcls_en_state_u;

/* define the union pcls_image_en_state_u */
typedef union {
    struct {
        /* bit map方式表示pcls地址是否存在vls重组后存在对应的镜像地址。 */
        unsigned int pcls_image_state        : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} pcls_image_en_state_u;

/* define the union rasc_curr_sta_rec_ctrl_u */
typedef union {
    struct {
        /*
         * 恢复rasc状态信息使能。
         * 0：完成恢复；
         * 1：进行恢复。
         */
        unsigned int rasc_sta_rec            : 1;       /* [0] */
        /*
         * 恢复pcls状态信息使能。
         * 0：完成恢复；
         * 1：进行恢复。
         */
        unsigned int pcls_rec                : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rasc_curr_sta_rec_ctrl_u;

/* define the union pcls_image_en_state_rec_u */
typedef union {
    struct {
        /* bit map方式表示pcls地址是否存在vls重组后存在对应的镜像地址。 */
        unsigned int pcls_image_state_rec    : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} pcls_image_en_state_rec_u;

/* define the union rasc_curr_sprnk_sta_rec_u */
typedef union {
    struct {
        /*
         * 做过rank sparing的rank状态寄存器。
         * rank编号。
         */
        unsigned int sprnk_rec               : 4;       /* [3:0] */
        /*
         * 是否做过rank sparing。
         * 0：无rank sparing；
         * 1：有rank执行过rank sparing流程。
         */
        unsigned int sprnk_vld_rec           : 1;       /* [4] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} rasc_curr_sprnk_sta_rec_u;

/* define the union rasc_curr_spdev_sta_rec_u */
typedef union {
    struct {
        /* 做过device sparing的rank标志寄存器。 */
        unsigned int spdev_vld_rec           : 8;       /* [7:0] */
        unsigned int reserved0               : 8;       /* [15:8] */
        /*
         * 对应rank0和rank1做过device tagging的device编号。
         * 【4:0】：rank0做过device tagging的device编号。
         * 【9:5】：rank1做过device tagging的device编号。
         */
        unsigned int spdev_dev0_rec          : 10;      /* [25:16] */
        unsigned int reserved1               : 6;       /* [31:26] */
    } bits;

    unsigned int val;
} rasc_curr_spdev_sta_rec_u;

/* define the union rasc_curr_spdev_dev1_rec_u */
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
        unsigned int spdev_dev1_rec          : 30;      /* [29:0] */
        unsigned int reserved                : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} rasc_curr_spdev_dev1_rec_u;

/* define the union rasc_curr_adddc_sta_rec_u */
typedef union {
    struct {
        /* region0启动的虚拟lockstep重组操作完成指示。 */
        unsigned int region0_done_rec        : 1;       /* [0] */
        /* region0启动的虚拟lockstep plush (tddc/tbdc)重组操作完成指示。 */
        unsigned int region0_vlsp_done_rec   : 1;       /* [1] */
        unsigned int reserved0               : 14;      /* [15:2] */
        /* region1启动的虚拟lockstep重组操作完成指示。 */
        unsigned int region1_vls_done_rec    : 1;       /* [16] */
        /* region1启动的逆虚拟lockstep操作完成指示。 */
        unsigned int region1_rvls_done_rec   : 1;       /* [17] */
        /* region1启动的虚拟lockstep还原再重组操作完成指示。 */
        unsigned int region1_rvls_vls_done_rec : 1;       /* [18] */
        /* region1启动的虚拟lockstep plush (tddc/tbdc)重组操作完成指示。 */
        unsigned int region1_vlsp_done_rec   : 1;       /* [19] */
        unsigned int reserved1               : 12;      /* [31:20] */
    } bits;

    unsigned int val;
} rasc_curr_adddc_sta_rec_u;

/* define the union rasc_his_w1_pulse_u */
typedef union {
    struct {
        /*
         * [dynamic]动态使能。
         * rasc内部edram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作，此存器需要和sram_ce_thres搭配使用。
         */
        unsigned int edram_err_cnt_clr       : 1;       /* [0] */
        /*
         * [dynamic]动态使能。
         * rasc内部ebram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作，此存器需要和sram_ce_thres搭配使用。
         */
        unsigned int ebram_err_cnt_clr       : 1;       /* [1] */
        /*
         * [dynamic]动态使能。
         * rasc内部reordram one bit error统计结果的清除信号：1：清除有效，0：清除无效
         * 注意：此寄存器不带复位端，在系统上电复位之后需要写1对计数器清零操作，此存器需要和sram_ce_thres搭配使用。
         */
        unsigned int reordram_err_cnt_clr    : 1;       /* [2] */
        /*
         * [dynamic]动态使能。
         * sram错误地址清除信号。
         * 此寄存器清除ebram出错地址
         */
        unsigned int sram_err_addr_clr       : 1;       /* [3] */
        /*
         * [dynamic]动态使能。
         * 清除reorder sram的数据为零。
         * 注：因为会未写就读，所以初始化时需要完成清零操作。
         */
        unsigned int reordram_data_clr       : 1;       /* [4] */
        /*
         * demand scrumb错误信息fifo overflow状态清零信号。
         * 1：清零；
         * 0：不清零。
         */
        unsigned int ds_errinfo_of_clr       : 1;       /* [5] */
        unsigned int reserved                : 26;      /* [31:6] */
    } bits;

    unsigned int val;
} rasc_his_w1_pulse_u;

/* define the union rasc_his_rwsc_dmc_reg_u */
typedef union {
    struct {
        /*
         * [dynamic]动态使能。
         * 查询基于bank的错误统计数使能。
         * 0--不使能；
         * 1--使能。
         * 软件需对该en写0再写1，才能触发对应search功能。
         */
        unsigned int bnk_idx_search_en       : 1;       /* [0] */
        /*
         * [dynamic]动态使能。
         * 查询基于device的错误统计数使能。
         * 0--不使能；
         * 1--软件配置使能，完成后自动清零。
         * 软件需对该en写0再写1，才能触发对应search功能。
         */
        unsigned int dev_idx_search_en       : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} rasc_his_rwsc_dmc_reg_u;

/* define the union ddrc_arer_rasc_int_clr_u */
typedef union {
    struct {
        /*
         * 原始中断地址为0x204的清除有效信号
         * 注意：此寄存器非功能寄存器，仅仅为arer清除原始中断和中断状态所使用。
         */
        unsigned int int_clr_h204            : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_arer_rasc_int_clr_u;

/* define the union rasc_his_dfx_fifo_ctrl_u */
typedef union {
    struct {
        /* 16个不可纠正数据fifo的dfx fifo的读使能，脉冲信号，dfx fifo的信息反馈在rasc_his_uncorr_rdata、
         * rasc_his_corr_addr_l、rasc_his_corr_addr_h、rasc_his_rcdtyp。 */
        unsigned int dfx_fifo_rd_en          : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} rasc_his_dfx_fifo_ctrl_u;

/* define the union rasc_his_dfx_fifo_st_u */
typedef union {
    struct {
        /* dfx fifo溢出标志，当dfx fifo满后在发生不可纠正错误，dfx fifo 溢出标志置1；当dfx不满后，溢出标志清0 */
        unsigned int dfx_fifo_overflow       : 1;       /* [0] */
        /* dfx fifo满标志 */
        unsigned int dfx_fifo_full           : 1;       /* [1] */
        /* dfx fifo空 */
        unsigned int dfx_fifo_empty          : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} rasc_his_dfx_fifo_st_u;


#endif /* __RASC_REG_C_UNION_DEFINE3_H__ */