// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/pci.h>

#include <drm/drm_atomic_helper.h>
#include <drm/drm_gem.h>
#include <drm/drm_gem_framebuffer_helper.h>
#include <drm/drm_gem_vram_helper.h>
#include <drm/drm_print.h>

#include "hibmc_drm_drv.h"

#define PITCH_ALIGN 128

int hibmc_mm_init(struct hibmc_drm_private *hibmc)
{
    int ret;
    struct drm_device *dev = hibmc->dev;
    ret = drmm_vram_helper_init(dev, hibmc->fb_base, hibmc->fb_size);
    if (ret) {
        drm_err(dev, "Error initializing VRAM MM; %d\n", ret);
        return ret;
    }

    return 0;
}

void hibmc_mm_fini(struct hibmc_drm_private *hibmc)
{
    /*
     * 6.6 起 VRAM MM 由 drmm_vram_helper_init() 注册的 drmm action
     * 在 drm_dev_put() 时自动释放，无需手工清理。
     */
    (void)hibmc;
}

int hibmc_dumb_create(struct drm_file *file, struct drm_device *dev, struct drm_mode_create_dumb *args)
{
    return drm_gem_vram_fill_create_dumb(file, dev, 0, PITCH_ALIGN, args);
}

const struct drm_mode_config_funcs hibmc_mode_funcs = {
    .mode_valid = drm_vram_helper_mode_valid,
    .atomic_check = drm_atomic_helper_check,
    .atomic_commit = drm_atomic_helper_commit,
    .fb_create = drm_gem_fb_create,
};

void hibmc_dump_edid(struct drm_device *dev, struct edid *edid)
{
    int i;

    drm_info(dev, "EDID:\n");
    drm_info(dev, "\theader: 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n",
             edid->header[0], edid->header[1], edid->header[2], edid->header[3],  /* head0,1,2,3 */
             edid->header[4], edid->header[5], edid->header[6], edid->header[7]); /* head4,5,6,7 */

    drm_info(dev, "Vendor & product info:\n");
    drm_info(dev, "\tmfg_id: 0x%02x 0x%02x\n", edid->mfg_id[0], edid->mfg_id[1]);
    drm_info(dev, "\tprod_code: 0x%02x 0x%02x\n", edid->prod_code[0], edid->prod_code[1]);
    drm_info(dev, "\tserial: 0x%08x\n", edid->serial);
    drm_info(dev, "\tmfg_week/year: 0x%02x 0x%02x\n", edid->mfg_week, edid->mfg_year);

    drm_info(dev, "EDID version:\n");
    drm_info(dev, "\tversion: 0x%02x\n", edid->version);
    drm_info(dev, "\trevision: 0x%02x\n", edid->revision);

    drm_info(dev, "Display info:\n");
    drm_info(dev, "\tinput: 0x%02x\n", edid->input);
    drm_info(dev, "\twidth_cm: 0x%02x\n", edid->width_cm);
    drm_info(dev, "\theight_cm: 0x%02x\n", edid->height_cm);
    drm_info(dev, "\tgamma: 0x%02x\n", edid->gamma);
    drm_info(dev, "\tfeatures: 0x%02x\n", edid->features);

    drm_info(dev, "Color characteristics:\n");
    drm_info(dev, "\tred_green_lo: 0x%02x\n", edid->red_green_lo);
    drm_info(dev, "\tblue/black_white_lo: 0x%02x\n", *(&edid->red_green_lo) + 1);
    drm_info(dev, "\tred_x/y: 0x%02x 0x%02x\n", edid->red_x, edid->red_y);
    drm_info(dev, "\tgreen_x/y: 0x%02x 0x%02x\n", edid->green_x, edid->green_y);
    drm_info(dev, "\tblue_x/y: 0x%02x 0x%02x\n", edid->blue_x, edid->blue_y);
    drm_info(dev, "\twhite_x/y: 0x%02x 0x%02x\n", edid->white_x, edid->white_y);

    drm_info(dev, "Est. timings and mfg rsvd timings:\n");
    drm_info(dev, "\test_timings_t1/2: 0x%02x 0x%02x\n", edid->established_timings.t1, edid->established_timings.t2);

    drm_info(dev, "Standard timings 1-8:\n");
    for (i = 0; i < ARRAY_SIZE(edid->standard_timings); i++) {
        drm_info(dev, "\tstandard_timings[%d] hsize/vfreq_aspect: 0x%02x 0x%02x\n",
                 i, edid->standard_timings[i].hsize, edid->standard_timings[i].vfreq_aspect);
    }

    drm_info(dev, "Detailing timings 1-4:\n");
    for (i = 0; i < ARRAY_SIZE(edid->detailed_timings); i++) {
        drm_info(dev, "\tdetailed_timing[%d] pixel_clock: 0x%04x\n", i, edid->detailed_timings[i].pixel_clock);
    }

    drm_info(dev, "Others:\n");
    drm_info(dev, "\textensions: 0x%02x\n", edid->extensions);
    drm_info(dev, "\tchecksum: 0x%02x\n", edid->checksum);
}
