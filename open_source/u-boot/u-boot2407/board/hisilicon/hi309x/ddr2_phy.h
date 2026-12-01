// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR drivers header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#ifndef __DDRPHY_1712_H__
#define __DDRPHY_1712_H__

#include <hi309x_common.h>
#include "bd_info.h"
#include "ddr2.h"
#define FW_BASE_ADDR 0x60087000 /* 0x60000000:SFC0 base addr 420000: ddr phy fw offet */
#define DDRPHY_FW_SIZE                      0x28000
#define FW_FUNC_TIMEOUT_INTERVAL 3000000
#define APP_FW_CTRL_API_CSR0 0x0
#define DDRPHY_REG_ADDR 0x18b00000
#define DDRPHY_BLOCK_USED_NUM 0x6
#define DDRPHY_AC_CKECS_USED_NUM 29
#define DDRPHY_CK_USED_NUM 2
#define DDRPHY_DX_BLOCK_USED_NUM 0x2
#define DDRPHY_DX_BLOCK_DQS_USED_NUM 0x1
#define DDRPHY_NB_USED_NUM 0x4
#define DDRPHY_REMAP_ODT_USED_NUM 0x2
#define DDRPHY_REMAP_CKE_USED_NUM 0x2
#define DDRPHY_REMAP_CS_USED_NUM 0x2
#define DDRPHY_PACK_ODT_USED_NUM 0x2
#define DDRPHY_PACK_CKE_USED_NUM 0x2
#define DDRPHY_CS_USED_NUM 0x2
#define DDRPHY_REG_ADDR 0x18b00000

#define DDRPHY_TOP_CSR_REG_BASE (DDRPHY_REG_ADDR + 0x0)
#define FW_FIRST_PC (DDRPHY_REG_ADDR + 0xc5000)
#define DDR_APP_FW_CTRL_API_BASE_ADDR (DDRPHY_REG_ADDR + 0xECF60)
#define DDR_PROTOCOL_API_BASE_ADDR (DDRPHY_REG_ADDR + 0xECE80)
#define DDR_CIRCUIT_API_BASE_ADDR (DDRPHY_REG_ADDR + 0xECE00)
#define MPI_DIP_RV_CORE_CFG_BASE_ADDR (DDRPHY_REG_ADDR + 0x60000)
#define DDRPHY_MCUWRAP_CSR_BASE_ADDR (DDRPHY_REG_ADDR + 0x80000)
#define DDRPHY_PACK_CSR_BASE_ADDR (DDRPHY_REG_ADDR + 0x1400)
#define DDRC_CRG_DIV_CTRL                   0x38
#define DIP_RV_CORE_ITCM_RGN_START_ADDR 0x24
#define DIP_RV_CORE_ITCM_RGN_END_ADDR 0x28
#define DIP_RV_CORE_DTCM_RGN_START_ADDR 0x2c
#define DIP_RV_CORE_DTCM_RGN_END_ADDR 0x30
#define DIP_RV_CORE_PMEM_RGN_START_ADDR 0x34
#define DIP_RV_CORE_PMEM_RGN_END_ADDR 0x38
#define DIP_RV_CORE_POR_RST_PC 0x18
#define DTCM_MEMORY_SIZE 0xC
#define ITCM_MEMORY_SIZE 0x10
#define TCM_RAM_CFG2_EN 0x0
#define TCM_RAM_CFG1_EN 0x4
#define TCM_RAM_CFG0_EN 0x8
#define DIP_RV_CORE_CPU_WAIT 0x10
#define CFG_AC_DISABLE 0x22A0
#define CFG_CK_CTRL 0x2444
#define CFG_AC_LDO_CHAN_SEL 0x24d0
#define BIT_EN_CONFIG 0x5c0
#define DDRPHY_BT_NUM_OFST 0x40
#define DDRPHY_DQS_NUM_OFST 0x10
#define SEC_CONFIG 0x400
#define CHANNEL_MAP 0x4
#define AC_CKECS_SELECT_CFG 0x1400
#define AC_IO_SWAP_CFG 0x220
#define DX_SWAP_DQ_MAP_TX 0x5c4
#define DX_SWAP_DM_MAP_TX 0x5c8
#define DX_SWAP_N2N_TX 0xce0
#define REMAP_ODT_CFG 0x180
#define REMAP_CKE_CFG 0x160
#define REMAP_CS_CFG 0x120
#define DPCP_REMAP_ODT 0x1660
#define DPCP_REMAP_CKE 0x1640
#define DPCP_REMAP_CS 0x1600
#define CSR0_REG_BASE                       0x0
#define BDL_WIDTH_MODE_END                  2
#define DDRPHY_BT_MAX_NUM                   10
#define DDRPHY_AC_DQ_MAX_NUM                32
#define DDRPHY_DX_BLOCK_DQ_NUM              8
#define LEFT                                0
#define RIGHT                               1
#define DOWN                                0
#define UP                                  1
#define CSR(x)                              (CSR0_REG_BASE + ((x) * REG_OFFSET))
#define BIT_OFFSET(x)                       (0x400 * (x))
#define BYTE_OFFSET(x)                      (0x4000 * (x))
#define DX_BLOCK_OFFSET(x)                  (0x400 * (x))
#define DX_BLOCK_DQS_OFFSET(x)              (0x400 * (x))
#define DX_BLOCK_DMY_OFFSET(x)              (0x400 * (x))
#define AC_OFFSET(x)                        (0x400 * (x))
#define AC_BLOCK_OFFSET(x)                  (0x1800 * (x))
#define AC_CKECS_OFFSET(x)                  (0x400 * (x))
#define AC_BLOCK_CK_OFFSET(x)               (0x400 * (x))
#define RANK_OFFSET(x)                      (0x4 * (x))
#define MAX_REG_WIDTH_BIT                   32

/* ddr health detect reg */
#define DDRPHY_DX_BLOCK_DM_NUM 0
#define DDRPHY_DX_BLOCK_DQS_NUM 1
#define DDRPHY_DX_BLOCK_DMY_NUM 1
#define DDRPHY_AC_BLOCK_NUM 7
#define DDRPHY_CKECS_NUM 15
#define DDRPHY_AC_NUM 40
#define DDRPHY_AC_BLOCK_CK_NUM 3
#define FW_V_SIZE 64

#define DDRPHY_AC_DQS_CSR(ab_n, ack_n) \
    (DDRPHY_REG_ADDR + 0x8000 + 59 * 0x400 + AC_BLOCK_OFFSET(ab_n) + AC_BLOCK_CK_OFFSET(ack_n))
#define DDRPHY_AC_CKECS_CSR(ace_n) (DDRPHY_REG_ADDR + 0x8000 + 41 * 0x400 + AC_CKECS_OFFSET(ace_n))
#define DDRPHY_AC_ANA_COM_CSR(ab_n) (DDRPHY_REG_ADDR + 0x8000 + 57 * 0x400 + AC_BLOCK_OFFSET(ab_n))
#define DDRPHY_AC_DQ_CSR(a_n) (DDRPHY_REG_ADDR + 0x8000 + AC_OFFSET(a_n))

#define DDRPHY_DX_COMMON_CSR(b_n) (DDRPHY_REG_ADDR + (0x30000 + BYTE_OFFSET(b_n) + 0xD * 0x400))
#define DDRPHY_DQ_CSR(b_n, dx_n) (DDRPHY_REG_ADDR + 0x30000 + BYTE_OFFSET(b_n) + DX_BLOCK_OFFSET(dx_n))
#define DDRPHY_DM_CSR(b_n, dx_n) (DDRPHY_REG_ADDR + 0x30000 + BYTE_OFFSET(b_n) + 0x8 * 0x400 + DX_BLOCK_OFFSET(dx_n))
#define DDRPHY_DQS_CSR(b_n, ds_n) \
    (DDRPHY_REG_ADDR + 0x30000 + BYTE_OFFSET(b_n) + 0xB * 0x400 + DX_BLOCK_DQS_OFFSET(ds_n))
#define DDRPHY_DMY_CSR(b_n, dm_n) \
    (DDRPHY_REG_ADDR + 0x30000 + BYTE_OFFSET(b_n) + 0x9 * 0x400 + DX_BLOCK_DMY_OFFSET(dm_n))

/* ddr eye scan macro */
#define MAX_DLY                   0x1ff
#define MAX_VREF_TX_DDR4          0x48
#define MAX_VREF_TX_DDR5          0x7D
#define SIGN_STEP                 0x2
#define TX_DIR_LEFT_OFFSET        0x50
#define RANGE_SWITCH_THRES        0x17 /* only for ddr4 */

typedef enum {
    CS_SCAN,
    CA_SCAN,
    GT_SCAN,
    MARGIN_SCAN,
    WL_SCAN,
    READ_EYE_SCAN,
    WRITE_EYE_SCAN,
    HOST_VREF_SCAN,
    DRAM_VREF_SCAN,
    DCC_MONITOR,
    DL_MEASURE,
    POWER_TEST,
    SET_BDL_VREF,
    BIST_TEST,
    MIDDLE_LPBK,
    MRW_MODE_REG,
    BDL_RECORD,
    BDL_RECOVER,
} dfx_func_sel_e;

typedef enum {
    PRBS7,
    LFSR,
    PRBS15,
    PRBS31,
    ALL_ZERO,
    ALL_ONE,
    CLK_PATTERN,
    PATTERN_SEL_END,
} pattern_sel_e;

typedef enum {
    TX,
    RX_EVEN,
    RX_ODD,
    RX_ERR,
    RX_LS,
    RX_EVEN_N_ODD,
} bdl_location_e;

typedef struct {
    u32 rank;
    u32 byte_id; /* if lane type is dx, this range is 0~9, ac is 0~1 ckecs is 0 */
    u32 bit_id;
    bdl_location_e location;
    pattern_sel_e pattern; /* for margin && eye scan */
    u32 scan_times;
} ddr_comm_header_s;

typedef struct {
    ddr_comm_header_s header;
    // Write Leveling Margin 结果,区分byte和左右宽度,单位为BDL细调Code
    u16 wl_margin[DDRPHY_BT_MAX_NUM][BDL_WIDTH_MODE_END];
    // Gate Margin 结果,区分byte和左右宽度,单位为BDL细调Code
    u16 gate_margin[DDRPHY_BT_MAX_NUM][BDL_WIDTH_MODE_END];
    // Gds Margin 结果,区分byte和左右宽度,单位为异步fifo延迟
    u16 gds_margin[DDRPHY_BT_MAX_NUM][BDL_WIDTH_MODE_END];
    // DDR5 CA Margin 结果,区分byte和左右宽度,DDR4不使用
    u16 ca_margin[DDRPHY_AC_DQ_MAX_NUM][BDL_WIDTH_MODE_END];
} margin_scan_s;

// *******************************************************************************
// Bist功能结果具体定义如下
// BistChechkResultSt 记录指定Byte上每个dq even odd 的pass 情况
// readPatternResult 记录Byte0上每根dq最近16个UI的读取结果
// *******************************************************************************

typedef union {
    struct {
        u32 dq0_even_chk_result : 1;  // dq 0 Even 比对结果,1为Fail, 0为Pass
        u32 dq0_odd_chk_result : 1;   // dq 0 Odd 比对结果,1为Fail, 0为Pass
        u32 dq1_even_chk_result : 1;  // dq 1 Even 比对结果,1为Fail, 0为Pass
        u32 dq1_odd_chk_result : 1;   // dq 1 Odd 比对结果,1为Fail, 0为Pass
        u32 dq2_even_chk_result : 1;  // dq 2 Even 比对结果,1为Fail, 0为Pass
        u32 dq2_odd_chk_result : 1;   // dq 2 Odd 比对结果,1为Fail, 0为Pass
        u32 dq3_even_chk_result : 1;  // dq 3 Even 比对结果,1为Fail, 0为Pass
        u32 dq3_odd_chk_result : 1;   // dq 3 Odd 比对结果,1为Fail, 0为Pass
        u32 dq4_even_chk_result : 1;  // dq 4 Even 比对结果,1为Fail, 0为Pass
        u32 dq4_odd_chk_result : 1;   // dq 4 Odd 比对结果,1为Fail, 0为Pass
        u32 dq5_even_chk_result : 1;  // dq 5 Even 比对结果,1为Fail, 0为Pass
        u32 dq5_odd_chk_result : 1;   // dq 5 Odd 比对结果,1为Fail, 0为Pass
        u32 dq6_even_chk_result : 1;  // dq 6 Even 比对结果,1为Fail, 0为Pass
        u32 dq6_odd_chk_result : 1;   // dq 6 Odd 比对结果,1为Fail, 0为Pass
        u32 dq7_even_chk_result : 1;  // dq 7 Even 比对结果,1为Fail, 0为Pass
        u32 dq7_odd_chk_result : 1;   // dq 7 Odd 比对结果,1为Fail, 0为Pass
        u32 dm_even_chk_result : 1;   // dm 0 Even 比对结果,1为Fail, 0为Pass
        u32 dm_odd_chk_result : 1;    // dm 0 Odd 比对结果,1为Fail, 0为Pass
        u32 reserved : 14;
    } bits;
    u32 value;
} bist_chk_result_u;

typedef struct {
    ddr_comm_header_s header;
    // 每个Byte的比对结果,1为Fail,0为Pass
    bist_chk_result_u bist_check_result[DDRPHY_BT_MAX_NUM][MAX_RANK];
    // 每个Byte0 每个dq 最近16个UI接收数据,用于参考,调试信息,无需关注
    u32 read_pattern_result[DDRPHY_DX_BLOCK_DQ_NUM][MAX_RANK];
} bist_result_s;

typedef enum {
    DQ0,
    DQ1,
    DQ2,
    DQ3,
    DQ4,
    DQ5,
    DQ6,
    DQ7,
    DM,
    DMY0,
    DMY1,
    DQS,
    RDQS
} dx_byte_e;

typedef enum {
    BDL,
    VREF
} bdl_vref_cfg_type_e;

typedef enum {
    DX,
    AC,
    CKECS,
} lane_type_e;

#define MAX_BYTE 2
#define MAX_BIT  0x8
#define INVAL_DATA 0xffffffff
#define MAX_DIR 0x2
#define MAX_DLY_SIZE 0x2
#define PHASECODE 0x0
#define TX_DIR 0x0
#define RX_DIR 0x1
#define PHY_DX_DLY_SCAN_STEP      0x8
#define COMPRESS_LEN              0x8
#define VREF_STEP                 0x4
#define MAX_DLY_RANGE             0x100
#define MAX_VREF                  0x100
#define EYE_SCAN_VREF_LEN         ((MAX_VREF) / (VREF_STEP))
#define EYE_SCAN_BDL_LEN          ((MAX_DLY_RANGE) / (PHY_DX_DLY_SCAN_STEP) / (COMPRESS_LEN))
#define MAX_USED_RANK             0x2

typedef struct {
    u32 dly_margin[MAX_USED_RANK][MAX_BYTE][MAX_BIT][BDL_WIDTH_MODE_END][MAX_DIR][MAX_DLY_SIZE];
    u32 vref_margin[MAX_USED_RANK][MAX_BYTE][MAX_BIT][BDL_WIDTH_MODE_END][MAX_DIR];
} eye_scan_result_s;

typedef struct {
    ddr_comm_header_s header;
    eye_scan_result_s result;
} eye_scan_cfg_s;

typedef struct {
    ddr_comm_header_s header;
    bdl_vref_cfg_type_e bdl_vref_type;
    lane_type_e lane_type;
    u32 bdl_offset;
    u32 vref_offset;
} bdl_vref_cfg_s;


s32 ddrphy_init(ddr_param_s *ddr_param);
void dmc_takeover_switch(bool en);
u32 get_dx_current_vref(bdl_vref_cfg_s *bdl_cfg);
s32 ddrphy_bist_test_api_cfg(bist_result_s *bist_result);
s32 ddrphy_dx_eye_scan(u8 phy_eyescan_result[EYE_SCAN_VREF_LEN][EYE_SCAN_BDL_LEN],
    eye_scan_cfg_s *cfg);
void print_dx_scan_eye(u8 phy_eyescan_result[EYE_SCAN_VREF_LEN][EYE_SCAN_BDL_LEN],
    eye_scan_cfg_s *cfg);
void print_margin_result(eye_scan_result_s result);
s32 ddrphy_dx_margin_scan(eye_scan_cfg_s *cfg);
s32 get_ddr_margin_result(void *user_data_addr, u32 *user_data_len);
s32 get_ddr_eye_result(void *user_data_addr, u32 *user_data_len);
void dx_margin(eye_scan_cfg_s *cfg);
void ddr_dx_eyescan(eye_scan_cfg_s *cfg);
u32 get_ddr_data_freq(ddr_freq_e freq);
#endif