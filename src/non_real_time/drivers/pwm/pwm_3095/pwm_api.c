// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: pwm module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/of_irq.h>
#include <linux/of_address.h>

#include "pwm_ker.h"
#include "pwm_api.h"

void pwm_dfx_dump(void *arg)
{
    u32 high_level_time, offset, ratio, prd, i;
    void __iomem *pwm_map_addr;

    for (i = 0; i < PWM_MAX_CHANNEL; i++) {
        pwm_map_addr = pwm_fan_baseoffset_convert(PWM_TYPE, i);
        offset = PWM_CSR_PRD0_OFFSET_ADDR + (pwm_fan_chan_convert(PWM_TYPE, i) * PWM_CH_OFFSET);
        prd = (readl(pwm_map_addr + offset) & PWM_PRD_MASK) + 1;
        offset = offset + PWM_PWL_OFFSET;
        high_level_time = readl(pwm_map_addr + offset);
        /* 临终遗言，即使异常数据，直接呈现给用户，不处理翻圈 */
        ratio = (u64)(prd - high_level_time) * LOW_RATIO / prd;
        pwm_counter_msg("[PWM] pwm num: %u, period: 0x%x, high level: 0x%x, ratio: %u.\n",
                        i, prd, high_level_time, ratio);
    }
    (void)arg; /* for code check */

    return;
}
