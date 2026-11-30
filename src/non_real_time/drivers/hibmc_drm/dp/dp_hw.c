// SPDX-License-Identifier: GPL-2.0-or-later
/*
* dp driver, which can be used with the Linux drm framework.
*
* Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
*/

#include <linux/io.h>
#include <linux/delay.h>
#include "dp_config.h"
#include "dp_comm.h"
#include "dp_reg.h"
#include "dp_hw.h"

static void hibmc_dp_set_tu(struct hibmc_dp_dev *dp, struct drm_display_mode *mode)
{
    u32 tu_symbol_frac_size;
    u32 tu_symbol_size;
    u32 rate_ks;
    u8 lane_num;
    u32 value;
    u32 bpp;

    lane_num = dp->link.cap.lanes;
    if (lane_num == 0) {
        drm_err(dp->dev, "set tu failed, lane num cannot be 0!\n");
        return;
    }

    bpp = HIBMC_DP_BPP;
    rate_ks = dp->link.cap.link_rate * HIBMC_DP_LINK_RATE_CAL;
    if (mode->clock >= 0) {
        value = ((u32)mode->clock * bpp * FIVE) / (SIXTY_ONE * lane_num * rate_ks);
    } else {
        drm_err(dp->dev, "Invalid clock value: %d\n", mode->clock);
        return;
    }

    if (value % TEN == CARRY_NINE) { /* 9 carry */
        tu_symbol_size = value / TEN + 1;
        tu_symbol_frac_size = 0;
    } else {
        tu_symbol_size = value / TEN;
        tu_symbol_frac_size = value % TEN + 1;
    }

    drm_dbg_dp(dp->dev, "tu value: %u.%u value: %u\n", tu_symbol_size, tu_symbol_frac_size, value);

    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_PACKET, HIBMC_DP_CFG_STREAM_TU_SYMBOL_SIZE, tu_symbol_size);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_PACKET, HIBMC_DP_CFG_STREAM_TU_SYMBOL_FRAC_SIZE, tu_symbol_frac_size);
}

static void hibmc_dp_set_sst(struct hibmc_dp_dev *dp, struct drm_display_mode *mode)
{
    u32 hblank_size;
    u32 htotal_size;
    u32 htotal_int;
    u32 hblank_int;
    u32 fclk; /* flink_clock */

    fclk = dp->link.cap.link_rate * HIBMC_DP_LINK_RATE_CAL;

    if (mode->clock <= 0) {
        drm_err(dp->dev, "Invalid clock value: %d", mode->clock);
        return;
    }
    /* Considering the effect of spread spectrum, the value may be deviated.
     * The coefficient (0.9947) is used to offset the deviation.
     */
    htotal_int = mode->htotal * NIN_THOUSAND_NINE_FORTY_SEVEN / TEH_THOUSAND;
    htotal_size = htotal_int * fclk / (HIBMC_DP_SYMBOL_PER_FCLK * ((u32)mode->clock / ONE_THOUSAND));

    hblank_int = mode->htotal - mode->hdisplay - mode->hdisplay * FIFTY_THREE / TEH_THOUSAND;
    hblank_size = hblank_int * fclk * NIN_THOUSAND_NINE_FORTY_SEVEN /
                  ((u32)mode->clock * TEN * HIBMC_DP_SYMBOL_PER_FCLK);

    drm_dbg_dp(dp->dev, "h_active %u v_active %u htotal_size %u hblank_size %u",
               mode->hdisplay, mode->vdisplay, htotal_size, hblank_size);
    drm_dbg_dp(dp->dev, "flink_clock %u pixel_clock %d", fclk, mode->clock / ONE_THOUSAND);

    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_HORIZONTAL_SIZE, HIBMC_DP_CFG_STREAM_HTOTAL_SIZE, htotal_size);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_HORIZONTAL_SIZE, HIBMC_DP_CFG_STREAM_HBLANK_SIZE, hblank_size);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_PACKET, HIBMC_DP_CFG_STREAM_SYNC_CALIBRATION,
                             HIBMC_DP_SYNC_DELAY(dp->link.cap.lanes));
}

static void hibmc_dp_time_cfg(struct hibmc_dp_dev *dp, struct drm_display_mode *mode)
{
    u32 vblank;

    vblank = mode->vtotal - mode->vdisplay;
    hibmc_dp_reg_write_field(dp, HIBMC_DP_TIMING_GEN_CONFIG0, HIBMC_DP_CFG_TIMING_GEN0_HBLANK,
                             mode->htotal - mode->hdisplay);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_TIMING_GEN_CONFIG0, HIBMC_DP_CFG_TIMING_GEN0_HACTIVE, mode->hdisplay);

    hibmc_dp_reg_write_field(dp, HIBMC_DP_TIMING_GEN_CONFIG2, HIBMC_DP_CFG_TIMING_GEN0_VBLANK, vblank);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_TIMING_GEN_CONFIG2, HIBMC_DP_CFG_TIMING_GEN0_VACTIVE, mode->vdisplay);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_TIMING_GEN_CONFIG3, HIBMC_DP_CFG_TIMING_GEN0_VFRONT_PORCH,
                             mode->vsync_start - mode->vdisplay);
}

static void hibmc_dp_video_cfg(struct hibmc_dp_dev *dp, struct drm_display_mode *mode)
{
    u32 vblank;
    u32 hstart;
    u32 vstart;

    vblank = mode->vtotal - mode->vdisplay;
    hstart = mode->htotal - mode->hsync_start;
    vstart = mode->vtotal - mode->vsync_start;
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CONFIG0, HIBMC_DP_CFG_STREAM_HACTIVE, mode->hdisplay);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CONFIG0, HIBMC_DP_CFG_STREAM_HBLANK, mode->htotal - mode->hdisplay);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CONFIG2, HIBMC_DP_CFG_STREAM_HSYNC_WIDTH,
                             mode->hsync_end - mode->hsync_start);

    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CONFIG1, HIBMC_DP_CFG_STREAM_VACTIVE, mode->vdisplay);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CONFIG1, HIBMC_DP_CFG_STREAM_VBLANK, vblank);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CONFIG3, HIBMC_DP_CFG_STREAM_VFRONT_PORCH,
                             mode->vsync_start - mode->vdisplay);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CONFIG3, HIBMC_DP_CFG_STREAM_VSYNC_WIDTH,
                             mode->vsync_end - mode->vsync_start);

    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_MSA0, HIBMC_DP_CFG_STREAM_VSTART, vstart);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_MSA0, HIBMC_DP_CFG_STREAM_HSTART, hstart);

    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CTRL, HIBMC_DP_CFG_STREAM_VSYNC_POLARITY,
                             mode->flags & DRM_MODE_FLAG_PVSYNC ? 1 : 0);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CTRL, HIBMC_DP_CFG_STREAM_HSYNC_POLARITY,
                             mode->flags & DRM_MODE_FLAG_PHSYNC ? 1 : 0);
}

static void hibmc_dp_link_cfg(struct hibmc_dp_dev *dp, struct drm_display_mode *mode)
{
    u32 timing_delay;
    timing_delay = mode->htotal - mode->hsync_start;

    hibmc_dp_time_cfg(dp, mode);
    hibmc_dp_video_cfg(dp, mode);
    /* MSA mic 0 and 1 */
    writel(HIBMC_DP_MSA1, dp->base + HIBMC_DP_VIDEO_MSA1);
    writel(HIBMC_DP_MSA2, dp->base + HIBMC_DP_VIDEO_MSA2);

    hibmc_dp_set_tu(dp, mode);

    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CTRL, HIBMC_DP_CFG_STREAM_RGB_ENABLE, 0x1);
    hibmc_dp_reg_write_field(dp, HIBMC_DP_VIDEO_CTRL, HIBMC_DP_CFG_STREAM_VIDEO_MAPPING, 0);

    /* divide 2: up even */
    if (timing_delay % TWO) {
        timing_delay++;
    }

    hibmc_dp_reg_write_field(dp, HIBMC_DP_TIMING_MODEL_CTRL, HIBMC_DP_CFG_PIXEL_NUM_TIMING_MODE_SEL1, timing_delay);

    hibmc_dp_set_sst(dp, mode);
}

int hibmc_dp_hw_init(struct hibmc_dp *dp)
{
    struct drm_device *drm_dev = dp->drm_dev;
    struct hibmc_dp_dev *dp_dev;
    int ret;

    dp_dev = devm_kzalloc(drm_dev->dev, sizeof(struct hibmc_dp_dev), GFP_KERNEL);
    if (!dp_dev) {
        return -ENOMEM;
    }

    mutex_init(&dp_dev->lock);
    dp->dp_dev = dp_dev;
    dp_dev->dev = drm_dev;
    dp_dev->base = dp->mmio + HIBMC_DP_OFFSET;

    hibmc_dp_aux_init(dp);

    ret = hibmc_dp_serdes_init(dp_dev);
    if (ret) {
        return ret;
    }

    dp_dev->link.cap.lanes = TWO;
    dp_dev->link.cap.link_rate = DP_LINK_BW_8_1;

    /* hdcp data */
    writel(HIBMC_DP_HDCP, dp_dev->base + HIBMC_DP_HDCP_CFG);
    /* int init */
    writel(0, dp_dev->base + HIBMC_DP_INTR_ENABLE);
    writel(HIBMC_DP_INT_RST, dp_dev->base + HIBMC_DP_INTR_ORIGINAL_STATUS);
    /* rst */
    writel(HIBMC_DP_DPTX_RST, dp_dev->base + HIBMC_DP_DPTX_RST_CTRL);
    /* clock enable */
    writel(HIBMC_DP_CLK_EN, dp_dev->base + HIBMC_DP_DPTX_CLK_CTRL);

    return 0;
}

void hibmc_dp_enable_int(struct hibmc_dp *dp)
{
    struct hibmc_dp_dev *dp_dev = dp->dp_dev;
    writel(HIBMC_DP_INT_ENABLE, dp_dev->base + HIBMC_DP_INTR_ENABLE);
}

void hibmc_dp_disable_int(struct hibmc_dp *dp)
{
    struct hibmc_dp_dev *dp_dev = dp->dp_dev;
    writel(0, dp_dev->base + HIBMC_DP_INTR_ENABLE);
    writel(HIBMC_DP_INT_RST, dp_dev->base + HIBMC_DP_INTR_ORIGINAL_STATUS);
}

void hibmc_dp_hpd_cfg(struct hibmc_dp *dp)
{
    struct hibmc_dp_dev *dp_dev = dp->dp_dev;

    hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_AUX_REQ, HIBMC_DP_CFG_AUX_SYNC_LEN_SEL, 0x0);
    hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_AUX_REQ, HIBMC_DP_CFG_AUX_TIMER_TIMEOUT, 0x1);
    hibmc_dp_reg_write_field(dp->dp_dev, HIBMC_DP_AUX_REQ, HIBMC_DP_CFG_AUX_MIN_PULSE_NUM, CARRY_NINE);
    writel(HIBMC_DP_HDCP, dp_dev->base + HIBMC_DP_HDCP_CFG);
    writel(0, dp_dev->base + HIBMC_DP_INTR_ENABLE);
    writel(HIBMC_DP_INT_RST, dp_dev->base + HIBMC_DP_INTR_ORIGINAL_STATUS);
    writel(HIBMC_DP_INT_ENABLE, dp_dev->base + HIBMC_DP_INTR_ENABLE);
    writel(HIBMC_DP_DPTX_RST, dp_dev->base + HIBMC_DP_DPTX_RST_CTRL);
    writel(HIBMC_DP_CLK_EN, dp_dev->base + HIBMC_DP_DPTX_CLK_CTRL);
}

void hibmc_dp_display_en(struct hibmc_dp *dp, bool enable)
{
    struct hibmc_dp_dev *dp_dev = dp->dp_dev;

    if (enable) {
        hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_VIDEO_CTRL, BIT(0), 0x1);
        writel(HIBMC_DP_SYNC_EN_MASK, dp_dev->base + HIBMC_DP_TIMING_SYNC_CTRL);
        hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_DPTX_GCTL0, BIT(TEN), 0x1);
        writel(HIBMC_DP_SYNC_EN_MASK, dp_dev->base + HIBMC_DP_TIMING_SYNC_CTRL);
    } else {
        hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_DPTX_GCTL0, BIT(TEN), 0);
        writel(HIBMC_DP_SYNC_EN_MASK, dp_dev->base + HIBMC_DP_TIMING_SYNC_CTRL);
        hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_VIDEO_CTRL, BIT(0), 0);
        writel(HIBMC_DP_SYNC_EN_MASK, dp_dev->base + HIBMC_DP_TIMING_SYNC_CTRL);
    }

    msleep(50);
}

int hibmc_dp_mode_set(struct hibmc_dp *dp, struct drm_display_mode *mode)
{
    struct hibmc_dp_dev *dp_dev = dp->dp_dev;
    int ret;

    if (!dp_dev->link.status.channel_equalized) {
        ret = hibmc_dp_link_training(dp_dev);
        if (ret) {
            drm_err(dp->drm_dev, "dp link training failed, ret: %d\n", ret);
            return ret;
        }
    }

    hibmc_dp_display_en(dp, false);
    hibmc_dp_link_cfg(dp_dev, mode);

    return 0;
}

void hibmc_dp_reset_link(struct hibmc_dp *dp)
{
    dp->dp_dev->link.status.clock_recovered = false;
    dp->dp_dev->link.status.channel_equalized = false;
}

static const struct hibmc_dp_color_raw g_rgb_raw[] = {
    {CBAR_COLOR_BAR, 0x000, 0x000, 0x000},
    {CBAR_WHITE,     0xfff, 0xfff, 0xfff},
    {CBAR_RED,       0xfff, 0x000, 0x000},
    {CBAR_ORANGE,    0xfff, 0x800, 0x000},
    {CBAR_YELLOW,    0xfff, 0xfff, 0x000},
    {CBAR_GREEN,     0x000, 0xfff, 0x000},
    {CBAR_CYAN,      0x000, 0x800, 0x800},
    {CBAR_BLUE,      0x000, 0x000, 0xfff},
    {CBAR_PURPLE,    0x800, 0x000, 0x800},
    {CBAR_BLACK,     0x000, 0x000, 0x000},
};

void hibmc_dp_set_cbar(struct hibmc_dp *dp, const struct hibmc_dp_cbar_cfg *cfg)
{
    struct hibmc_dp_dev *dp_dev = dp->dp_dev;
    struct hibmc_dp_color_raw raw_data;

    if (cfg->enable) {
        hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL, BIT(CARRY_NINE), cfg->self_timing);
        hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL, GENMASK(EIGHT, 1), cfg->dynamic_rate);
        if (cfg->pattern == CBAR_COLOR_BAR) {
            hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL, BIT(TEN), 0);
        } else {
            raw_data = g_rgb_raw[cfg->pattern];
            drm_dbg_dp(dp->drm_dev, "r:%x g:%x b:%x\n", raw_data.r_value, raw_data.g_value, raw_data.b_value);
            hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL, BIT(TEN), 1);
            hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL, GENMASK(TWENTY_THREE, TWELVE), raw_data.r_value);
            hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL1, GENMASK(TWENTY_THREE, TWELVE), raw_data.g_value);
            hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL1, GENMASK(ELEVEN, 0), raw_data.b_value);
        }
    }

    hibmc_dp_reg_write_field(dp_dev, HIBMC_DP_COLOR_BAR_CTRL, BIT(0), cfg->enable);
    writel(HIBMC_DP_SYNC_EN_MASK, dp_dev->base + HIBMC_DP_TIMING_SYNC_CTRL);
}