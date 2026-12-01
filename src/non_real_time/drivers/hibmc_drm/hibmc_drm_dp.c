// SPDX-License-Identifier: GPL-2.0-or-later
/*
* GPU vga and dp driver, which can be used with the Linux drm framework.
*
* Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
*/

#include <linux/io.h>

#include <drm/drm_probe_helper.h>
#include <drm/drm_simple_kms_helper.h>
#include <drm/drm_atomic_helper.h>
#include <drm/drm_modes.h>
#include <drm/drm_drv.h>
#include <drm/drm_edid.h>
#include <drm/drm_connector.h>

#include "hibmc_drm_drv.h"
#include "hibmc_drm_regs.h"
#include "dp/dp_hw.h"

#define DP_MASKED_SINK_HPD_PLUG_INT	BIT(2)

static int hibmc_connector_get_modes(struct drm_connector *connector)
{
    int count;
    struct edid *drm_edid;
    printk("hibmc_connector_get_modes!\n");

    drm_edid = drm_get_edid(connector, connector->ddc);
    if (drm_edid) {
        drm_info(connector->dev, "hibmc connector get modes suceess\n");
        count = drm_add_edid_modes(connector, drm_edid);
        if (count) {
            goto out;
        }
    }

    count = drm_add_modes_noedid(connector, connector->dev->mode_config.max_width,
                                 connector->dev->mode_config.max_height);
    drm_set_preferred_mode(connector, 1920, 1080); /* 1920x1080 */
    drm_warn(connector->dev, "Get eiids failed.");
out:
    kfree(drm_edid);
    return count;
}

static int hibmc_dp_detect(struct drm_connector *connector, struct drm_modeset_acquire_ctx *ctx, bool force)
{
    mdelay(200);
    struct i2c_adapter *ddc = connector->ddc;
    if (ddc) {
        if (drm_probe_ddc(ddc)) {
            drm_info(connector->dev, "hibmc connector status connected\n");
            return connector_status_connected;
        } else {
            drm_info(connector->dev, "hibmc connector status disconnected\n");
            return connector_status_disconnected;
        }
    }

    return connector_status_unknown;
}

static enum drm_mode_status hibmc_connector_mode_valid(struct drm_connector *connector, struct drm_display_mode *mode)
{
    return MODE_OK;
}

static const struct drm_connector_helper_funcs hibmc_dp_conn_helper_funcs = {
    .get_modes = hibmc_connector_get_modes,
    .mode_valid = hibmc_connector_mode_valid,
    .detect_ctx = hibmc_dp_detect,
};

static int hibmc_dp_late_register(struct drm_encoder *encoder)
{
    struct hibmc_dp *dp = encoder_to_hibmc_dp(encoder);
    hibmc_dp_enable_int(dp);
    return drm_dp_aux_register(&dp->aux);
}

static void hibmc_dp_early_unregister(struct drm_encoder *encoder)
{
    struct hibmc_dp *dp = encoder_to_hibmc_dp(encoder);
    drm_dp_aux_unregister(&dp->aux);
    hibmc_dp_disable_int(dp);
}

static const struct drm_encoder_funcs hibmc_encoder_funcs = {
    .destroy = drm_encoder_cleanup,
    .late_register = hibmc_dp_late_register,
    .early_unregister = hibmc_dp_early_unregister,
};

static const struct drm_connector_funcs hibmc_dp_conn_funcs = {
    .reset = drm_atomic_helper_connector_reset,
    .fill_modes = drm_helper_probe_single_connector_modes,
    .destroy = drm_connector_cleanup,
    .atomic_duplicate_state = drm_atomic_helper_connector_duplicate_state,
    .atomic_destroy_state = drm_atomic_helper_connector_destroy_state,
};

static inline int hibmc_dp_prepare(struct hibmc_dp *dp, struct drm_display_mode *mode)
{
    int ret;

    hibmc_dp_display_en(dp, false);

    ret = hibmc_dp_mode_set(dp, mode);
    if (ret) {
        drm_err(dp->drm_dev, "hibmc dp mode set failed: %d\n", ret);
    }

    return ret;
}

static void hibmc_dp_encoder_enable(struct drm_encoder *drm_encoder, struct drm_atomic_state *state)
{
    struct hibmc_dp *dp = container_of(drm_encoder, struct hibmc_dp, encoder);
    struct drm_display_mode *mode = &drm_encoder->crtc->state->mode;

    if (hibmc_dp_prepare(dp, mode)) {
        return;
    }

    hibmc_dp_display_en(dp, true);
}

static void hibmc_encoder_mode_set(struct drm_encoder *encoder, struct drm_display_mode *mode,
                                   struct drm_display_mode *adj_mode)
{
    u32 reg;
    struct drm_device *dev = encoder->dev;
    struct hibmc_drm_private *priv = dev->dev_private;

    reg = readl(priv->mmio + HIBMC_DISPLAY_CONTROL_HISILE);
    reg |= HIBMC_DISPLAY_CONTROL_FPVDDEN(1);
    reg |= HIBMC_DISPLAY_CONTROL_PANELDATE(1);
    reg |= HIBMC_DISPLAY_CONTROL_FPEN(1);
    reg |= HIBMC_DISPLAY_CONTROL_VBIASEN(1);
    writel(reg, priv->mmio + HIBMC_DISPLAY_CONTROL_HISILE);
}

static void hibmc_dp_encoder_disable(struct drm_encoder *drm_encoder, struct drm_atomic_state *state)
{
    struct hibmc_dp *dp = container_of(drm_encoder, struct hibmc_dp, encoder);

    hibmc_dp_display_en(dp, false);
}

static const struct drm_encoder_helper_funcs hibmc_dp_encoder_helper_funcs = {
    .atomic_enable = hibmc_dp_encoder_enable,
    .atomic_disable = hibmc_dp_encoder_disable,
    .mode_set = hibmc_encoder_mode_set,
};

irqreturn_t hibmc_dp_hpd_isr(int irq, void *arg)
{
    struct drm_device *dev = (struct drm_device *)arg;
    struct hibmc_drm_private *priv = to_hibmc_drm_private(dev);
    int idx;
    if (!drm_dev_enter(dev, &idx)) {
        return -ENODEV;
    }

    if (priv->dp.irq_status & DP_MASKED_SINK_HPD_PLUG_INT) {
        drm_info(priv->dev, "HPD IN isr occur!\n");
        hibmc_dp_hpd_cfg(&priv->dp);
    } else {
        drm_info(priv->dev, "HPD OUT isr occur!\n");
        hibmc_dp_reset_link(&priv->dp);
    }

    if (dev->registered) {
        drm_info(priv->dev, "Call kernel api sent hotplug event\n");
        drm_helper_hpd_irq_event(dev);
    }

    drm_dev_exit(idx);
    return IRQ_HANDLED;
}

int hibmc_dp_init(struct hibmc_drm_private *priv)
{
    struct drm_device *dev = priv->dev;
    struct drm_crtc *crtc = &priv->crtc;
    struct hibmc_dp *dp = &priv->dp;
    struct drm_connector *connector = &dp->connector;
    struct drm_encoder *encoder = &dp->encoder;
    int ret;

    dp->mmio = priv->mmio;
    dp->drm_dev = dev;

    ret = hibmc_dp_hw_init(&priv->dp);
    if (ret) {
        drm_err(dev, "hibmc dp hw init failed: %d\n", ret);
        return ret;
    } else {
        drm_info(dev, "hibmc dp hw init success\n");
    }

    hibmc_dp_display_en(&priv->dp, false);

    encoder->possible_crtcs = drm_crtc_mask(crtc);
    ret = drm_encoder_init(dev, encoder, &hibmc_encoder_funcs, DRM_MODE_ENCODER_TMDS, NULL);
    if (ret) {
        drm_err(dev, "init dp encoder failed: %d\n", ret);
        return ret;
    }

    drm_encoder_helper_add(encoder, &hibmc_dp_encoder_helper_funcs);

    ret = drm_connector_init_with_ddc(dev, connector, &hibmc_dp_conn_funcs,
                                      DRM_MODE_CONNECTOR_DisplayPort, &dp->aux.ddc);
    if (ret) {
        drm_err(dev, "init dp connector failed: %d\n", ret);
        return ret;
    }

    drm_connector_helper_add(connector, &hibmc_dp_conn_helper_funcs);
    drm_connector_attach_encoder(connector, encoder);
    connector->polled = DRM_CONNECTOR_POLL_HPD;
    return 0;
}
