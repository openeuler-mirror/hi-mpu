// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb user api - Version 3095
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _IPMB_USR_API_H_
#define _IPMB_USR_API_H_

/* 依赖公共头文件 */
#include "comm/ipmb_usr_common_api.h"

/* 3095版本特有定义 */
#define IPMB_MAX_CHANNEL 7
#define MIN_MSG_LEN      6
#define MAX_IPMB_NUM     (IPMB_MAX_CHANNEL + 1)

/* 3095版本额外命令 */
#define IPMB_CMD_SET_SCL    _IOW(IPMB_IOC_MAGIC, 10, int)
#define IPMB_CMD_GET_SCL    _IOR(IPMB_IOC_MAGIC, 11, int)
#define IPMB_CMD_SET_PRER   _IOW(IPMB_IOC_MAGIC, 12, int)
#define IPMB_CMD_GET_PRER   _IOR(IPMB_IOC_MAGIC, 13, int)
#define IPMB_CMD_GET_MTSR_REG   _IOR(IPMB_IOC_MAGIC, 14, ipmb_mtsr_reg_s)
#define IPMB_CMD_FORCE_RESET    _IOW(IPMB_IOC_MAGIC, 15, int)

#define IPMB_SCL_MIN        8
#define IPMB_SCL_MAX        28

/* 3095版本特有结构体 */
typedef struct {
    u32 bus;
    u32 mtsr_reg;
} ipmb_mtsr_reg_s;

typedef struct {
    u32 timeout;
    u8 mask_read[MAX_IPMB_NUM];
    u8 data_ready[MAX_IPMB_NUM];
    u32 reserved;
} ipmb_check_info_s, *pipmb_check_info_s;

typedef struct {
    u32 bus_id;
    u32 scl;            /* 配置SCL的低电平占空比，取值[8, 28](一个频率周期分为29等份) */
} ipmb_scl_s, *pipmb_scl_s;

/* 注意：与公共头文件定义不同，这里没有指针类型 */
typedef struct {
    u32 bus_id;
    u32 prer;            /* 配置ipmb的预分频系数, 取值范围[8-35] */
} ipmb_prer_s;

typedef struct {
    u64 core_dis_cnt;
    u64 intr_time_out_flag_cnt;
    u64 intr_sda_hi_cnt;
    u64 intr_scl_hi_cnt;
    u64 intr_sda_lo_cnt;
    u64 intr_scl_lo_cnt;
    u64 intr_sto_except_flag_cnt;
    u64 intr_trans_busy_cnt;
    u64 recv_num_zero_cnt;
    u64 recv_queue_invld_cnt;
} ipmb_err_info_s;

#endif /* _IPMB_USR_API_H_ */