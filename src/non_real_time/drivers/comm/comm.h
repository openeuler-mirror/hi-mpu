// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * public module comm external interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _COMM_H_
#define _COMM_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DEV_COMM_NAME "comm_dev"

/* using standard ioctl commands. */
#define COMM_IOC_MAGIC        'c'
#define COMM_CMD_GET_VERSION  _IOWR(COMM_IOC_MAGIC, 0, int)
#define COMM_CMD_MOD_RESET    _IOWR(COMM_IOC_MAGIC, 1, int)
#define COMM_CMD_IOCFG_CHECK  _IOWR(COMM_IOC_MAGIC, 2, int)
#define COMM_CMD_IOCFG_CONFIG _IOWR(COMM_IOC_MAGIC, 3, int)

#define LPC_DELAY_TIME 10

/* 每个子系统复位中断的类型数目:上升沿&下降沿 */
#define SUBSYS_RST_INT_MAX_TYPE_COUNT 0x2

#define SUBSYS_RST_INT_TYPE_RAISE 0x0
#define SUBSYS_RST_INT_TYPE_FALL  0x1

#define IRQ_NAME_STRING_MAX_LEN 32

#define SUBSYS_PLL_INT_IDX          0
#define SUBSYS_RST_INT_IDX          1
#define SUBSYS_RST_INT_A55_LOCK_IDX 9
#define SUBSYS_ECC_INT_IDX          11

typedef struct {
    unsigned long arg;
    subsys_rst_callback pfn_raise;
    subsys_rst_callback pfn_fall;
    subsys_rst_callback pfn_delay;
} subsys_rst_module_callback_s;

typedef struct {
    spinlock_t rst_lock;  /* lock for handling reset domain interrupts. */
    u32 rst_raise_virq;  /* interrupt number for reset domain rising edge. */
    u32 rst_fall_virq;  /* interrupt number for reset domain falling edge. */

    /* names of interrupts for rising edge and falling edge. */
    s8 int_name[SUBSYS_RST_INT_MAX_TYPE_COUNT][IRQ_NAME_STRING_MAX_LEN];
    struct delayed_work rst_delayed_work;  /* delayed work for reset domain. */

    /* callback functions registered for each reset domain. */
    subsys_rst_module_callback_s rst_module_callback[SUBSYS_RST_MAX_CB_MODULES];
} subsys_rst_module_ops_s;

typedef struct {
    /* cpll失锁中断号 */
    u32 fnpll_dlock_virq;

    /* lp_ecc中断号 */
    u32 lp_ecc_virq;

    /* a55 lock中断号 */
    u32 a55_lock_virq;

    /* 各模块注册的host复位域处理函数 */
    subsys_rst_module_ops_s rst_module_ops[SUBSYS_RST_MAX_COUNT];
} comm_private_info_s;

typedef struct {
    u32 subsys : 4;         /* 复位模块类型，比如 SUBSYS_RST_HOST */
    u32 int_type : 1;       /* 0 for raise，1 for fall */
    u32 rsvd : 27;
} subsys_rst_lock_info_s;

typedef struct m_reset_stru {
    unsigned int reg_offset; /* resetting register offset address. */
    unsigned int mask;       /* reset mask: 1, only 1 valid,
                              * indicates that the corresponding one or more modules should be reset. */
} m_reset_s;

#ifdef __cplusplus
}
#endif

#endif
