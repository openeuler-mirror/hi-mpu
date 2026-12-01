// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: sgpio interface header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _SGPIO_KER_H_
#define _SGPIO_KER_H_
#include "sgpio_usr_api.h"
#include "sgpio_reg.h"

// 在kernel中使用的设备名，和用户态设备名的区别就是少了/dev
#define SGPIO_DEV_NAME_KER "sgpio"

#define ENABLE                      1
#define DISABLE                     0
#define SGPIO_IRQ_GROUP_MAX         2   /* 最大SGPIO中断号dts索引 */

#define SGPIO_IRQNO_GROUP0                  (58)
#define SGPIO_IRQNO_GROUP1                  (59)
#define SGPIO_PORT_MAX_IN_ONEGROUP          4
#define SGPIO_GROUP_NUM                     8
#define SGPIO_PORT_MAX                      32


#define SGPIO_INT_STATE_IDLE 0        /* 没有中断产生 */
#define SGPIO_INT_STATE_READY 1       /* 中断产生 */

#define SGPIO_WAIT_ALL_TIME 0xffffffff

#define BITS_0_7    0xff
#define BITS_8_15   0xff00
#define BITS_16_23  0xff0000
#define BITS_24_31  0xff000000UL

#define ITER_0(i)    (4 * (i) + 0)
#define ITER_1(i)    (4 * (i) + 1)
#define ITER_2(i)    (4 * (i) + 2)
#define ITER_3(i)    (4 * (i) + 3)
#define ITER_j(i, j) (4 * (i) + (j))
#define OFFSET_0    0
#define OFFSET_8    8
#define OFFSET_16   16
#define OFFSET_24   24

typedef union {
    /* Define the struct bits */
    struct {
        u32    sgpio_enable                  : 1   ; /* [0]  */
        u32    reserved_0                    : 3   ; /* [1..3]  */
        u32    sgpio_clk_inverse             : 1   ; /* [4]  */
        u32    reserved_1             		 : 3   ; /* [5..7]  */
        u32    sgpio_load_inverse            : 1   ; /* [8]  */
        u32    reserved_2                    : 3   ; /* [9..11]  */
        u32    sgpio_pin_num                 : 6   ; /* [12..17]  */
        u32    reserved                      : 14  ; /* [18..31] */
    } bits;
    /* Define an unsigned member */
    u32 val;
} u_sgpio_cfg02;  /* for Hi1712 */

typedef union {
    struct {
        u32    sgpio_clk_div                 : 16  ; /* [0..15]  */
        u32    reserved                      : 16  ; /* [16..31] */
    } bits;
    u32 val;
} u_sgpio_cfg1;

typedef struct {
    /*  对多个应用进程访问的互斥    */
    struct semaphore access_sem;
    /*  对请求处理的同步    */
    wait_queue_head_t wait_queue;

    /* 对读缓冲的操作的互斥 */
    spinlock_t r_lock;
} sgpio_private_s;

typedef struct {
    void __iomem *sgpio_base[SGPIO_MAX_DEV_NUM];
    u32 sgpio_virq[SGPIO_MAX_DEV_NUM];
    u32 irq_flag[SGPIO_MAX_DEV_NUM];
    char *sgpio_irq_name[SGPIO_MAX_DEV_NUM];
} sgpio_com_s;

#endif
