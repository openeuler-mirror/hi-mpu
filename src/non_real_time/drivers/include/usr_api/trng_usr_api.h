// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * trng module user interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef _TRNG_USR_API_H_
#define _TRNG_USR_API_H_

/* 设备名 */
#define DEV_TRNG_NAME "trng"

/* 命令字 */
#define LP_TRNG_IOC_MAGIC 't'
#define LP_TRNG_RANDOM       _IOWR(LP_TRNG_IOC_MAGIC, 3, trng_rand_s)
#define LP_TRNG_RESET        _IOWR(LP_TRNG_IOC_MAGIC, 4, int)

#define RANDOM_MAX_CNT (256)   /* 单位为 32bit */

typedef struct tag_trng_rand_s {
    u32 *rand_data;  /* 存储TRNG返回的真随机数的buffer */
    u32 cnt;         /* 要获取的真随机数个数（最大256），一个真随机数占用32bits */
    u32 reserved[2]; /* 保留字段，后续使用 */
} trng_rand_s;

#endif
