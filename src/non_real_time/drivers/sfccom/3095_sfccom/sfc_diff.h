// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sfc diff
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _SFC_DIFF_H_
#define _SFC_DIFF_H_
/* Specification Differences */
#define SFC_CTRL_CNT (2)
#define SFC_CS_CNT   (2)
#define SFC_TOTAL_CS (SFC_CTRL_CNT * SFC_CS_CNT)

#define SFC_INPUT_CLK         (400) /* 400M */
#define SFC_CLK_DIV_MAX         (0x3fUL)
#define SFC_CLK_DIV_SHIFT(bus)  ((bus)*6 + 15)

#define SFC_CLK_DIV_MASK(bus)   (SFC_CLK_DIV_MAX << SFC_CLK_DIV_SHIFT(bus))

#define SFC0_CS0_MEM_ADDR 0x60000000
#define SFC0_CS1_MEM_ADDR 0x68000000
#define SFC1_CS0_MEM_ADDR 0x70000000
#define SFC1_CS1_MEM_ADDR 0x78000000
#define SFC_CS_SIZE       0x8000000
#define CFG_OFF_ADDR      0x80000000

typedef struct {
    unsigned int reg_base;
    unsigned int bus_buf_base;
    unsigned int busid;
    unsigned int sfccsid;
    unsigned int intnum;
} sfc_dev_info;

typedef struct {
    sfc_dev_info dev_info[SFC_CTRL_CNT];
} sfc_diff_mgr;

#endif
