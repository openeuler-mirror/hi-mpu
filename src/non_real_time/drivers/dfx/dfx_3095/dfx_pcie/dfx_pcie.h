// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx core Driver interface Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_PCIE_H
#define DFX_PCIE_H

#define PCIE0_TL_REG_BASE_ADDR                      0x1e120000
#define PCIE1_TL_REG_BASE_ADDR                      0x1e220000
#define PCIE_TL_REG_SIZE                            0x100
#define PCIE_TL_CFG_ACCESS_CTRL                     0xFC
#define PCIE_PF_NUM_SHIFT                           8
#define PCIE_PF_NUM_MASK                            0xFF00
#define PCIE0_EPF_CFGSPACE_BASE_ADDR                0x1e140000
#define PCIE1_EPF_CFGSPACE_BASE_ADDR                0x1e240000
#define PCIE_EPF_CFGSPACE_SIZE                      0x100
#define PCIE_EPF_CFGSPACE_PCIHDR_CMDSTS_OFFSET      0x4
#define PCIE_EPF_CFGSPACE_DEVICE_CTRL_STATUS_OFFSET 0x48

#define GetBit(dat, i) (((dat) & ((u32)1 << (i))) ? 1 : 0)

/* 已计算过字符串最大长度，不存在执行失败场景，不再判断snprintf_s返回值 */
#define print_sys(buf, count, buff_size, fmt, ...) do { \
    if ((*count) < (buff_size)) { \
        (*count) += (u64)(u32)snprintf_s(buf + (*count), (size_t)(buff_size - (*count)), \
            (size_t)(buff_size - (*count)), fmt, ##__VA_ARGS__); \
    } \
    if ((*count) >= buff_size) { \
        (*count) = buff_size; \
    } \
} while (0)

#define TXDETRX_SHIFT                   48
#define TXDETRX_MASK                    0xffff
#define OUTPUT2_TRAIN_BIT_MAP_SHIFT     32
#define OUTPUT2_TRAIN_BIT_MAP_MASK      0xffff
#define SUCC_SPEED_NEGO_SHIFT           31
#define SUCC_SPEED_NEGO_MASK            0x1
#define CHANGE_SPEED_RECOVERY_SHIFT     30
#define CHANGE_SPEED_RECOVERY_MASK      0x1
#define ANY_LAN_RCV_SPEED_CHANGE_SHIFT  29
#define ANY_LAN_RCV_SPEED_CHANGE_MASK   0x1
#define RXL0S_TO_RECOVERY_SHIFT         28
#define RXL0S_TO_RECOVERY_MASK          0x1
#define ANY_DET_EIEOS_TS_SHIFT          27
#define ANY_DET_EIEOS_TS_MASK           0x1
#define DIRECTED_SPEED_CHANGE_SHIFT     26
#define DIRECTED_SPEED_CHANGE_MASK      0x1
#define ALL_PHY_RXE_RX_SKIP_SHIFT       25
#define ALL_PHY_RXE_RX_SKIP_MASK        0x1
#define DL_RETRAIN_SHIFT                24
#define DL_RETRAIN_MASK                 0x1
#define RCV_EIOS_SHIFT                  23
#define RCV_EIOS_MASK                   0x1
#define ANY_CHANGE_PIPE_SHIFT           22
#define ANY_CHANGE_PIPE_MASK            0x1
#define RXL0S_ST_SHIFT                  20
#define RXL0S_ST_MASK                   0x3
#define OUTPUT1_TRAIN_BIT_MAP_SHIFT     12
#define OUTPUT1_TRAIN_BIT_MAP_MASK      0x7f
#define MAC_RATE_SHIFT                  10
#define MAC_RATE_MASK                   0x3
#define DURATION_COUNTER_SHIFT          6
#define DURATION_COUNTER_MASK           0xf
#define LTSSM_ST_SHIFT                  0
#define LTSSM_ST_MASK                   0x3f

#define GET_LTSSM_TRACER_RETRY_CNT      1250
#define GET_LTSSM_TRACER_RETRY_INTERVAL 20

#define TRACER_MODE_BIT                 7
#define TRACER_OUTPUT_2_SHIFT           32
#define MAX_TRACER_ADDR_INDEX           63
#define LTSSM_TRACER_ADDR_ROLLBACK      1

#define PCIE0                           0
#define PCIE1                           1
#define PCIE_CORE_NUM                   2

#define TRACE_STR_NUM                   0x20
#define TRACER_DEPTH                    65

#define PCIE0_MAC_BASE_ADDR             0x1E170000
#define PCIE1_MAC_BASE_ADDR             0x1E270000
#define PCIE_DFX_REG_SIZE               0x300

#define PCIE_REG_MAC_LTSSM_TRACER_CFG0_REG           0x2dc
#define PCIE_REG_MAC_REG_LINK_INFO_REG               0x060
#define PCIE_REG_MAC_REG_LTSSM_TRACER_LAST_ADDR_REG  0x088
#define PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_OK_REG  0x2A4
#define PCIE_REG_MAC_REG_LTSSM_TRACERADDR_REG        0x2F8
#define PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_1_REG   0x084
#define PCIE_REG_MAC_REG_LTSSM_TRACER_OUTPUT_2_REG   0x2A0
#define PCIE_MAC_REG_LTSSM_TRACER_INPUT_REG          0x050

typedef struct {
    u32 used_lenth;
    u32 buf_size;
    char *buf;
} pcie_trace_info_s;

struct pcie_ltssm_num_string {
    s32 ltssm;
    char ltssm_c[TRACE_STR_NUM];
};

typedef struct {
    u32 phy_addr[PCIE_CORE_NUM];
    u8 *virt_addr[PCIE_CORE_NUM];
    struct kobject *kobj;
} pcie_dfx_info_s;

typedef union {
    struct {
        u32 ltssm_trace_signal_mask : 6;   /* [5..0]  */
        u32 reserved_0 : 3;                /* [8..6]  */
        u32 ltssm_trace_timer_clk_sel : 1; /* [9]  */
        u32 reserved_1 : 6;                /* [15..10]  */
        u32 ltssm_trace_lane_num : 4;      /* [19..16]  */
        u32 reserved_2 : 4;                /* [23..20]  */
        u32 sel_trace_rx_data_mode : 8;    /* [31..24]  */
    } bits;
    u32 val;
} mac_ltssm_tracer_cfg0_u;

typedef union {
    /* Define the struct bits */
    struct {
        u32 reg_ltssm_tracer_recap : 1;    /* [0]  */
        u32 reg_ltssm_tracer_cap_mode : 1; /* [1]  */
        u32 reserved_0 : 30;               /* [31..2]  */
    } bits;

    /* Define an unsigned member */
    u32 val;
} pcie_mac_reg_ltssm_tracer_input_u;

/* Define the union mac_reg_ltssm_tracer_last_addr_u */
typedef union {
    /* Define the struct bits */
    struct {
        u32    ltssm_tracer_last_waddr : 6   ; /* [5..0]  */
        u32    ltssm_tracer_addr_rollback : 1   ; /* [6]  */
        u32    reserved_0            : 25  ; /* [31..7]  */
    } bits;

    /* Define an unsigned member */
    u32    val;
} mac_reg_ltssm_tracer_last_addr_u;

/* Define the union mac_reg_ltssm_tracer_output_ok_u */
typedef union {
    /* Define the struct bits */
    struct {
        u32    ltssm_tracer_data_ok  : 1   ; /* [0]  */
        u32    reserved_0            : 31  ; /* [31..1]  */
    } bits;

    /* Define an unsigned member */
    u32    val;
} mac_reg_ltssm_tracer_output_ok_u;

typedef union {
    /* Define the struct bits */
    struct {
        u32    reg_ltssm_tracer_raddr : 6   ; /* [5..0]  */
        u32    reserved_0            : 26  ; /* [31..6]  */
    } bits;

    /* Define an unsigned member */
    u32    val;
} mac_reg_ltssm_traceraddr_u;

s32 dfx_pcie_init(void);
void dfx_pcie_exit(void);

#endif