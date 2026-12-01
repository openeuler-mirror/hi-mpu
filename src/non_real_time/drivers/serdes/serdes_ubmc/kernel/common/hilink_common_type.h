// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: this file is define hilink common type for all hilink type
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef HILINK_COMMON_TYPE_H
#define HILINK_COMMON_TYPE_H

#include "osal.h"
#include "hilink_ubmc_api.h"

/* CS cfg info */
typedef struct {
    u8 init_type;            /* init_type: value is specified by hilink_init_type_e */
    u8 serdes_rate;          /* rate */
    u8 ref_clock_sel;        /* refclk_id used by cs: 0-refclk0 or 1-refclk1 */
    hilink_ssc_type_e ssc_type;
    hilink_use_mode_e use_mode;
} hilink_cs_use_s;

/* DS cfg info */
#define HILINK_DS_RSV_BYTE_NUM 2
typedef struct {
    u8 tx_rate;            /* rate */
    u8 rx_rate;            /* rate */
    u8 slave_en;           /* master/slave mode select: 0-master or 1-slave */
    u8 tx_cs_sel;          /* pll_id used by tx */

    u8 rx_cs_sel;          /* pll_id used by tx */
    u8 tx_pn;
    u8 rx_pn;
    u8 tx_bitorder;

    u8 rx_bitorder;
    u8 rxtermfloating;
    u8 rsv[HILINK_DS_RSV_BYTE_NUM];
    hilink_tx_para_s tx_cfg;
    hilink_rx_para_s rx_cfg;
    hilink_pam_mode_e pam_mode;
    hilink_use_mode_e use_mode;
} hilink_ds_use_s;

#define HILINK_MACRO_INIT_RSV_BYTE_NUM 3
/* Init data for internal use */
typedef struct {
    u32 system_clk_khz;
    void *eye_lock;
    void *handle;
    hilink_cs_use_s cs_info[HILINK_SERDES_MAX_CS_NUM];
    hilink_ds_use_s ds_info[HILINK_SERDES_MAX_DS_NUM];
    u8 app_mode;
    u8 rsv[HILINK_MACRO_INIT_RSV_BYTE_NUM]; /* reserved parameter: flexibly specified based on
                                                the application scenario of the chip. */
} hilink_macro_init_s;

/*
 * hilink initial state machine.
 */
typedef enum {
    GLB_PRO_OPCODE_CS_RTB     = 0,  /* 920B & 920F H32 use */
    GLB_PRO_OPCODE_RATE_SW_PREPARE, /* 920B use */
    GLB_PRO_OPCODE_FCW_CFG,         /* 920F use */
    GLB_PRO_OPCODE_FCW_ENABLE,      /* 920F use */
    GLB_PRO_OPCODE_MRSTB,           /* 920F H60 use */
} serdes_glb_pro_opcode_e;

/* Chip info define */
typedef u32 (* serdes_write_reg)(u32 chip_id, u32 macro_id, u32 reg_addr, u32 value);
typedef u32 (* serdes_read_reg)(u32 chip_id, u32 macro_id, u32 reg_addr, u32 *value);
typedef u32 (* serdes_fw_load)(u32 chip_id, u32 macro_id, u32 reg_addr, u32 fw_type);
typedef u32 (* serdes_glb_process)(u32 chip_id, u32 macro_id, u32 opcode, void *param0, void *param1);

typedef struct {
    serdes_fw_load fw_load;             /* Function: hilink fw load. When it value is NULL,
                                            FW loading from internal of SDK */
    hilink_serdes_model_e hilink_model; /* Hilink model maybe different between macros */

    u8 ss_macro_flag;               /* The macro has SS modlue or not */
    u8 cs_num;                      /* The count of CS or PLL: Max count is defined by HILINK_SERDES_MAX_CS_NUM */
    u8 ds_num;                      /* The count of DS: Max count is defined by HILINK_SERDES_MAX_DS_NUM */
    u8 available_ds_mask;
    u8 ds_id_north_cs;              /* Used to power up/down wiclk */
} chip_macro_info_s;

typedef struct {
    chip_macro_info_s *macro_info;      /* all macro info */
    u32 macro_num;
    u8 *savemem_space;               /* savemem space */
    serdes_glb_process glb_process;
} chip_serdes_info_s;

/* Chip_SerDes info comprehensive definition, used for parameter unified processing */
typedef struct {
    u8 chip_id;
    u8 macro_id;
    u8 csds_id;                       /* cs_id or ds_id, not used at the same time */
    chip_serdes_info_s *serdes_info;
} chip_info_s;

#define DUMP_BUFFER_RSVD_LEN_SERDES 532
/*
 * hilink initial state machine.
 */
typedef enum {
    HILINK_INIT_FSM_START           = 0, /* 0x0:INIT_FSM_START ，初始状态，未上电； */
    HILINK_INIT_FSM_ROM_PWRDB_DONE,      /* 0x1:INIT_FSM_ROM_PWRDB_DONE, macropwrdb设置1等done成功； */
    HILINK_INIT_FSM_ROM_CALIB_DONE,      /* 0x2:INIT_FSM_ROM_CALIB_DONE, ROM配置第29步等TOP_FSM_DONE_API为1成功； */
    HILINK_INIT_FSM_ROM_CALIB_FAIL,      /* 0x3:INIT_FSM_ROM_CALIB_FAIL,ROM配置第29步等TOP_FSM_DONE_API为1失败； */
    HILINK_INIT_FSM_CLK_ROUTE,           /* 0x4:INIT_FSM_CLK_ROUTE，时钟路由配置； */
    HILINK_INIT_FSM_MACRO_UP,            /* 0x5:INIT_FSM_MACRO_UP，macro 上电； */
    HILINK_INIT_FSM_LOAD_FW,             /* 0x6:INIT_FSM_LOAD_FW，macro加载FW； */
    HILINK_INIT_FSM_PRE_CFG,             /* 0x7:INIT_FSM_PRE_CFG，macro初始化校准前配置； */
    HILINK_INIT_FSM_CALIB,               /* 0x8:INIT_FSM_CALIB，macro初始化校准； */
    HILINK_INIT_FSM_POST_CFG,            /* 0x9:INIT_FSM_POST_CFG，macro初始化校准后配置； */
    HILINK_INIT_FSM_INIT_DONE,           /* 0xA:INIT_FSM_INIT_DONE，macro初始化完成； */
} hilink_init_fsm_e;

#endif
