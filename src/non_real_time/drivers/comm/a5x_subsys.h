// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * a5x_subsys module interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __A5X_SUBSYS_H__
#define __A5X_SUBSYS_H__

typedef struct a5x_mgr {
    atomic_t init_flag;
    spinlock_t lock;
    unsigned long virt_base;
} a5x_mgr_s;

/* Define the union u_a55_lp_1x2_ctrl */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    sc_lp_1x2_dlock_slave    : 4; /* [3..0]  */
        unsigned int    sc_lp_1x2_dlock_master  : 2; /* [5..4]  */
        unsigned int    sc_lp_1x2_dbg_idle      : 1; /* [6]  */
        unsigned int    reserved                : 25; /* [31..7]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    val;
} u_a55_lp_1x2_ctrl;

/* Define the union u_a55_ace_1x2_ctrl */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    sc_ace_1x2_dlock_slave   : 4; /* [3..0]  */
        unsigned int    sc_ace_1x2_dlock_master  : 2; /* [5..4]  */
        unsigned int    sc_ace_1x2_dbg_idle      : 1; /* [6]  */
        unsigned int    reserved                 : 25; /* [31..7]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    val;
} u_a55_ace_1x2_ctrl;

/* Define the union u_a55_emptier_err */
typedef union {
    /* Define the struct bits */
    struct {
        unsigned int    emptier_bresp_err   : 1;  /* [0]  */
        unsigned int    emptier_rresp_err   : 1;  /* [1]  */
        unsigned int    reserved            : 30; /* [31..2]  */
    } bits;

    /* Define an unsigned member */
    unsigned int    val;
} u_a55_emptier_err;

extern s32 a5x_init(void);
extern s32 a5x_exit(void);
extern s32 a5x_reg_read(u32 reg_offset, u32 *reg_val);
extern s32 a5x_reg_write(u32 reg_offset, u32 reg_val);

#endif /* __A5X_SUBSYS_H__ */
