// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */


#ifndef _ADC2_H
#define _ADC2_H

#define ADC_CH_PER_REG          2
#define ADC_DATA_REG_OFFSET     4
#define ADC_DATA_REG_SHIFT_16   16

#define VSENSOR_CTRL1_DEFAULT_CFG 0x41C011

#define VSENSOR_CHAN_EN         BIT(15)
#define VSENSOR_BGR_TOP_EN      BIT(10)
#define VSENSOR_START           BIT(1)
#define VSENSOR_EN              BIT(0)

#define VSENSOR_AVERAGE_NUM             0x10
#define VSENSOR_CRTL0_BGR_TRIM_DC_SHIFT 2

typedef struct adc_host {
    cdev_st adc_dev;
    spinlock_t adc_lock;
    u32 virq;
    u32 alarm_msg;
    /* reserved */
} adc_host_s;

typedef struct adc_alarm adc_alarm_s;
typedef struct adc_voltage adc_voltage_s;

#define ADC_ENABLE               0x1
#define ADC_DISABLE              0x0
#define ADC_CHANNEL_NUM          16
#define ADC_IOC_MAXNR            4
#define ADC_IRQ_DISABLE          0x0
#define ADC_ALARM_THRES_MASK     0xFFF
#define ADC_VOL_VALUE_MASK       0xFFF
#define ADC_ALARM_H_THRES_SHIFT  12

#endif /* _ADC_H */
