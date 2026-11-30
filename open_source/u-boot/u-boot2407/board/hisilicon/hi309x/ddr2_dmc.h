// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: DDR DMC header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */
#ifndef __DDR_1712_DMC_H__
#define __DDR_1712_DMC_H__

#include "ddr2.h"
#include "ddr/dmc_reg_ope0_c_union_define.h"
#include "ddr/dmc_reg_ope0_reg_offset.h"
#include "ddr/dmc_reg_ope1_c_union_define.h"
#include "ddr/dmc_reg_ope1_reg_offset.h"
#include "ddr/dmc_reg_ope2_c_union_define.h"
#include "ddr/dmc_reg_ope2_reg_offset.h"

typedef struct {
    u32 ac_pipe_num;
    u32 tim_rodt;
    u32 tim_wden;
    u32 tim_wdcs;
    u32 tim_wdda;
    u32 tim_rden;
    u32 tim_rdcs;
} dfi_timing_s;

typedef union {
    struct {
        u32 reserved : 1; /* [0] */
        u32 col_l    : 8; /* [8:1] */
        u32 bg       : 2; /* [10:9] */
        u32 ba       : 2; /* [12:11] */
        u32 col_h    : 2; /* [14:13] */
        u32 row      : 17; /* [31:15] */
    } bits;

    u32 val;
} addr_matrix_u;

#define DDR5_3600_PARAMS \
    {0x0090803a, 0x02d02020, 0x00801002, 0x00000db6, 0x426ab000, 0x00003609, \
     0x00343434, 0x00000014, 0x08000b00, 0x12002400, 0x001e3636, 0x00200e0e, \
     0x20002000, 0x1400070a, 0x048e0618, 0x12404400, 0x001a0300, 0x001f0e0e, \
     0x000003ff, 0x001a1a09, 0x00380000, 0x00000000, 0x002d22e1, 0x0a070909, \
     0x0c0c0d0c, 0x220405c3}

#define DDR4_3200_PARAMS \
    {0x00804034, 0x02201818, 0x00600c00, 0x00001860, \
     0x6e0007ff, 0x00000f1f, 0x00343434, 0x00000014, \
     0x04000801, 0x09000001, 0x00141818, 0x00160c0c, \
     0x10001000, 0x0c00040a, 0x00140620, 0x09380400, \
     0x00000000, 0x001f080a, 0x000003ff, 0x00080f18, \
     0x00820400, 0x0f0f0000, 0x00221370, 0x0a040808, \
     0x0c0c0c0c, 0x220405c3}

#define DDR4_2666_PARAMS \
    {0x0070402b, 0x01c01414, 0x00500a00, 0x00000a28, \
     0x5bc007ff, 0x00000f1f, 0x00343434, 0x00000014, \
     0x04000701, 0x08000001, 0x00121414, 0x00140a0a, \
     0x10001000, 0x0a00040a, 0x0012061e, 0x082ec400, \
     0x00000000, 0x001f0708, 0x000003ff, 0x00080f18, \
     0x00820400, 0x0f0f0000, 0x001c12de, 0x0a040707, \
     0x0c0c0c0c, 0x220405c3}

#define DDR4_2400_PARAMS \
    {0x00604027, 0x01a01212, 0x00480900, 0x00000924, \
     0x52a007ff, 0x00000f1f, 0x00343434, 0x00000014, \
     0x04000601, 0x07000001, 0x00101212, 0x00120909, \
     0x10001000, 0x0900030a, 0x0010061c, 0x072a1300, \
     0x00000000, 0x001f0608, 0x000003ff, 0x00080f18, \
     0x00820400, 0x0f0f0000, 0x001a1295, 0x0a030606, \
     0x0c0c0b0c, 0x220405c3}

#define DDR4_2133_PARAMS \
    {0x00604024, 0x01701010, 0x00400800, 0x00000820, \
     0x496007ff, 0x00000f1f, 0x00343434, 0x00000014, \
     0x04000601, 0x07000001, 0x000e1010, 0x00100808, \
     0x10001000, 0x0800030a, 0x000f061b, 0x07256300, \
     0x00000000, 0x001f0607, 0x000003ff, 0x00080f18, \
     0x00820400, 0x0f0f0000, 0x0017124b, 0x0a030606, \
     0x0c0c0b0c, 0x220405c3}

#define DDR4_1600_PARAMS \
    {0x0050401c, 0x01400c0c, 0x00300600, 0x00000618, \
     0x370007ff, 0x00000f1f, 0x00343434, 0x00000014, \
     0x04000500, 0x06000000, 0x000b0c0c, 0x000c0606, \
     0x10001000, 0x0c000a0d, 0x000c0618, 0x051c0255, \
     0x00000000, 0x001f0405, 0x000003ff, 0x00080f18, \
     0x00820400, 0x0f0f0000, 0x001411b8, 0x0a020505, \
     0x0c0c0f12, 0x220405c3}

#define DMC_TIMING_REG_NUM                  26
#define DMC_TIMING_OSC_REG_NUM              2
#define DMC_TIMING_BAK_REG_NUM              10
#define DMC_TIMING_WCK_BAK_REG_NUM          2
#define DMC_OSC_REG_NUM                     3
#define BAK8                                8
#define DPCP_TIMER0_REG    0x14a4
#define DPCP_TIMER1_REG    0x14a8
#define TRP_AB_WIDTH       0xb
#define TRP_PB_WIDTH       0x9
#define TRFC_AB_WIDTH      0xb
#define TRFC_PB_WIDTH      0xa
void ddrc_fsp_op_cfg(void);
void ddrc_dram_type_init(void);
void ddrc_dmc_init(ddr_freq_e freq);
void ddrc_sref_switch(bool en);
void ddrc_dmc_rst(void);
s32 ddrc_pd_exit(void);
s32 ddrc_sref_exit(void);
void ddrc_pd_switch(bool en);
s32 ddrc_err_inj(u32 is_multi, u32 rank, u32 bank, u32 row, u32 col);
void ddrc_ca_inj(u32 cmd, u32 pos, u32 num);
#endif