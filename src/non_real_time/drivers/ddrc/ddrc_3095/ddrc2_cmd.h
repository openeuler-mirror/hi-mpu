// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ddrc2 driver cmd header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _DDRC2_CMD_H
#define _DDRC2_CMD_H

#include "msg_scmi.h"
#include "msg_scm3_user_api.h"
#include "msg_mailbox.h"

/* ddr eye related */
#define MAX_RANK                    0x2
#define MAX_BYTE                    0x2
#define MAX_BIT                     0x8
#define BDL_WIDTH_MODE_END          0x2
#define MAX_DIR                     0x2
#define MAX_DLY_SIZE                0x2
#define PHY_DX_DLY_SCAN_STEP        0x8
#define COMPRESS_LEN                0x8
#define VREF_STEP                   0x4
#define MAX_DLY_RANGE               0x100
#define MAX_VREF                    0x100
#define EYE_SCAN_VREF_LEN           ((MAX_VREF) / (VREF_STEP))
#define EYE_SCAN_BDL_LEN            ((MAX_DLY_RANGE) / (PHY_DX_DLY_SCAN_STEP) / (COMPRESS_LEN))

/* ddr refresh related */
#define get_trfc_ab(param) (get_bits(param, 21, 11))
#define get_trfc_pb(param) (get_bits(param, 11, 10))
#define get_trp_ab(param) (get_bits(param, 7, 11))
#define get_trp_pb(param) (get_bits(param, 18, 9))

/* ddr ca margin related */
#define DDRPHY_ACDQ_MAX_NUM         32

/* ddr retrain related */
#define ZQ_CAL_FSM_END 4
#define DDRPHY_AC_BLOCK_MAX_NUM 8
#define DDRPHY_DX_BLOCK_MAX_NUM 10
#define RT_LOG_RANK_MAX_NUM 2
#define DDRPHY_BT_MAX_NUM   10
#define DDRPHY_DX_BLOCK_DMY_MAX_NUM 0x2
#define DDRPHY_DX_BLOCK_DQ_MAX_NUM 0x8
#define DDRPHY_DX_BLOCK_DM_MAX_NUM 0x1

#define DDRPHY_REG_ADDR 0x18b00000
#define RETRAIN_SUCCESS_STATUS_API 0x2
#define APP_FW_CTRL_API_BASE     (0xecf60)
#define APP_FW_CTRL_API_CSR19_REG (APP_FW_CTRL_API_BASE + 0x4c)
#define APP_FW_CTRL_API_CSR20_REG (APP_FW_CTRL_API_BASE + 0x50)
#define APP_FW_CTRL_API_CSR21_REG (APP_FW_CTRL_API_BASE + 0x54)
#define REG_OFFSET 4

typedef struct {
    u32 dly_margin[MAX_RANK][MAX_BYTE][MAX_BIT][BDL_WIDTH_MODE_END][MAX_DIR][MAX_DLY_SIZE];
    u32 vref_margin[MAX_RANK][MAX_BYTE][MAX_BIT][BDL_WIDTH_MODE_END][MAX_DIR];
} EYE_SCAN_RESULT_S;

typedef struct {
    msg_user_head_s sec_cmd_head;
    EYE_SCAN_RESULT_S ddr_margin;
    u16 crc_16;
} __attribute__((packed)) ddrc_margin_cmd_s;

typedef struct {
    u32 exmbist_result;
    u32 exmbist_bitmap;
} ddr_exmbist_result_s;

typedef struct {
    msg_user_head_s sec_cmd_head;
    u32 exmbist_result;
    u32 exmbist_bitmap;
    u16 crc_16;
} __attribute__((packed)) ddrc_exmbist_cmd_s;

typedef struct {
    u32 trp_ab;
    u32 trp_pb;
    u32 trfc_ab;
    u32 trfc_pb;
} DDRC_REFRESH_PARAM_S;

typedef struct {
    u8 rank;
    u8 bit;
} ddrphy_param_s;

typedef struct {
    ddrphy_param_s param;
    u8 result_perbit[EYE_SCAN_VREF_LEN][EYE_SCAN_BDL_LEN];
} phy_eyescan_result_perbit_s;

typedef struct {
    msg_user_head_s sec_cmd_head;
    u8 result_perbit[EYE_SCAN_VREF_LEN][EYE_SCAN_BDL_LEN];
    u16 crc_16;
} __attribute__((packed)) phy_eyescan_cmd_s;

typedef struct {
    u32 ca_margin_width[DDRPHY_ACDQ_MAX_NUM];
} CA_MARGIN_RESULT_S;

typedef struct {
    msg_user_head_s sec_cmd_head;
    CA_MARGIN_RESULT_S ddr_ca_margin;
    u16 resp_code;
    u16 crc_16;
} __attribute__((packed)) ddrc_ca_margin_cmd_s;

typedef struct {
    u32 is_multi;
    u32 sys_addr;
} ecc_err_inj_s;

typedef struct {
    msg_user_head_s sec_cmd_head;
    u16 resp_code;
    ecc_err_inj_s ecc_err_inj;
    u16 crc_16;
} __attribute__((packed)) ddrc_ecc_err_inj_cmd_s;

typedef struct {
    u32 timer_low;
    u32 timer_hight;
} UCE_TIMER_ST;

typedef struct {
    u16 zq_calib_code[ZQ_CAL_FSM_END]; // 4
    u16 ac_dll_reg[DDRPHY_AC_BLOCK_MAX_NUM]; // 8
    u16 dx_dll_reg[DDRPHY_DX_BLOCK_MAX_NUM]; // 10
    u32 gds_log;
} ZQ_DLL_GDS_FLOW_LOG_S;

typedef struct {
    u16 dmy_bdl_left_code;
    u16 dmy_phase_left_code;
    u16 result_left;
    u16 result_right;
    u16 dmy_bdl_right_code;
    u16 dmy_phase_right_code;
    u16 dmy_bdl_code;
    u16 dmy_phase_code;
} GATE_FLOW_LOG_S;

typedef struct {
    u16 dx_rx_dq_bdl_even_left;
    u16 dx_rx_dq_bdl_odd_left;
    u16 dx_rx_dq_result_left;
    u16 dx_rx_dq_result_right;
    u16 dx_rx_dq_bdl_even_right;
    u16 dx_rx_dq_bdl_odd_right;
    u16 dx_rx_dq_bdl_even;
    u16 dx_rx_dq_bdl_odd;
} RDERT_FLOW_LOG_DQ_S;

typedef struct {
    u16 dx_rx_dm_bdl_even; // 1
    u16 dx_rx_dm_bdl_odd; // 1
} RDERT_FLOW_LOG_DM_S;

typedef struct {
    u16 dx_tx_dq_bdl_left;
    u16 dx_tx_dq_phase_left;
    u32 dx_tx_dq_result_left;
    u32 dx_tx_dq_result_right;
    u16 dx_tx_dq_bdl_right;
    u16 dx_tx_dq_phase_right;
    u16 dx_tx_dq_bdl;
    u16 dx_tx_dq_phase;
} WDERT_FLOW_LOG_DQ_S;

typedef struct {
    u16 dx_tx_dm_bdl;
    u16 dx_tx_dm_phase;
} WDERT_FLOW_LOG_DM_S;

typedef struct {
    u32 minus_step_cnt;
    u32 add_step_cnt;
} RET_ADJ_CNT_S;

typedef struct {
    UCE_TIMER_ST uce_timer[15];
    ZQ_DLL_GDS_FLOW_LOG_S zq_dll_gds_log;
    GATE_FLOW_LOG_S gate_log[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DMY_MAX_NUM];
    RDERT_FLOW_LOG_DQ_S rdert_log_dq[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DQ_MAX_NUM];
    RDERT_FLOW_LOG_DM_S rdert_log_dm[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DM_MAX_NUM];
    WDERT_FLOW_LOG_DQ_S wdert_log_dq[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DQ_MAX_NUM];
    WDERT_FLOW_LOG_DM_S wdert_log_dm[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DM_MAX_NUM];
    RET_ADJ_CNT_S gate_adj_cnt_arr[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DMY_MAX_NUM];
    RET_ADJ_CNT_S rdert_dq_adj_cnt_arr[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DQ_MAX_NUM];
    RET_ADJ_CNT_S wdert_dq_adj_cnt_arr[RT_LOG_RANK_MAX_NUM][DDRPHY_BT_MAX_NUM][DDRPHY_DX_BLOCK_DQ_MAX_NUM];
} RET_FLOW_LOG_S;

#define MAX_UCE_RSV_NUM 32
typedef struct {
    u32 uce_rsv_size;
    u32 uce_os_rsv_size;
    u64 uce_rsv_addrs[MAX_UCE_RSV_NUM];
    u64 uce_os_rsv_addrs[MAX_UCE_RSV_NUM];
} ddr_uce_adddr_log_s;

typedef struct {
    msg_user_head_s sec_cmd_head;
    ddr_uce_adddr_log_s uce_addr_log;
    u16 resp_code;
    u16 crc_16;
} __attribute__((packed)) ddrc_uce_addr_log_cmd_s;

s32 ddrc_cmd_get_margin(u32 cmd, unsigned long arg);
s32 ddrc_cmd_get_exmbist_status(u32 cmd, unsigned long arg);
s32 ddrc_cmd_get_refresh_param(u32 cmd, unsigned long arg);
s32 ddrc_cmd_get_eyescan(u32 cmd, unsigned long arg);
s32 ddrc_cmd_get_ca_margin(u32 cmd, unsigned long arg);
s32 ddrc_cmd_ecc_err_inj(u32 cmd, unsigned long arg);
s32 ddrc_cmd_get_retrain_log(u32 cmd, unsigned long arg);
s32 ddrc_cmd_uce_addr_log(u32 cmd, unsigned long arg);
#endif