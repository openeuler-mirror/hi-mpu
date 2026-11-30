// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: trng driver api interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <asm/memory.h>
#include <linux/io.h>   /* ioremap */
#include <linux/delay.h>

#include "trng_ker.h"
#include "trng_api.h"

s32 trng_get_random_user(u32 *data, u32 random_nums)
{
    u32 temp_data[RANDOM_GRP_CNT]; /* 一组随机数包含 4 个word，128bit */
    u32 cp_size = 0;
    u32 time_out;
    s32 ret;
    u32 i;

    if (data == NULL) {
        LOG(LOG_ERROR, "[T] data is NULL!");
        return -EINVAL;
    }

    for (i = 0; i < random_nums; i += cp_size) {
        time_out = TRNG_RANDOM_TMOUT;
        do {
            /* 读取128bit随机数 */
            temp_data[RANDOM_0] = trng_readl(LP_TRNG_RAN_DATA0_REG); /* random 0 */
            temp_data[RANDOM_1] = trng_readl(LP_TRNG_RAN_DATA1_REG); /* random 1 */
            temp_data[RANDOM_2] = trng_readl(LP_TRNG_RAN_DATA2_REG); /* random 2 */
            temp_data[RANDOM_3] = trng_readl(LP_TRNG_RAN_DATA3_REG); /* random 3 */
            if (time_out != TRNG_RANDOM_TMOUT) {
                msleep(1);
            }
            --time_out;
        } while ((!temp_data[RANDOM_0] || !temp_data[RANDOM_1] || !temp_data[RANDOM_2] || !temp_data[RANDOM_3])
                 && time_out > 0);

        if (time_out == 0) {
            LOG(LOG_ERROR, "[T] lp trng get random timeout!");
            return -EFAULT;
        }

        /* 拷贝128bit随机数到目标地址 */
        cp_size = (random_nums - i > RANDOM_GRP_CNT) ? RANDOM_GRP_CNT : (random_nums - i);
        ret = memcpy_s(data + i, (random_nums - i) * sizeof(u32), temp_data, cp_size * sizeof(u32));
        if (ret != 0) {
            LOG(LOG_ERROR, "memcpy_s failed, dst_len: %u, src_len: %u",
                (random_nums - i) * sizeof(u32), cp_size * sizeof(u32));
            return -EFAULT;
        }
    }

    return 0;
}
EXPORT_SYMBOL(trng_get_random_user);
