// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: pwm module sdk interface header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */
#ifndef _PWM_KER__H_
#define _PWM_KER__H_

#include "pwm_csr_addr_define.h"
#include "comm_knl_api.h"
#include "pwm_usr_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys.h"

#define INT_IRQ         0x104
#define COMM_INFO       0
#define FAN_INFO_OFFSET 0xA4
#define PWM_IO_ADD      0x0110
#define FAN_IO_ADD      0x0140
#define FAN_STATUS_ADD  0xA0

#define PWM_TYPE 0x0
#define FAN_TYPE 0x1

#define FAN_LOW_MASK  0xFFFF     /* the mask of channel 0-7 fan. */
#define FAN_HIGH_MASK 0xFFFF0000 /* the mask of channel 8-15 */
#define PWM_LOW_MASK  0x3F
#define PWM_HIGH_MASK 0xFC0

#define PWM_FIRST_HALF             5 /* 0-5 */
#define PWM_MAX_CHANNEL            12
#define PWM_FAN_PAD_CONNECT_FULL   (0xFFFFFFF)
#define FAN_FIRST_HALF             7 /* 0-7 */
#define FAN_MAX_CHANNEL           16
#define FAN_STATUS_MAX_BIT         16
#define FAN_PWM_SECOND_BASE_OFFSET (0x800) /* Base address of the second PWM module */

#define PWM_CLK_FREQ        100000000
#define FAN_NEED_HZ 1000
#define CYCLE_NUM   (PWM_CLK_FREQ / FAN_NEED_HZ) /* 100000 */
#define CYCLE_NUM_2HZ       (PWM_CLK_FREQ / 2) /* 频率 2Hz */
#define HIGH_RATIO  1000
#define LOW_RATIO   100

#define FAN_MEASURE_TIME_REG 0x108

#define FAN_MEASURE_TIME_VALUE 3199

#define DEV_PWM_NAME_KER "pwm"

#define PWM3 3

#define PWM_FAN_MODULE_NUM 2
#define PWM_FAN_MODULE0    0
#define PWM_FAN_MODULE1    1

#define PWM_CHEN_MASK    (0x103f) /* bit0-5,bit12 */
#define PWM_HALF_CH_AMSK (0x3f)   /* bit0-5 */
#define PWM_CHEN_BIT_NUM (6)

#define PWM_CH_OFFSET 12
#define PWM_PWH_OFFSET 8
#define PWM_PWL_OFFSET 4

#define FAN_REG_OFFSET 8
#define FAN_SRD_BIT 8

#define PWM_PAD_WIDTH 4

#define pwm_counter_msg(format, args...) KBOX_MSG(KBOX_COUNTER, format, ##args)

#define PWM_PRD_MASK        0x0FFFFFFF
#define PWM_FAN_TIME_OUT    0x500
typedef struct {
    u32 fan_pad[FAN_MAX_CHANNEL];
    u32 pwm_pad[PWM_MAX_CHANNEL];
} pwm_fan_pad_info;

typedef struct {
    pwm_fan_pad_info pwm_fan_pad;
    u32 virq[PWM_FAN_MODULE_NUM];
    cdev_st infra_pwm_dev;
    void __iomem *infra_pwm_map_addr;
} fan_pwm_mgr;

extern void __iomem *pwm_fan_baseoffset_convert(u32 type, u32 chan);
extern u32 pwm_fan_chan_convert(u32 type, u32 ori_chan);

#endif /* _PWM_KER__H_ */
