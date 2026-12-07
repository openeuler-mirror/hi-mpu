// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef HIBMC_DRM_DRV_H
#define HIBMC_DRM_DRV_H

#include <linux/gpio/consumer.h>
#include <linux/i2c-algo-bit.h>
#include <linux/i2c.h>

#include <drm/drm_edid.h>
#include <drm/drm_fb_helper.h>
#include <drm/drm_framebuffer.h>

#include "comm_knl_api.h"

struct drm_device;

struct hibmc_lvds {
    struct drm_device *dev;
    struct drm_panel *panel;
    struct drm_encoder encoder;
    struct drm_connector connector;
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
    struct hibmc_lvds lvds;
    bool mode_config_initialized;
    bool irq_installed;
    int irq;
};

static inline struct hibmc_lvds *to_hibmc_lvds(struct drm_connector *connector)
{
    return container_of(connector, struct hibmc_lvds, connector);
}

static inline struct hibmc_drm_private *to_hibmc_drm_private(struct drm_device *dev)
{
    return (struct hibmc_drm_private *)(dev->dev_private);
}

void hibmc_set_power_mode(struct hibmc_drm_private *priv, unsigned int power_mode);
void hibmc_set_current_gate(struct hibmc_drm_private *priv, unsigned int gate);

int hibmc_de_init(struct hibmc_drm_private *priv);
int hibmc_lvds_init(struct hibmc_drm_private *priv);

int hibmc_mm_init(struct hibmc_drm_private *hibmc);
void hibmc_mm_fini(struct hibmc_drm_private *hibmc);
int hibmc_dumb_create(struct drm_file *file, struct drm_device *dev, struct drm_mode_create_dumb *args);

void hibmc_dump_edid(struct drm_device *dev, struct edid *edid);
extern const struct drm_mode_config_funcs hibmc_mode_funcs;

#endif
