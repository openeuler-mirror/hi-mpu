// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * gpio module header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026 All rights reserved.
 */

#ifndef _GPIO_KER_H_
#define _GPIO_KER_H_
#include "gpio_usr_api.h"
#include "gpio_interrupt.h"

#define GPIO_DEV_NAME_KER "gpio_hisi"

#define GPIO_ADDR_OFFSET_LEN 0x10000

#define GROUP0_INDEX 0 /* 第1组管脚对应的索引 */
#define GROUP1_INDEX 1 /* 第2组管脚对应的索引 */
#define GROUP2_INDEX 2 /* 第3组管脚对应的索引 */
#define GROUP3_INDEX 3 /* 第4组管脚对应的索引 */
#define GROUP4_INDEX 4 /* 第5组管脚对应的索引 */
#define GROUP5_INDEX 5 /* 第6组管脚对应的索引 */

#define MAX_GPIO_IRQNAME_LEN 10

/* GPIO寄存器地址 ,GPIO 32bit 寄存器，每个bit代表一个管脚 */
#define REG_GPIO_OUTPUT       0x0  /* OUTPUT寄存器 */
#define REG_GPIO_DIR          0x4  /* 方向寄存器 0-输入 1-输出 */
#define REG_GPIO_PORTCTRL     0x8  /* 保留0-软件控制 1-硬件控制 */
#define REG_GPIO_INTEN        0x30 /* 0 - 正常GPIO信号，1 - 中断信号 */
#define REG_GPIO_INTMASK      0x34 /* 中断屏蔽寄存器 0-不屏蔽，1-屏蔽 */
#define REG_GPIO_INTTYPE      0x38 /* 中断触发类型 0-电平触发，1-边沿触发 */
#define REG_GPIO_INTPOLARITY  0x3c /* 中断触发极性 0-低电平/下降沿触发 ，1-高电平/上升沿触发 */
#define REG_GPIO_INTSTATUS    0x40 /* 屏蔽后状态状态寄存器 */
#define REG_GPIO_INTRAWSTATUS 0x44 /* 原始中断状态寄存器 */
#define REG_GPIO_INTDEBOUNCE  0x48 /* 去毛刺控制寄存器 */
#define REG_GPIO_INTCLR       0x4c /* 中断清除 0-不清除，1-清除 */
#define REG_GPIO_INPUT        0x50 /* INPUT寄存器 */
#define REG_GPIO_SYNC         0x60 /* 中断同步使能寄存器 0-不同步到PCLK,1-同步到PCLK */

#define MAX_FUNC_CNT  8
#define GPIO_NAME_LEN 20

#define FALLING_EDGE 2
#define RISING_EDGE  3
 
#define GPIO_LEVEL_LOW  0
#define GPIO_LEVEL_HIGH 1

#define GPIO_TOTAL_MAX_PIN_NUM 160 /* 指示最大可用的gpio脚，主要用于isr个数的指定 */
#define GPIO_IRQ_TYPE          3

#define GPIO24  24
#define GPIO99  99
#define GPIO100 100
#define GPIO118 118
#define GPIO_TEST_PIN  127

/* 一个脚配置成一种一种功能一个寄存器就可以搞定，但是存在一个寄存器可以控制多个脚的情况 */
#define MAX_GPIO_CNT 127
#define FUNC_GPIO    1
#define MAX_GPIO_CNT_V2 148

#define SPEC_GPIO_BIT30_PIN 158
#define SPEC_GPIO_BIT31_PIN 159

#define GPIO_BIT30 BIT(30)
#define GPIO_BIT0  1U

#define CLEAR_BIT(val, mask)                     ((val) & (~(mask)))
#define SET_BIT(val, mask)                       ((val) | (mask))

u32 gpio_read_reg(u32 group, u32 offset);
void gpio_write_reg(u32 group, u32 offset, u32 val);

#define GPIO_CLEAR_REG_BIT(group, reg, pin_mask) \
    do {                                         \
        u32 val;                                 \
        val = gpio_read_reg(group, reg);         \
        val = CLEAR_BIT(val, pin_mask);          \
        gpio_write_reg(group, reg, val);         \
    } while (0)
#define GPIO_SET_REG_BIT(group, reg, pin_mask) \
    do {                                       \
        u32 val;                               \
        val = gpio_read_reg(group, reg);       \
        val = SET_BIT(val, pin_mask);          \
        gpio_write_reg(group, reg, val);       \
    } while (0)

// 给第port组gpio的reg寄存器的第pinmask管脚清0，或者置1
#define GPIO_SET_REG_BIT_VAL(group, reg, pin_mask, bitval) \
    do {                                                   \
        if ((bitval) == 0) {                                 \
            GPIO_CLEAR_REG_BIT(group, reg, pin_mask);      \
        } else {                                           \
            GPIO_SET_REG_BIT(group, reg, pin_mask);        \
        }                                                  \
    } while (0)
#define GPIO_GET_REG_BIT_VAL(group, reg, pin_mask) ((gpio_read_reg(group, reg) & (pin_mask)) ? 1 : 0)

/* 驱动内部定义外部中断引脚 */
#define TOTAL_INT_NUM 21

/* 提供接口供上层使用的外部中断引脚 */
#define TOTAL_USER_INT_NUM 20

#define GPIO_INT_STATE_IDLE  0 /* 没有中断产生 */
#define GPIO_INT_STATE_READY 1 /* 中断产生 */

#define INT_NO_HAPPEN 0
#define INT_HAPPEN    1

#define WAIT_ALL_TIME 0xffffffff

#define EDGE_TYPE 1 /* 边沿触发 */
#define UP_TYPE   1 /* 上升沿或高电平触发 */

#define IO_R_GPIO_NUM (64) /* ioconfig(R)中可配置的gpio管脚数 */
#define IO_T_GPIO_NUM (63) /* ioconfig(T)中可配置的gpio管脚数 */

#define IO_MAX_ID (126) /* 可配置驱动力的最大管脚号(对应GPIO的最大管脚号) */
#define IO_MAX_ID_V2 147 /* 可配置驱动力的最大管脚号(对应GPIO的最大管脚号) */

#define GPIO_DIR_INPUT  0
#define GPIO_DIR_OUTPUT 1

typedef struct {
    u32 pin;
    u32 s_pin_start; /* pin配置为gpio时，同步变化的gpio脚的起始pin,做保留使用 */
    u32 s_pin_end;   /* pin配置为gpio时，同步变化的gpio脚的终止pin */
    u32 func_cnt;    /* 该管脚支持配置功能的个数 */
    u32 func[MAX_FUNC_CNT];
    u32 reg_type[MAX_FUNC_CNT];
    u32 reg_off[MAX_FUNC_CNT];
    u32 reg_mask[MAX_FUNC_CNT];
    u32 reg_val[MAX_FUNC_CNT];
} gpio_func_set_s;

typedef struct {
    /* 对多个应用进程访问的互斥 */
    struct semaphore access_sem;

    /* 对请求处理的同步 */
    wait_queue_head_t wait_queue;
} gpio_int_private_s;

typedef struct {
    u32 ext_int_num; /* 0-19的索引 */
    u32 gpio_pin;    /* 对应的gpio引脚 */
} ext_int_s;

typedef struct gpio_isr_handler_st {
    gpio_isr isr;
    void *data;
} gpio_isr_handler_s;

typedef struct {
    u32 int_event[TOTAL_INT_NUM];
    u32 init_flag;                            /* 已初始化1，未初始化0 */
    u32 ext_int_pin_mask[GPIO_GROUP_ARR_SIZE]; /* 对应的mask为1则代表为外部中断管脚 */
    ext_int_s ext_int_info[TOTAL_INT_NUM];
    gpio_isr_handler_s gpio_isr_handler[GPIO_TOTAL_MAX_PIN_NUM];
    gpio_int_private_s gpio_int_private[TOTAL_INT_NUM];
} gpio_int_mgr_s;

typedef struct {
    void __iomem *gpio_base;
    cdev_st gpio_dev;
    spinlock_t gpio_lock[GPIO_GROUP_ARR_SIZE];
    spinlock_t gpio_register_lock[GPIO_GROUP_ARR_SIZE];
    u32 virq[GPIO_GROUP_ARR_SIZE];
    s8 gpio_irq_name[GPIO_GROUP_ARR_SIZE][MAX_GPIO_IRQNAME_LEN];
    u32 irq_flag[GPIO_GROUP_ARR_SIZE];
    u32 init_flag; /* 0-未初始化 1-已初始化 */
} gpio_pri_mgr_s;

typedef struct {
    gpio_int_mgr_s* (*get_ext_int)(void);
    gpio_func_set_s* (*get_pin_mult_tbl)(void);
    bool (*gpio_pin_num_valid)(u32 pin);
    s32 (*gpio_set_drive_config)(const io_drive_config_info_s *io_drive_config_info);
    s32 (*gpio_get_drive_config)(io_drive_config_info_s *io_drive_config_info);
    s32 (*gpio_check_pin)(const gpio_info_s *gpio_info);
    u32 (*get_group_pin_count)(u32 group_num);
    u32 (*get_group_pin_mask)(u32 group_num, u32 pin_no);
    s32 (*io_cfg_reg_read_write_by_type)(u32 reg_type, u32 off, u32 mask, u32 val);
    s32 (*io_cfg_reg_read_by_type)(u32 reg_type, u32 off, u32 mask, u32 *val);
} gpio_process_func_s;

s32 gpio_config(u32 pin);
s32 gpio_write(u32 pin, u8 val);
s32 gpio_read(u32 pin, u8 *val);
s32 gpio_write_regs(u32 pin, u8 val);
s32 gpio_isr_start(u32 pin);
s32 gpio_isr_stop(u32 pin);
s32 gpio_isr_clean(u32 pin);
s32 gpio_set_reuse_by_pinfunc(u32 pin, u32 func_type);
gpio_process_func_s get_gpio_func_ops(void);
spinlock_t* get_gpio_group_lock(u32 group);
spinlock_t* get_gpio_group_register_lock(u32 group);
s32 gpio_get_group_pin_num(u32 pin, u32 *group, u32 *pin_num, u32 *pin_mask);
s32 gpio_check_init(void);

#endif
