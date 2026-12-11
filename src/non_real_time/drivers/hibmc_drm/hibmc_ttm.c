// SPDX-License-Identifier: GPL-2.0-or-later
/*
* GPU vga and dp driver, which can be used with the Linux drm framework.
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
