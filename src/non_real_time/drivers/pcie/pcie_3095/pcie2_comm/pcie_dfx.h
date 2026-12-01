// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pcie rx dfx header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef PCIE_RC_DFX_H
#define PCIE_RC_DFX_H

#include <linux/types.h>
#include "comm_knl_api.h"

#define GetBit(dat, i) (((dat) & ((u32)1 << (i))) ? 1 : 0)

#define MAX_PORTS 1
#define TRACER_DEPTH (65)
#define MAC_REG_OFFSET 0x70000
#define PCIe_HIPCIEC_MAC_REG_MAC_LTSSM_TRACER_CFG0_REG (0x2DC)
#define PCIe_HIPCIEC_MAC_REG_MAC_REG_LINK_INFO_REG (0x60)
#define PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_LAST_ADDR_REG (0x88)
#define PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_OUTPUT_OK_REG (0x2A4)
#define PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACERADDR_REG (0x2F8)
#define PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_OUTPUT_1_REG (0x84)
#define PCIe_HIPCIEC_MAC_REG_MAC_REG_LTSSM_TRACER_OUTPUT_2_REG (0x2A0)

#define PCIe_IOC_MAGIC 'm'
#define PCIe_IOC_MAXNR 5
#define PCIe_CMD_GET_RAS_STATUS _IO(PCIe_IOC_MAGIC, 0)

typedef struct _print_info {
    char *buff;
    u64 buff_size;
    u64 used_lenth;
} print_info;

struct pcie_dev_info {
    cdev_st pcie_cdev;
    void *base_addr;
    uint8_t reserved[4];
};

typedef union {
    struct {
        unsigned int ltssm_trace_signal_mask : 6;   /* [5..0]  */
        unsigned int reserved_0 : 3;                /* [8..6]  */
        unsigned int ltssm_trace_timer_clk_sel : 1; /* [9]  */
        unsigned int reserved_1 : 6;                /* [15..10]  */
        unsigned int ltssm_trace_lane_num : 4;      /* [19..16]  */
        unsigned int reserved_2 : 4;                /* [23..20]  */
        unsigned int sel_trace_rx_data_mode : 8;    /* [31..24]  */
    } bits;
    unsigned int u32;
} U_MAC_LTSSM_TRACER_CFG0;

/* Define the union U_MAC_REG_LTSSM_TRACER_LAST_ADDR */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    ltssm_tracer_last_waddr : 6   ; /* [5..0]  */
        unsigned int    ltssm_tracer_addr_rollback : 1   ; /* [6]  */
        unsigned int    reserved_0            : 25  ; /* [31..7]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    u32;
} U_MAC_REG_LTSSM_TRACER_LAST_ADDR;

/* Define the union U_MAC_REG_LTSSM_TRACER_OUTPUT_OK */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    ltssm_tracer_data_ok  : 1   ; /* [0]  */
        unsigned int    reserved_0            : 31  ; /* [31..1]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    u32;
} U_MAC_REG_LTSSM_TRACER_OUTPUT_OK;

/* Define the union U_MAC_REG_LTSSM_TRACERADDR */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    reg_ltssm_tracer_raddr : 6   ; /* [5..0]  */
        unsigned int    reserved_0            : 26  ; /* [31..6]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    u32;
} U_MAC_REG_LTSSM_TRACERADDR;

/* Define the union U_MAC_REG_LTSSM_TRACER_OUTPUT_1 */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    ltssm_st              : 6   ; /* [5..0]  */
        unsigned int    duration_counter      : 4   ; /* [9..6]  */
        unsigned int    mac_rate              : 2   ; /* [11..10]  */
        unsigned int    train_bit_map         : 8   ; /* [19..12]  */
        unsigned int    rxl0s_st              : 2   ; /* [21..20]  */
        unsigned int    any_change_pipe_req   : 1   ; /* [22]  */
        unsigned int    rcv_eios              : 1   ; /* [23]  */
        unsigned int    dl_retrain            : 1   ; /* [24]  */
        unsigned int    all_phy_rxeleidle_or_rx_skp_interval_timeout : 1   ; /* [25]  */
        unsigned int    directed_speed_change : 1   ; /* [26]  */
        unsigned int    any_det_eieos_ts      : 1   ; /* [27]  */
        unsigned int    rxl0s_to_recovery     : 1   ; /* [28]  */
        unsigned int    any_lane_rcv_speed_change : 1   ; /* [29]  */
        unsigned int    changed_speed_recovery : 1   ; /* [30]  */
        unsigned int    suceessful_speed_negotiation : 1   ; /* [31]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    u32;
} U_MAC_REG_LTSSM_TRACER_OUTPUT_1;

/* Define the union U_MAC_REG_LTSSM_TRACER_OUTPUT_2 */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    train_bit_map         : 16  ; /* [15..0]  */
        unsigned int    txdetrx               : 16  ; /* [31..16]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    u32;
} U_MAC_REG_LTSSM_TRACER_OUTPUT_2;

typedef union {
    /* Define the struct bits */
    struct {
        unsigned int reg_ltssm_tracer_recap : 1;    /* [0]  */
        unsigned int reg_ltssm_tracer_cap_mode : 1; /* [1]  */
        unsigned int reserved_0 : 30;               /* [31..2]  */
    } bits;

    /* Define an unsigned member */
    unsigned int u32;
} PCIE_MAC_REG_LTSSM_TRACER_INPUT;

void pcie_sysfs_add_nodes(uint32_t chip_id, void *base_addr);
void pcie_sysfs_remove_nodes(uint32_t chip_id);
void agentdev_pcie_set_reg_ltssm_tracer_recap(void *io_base, u32 val);

#endif
