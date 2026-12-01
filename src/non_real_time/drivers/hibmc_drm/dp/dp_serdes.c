// SPDX-License-Identifier: GPL-2.0-or-later
/*
* dp driver, which can be used with the Linux drm framework.
*
* Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
*/

#include <drm/drm_device.h>
#include <drm/drm_print.h>
#include <linux/delay.h>
#include "dp_comm.h"
#include "dp_config.h"
#include "dp_reg.h"

#define FOUR 4
#define THREE_HUNDRED 300
#define FIVE_HUNDRED 500
#define TEN 10
#define ONE_HUNDRED_SIXTY_TWO 162

int hibmc_dp_serdes_set_tx_cfg(struct hibmc_dp_dev *dp, u8 train_set[HIBMC_DP_LANE_NUM_MAX], size_t train_set_size)
{
    static const u32 serdes_tx_cfg[FOUR][FOUR] = {
        {DP_SERDES_VOL0_PRE0, DP_SERDES_VOL0_PRE1, DP_SERDES_VOL0_PRE2, DP_SERDES_VOL0_PRE3},
        {DP_SERDES_VOL1_PRE0, DP_SERDES_VOL1_PRE1, DP_SERDES_VOL1_PRE2},
        {DP_SERDES_VOL2_PRE0, DP_SERDES_VOL2_PRE1},
        {DP_SERDES_VOL3_PRE0}
    };

    if (train_set_size / sizeof(u8) < HIBMC_DP_LANE_NUM_MAX) {
        return -EINVAL;
    }

    int cfg[2];
    int i;

    for (i = 0; i < HIBMC_DP_LANE_NUM_MAX; i++) {
        cfg[i] = serdes_tx_cfg[FIELD_GET(DP_TRAIN_VOLTAGE_SWING_MASK, train_set[i])]
                              [FIELD_GET(DP_TRAIN_PRE_EMPHASIS_MASK, train_set[i])];
        if (!cfg[i]) {
            return -EINVAL;
        }

        /* lane1 offset is 4 */
        writel(FIELD_PREP(HIBMC_DP_PMA_TXDEEMPH, cfg[i]),
               dp->serdes_base + HIBMC_DP_PMA_LANE0_OFFSET + i * FOUR);
    }

    usleep_range(THREE_HUNDRED, FIVE_HUNDRED);

    if (readl(dp->serdes_base + HIBMC_DP_LANE_STATUS_OFFSET) != DP_SERDES_DONE) {
        drm_dbg_dp(dp->dev, "dp serdes cfg failed\n");
        return -EAGAIN;
    }

    return 0;
}

int hibmc_dp_serdes_rate_switch(u8 rate, struct hibmc_dp_dev *dp)
{
    writel(rate, dp->serdes_base + HIBMC_DP_LANE0_RATE_OFFSET);
    writel(rate, dp->serdes_base + HIBMC_DP_LANE1_RATE_OFFSET);

    usleep_range(THREE_HUNDRED, FIVE_HUNDRED);

    if (readl(dp->serdes_base + HIBMC_DP_LANE_STATUS_OFFSET) != DP_SERDES_DONE) {
        drm_dbg_dp(dp->dev, "dp serdes rate switching failed\n");
        return -EAGAIN;
    }

    if (rate < DP_SERDES_BW_8_1)
        drm_dbg_dp(dp->dev, "reducing serdes rate to :%d\n",
                   rate ? rate * HIBMC_DP_LINK_RATE_CAL * TEN : ONE_HUNDRED_SIXTY_TWO);

    return 0;
}

int hibmc_dp_serdes_init(struct hibmc_dp_dev *dp)
{
    dp->serdes_base = dp->base + HIBMC_DP_HOST_OFFSET;

    writel(FIELD_PREP(HIBMC_DP_PMA_TXDEEMPH, DP_SERDES_VOL0_PRE0),
           dp->serdes_base + HIBMC_DP_PMA_LANE0_OFFSET);
    writel(FIELD_PREP(HIBMC_DP_PMA_TXDEEMPH, DP_SERDES_VOL0_PRE0),
           dp->serdes_base + HIBMC_DP_PMA_LANE1_OFFSET);

    return hibmc_dp_serdes_rate_switch(DP_SERDES_BW_8_1, dp);
}
