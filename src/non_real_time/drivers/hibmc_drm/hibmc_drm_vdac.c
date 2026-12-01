// SPDX-License-Identifier: GPL-2.0-or-later
/*
* GPU vga and dp driver, which can be used with the Linux drm framework.
*
* Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
*/

#include <drm/drm_atomic_helper.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_print.h>

#include "hibmc_drm_drv.h"
#include "hibmc_drm_regs.h"

static int hibmc_connector_get_modes(struct drm_connector *connector)
{
    int count;
    void *edid;
    struct hibmc_vdac *vdac = to_hibmc_vdac(connector);

    edid = drm_get_edid(connector, &vdac->adapter);
    if (edid) {
        drm_connector_update_edid_property(connector, edid);
        count = drm_add_edid_modes(connector, edid);
        if (count) {
            goto out;
        }
    }

    count = drm_add_modes_noedid(connector, connector->dev->mode_config.max_width,
                                 connector->dev->mode_config.max_height);
                                 
    drm_set_preferred_mode(connector, 1920, 1080); /* 1920x1080 */

    drm_warn(connector->dev, "Get eiids failed.");

out:
    kfree(edid);
    return count;
}

static enum drm_mode_status hibmc_connector_mode_valid(struct drm_connector *connector, struct drm_display_mode *mode)
{
    return MODE_OK;
}

static void hibmc_connector_destroy(struct drm_connector *connector)
{
    struct hibmc_vdac *vdac = to_hibmc_vdac(connector);

    i2c_del_adapter(&vdac->adapter);
    drm_connector_cleanup(connector);
}

static int hibmc_vdac_detect(struct drm_connector *connector, struct drm_modeset_acquire_ctx *ctx, bool force)
{
    mdelay(200);
    struct i2c_adapter *ddc = connector->ddc;
    if (ddc) {
        if (drm_probe_ddc(ddc)) {
            return connector_status_connected;
        } else {
            return connector_status_disconnected;
        }
    }

    return connector_status_unknown;
}

static const struct drm_connector_helper_funcs
    hibmc_connector_helper_funcs = {
    .get_modes = hibmc_connector_get_modes,
    .mode_valid = hibmc_connector_mode_valid,
    .detect_ctx = hibmc_vdac_detect,
};

static const struct drm_connector_funcs hibmc_connector_funcs = {
    .fill_modes = drm_helper_probe_single_connector_modes,
    .destroy = hibmc_connector_destroy,
    .reset = drm_atomic_helper_connector_reset,
    .atomic_duplicate_state = drm_atomic_helper_connector_duplicate_state,
    .atomic_destroy_state = drm_atomic_helper_connector_destroy_state,
};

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

static const struct drm_encoder_helper_funcs hibmc_encoder_helper_funcs = {
    .mode_set = hibmc_encoder_mode_set,
};

static const struct drm_encoder_funcs hibmc_encoder_funcs = {
    .destroy = drm_encoder_cleanup,
};

int hibmc_vdac_init(struct hibmc_drm_private *priv)
{
    struct drm_device *dev = priv->dev;
    struct hibmc_vdac *vdac = &priv->vdac;
    struct drm_encoder *encoder = &vdac->encoder;
    struct drm_connector *connector = &vdac->connector;
    int ret;

    ret = hibmc_ddc_create(dev, vdac);
    if (ret) {
        drm_err(dev, "failed to create ddc: %d\n", ret);
        return ret;
    }

    encoder->possible_crtcs = 0x1;
    ret = drm_encoder_init(dev, encoder, &hibmc_encoder_funcs, DRM_MODE_ENCODER_DAC, NULL);
    if (ret) {
        drm_err(dev, "failed to init encoder: %d\n", ret);
        return ret;
    }

    drm_encoder_helper_add(encoder, &hibmc_encoder_helper_funcs);

    ret = drm_connector_init_with_ddc(dev, connector, &hibmc_connector_funcs, DRM_MODE_CONNECTOR_VGA, &vdac->adapter);
    if (ret) {
        drm_err(dev, "failed to init connector: %d\n", ret);
        return ret;
    }
    drm_connector_helper_add(connector, &hibmc_connector_helper_funcs);

    drm_connector_attach_encoder(connector, encoder);

    return 0;
}
