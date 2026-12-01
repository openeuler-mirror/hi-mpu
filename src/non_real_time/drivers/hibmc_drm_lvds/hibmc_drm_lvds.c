// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <drm/drm_atomic_helper.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_print.h>
#include <drm/drm_panel.h>
#include <drm/drm_crtc.h>
#include <drm/drm_panel.h>
#include <video/display_timing.h>
#include <video/of_display_timing.h>
#include <video/videomode.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include "hibmc_drm_drv.h"
#include "hibmc_drm_regs.h"
#include "lvds/hibmc_lvds.h"

static int hibmc_connector_get_modes(struct drm_connector *connector)
{
    struct hibmc_lvds *lvds = to_hibmc_lvds(connector);
    struct drm_panel *panel = lvds->panel;
    struct drm_display_mode *mode;
    int hdisplay = 0;
    int vdisplay = 0;
    int ret;
    int count;

    ret = drm_panel_get_modes(panel, connector);

    list_for_each_entry(mode, &connector->probed_modes, head)  {
        printk("hdisplay is %d, vdisplay is %d\n", mode->hdisplay, mode->vdisplay);
        hdisplay = mode->hdisplay;
        vdisplay = mode->vdisplay;
    }

    count = drm_add_modes_noedid(connector, connector->dev->mode_config.max_width,
                                 connector->dev->mode_config.max_height);
    drm_set_preferred_mode(connector, hdisplay, vdisplay);

    return ret;
}

static const struct drm_encoder_funcs hibmc_encoder_funcs = {
    .destroy = drm_encoder_cleanup,
};

static const struct drm_connector_helper_funcs hibmc_connector_helper_funcs = {
    .get_modes = hibmc_connector_get_modes,
};

static const struct drm_connector_funcs hibmc_connector_funcs = {
    .fill_modes = drm_helper_probe_single_connector_modes,
    .destroy = drm_connector_cleanup,
    .reset = drm_atomic_helper_connector_reset,
    .atomic_duplicate_state = drm_atomic_helper_connector_duplicate_state,
    .atomic_destroy_state = drm_atomic_helper_connector_destroy_state,
};

static void hibmc_encoder_mode_set(struct drm_encoder *encoder,
                                   struct drm_display_mode *mode,
                                   struct drm_display_mode *adj_mode)
{
    u32 reg;
    struct drm_device *dev = encoder->dev;
    struct hibmc_drm_private *priv = to_hibmc_drm_private(dev);

    reg = readl(priv->mmio + HIBMC_DISPLAY_CONTROL_HISILE);
    reg |= HIBMC_DISPLAY_CONTROL_FPVDDEN(1);
    reg |= HIBMC_DISPLAY_CONTROL_PANELDATE(1);
    reg |= HIBMC_DISPLAY_CONTROL_FPEN(1);
    reg |= HIBMC_DISPLAY_CONTROL_VBIASEN(1);
    writel(reg, priv->mmio + HIBMC_DISPLAY_CONTROL_HISILE);
}

static void hibmc_lvds_encoder_enable(struct drm_encoder *drm_encoder,
                                      struct drm_atomic_state *state)
{
    printk("lvds init\n");
    drv_lvds_module_init();
}

static void hibmc_lvds_encoder_disable(struct drm_encoder *drm_encoder,
                                       struct drm_atomic_state *state)
{
    printk("lvds exit\n");
    drv_lvds_module_exit();
}

static const struct drm_encoder_helper_funcs hibmc_encoder_helper_funcs = {
    .atomic_enable = hibmc_lvds_encoder_enable,
    .atomic_disable = hibmc_lvds_encoder_disable,
    .mode_set = hibmc_encoder_mode_set,
};

int hibmc_find_panel(struct drm_panel **panel)
{
    struct device_node *nd;
    struct platform_device *pdev;

    nd = of_find_node_by_name(NULL, "panel-lvds");
    if (nd == NULL) {
        printk("can't find device_node panel-lvds\n");
        return -ENODEV;
    }

    pdev = of_find_device_by_node(nd);
    if (!pdev) {
        printk("Device not found for given device node.\n");
        return -ENODEV; // 处理设备未找到的情况
    }

    *panel = of_drm_find_panel(nd);
    if (*panel == NULL) {
        printk("can't find panel\n");
    }

    return 0;
}

int hibmc_lvds_init(struct hibmc_drm_private *priv)
{
    struct drm_device *dev = priv->dev;
    struct hibmc_lvds *lvds = &priv->lvds;
    struct drm_encoder *encoder = &lvds->encoder;
    struct drm_crtc *crtc = &priv->crtc;
    struct drm_connector *connector = &lvds->connector;
    int ret;

    lvds->dev = dev;
    ret = hibmc_find_panel(&lvds->panel);
    if (ret) {
        return ret;
    }

    ret = drv_lvds_init_addr();
    if (ret) {
        return ret;
    }

    encoder->possible_crtcs = drm_crtc_mask(crtc);
    ret = drm_encoder_init(dev, encoder, &hibmc_encoder_funcs, DRM_MODE_ENCODER_LVDS, NULL);
    if (ret) {
        drm_err(dev, "failed to init encoder: %d\n", ret);
        return ret;
    }

    drm_encoder_helper_add(encoder, &hibmc_encoder_helper_funcs);

    ret = drm_connector_init(dev, connector, &hibmc_connector_funcs, DRM_MODE_CONNECTOR_LVDS);
    if (ret) {
        drm_err(dev, "failed to init connector: %d\n", ret);
        return ret;
    }

    drm_connector_helper_add(connector, &hibmc_connector_helper_funcs);
    drm_connector_attach_encoder(connector, encoder);

    return 0;
}