// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR driver REGs
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DMC_REG_OPE0_C_UNION_DEFINE2_H__
#define __DMC_REG_OPE0_C_UNION_DEFINE2_H__

/* define the union ddrc_cfg_phyupd_u */
typedef union {
    struct {
        unsigned int reserved0               : 5;       /* [4:0] */
        /*
         * 如果有phyupd请求时，如果器件在自刷新状态下则不退。
         * 0：只要有phyupd请求就退出；
         * 1：在自刷新状态下，有phyupd但可以不退出自刷新。
         */
        unsigned int phyup_insref            : 1;       /* [5] */
        unsigned int reserved1               : 6;       /* [11:6] */
        /*
         * 控制器响应ddrphy发起dfi_phyupd_en。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int phy_upden               : 1;       /* [12] */
        unsigned int reserved2               : 11;      /* [23:13] */
        /*
         * phy update的no precharge功能使能。
         * 0：关闭no precharge功能，即所有type的update在返回dfi_phyupd_ack前都需要发送precharge all命令。
         * 1：打开no precharge功能。即当phy的update type与指定的phy_n_pre_type相同，则不发送precharge all命令，
         *    否则发送precharge all功能。
         */
        unsigned int phyupd_n_pre            : 1;       /* [24] */
        unsigned int reserved3               : 3;       /* [27:25] */
        /* no precharge指定的type类型。即当phyupd_n_pre有效时，当该值与phy发送过来的dfi_phyupd_type相等，则不发送precharge。 */
        unsigned int phyupd_n_pre_type       : 2;       /* [29:28] */
        /*
         * 【仅lppddr5支持】在phyupd状态时是否可以发sfc命令。
         * 0x0：不支持
         * 0x1：支持
         */
        unsigned int phyupd_do_sfc           : 1;       /* [30] */
        unsigned int reserved4               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_phyupd_u;

/* define the union ddrc_cfg_rec0_u */
typedef union {
    struct {
        /* turn on rec */
        unsigned int rec_on                  : 1;       /* [0] */
        /* rec turn off resend */
        unsigned int rec_resend_off          : 1;       /* [1] */
        /* write latency on dmc bus for wcmd-wdata */
        unsigned int rec_dmc_wl              : 4;       /* [5:2] */
        /* release from interrupt state */
        unsigned int rec_release_int_st      : 1;       /* [6] */
        /* start cmd fifo and wdata fifo data collection */
        unsigned int rec_fifo_on             : 1;       /* [7] */
        /* clear bphy rfifo before recover */
        unsigned int rec_clr_bphy_en         : 1;       /* [8] */
        /* clear aref pstpnd before recover */
        unsigned int rec_aref_flush_en       : 1;       /* [9] */
        unsigned int reserved                : 22;      /* [31:10] */
    } bits;

    unsigned int val;
} ddrc_cfg_rec0_u;

/* define the union ddrc_cfg_rec1_u */
typedef union {
    struct {
        /* wdata crc error pointer on cmd fifo */
        unsigned int rec_wcrc_ptr            : 8;       /* [7:0] */
        /*
         * ca parity error pointer on cmd fifo
         * 注意：窗口为配置值加4，如：0x01表示为5个周期。
         * 同时func降频功能开启后配置值代表的周期数变为2倍，如：0x01: 5*2=10个周期。
         */
        unsigned int rec_ca_err_ptr          : 8;       /* [15:8] */
        /* wdata stored size from wcrc_ptr */
        unsigned int rec_wcrc_wd_ptr         : 8;       /* [23:16] */
        /* number of cycles (x16) wait for rdata after rec stopping pipeline
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int rec_wait_wd             : 4;       /* [27:24] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_rec1_u;

/* define the union ddrc_cfg_rec2_u */
typedef union {
    struct {
        /*
         * rec timer0 > max(trp,trcd,trtp)
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int rec_timer0              : 8;       /* [7:0] */
        /*
         * rec timer1 > twr+twl
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int rec_timer1              : 8;       /* [15:8] */
        unsigned int reserved                : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_rec2_u;

/* define the union ddrc_cfg_rec3_u */
typedef union {
    struct {
        /*
         * rec rank-to-rank cmd gap
         * no use in v620
         */
        unsigned int rec_trank               : 5;       /* [4:0] */
        /* alert_n active period for crc error注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int rec_crc_alrt_pw         : 8;       /* [12:5] */
        /* number of cycles (x4) farb request considered stuck waiting and rec takeover
         * (if set to 0, disable rec takeover because of stuck waiting) */
        unsigned int rec_stuck_count         : 9;       /* [21:13] */
        /* alert_n active period for overtime error注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int rec_alrt_pw_ov          : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_rec3_u;

/* define the union ddrc_cfg_small_prd_u */
typedef union {
    struct {
        /*
         * 是否使用tmon的小周期计数。
         * 0x0：不使用；
         * 0x1：使用。
         */
        unsigned int tmon_small_en           : 1;       /* [0] */
        /*
         * 是否使用dum的小周期计数。
         * 0x0：不使用；
         * 0x1：使用。
         */
        unsigned int dum_small_en            : 1;       /* [1] */
        /*
         * 是否使用osc的小周期计数。
         * 0x0：不使用；
         * 0x1：使用。
         */
        unsigned int osc_small_en            : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_cfg_small_prd_u;

/* define the union ddrc_his_bp_ctrl_u */
typedef union {
    struct {
        /* func向主通路提起bp后需要等待的时间。                                 一般情况下使用默认值 */
        unsigned int bp_pipe                 : 5;       /* [4:0] */
        unsigned int reserved                : 27;      /* [31:5] */
    } bits;

    unsigned int val;
} ddrc_his_bp_ctrl_u;

/* define the union ddrc_cfg_mid_push_rsel_u */
typedef union {
    struct {
        /*
         * mid push功能使能时，由该寄存器决定哪些mid需要进行mid push。
         * mid_push_rd_bit_sel【0】=0，表示mid=0的读命令不需要进行mid_push。
         * mid_push_rd_bit_sel【0】=1，表示mid=0的读命令需要进行mid_push。
         * （有效bit位由实际需要进行mid push的id总个数决定。mid_push信号由外部生成的项目该寄存器无具体作用。）
         */
        unsigned int mid_push_rsel           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_mid_push_rsel_u;

/* define the union ddrc_cfg_mid_push_wsel_u */
typedef union {
    struct {
        /*
         * mid push功能使能时，由该寄存器决定哪些mid需要进行mid push。
         * mid_push_wr_bit_sel【0】=0，表示mid=0的写命令不需要进行mid_push。
         * mid_push_wr_bit_sel【0】=1，表示mid=0的写命令需要进行mid_push。（有效bit位由实际需要进行mid push的id总个数决定。
         * mid_push信号由外部生成的项目该寄存器无具体作用。）
         */
        unsigned int mid_push_wsel           : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_cfg_mid_push_wsel_u;

/* define the union ddrc_cfg_workmode_u */
typedef union {
    struct {
        /*
         * 当存在读写命令rowhit时，在group的情况下使用auto-precharge把不属于该group的命令给precharge掉。
         * 0：禁止；
         * 1：使能。
         * 新增功能，在adaptive page策略下打开此功能可以使写命令强制选择closed page。如需要用原始功能，请把apre_en也打开。
         */
        unsigned int grp_ap_en               : 1;       /* [0] */
        /*
         * 当某一个bank存在不同行的命令时，通过发送auto-precharge命令以节省时隙。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int enhan_ap_en             : 1;       /* [1] */
        /*
         * 当page自适应过程中page open适配到open时间为0的时候，发送auto precharge使能：
         * 1：使能；
         * 0：禁止。
         */
        unsigned int page_adpt_ap_en         : 1;       /* [2] */
        /*
         * auto precharge功能使能：
         * 1：使能close page功能，当que中不存在rowhit命令的时候，当前读写命令执行最后发送读ap或者写ap；
         * 0：禁止。
         */
        unsigned int apre_en                 : 1;       /* [3] */
        unsigned int reserved0               : 2;       /* [5:4] */
        /*
         * 优先级adpt功能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int priadpt_en              : 1;       /* [6] */
        /*
         * addr push优先级功能。
         * 0：禁止；
         * 1：使用。
         */
        unsigned int addr_push_en            : 1;       /* [7] */
        /*
         * mid push优先级功能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int mid_push_en             : 1;       /* [8] */
        /*
         * 自适应page功能使能。
         * 0：禁止；
         * 1：使用。
         */
        unsigned int page_adpt_en            : 1;       /* [9] */
        /*
         * open page timeout功能。
         * 0：禁止；
         * 1：使用。
         */
        unsigned int page_timeout_en         : 1;       /* [10] */
        /*
         * pbr功能使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int pbr_en                  : 1;       /* [11] */
        /*
         * timeout功能使能。（未用）
         * 0：禁止；
         * 1：使能。
         */
        unsigned int timeout_en              : 1;       /* [12] */
        /*
         * bypass act功能使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int byp_act_en              : 1;       /* [13] */
        /*
         * 是否打开dmc core的双发射功能。非hihbm颗粒当前不支持。该配置无效。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int core_concurr            : 1;       /* [14] */
        /*
         * 优化规格，主通路如果没有打开的bank，func也不需要去发precharge all。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int save_pre_en             : 1;       /* [15] */
        /*
         * dmc读命令burst间插使能。
         * 0：禁止；
         * 1：使能。
         * 在lpddr5 bg模式下，配置为1可以获得最高性能，其他模式建议配置为0。
         */
        unsigned int rd_intlv_en             : 1;       /* [16] */
        /*
         * dmc写命令burst间插使能。
         * 0：禁止；
         * 1：使能。
         * 在lpddr5 bg模式下，配置为1可以获得最高性能，其他模式建议配置为0。
         */
        unsigned int wr_intlv_en             : 1;       /* [17] */
        /*
         * 是否软件强制对所有命令都做id冲突检查。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int soft_idcmp_en           : 1;       /* [18] */
        /*
         * 选择输出哪些统计信息给perf monitor。
         * 0：输出命令个数、数据量、timeout命令个数、读写group状态信息
         * 1：输出act pd状态的时间、act非pd的时间、pd的时间、刷新命令个数
         */
        unsigned int monitor_data_mode       : 1;       /* [19] */
        /*
         * 写命令在dmc数量超过16个时，禁止写命令发送ap。
         * 1：禁止
         * 0：不禁止
         * 说明：在ddr5场景下使能gbuf的rowhit连发，部分rowhit写命令由于ap提前关闭bank导致性能下降。
         */
        unsigned int ap_wcmd_disable         : 1;       /* [20] */
        unsigned int reserved1               : 3;       /* [23:21] */
        /*
         * ddr地址线翻转模式选择。
         * 000：idle时回到1状态；
         * 001：idle时保持前一个命令的状态；
         * 010：idle时与前一次状态取反；
         * 011：idle时回到0状态。
         * 其他：保留。
         * 注：对于lpddrx，addr_mode必须配置成011。
         */
        unsigned int addr_mode               : 3;       /* [26:24] */
        /*
         * 通道内读数据在dmc返回时的交织模式。
         * 00：若两个不需要调序的dmc命令交织执行时，则其所带的数据可交织返回；若其中任意一个dmc命令的数据需要调序时，
         *     则不允许数据交织。（dmc wrap命令调度时，若ddr burst不是按照wrap顺序发送，所以颗粒返回读数据后，
         *     需要严格按照关键字优先的顺序调整，注意，dmc wrap命令如果对齐至1个ddr burst则不需要调序）
         * 01：交织命令的数据强制不交织返回（即两个dmc命令的数据不交织返回）。
         * 10：交织命令的数据强制交织返回（即，返回前级的读数据，不是按照wrap关键字优先的顺序，
         *     而是按照颗粒的读顺序，此模式需要前级接口支持rdata index，一般用于mata接口）。
         * 11：交织命令的数据强制按照两个ddr burst为粒度交织返回。（该规格不再支持，hihbm也不支持）
         * 注：模式00和01下，wrap类型的读数据严格按照关键字优先的顺序返回；模式10下，所有读数据都按照颗粒的读顺序返回前级
         *    (此模式需要前级接口支持，一般用于mata接口)，因此不保证wrap读数据的关键字优先。11模式下交织粒度为2个burst，
         *    所以需要确保wrap起始地址对齐2个burst长度。
         */
        unsigned int rdata_intlv_mode        : 2;       /* [28:27] */
        unsigned int reserved2               : 2;       /* [30:29] */
        /* 为增加对tbl分配的验证压力,打开此开关之后新进命令不分配tbl位置，需要靠dummy请求分配 */
        unsigned int tbl_new_dis             : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_workmode_u;

/* define the union ddrc_cfg_workmode1_u */
typedef union {
    struct {
        /* 配置每个ddr沿的byteline使能。匹配phy的bytenum配置。 */
        unsigned int byte_en                 : 10;      /* [9:0] */
        /*
         * 是否处理target act命令，使能时会在收到target act命令后，它对应的bank没有被分配时，将分配这个bank，
         * 并在满足发送act条件时将act命令发出去。
         * 0：禁止
         * 1：使能
         * 注：target act规格也叫pre-act。
         */
        unsigned int tact_en                 : 1;       /* [10] */
        /*
         * 表示什么编码的命令为target act。
         * 注：target act规格也叫pre-act。
         */
        unsigned int tact_opcode             : 4;       /* [14:11] */
        /*
         * 命令队列中命令个数大于或等于此水线时产生反压信号，使上游不再发出target act命令。
         * 注：target act规格也叫pre-act。
         */
        unsigned int tact_level              : 6;       /* [20:15] */
        /*
         * dmc 返回resp的模式
         * 001：last模式 默认模式 一条命令只返回最后一个ddrburst的resp vld/last/first均最后一拍有效
         * 010：first模式 一条命令只返回第一个ddrburst的resp vld/last/first均第一拍有效
         * 100：muti模式一条命令第一个resp vld/first有效 最后一个resp vld/last有效 ddr4打开gbuf的joint_en时，
         * 必须配置成这种模式；ddr4_tdm模式必须配置成这种模式
         */
        unsigned int resp_type               : 3;       /* [23:21] */
        /*
         * 是否允许命令进控制器。
         * 1'b0: 不允许
         * 1'b1: 允许
         */
        unsigned int allow_cmdin             : 1;       /* [24] */
        /*
         * ddrx 3ds模式使能控制
         * 0：禁止
         * 1：使能
         * 注意：cke_share_map!=00时，不能同时打开fast_pd_en和force_pre_pd_en
         */
        unsigned int ddrx_3ds_en             : 1;       /* [25] */
        /*
         * wck使能扩展信号。
         * 1'b1：使能有效；
         * 1'b0：使能无效。
         */
        unsigned int wck_en_ext              : 4;       /* [29:26] */
        /*
         * bypass act 超频模式下优化开关。使能后，当que为空的时候会根据目前的奇偶拍选择对应的时间释放命令进入que。
         * 0：不使能；
         * 1：使能。
         * 注：gbuf+dmc超频下关闭该功能。
         */
        unsigned int bypass_act_opt          : 1;       /* [30] */
        /*
         * 在使能gbuf的时候强行关闭dmc的id/ad保序，避免cancel命令产生意想不到的结果
         * 0：默认关闭
         * 1：开启，强行关闭dmc的id/ad保序
         */
        unsigned int soft_idadcmp_dis        : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_workmode1_u;

/* define the union ddrc_cfg_rnkvol_u */
typedef union {
    struct {
        /*
         * 单片sdram列地址位宽配置。
         * 000：8 bit；
         * 001：9 bit；
         * 010：10 bit；
         * 011：11 bit；
         * 100：12 bit；
         * 其它保留。
         * 注意：ddrc不支持col地址小于8的器件（即32bit位宽，总容量64mbit的lpddr2器件）。
         */
        unsigned int mem_col                 : 3;       /* [2:0] */
        unsigned int reserved0               : 1;       /* [3] */
        /*
         * 单片sdram行地址位宽配置。
         * 000：11 bit；
         * 001：12 bit；
         * 010：13 bit；
         * 011：14 bit；
         * 100：15 bit；
         * 101：16 bit；
         * 110: 17 bit；
         * 111: 18 bit；
         */
        unsigned int mem_row                 : 3;       /* [6:4] */
        unsigned int reserved1               : 1;       /* [7] */
        /*
         * 单片sdram bank数。
         * 0：2 bank；
         * 1：4 bank；
         * 2：8 bank；
         * 3：16 bank；
         * 注意：这里是指每个bank group的bank的个数。
         */
        unsigned int mem_bank                : 2;       /* [9:8] */
        /*
         * 单片sdram bank group数。
         * 0：1个bank group；
         * 1：2个bank group；
         * 2：4个bank group；
         * 3：8个bank group。
         */
        unsigned int mem_bankgroup           : 2;       /* [11:10] */
        /*
         * ddrx 3ds器件单个物理rank的对应的逻辑rank数,hihbm或hbm配置为sid数目。
         * 0：1个逻辑rank；
         * 1：2个逻辑rank；
         * 2：4个逻辑rank；
         * 3：8个逻辑rank；
         * 4：16个逻辑rank；
         * 其余：保留
         * 注意：ddr4最大支持8个逻辑rank，ddr5最大支持16个逻辑rank，hihbm支持配置为1，hbm 根据具体颗粒配置为1或者2。
         */
        unsigned int lg_rank                 : 3;       /* [14:12] */
        /*
         * 每个rank group物理rank个数。
         * 0：1个物理rank；
         * 1：2个物理rank；
         * 2：4个物理rank；
         * 3：8个物理rank；
         */
        unsigned int rank                    : 2;       /* [16:15] */
        unsigned int reserved2               : 15;      /* [31:17] */
    } bits;

    unsigned int val;
} ddrc_cfg_rnkvol_u;

/* define the union ddrc_cfg_ddrmode0_u */
typedef union {
    struct {
        /*
         * 外部存储器类型。
         * 0100：ddr4；
         * 0101：ddr5；
         * 1000：lpddr4；
         * 1001：lpddr5；
         * 1110：hbm
         * 1111：rm-d
         * 其他：保留。
         */
        unsigned int dram_type               : 4;       /* [3:0] */
        /*
         * 存储数据总线位宽。
         * 00： 8bit；
         * 01： 16bit；
         * 10： 32bit；
         * 11： 64bit。
         */
        unsigned int mem_width               : 2;       /* [5:4] */
        /*
         * 【仅ddr5】当前模式下，是否根据写命令长度来判断dram是否执行rmw。
         * 0：长命令不触发读改写；
         * 1：长命令和短命令都触发读改写。
         * 例如ddr5x4器件，工作在bl32模式下配置为0，根据协议bl32 命令不会触发读改写。bl16则会。若ddr5x4器件，
         * 工作在bl16 otf模式下配置为1。长命令bl16与短命令bc8则均会触发颗粒内部rmw。ddr5x8 和x16模式下配置为0，
         * 长命令bl16不会触发颗粒内部rmw。
         */
        unsigned int otf_ind_rmw             : 1;       /* [6] */
        /*
         * in rank mirror功能使能，如果使能，一个rank内颗粒间可以mirror。
         * 0--不使能
         * 1--使能；
         */
        unsigned int rank_mirr               : 1;       /* [7] */
        /*
         * ddr5处于2n mode。
         * 0--非2n mode；
         * 1--2n mode。
         */
        unsigned int ddr5_2n_mode            : 1;       /* [8] */
        /*
         * 【仅ddr4/ddr5】
         * ddr4/ddr5判断写命令是否为mask write的模式。
         * 00：ddr4使用，没有mask
         * 01：保留，禁止配置
         * 10：保留，禁止配置。
         * 11：ddr5使用，仅看数据的mask，命令带的数据中有mask的则为mask write。
         */
        unsigned int wmsk_mode               : 2;       /* [10:9] */
        /*
         * 命令是否要开启row保序功能
         * 00：默认配置，不开启
         * 01：只有读命令需要开启row保序
         * 10：hihbm的bank保序规格，打开之后同bank的写写、读写命令会按照进入dmc的顺序执行
         * 11:保留待规格拓展
         */
        unsigned int cmd_row_order           : 2;       /* [12:11] */
        unsigned int reserved0               : 3;       /* [15:13] */
        /*
         * 【仅lp4支持】
         * 是否使用有row17的器件，使用的话在发act2命令时，需要用row地址17bit填命令编码，每个rank可以独立控制。
         * 1'b0: 不支持row17
         * 1'b1: 支持row17
         */
        unsigned int lp4_r17_en              : 4;       /* [19:16] */
        /*
         * 【仅lp4支持】
         * 使用有row17的器件时，act命令中原r18位置取1还是0。
         * 1'b0: r18位置取0值
         * 1'b1: r18位置取1值
         */
        unsigned int lp4_r18_high            : 1;       /* [20] */
        /*
         * ddr刷新模式选择，需要和器件的模式寄存器配置匹配：
         * 00--ddr4 fix1x模式，ddr5 normal模式；
         * 01--ddr4 fix2x模式，ddr5 fgr模式；
         * 其他--保留；
         */
        unsigned int aref_rate_mode          : 2;       /* [22:21] */
        /*
         * 配置工作在ddr4 tdm模式
         * 0--非ddr4 tdm模式；
         * 1--ddr4 tdm模式。
         */
        unsigned int ddr4_tdm                : 1;       /* [23] */
        /*
         * 是否不看dmie接口的加解扰通道的hit信息，bypass生效时，写命令不需要等加解扰信息到来就可以发，
         * 读命令的读数据返回dmc后不看加解扰信息，是否全部做加解扰看enc_level。
         * 0：禁止
         * 1：使能
         */
        unsigned int enc_bypass              : 1;       /* [24] */
        /*
         * enc_bypass使能时生效，表示所有经过dmc的命令是否做加解扰。
         * 0：全部不做加解扰
         * 1：全部做加解扰
         */
        unsigned int enc_level               : 1;       /* [25] */
        /*
         * hihbm的时候将控制器的act命令替换为act_2wl命令。使能这个模式的时候，dram row行数减半。
         * trrd trrdl trcdr trcdw等时序参数配置需要不同模式。
         * 0：不使能。
         * 1：使能。
         */
        unsigned int act_2wl_en              : 1;       /* [26] */
        /*
         * 写数据乱序分支的search_buf要不要打开乱序功能
         * 1：默认需要
         * 0:580 cpro打开了iecc的情况需要关闭
         */
        unsigned int dmie_en                 : 1;       /* [27] */
        /*
         * 【仅lp5支持】
         * 0:默认，act1加载trrd，act2随着act1发送
         * 1：act1可以提前发送，act2加载trrd，对纯读性能有好处
         */
        unsigned int act2_split_en           : 1;       /* [28] */
        unsigned int wdata_intv_en           : 1;       /* [29] */
        unsigned int reserved1               : 2;       /* [31:30] */
    } bits;

    unsigned int val;
} ddrc_cfg_ddrmode0_u;

/* define the union ddrc_cfg_ddrmode1_u */
typedef union {
    struct {
        /*
         * [仅lpddr5支持]
         * 使能wck always on模式，所有rank共用此配置。
         * 0：禁止
         * 1：使能
         */
        unsigned int wck_on                  : 1;       /* [0] */
        /*
         * [仅lpddr5支持]
         * 是否使能全0 pattern的write x功能，仅在非always on模式支持。
         * 0：禁止
         * 1：使能
         */
        unsigned int writex_en               : 1;       /* [1] */
        /*
         * [仅lpddr5支持]
         * 是否使能全1 pattern的write x功能，仅在非always on模式支持。
         * 0：禁止
         * 1：使能
         */
        unsigned int writex1_en              : 1;       /* [2] */
        unsigned int reserved0               : 1;       /* [3] */
        /*
         * [仅lpddr5支持]
         * write x的数据pattern。当前仅支持配置为全0。
         */
        unsigned int wrx_pattern             : 8;       /* [11:4] */
        /*
         * [仅lpddr5支持]
         * write x 1的数据pattern。当前仅支持配置为全1。
         */
        unsigned int wrx1_pattern            : 8;       /* [19:12] */
        unsigned int reserved1               : 3;       /* [22:20] */
        /*
         * 【仅lpddr5支持】
         * 是否使用cas广播模式。lp5 cas广播开启时不能disable bank，即tbl_disable要配为全0。
         * 0：不使用
         * 1：使用
         */
        unsigned int cas_bc_en               : 1;       /* [23] */
        /*
         * 【仅lpddr5支持】
         * 是否使用软件配置分支的wck full toggle pattern。
         * 0：不使用
         * 1：使用
         */
        unsigned int fulltog_en              : 1;       /* [24] */
        /*
         * 【仅lpddr5支持】
         * 是否将wckpst中不足1个ck的翻转mask掉。
         * 0：不使用
         * 1：使用
         */
        unsigned int wckpst_mask             : 1;       /* [25] */
        /*
         * 【仅lpddr5支持】
         * wck的sync_cnt即同步状态计数时，不能仲裁的周期是否用软件分支来控。
         * 0：不使用
         * 1：使用
         */
        unsigned int wck_invld_en            : 1;       /* [26] */
        /* wck_on模式下wck的后导扩展 */
        unsigned int wck_on_ext              : 3;       /* [29:27] */
        /* cas功能关闭扩展。 */
        unsigned int cas_off_ext             : 1;       /* [30] */
        unsigned int reserved2               : 1;       /* [31] */
    } bits;

    unsigned int val;
} ddrc_cfg_ddrmode1_u;

/* define the union ddrc_cfg_fsp_op_u */
typedef union {
    struct {
        /*
         * 当前工作的shadow寄存器选择
         * 00：shadow0寄存器；
         * 01：shadow1寄存器；
         * 10：shadow2寄存器；
         * 11：reserved。
         */
        unsigned int fsp_op                  : 2;       /* [1:0] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_fsp_op_u;

/* define the union ddrc_cfg_dimm_u */
typedef union {
    struct {
        unsigned int reserved0               : 1;       /* [0] */
        /*
         * dimm奇偶校验使能。
         * 1：使能；
         * 0：禁止。
         */
        unsigned int parity_en               : 1;       /* [1] */
        /*
         * 根据dimm的要求配置是否要延一个cycel.
         * 0:表示parity_in信号不延时；
         * 1:表示parity_in信号延时一个cycle。
         */
        unsigned int par_dly                 : 1;       /* [2] */
        /*
         * ddr5 rcd处理ca总线时，是否在sdr模式。
         * 0--非sdr模式；
         * 1--sdr模式。
         */
        unsigned int rcd_sdr_mode            : 1;       /* [3] */
        /*
         * dimm多rank共享模式。
         * 3:rank0,3共享1个cke管脚，
         * rank1,2共享1个cke管脚；
         * 2：rank0,2共享1个cke管脚，rank1,3共享1个cke管脚；
         * 1：rank0,1共享1个cke管脚，rank2,3共享1个cke管脚；
         * 0：每个rank单独1个cke管脚；
         * 其它保留。
         * 注意：ddr4非3ds rank_disable配置为8'h00或8'hf0的场景下需要配置为2，其余场景固定配置为0。
         * ddr5非3ds、ddr4/ddr5 3ds场景下固定配置为0.
         * 注意：cke_share_map!=0时，不能同时打开fast_pd_en和force_pre_pd_en
         */
        unsigned int cke_share_map           : 2;       /* [5:4] */
        unsigned int reserved1               : 15;      /* [20:6] */
        /*
         * ddr dimm rank间时序参数间隔是否区分不同dimm。
         * 0：不区分，
         * 1：将rank分为两个dimm。rank编号最高bit为dimm编号。
         */
        unsigned int dimm_rnk_tim_en         : 1;       /* [21] */
        /*
         * [仅ddr5 dimm支持]
         * ddr5 rdimm场景使能。
         * 0：非ddr5 rdimm;
         * 1：ddr5 rdimm。
         */
        unsigned int ddr5_rdimm_en           : 1;       /* [22] */
        /*
         * [仅ddr4 dimm支持]
         * ddr4 rdimm场景使能。
         * 0：非ddr4 rdimm;
         * 1：ddr4 rdimm。
         */
        unsigned int ddr4_rdimm_en           : 1;       /* [23] */
        unsigned int reserved2               : 8;       /* [31:24] */
    } bits;

    unsigned int val;
} ddrc_cfg_dimm_u;

/* define the union ddrc_cfg_ofreq_u */
typedef union {
    struct {
        /* tick信号在power down状态下是否也常开。 */
        unsigned int ofreq_tick_on           : 1;       /* [0] */
        unsigned int reserved                : 31;      /* [31:1] */
    } bits;

    unsigned int val;
} ddrc_cfg_ofreq_u;

/* define the union ddrc_his_casoff_cfg_u */
typedef union {
    struct {
        /* 适配cas off后的wck的toggle时间。 */
        unsigned int casoff_tim_en           : 1;       /* [0] */
        /*
         * cas广播状态结束的选择开关。
         * 0：表示广播的主rank在同步状态结束时副rank还未发读写请求则结束广播状态
         * 1：表示被广播的rank在发出读写后再结束广播状态
         */
        unsigned int casoff_opt              : 1;       /* [1] */
        /* 适配进pd后，wck的toggle时间。 */
        unsigned int pd_wck_ext              : 1;       /* [2] */
        unsigned int reserved                : 29;      /* [31:3] */
    } bits;

    unsigned int val;
} ddrc_his_casoff_cfg_u;

/* define the union ddrc_cfg_dmclvl_u */
typedef union {
    struct {
        /*
         * dmc中，命令寄存器fifo的深度。
         * 0x1～0x20： 合法值（最大不超过宏定义）
         * 其它保留。
         * 注意：默认值为dmc que有配置深度。即该默认值会随着具体项目的配置不同而不同。
         */
        unsigned int que_level               : 8;       /* [7:0] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_dmclvl_u;

/* define the union ddrc_cfg_timeout0_u */
typedef union {
    struct {
        /*
         * 是否使能adapt和timeout计数。
         * 0：使能
         * 1：禁止
         */
        unsigned int tout_dis                : 1;       /* [0] */
        /*
         * 是否使能qos方案二，即命令timeout以后不存在更高优先级的命令才提timeout请求。
         * 这种配置下，adapt不再提示优先级，而是作为timeout计数的放大倍数。
         * 0：禁止
         * 1：使能
         */
        unsigned int tout_less_pri           : 1;       /* [1] */
        unsigned int reserved0               : 6;       /* [7:2] */
        /*
         * timeout水线使能。
         * 0：禁止；
         * 1：使能。
         */
        unsigned int tout_level_en           : 1;       /* [8] */
        /* 允许的同时timeout命令个数水线，timeout的命令个数达到此水线后，会停掉adapt和timeout的计数器，
         * 直到当前所有timeout的命令都走掉后再放开adapt和timeout计数。 */
        unsigned int tout_level              : 6;       /* [14:9] */
        /*
         * 是否关闭dmc的绿色通道功能，若打开绿色通道功能。
         * 0：优先级最高（cmd_pri为0）的命令表示绿色通道的命令，进入dmc后按照timeout命令处理。
         * 1：关闭绿色通道功能，dmc会将所有命令cmd_pri进行+1。所有命令都不会再进入dmc后立即timeout。
         */
        unsigned int green_path_dis          : 1;       /* [15] */
        unsigned int reserved1               : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_timeout0_u;

/* define the union ddrc_cfg_qos_u */
typedef union {
    struct {
        unsigned int reserved0               : 8;       /* [7:0] */
        /* 优先级adapt的基础计数器的放大值，它计数到以后触发smallcnt计数，4bit的smallcnt计数到4'hf后触发adapt计数 */
        unsigned int adpt_zoom               : 8;       /* [15:8] */
        /*
         * 在qos2方案中，对realtime（rt）命令的timeout策略进行调整，rt类型的命令计到timeout后，
         * 不看队列中是否有更高优先级命令，它可以直接timeout。
         * 0x1：打开此功能
         * 0x0：关闭此功能
         */
        unsigned int cmd_rt_en               : 1;       /* [16] */
        /*
         * 配置realtime（rt）命令类型。
         * 在qice总线上支持4个虚拟通道，其中有一个通道为rt类型的，这种类型的命令在dmc中调度时要保证其timeout时间，
         * 计到timeout之后要马上被调度。
         */
        unsigned int cmd_rt_type             : 2;       /* [18:17] */
        unsigned int reserved1               : 13;      /* [31:19] */
    } bits;

    unsigned int val;
} ddrc_cfg_qos_u;

/* define the union ddrc_cfg_rhit_u */
typedef union {
    struct {
        /*
         * 是否使能rowhit打断。
         * 0：禁止
         * 1：使能
         */
        unsigned int rhit_break_en           : 1;       /* [0] */
        /* rowhit打断的水线。当同bank不同行存在命令时，当前行已经连续执行了超过此水线的命令个数，那么强制打断当前行的执行。 */
        unsigned int rhit_break_level        : 7;       /* [7:1] */
        unsigned int reserved                : 24;      /* [31:8] */
    } bits;

    unsigned int val;
} ddrc_cfg_rhit_u;

/* define the union ddrc_cfg_page0_u */
typedef union {
    struct {
        /*
         * ppc的阀值。
         * 注意：在使能page_adpt_en前配置此阈值，且勿配成0，因为配成0无实际意义。实际使用值为配置值的16倍。
         */
        unsigned int page_ppc_th             : 8;       /* [7:0] */
        /*
         * opc的阀值。
         * 注意：在使能page_adpt_en前配置此阈值，且勿配成0，因为配成0无实际意义。实际使用值为配置值的16倍。
         */
        unsigned int page_opc_th             : 8;       /* [15:8] */
        /* 自适应page统计窗口大小。实际使用值为配置值的16倍。 */
        unsigned int page_win_size           : 8;       /* [23:16] */
        /*
         * 自适应page的计数模式。
         * 1：表示所有命令都计入窗口；
         * 0：表示只有opc/ppc命令计入窗口。
         */
        unsigned int page_win_mode           : 1;       /* [24] */
        /*
         * table回收机制开关。当某个tg全部被占用后，que中存在无法获得的table的命时，table竹筒precharge一个空act的位置。
         * 0：关闭table主动回收。
         * 1：打开table主动回收。
         */
        unsigned int tbl_recyc               : 1;       /* [25] */
        /*
         * table判断需要发送precharge命令时是否需要唤醒对应的rank。
         * 0：不需要；
         * 1：需要；
         */
        unsigned int tbl_pd_pre_en           : 1;       /* [26] */
        /*
         * table判断需要发送act命令时是否需要唤醒对应的rank。
         * 0：不需要；
         * 1：需要；
         */
        unsigned int tbl_pd_act_en           : 1;       /* [27] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_page0_u;

/* define the union ddrc_cfg_page1_u */
typedef union {
    struct {
        /*
         * open page延时控制：
         * 0x0：禁止open page功能；
         * 0x1~0x3fff：open page延时时间。
         * 注意：ddrc_cfg_workmode.apre_en使能时，open page功能失效
         */
        unsigned int openpage_time           : 14;      /* [13:0] */
        unsigned int reserved                : 18;      /* [31:14] */
    } bits;

    unsigned int val;
} ddrc_cfg_page1_u;

/* define the union ddrc_tbl_dis_u */
typedef union {
    struct {
        /*
         * table slt掩码，配置为1，对应的那个位置talbe不分配给命令使用。
         * 禁止某一个group中全部slt进行disable，会导致dmc挂死。
         * lp5 cas广播开启时（cas_bc_en）不能disable bank，即tbl_disable要配为全0。
         */
        unsigned int tbl_disable             : 32;      /* [31:0] */
    } bits;

    unsigned int val;
} ddrc_tbl_dis_u;

/* define the union ddrc_cfg_group0_u */
typedef union {
    struct {
        /*
         * 是否使能读写group。
         * 0：禁止
         * 1：使能
         */
        unsigned int grp_rw_en               : 1;       /* [0] */
        /*
         * 是否在切到下一个group后将上一个group中rowhit的命令打断。不支持动态配置。
         * 0：禁止
         * 1：使能
         */
        unsigned int grp_break_rhit          : 1;       /* [1] */
        unsigned int reserved0               : 6;       /* [7:2] */
        /* 在读group连续执行的低水线，到达后且写累积到cmd_wlevelh水线考虑切到写。 */
        unsigned int serial_rlevell          : 7;       /* [14:8] */
        /* 当前分组满足wlevelh和rlevell条件时若读命令也小于该配置值，则判定为满足切组条件。反之不切组。 */
        unsigned int rlevel_r2w              : 7;       /* [21:15] */
        /*
         * 当前分组不满足wlevell但是满足serial_wlevell条件时若总命令数小于该配置值，则判定为满足切组条件。反之不切组。
         * 只在hihbm模式下使用该参数。其他协议不看这个条件。
         */
        unsigned int alevel_w2r              : 7;       /* [28:22] */
        unsigned int reserved1               : 3;       /* [31:29] */
    } bits;

    unsigned int val;
} ddrc_cfg_group0_u;

/* define the union ddrc_cfg_group1_u */
typedef union {
    struct {
        /* 进入group的总的命令水线。退组水线须小于进组水线。 */
        unsigned int engrp_level             : 7;       /* [6:0] */
        /* 退出group的总的命令水线。退组水线须小于进组水线。 */
        unsigned int exgrp_level             : 7;       /* [13:7] */
        /* rank切了这么多次都未切到当前rank，下次优先切到此rank */
        unsigned int switch_level            : 7;       /* [20:14] */
        /* 在读group连续执行的读水线，到达后且有可执行的写，则考虑切到写。 */
        unsigned int serial_rlevelh          : 7;       /* [27:21] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_group1_u;

/* define the union ddrc_cfg_group2_u */
typedef union {
    struct {
        /* 写命令连续执行的水线下限值，执行写命令超过此值且写命令少于cmd_wlevell，考虑切到读group */
        unsigned int serial_wlevell          : 7;       /* [6:0] */
        /* 写命令连续执行的水线上限值，执行写命令超过此值，有读命令时切到读group */
        unsigned int serial_wlevelh          : 7;       /* [13:7] */
        /* queue中写命令水线下限值，写命令个数达到此值且执行了serial_wlevell条写命令，考虑切到读group */
        unsigned int cmd_wlevell             : 7;       /* [20:14] */
        /* queue中写命令水线上限值，写命令个数超过此值时，考虑从读切到写group */
        unsigned int cmd_wlevelh             : 7;       /* [27:21] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_group2_u;

/* define the union ddrc_cfg_group3_u */
typedef union {
    struct {
        /*
         * 读命令强行切rank功能
         * 0：不使能
         * 1：开启，当某一个rank的读命令数量大于配置水线切不是当前读组正在执行的rank的时候强行切换
         *    需要配合打开grp_break_rhit开关一起用
         */
        unsigned int rcmd_rank_switch_en     : 1;       /* [0] */
        /*
         * 读命令强行切rank的水线
         * 当某一个rank的读命令达到该水线
         * 并且正在执行的rank非此rank的时候，如果配置了强行切rank可以切换
         */
        unsigned int rcmd_rank_switch        : 7;       /* [7:1] */
        /*
         * 当硬件判断row-hit率高的时候，读切写的水线。
         * 读命令小于此水线切成写组
         */
        unsigned int cmd_rlevell             : 7;       /* [14:8] */
        /*
         * 当硬件判断row-hit率高的时候，写切读的水线。
         * 读命令大于此水线切成读组
         */
        unsigned int cmd_rlevelh             : 7;       /* [21:15] */
        unsigned int reserved                : 10;      /* [31:22] */
    } bits;

    unsigned int val;
} ddrc_cfg_group3_u;

/* define the union ddrc_cfg_hardware_rhit_u */
typedef union {
    struct {
        /*
         * 是否开启硬件自动识别rhit率
         * 1：开启
         * 0：关闭
         */
        unsigned int hardware_rhit_en        : 1;       /* [0] */
        /*
         * 读写命令的窗口
         * 100:100个读写命令为一个窗口
         */
        unsigned int rhit_rw_cmd_num         : 12;      /* [12:1] */
        /*
         * 在读写命令窗口里面act命令的水线
         * 100：比如act命令超过100个认为是高rhit率
         */
        unsigned int rhit_act_cmd_num        : 12;      /* [24:13] */
        unsigned int reserved                : 7;       /* [31:25] */
    } bits;

    unsigned int val;
} ddrc_cfg_hardware_rhit_u;

/* define the union ddrc_cfg_adptpd0_u */
typedef union {
    struct {
        /*
         * 每次退出pd时将处于pd状态的时间与寄存器ddrc_cfg_adptpd2~ddrc_cfg_adptpd4中配置的几个水线进行比较，
         * 根据比较结果对pd_adpt_cnt进行加或减操作，pd_adpt_cnt的计数值与初始值偏移大于等于pd_adpt_cnt_th时会进行档位切换。
         * 0：偏移大于等于1时进行档位切换；
         * 1~0xff：偏移大于等于n时进行档位切换。
         * 注意：func降频功能开启后配置值对应2n个时钟周期。如：0x01:偏移大于等于2时进行档位切换。
         */
        unsigned int pd_adpt_cnt_th          : 8;       /* [7:0] */
        /*
         * 选择某一个rank为基准进行pd状态监控:
         * 0x0:rank0做为master rank
         * …
         * 0x7:rank7做为master rank
         */
        unsigned int pd_master_sel           : 3;       /* [10:8] */
        unsigned int reserved                : 21;      /* [31:11] */
    } bits;

    unsigned int val;
} ddrc_cfg_adptpd0_u;

/* define the union ddrc_cfg_adptpd1_u */
typedef union {
    struct {
        /*
         * 自适应pd下调的周期数。
         * pd_prd_down应该不大于pd_prd。
         * 当pd_prd_down配置为0时，只在预设档位和慢速档位之间切换。
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 下调2个周期。
         */
        unsigned int pd_prd_down             : 14;      /* [13:0] */
        /*
         * 自适应pd上调的周期数。
         * 当pd_prd_up配置为0时，只在预设档位和快速档位之间切换。
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 上调2个周期。
         */
        unsigned int pd_prd_up               : 14;      /* [27:14] */
        unsigned int reserved                : 4;       /* [31:28] */
    } bits;

    unsigned int val;
} ddrc_cfg_adptpd1_u;

/* define the union ddrc_cfg_adptpd2_u */
typedef union {
    struct {
        /*
         * 处于pd状态时间的2级上水线，
         * inpd_thup_lv2<inpd_thup_lv3               注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int inpd_thup_lv2           : 16;      /* [15:0] */
        /* 处于pd状态时间的3级上水线               注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int inpd_thup_lv3           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_adptpd2_u;

/* define the union ddrc_cfg_adptpd3_u */
typedef union {
    struct {
        /*
         * 处于pd状态时间的1级下水线，
         * inpd_thup_lv1>inpd_thdown_lv1>inpd_thdown_lv2
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int inpd_thdown_lv1         : 16;      /* [15:0] */
        /*
         * 处于pd状态时间的1级上水线，
         * inpd_thdown_lv1<inpd_thup_lv1<inpd_thup_lv2
         * 注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int inpd_thup_lv1           : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_adptpd3_u;

/* define the union ddrc_cfg_adptpd4_u */
typedef union {
    struct {
        /* 处于pd状态时间的3级下水线                注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。 */
        unsigned int inpd_thdown_lv3         : 16;      /* [15:0] */
        /*
         * 处于pd状态时间的2级下水线，
         * inpd_thdown_lv2>inpd_thdown_lv3              注意：func降频功能开启后配置值代表的周期数变为2倍。如：0x01: 2个周期。
         */
        unsigned int inpd_thdown_lv2         : 16;      /* [31:16] */
    } bits;

    unsigned int val;
} ddrc_cfg_adptpd4_u;

/* define the union ddrc_cfg_cmd2t_u */
typedef union {
    struct {
        /*
         * [仅ddr4支持]
         * ddr 命令线2t timing 模式。
         * 1：使能；
         * 0：禁止。
         * 注意，只对ddr4有效，其他模式下必须配置为0。配置为1时，命令延时会增加1拍。
         * 当mddrc代码配置为sdr模式时，必须要在系统中产生合适的tdm_en信号，否则此功能不能使用；当代码配置为hdr模式时，可以使用。
         */
        unsigned int cmd_2t_en               : 1;       /* [0] */
        /*
         * 2t时序使能的时候，cs信号放在ac信号的前一拍还是后一拍选择。
         * 1'b0:后一拍；
         * 1'b1:前一拍；
         * 注意：仅支持sdr模式。非sdr模式配置为0。
         */
        unsigned int cs_2t_pos               : 1;       /* [1] */
        unsigned int reserved                : 30;      /* [31:2] */
    } bits;

    unsigned int val;
} ddrc_cfg_cmd2t_u;

#endif /* __DMC_REG_OPE0_C_UNION_DEFINE2_H__ */