// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDRC EXMBIST header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DDR_1712_MBT_H__
#define __DDR_1712_MBT_H__

#include <hi309x_common.h>
#include "ddr2.h"

typedef struct {
    u32 row_bits;
    u32 col_bits;
    u32 bank_bits;
    u32 width;
    u32 ecc_on;
    u32 dual_ch_en;
    u32 broadcast_mode;
    u32 exmbist_ch_sel; /* only for dual channel */
    u32 pattern_val;
    u32 is_interleave;
    u32 intlv_mode;
    u32 intlv_bits;
    u32 stop_on_err_en;
    u32 stop_on_err_cnt;
    u32 base_addr_step_en;
    u32 base_addr_step_type;
    u32 base_addr_step;
    u32 addr_start;
    u32 addr_end;
    u32 algo_id;
    u32 is_memclr;
    u32 cfg_workmode;
    u32 rasc_ctrl_mode;
    u32 cfg_ddrvmode;
    u32 cfg_topmode;
    u32 cfg_scramb;
    u32 tbl_dis;
    u32 is_memclr_ecc;
    u32 rank;
} exmbist_param_s;

typedef enum {
    EXMBIST_ALGO_RW = 0,
    EXMBIST_ALGO_3STEP,
    EXMBIST_ALGO_PRBS,
    EXMBIST_ALGO_SELF_CHK,
    EXMBIST_ALGO_MARCH_IC,
    EXMBIST_ALGO_MEMCLR,
    EXMBIST_ALGO_MSCAN,
    EXMBIST_ALGO_ADDR_PRBS,
    EXMBIST_ALGO_DATA_PRBS,
    EXMBIST_ALGO_RD,
    EXMBIST_ALGO_MARCH_C,
    EXMBIST_ALGO_MARCH_G,
    EXMBIST_ALGO_BUTTERFLY,
    EXMBIST_ALGO_SURROUND,
    EXMBIST_ALGO_MARCH_RAW,
    EXMBIST_ALGO_MARCH_SL,
    EXMBIST_ALGO_MARCH_SS,
    EXMBIST_ALGO_MARCH_LA,
    EXMBIST_ALGO_MARCH_U,
    EXMBIST_ALGO_MARCH_LR,
    EXMBIST_ALGO_MARCH_SR,
    EXMBIST_ALGO_CHECKBOARD,
    EXMBIST_ALGO_END,
} ddr_exmbist_algo_e;

typedef enum {
    MBT_CMD_FULL_RST = 0,
    MBT_CMD_HALF_RST,
    MBT_CMD_SET_ADDR_RANGE = 0x11,
    MBT_CMD_SET_ROW_COL_BANK_BITS,
    MBT_CMD_SET_BASE_PAT,
    MBT_CMD_SET_ALT_PAT,
    MBT_CMD_SET_REPEAT_CNT,
    MBT_CMD_SET_DIAG_CNT,
    MBT_CMD_SET_LOOP_EN,
    MBT_CMD_SET_ITL,
    MBT_CMD_SET_COMP_MSK,
    MBT_CMD_LOAD_INST = 0x20,
    MBT_CMD_LOAD_CNT,
    MBT_CMD_DIAG_FIFO_ADVANCE = 0x26,
    MBT_CMD_SEL_PRBS = 0x27,
    MBT_CMD_SET_ADDR_PRBS_SEED = 0x28,
    MBT_CMD_SET_ALT_FIX_ADDR = 0x30,
    MBT_CMD_BASE_ADDR_STEP = 0x34,
    MBT_CMD_WDATA_MASK = 0x35,
    MBT_CMD_WDATA_MASK_DATA = 0x38,
    MBT_CMD_SET_DATA_PRBS_ADDR_RANGE = 0x3A,
    MBT_CMD_SET_STOP_ON_ERR,
    MBT_CMD_GET_DIAG_ADDR = 0x80,
    MBT_CMD_GET_DIAG_ACTUAL,
    MBT_CMD_GET_DIAG_EXP,
    MBT_CMD_GET_FAIL_CNT,
} mbt_cmd_write_e;

typedef enum {
    MBT_CMD_RD_FULL_RST = 0x40,
    MBT_CMD_RD_HALF_RST,
    MBT_CMD_RD_SET_ADDR_RANGE,
    MBT_CMD_RD_SET_ROW_COL_RANK_BITS,
    MBT_CMD_RD_SET_BASE_PAT,
    MBT_CMD_RD_SET_ALT_PAT,
    MBT_CMD_RD_SET_REPEAT_CNT,
    MBT_CMD_RD_SET_DIAG_CNT,
    MBT_CMD_RD_SET_LOOP_EN,
    MBT_CMD_RD_SET_ITL,
    MBT_CMD_RD_SET_COMP_MSK,
    MBT_CMD_RD_LOAD_INST,
    MBT_CMD_RD_LOAD_CNT,
    MBT_CMD_RD_SEL_PRBS = 0x52,
    MBT_CMD_RD_SET_ADDR_PRBS_SEED,
    MBT_CMD_RD_SET_ALT_FIX_ADDR = 0x55,
    MBT_CMD_RD_SET_WDATA_MASK_DATA = 0x5d,
    MBT_CMD_RD_SET_DATA_PRBS_ADDR_RANGE = 0x5f,
    MBT_CMD_RD_SET_STOP_ON_ERR,
    MBT_CMD_GET_DIAG_FIRST_ADDR0 = 0x80,
    MBT_CMD_GET_DIAG_LAST_ADDR = 0x8a,
} mbt_cmd_read_e;

#define THREE_STEP_SHT              9
#define THREE_STEP_SHT_LEN          3
#define THREE_STEP_ADDR_LEN         2
#define WDATA_MSK_LEN               3
#define PATTERN_LEN                 20
#define ADDR_LEN                    2
#define DIAG_FIFO_LAST              6

#define CMD_DELAY   0xFFFFFFFF

/* 保留内存中用于记录DDR初始化、自检结果的起始地址 */
#define DDR_RSV_MEM_START       (0x84804000)
#define DDR_RSV_MEM_BIST_RESULT (DDR_RSV_MEM_START + 0x4)
#define DDR_RSV_MEM_INIT_RESULT (DDR_RSV_MEM_START + 0x8)


s32 dram2_exmbist(exmbist_param_s *param);
u32 ddrc_data_field_clear(u32 rank);
void ddrc2_exmbist_on(void);
u32 get_mbt_max_addr(u32 bank, u32 row, u32 col, u32 itl_en);
u32 get_ddr_max_bank_bit(void);
s32 get_ddr_exmbist_result(void *user_data_addr, u32 *user_data_len);
void dram2_exmbist_exec_cmd(u32 cmd_set, u32 *din, u32 din_len);
s32 dram2_exmbist_check_result(int stg);
#endif
