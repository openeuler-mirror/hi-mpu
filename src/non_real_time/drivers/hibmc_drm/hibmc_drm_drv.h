// SPDX-License-Identifier: GPL-2.0-or-later
/*
* GPU vga and dp driver, which can be used with the Linux drm framework.
*
* Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
*/

#ifndef HIBMC_DRM_DRV_H
#define HIBMC_DRM_DRV_H

#include <drm/drm_edid.h>
#include <drm/drm_fb_helper.h>
#include <drm/drm_framebuffer.h>
#include <linux/gpio/consumer.h>
#include <linux/i2c-algo-bit.h>
#include <linux/i2c.h>
#include "comm_knl_api.h"
#include "dp/dp_hw.h"

struct drm_device;

struct hibmc_vdac {
    struct drm_device *dev;
    struct drm_encoder encoder;
    struct drm_connector connector;
    struct i2c_adapter adapter;
    struct i2c_algo_bit_data bit_data;
};

struct hibmc_drm_private {
    /* hw */
    void __iomem   *mmio;
    void __iomem   *fb_map;
    unsigned long  fb_base;
    unsigned long  fb_size;
    /* drm */
    struct drm_device  *dev;
    struct drm_plane primary_plane;
    struct drm_crtc crtc;
    struct hibmc_vdac vdac;
    struct hibmc_dp dp;

    bool mode_config_initialized;
    bool irq_installed;
    int irq;
};

static inline struct hibmc_dp *to_hibmc_dp(struct drm_connector *connector)
{
    return container_of(connector, struct hibmc_dp, connector);
}

static inline struct hibmc_dp *encoder_to_hibmc_dp(struct drm_encoder *encoder)
{
    return container_of(encoder, struct hibmc_dp, encoder);
}

static inline struct hibmc_drm_private *to_hibmc_drm_private(struct drm_device *dev)
{
    return (struct hibmc_drm_private *)(dev->dev_private);
}

static inline struct hibmc_vdac *to_hibmc_vdac(struct drm_connector *connector)
{
    return container_of(connector, struct hibmc_vdac, connector);
}

void hibmc_set_power_mode(struct hibmc_drm_private *priv, unsigned int power_mode);
void hibmc_set_current_gate(struct hibmc_drm_private *priv, unsigned int gate);

int hibmc_de_init(struct hibmc_drm_private *priv);
int hibmc_vdac_init(struct hibmc_drm_private *priv);

int hibmc_mm_init(struct hibmc_drm_private *hibmc);
void hibmc_mm_fini(struct hibmc_drm_private *hibmc);
int hibmc_dumb_create(struct drm_file *file, struct drm_device *dev, struct drm_mode_create_dumb *args);
int hibmc_ddc_create(struct drm_device *drm_dev, struct hibmc_vdac *connector);

int hibmc_dp_init(struct hibmc_drm_private *priv);
irqreturn_t hibmc_dp_hpd_isr(int irq, void *arg);

extern const struct drm_mode_config_funcs hibmc_mode_funcs;

#endif
