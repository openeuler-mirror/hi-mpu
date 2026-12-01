// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * GPU and lvds linux driver, which can be used with the Linux drm framework.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <drm/drm_atomic_helper.h>
#include <drm/drm_drv.h>
#include <drm/drm_gem_vram_helper.h>
#include <drm/drm_irq.h>
#include <drm/drm_managed.h>
#include <drm/drm_vblank.h>
#include <linux/module.h>
#include <linux/pci.h>
#include <linux/jiffies.h>
#include <linux/platform_device.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include "comm_knl_api.h"
#include "hibmc_drm_regs.h"
#include "hibmc_drm_drv.h"

#define HIBMC_DP_HOST_SERDES_CTRL	0x1f001c
#define HIBMC_DP_INTSTAT		0x1e0724
#define HIBMC_DP_INTCLR			0x1e0728
#define MAX_WIDTH 1920
#define MAX_HEIGHT 1200
#define PERFERRED_DEPTH 32

#define PLAT_SOURCE_LEN  2

DEFINE_DRM_GEM_FOPS(hibmc_fops);

irqreturn_t hibmc_drm_interrupt(int irq, void *arg)
{
    struct drm_device *dev = (struct drm_device *)arg;
    struct hibmc_drm_private *priv = to_hibmc_drm_private(dev);
    u32 status;

    status = readl(priv->mmio + HIBMC_RAW_INTERRUPT);
    if (status & HIBMC_RAW_INTERRUPT_VBLANK(1)) {
        writel(HIBMC_RAW_INTERRUPT_VBLANK(1),
            priv->mmio + HIBMC_RAW_INTERRUPT);
        drm_handle_vblank(dev, 0);
    }

    return IRQ_HANDLED;
}

static struct drm_driver hibmc_driver = {
    .driver_features    = DRIVER_GEM | DRIVER_MODESET | DRIVER_ATOMIC,
    .fops           = &hibmc_fops,
    .name           = "hibmc",
    .date           = "20160828",
    .desc           = "hibmc drm driver",
    .major          = 1,
    .minor          = 0,
    .debugfs_init           = drm_vram_mm_debugfs_init,
    .dumb_create            = hibmc_dumb_create,
    .dumb_map_offset        = drm_gem_vram_driver_dumb_mmap_offset,
    .gem_prime_mmap     = drm_gem_prime_mmap,
    .irq_handler        = hibmc_drm_interrupt,
};

int __maybe_unused hibmc_pm_suspend(struct device *dev)
{
    struct drm_device *drm_dev = dev_get_drvdata(dev);

    return drm_mode_config_helper_suspend(drm_dev);
}

int  __maybe_unused hibmc_pm_resume(struct device *dev)
{
    struct drm_device *drm_dev = dev_get_drvdata(dev);

    return drm_mode_config_helper_resume(drm_dev);
}

static const struct dev_pm_ops hibmc_pm_ops = {
    SET_SYSTEM_SLEEP_PM_OPS(hibmc_pm_suspend, hibmc_pm_resume)
};

int hibmc_kms_init(struct hibmc_drm_private *priv)
{
    int ret;

    drm_mode_config_init(priv->dev);
    priv->mode_config_initialized = true;

    priv->dev->mode_config.min_width = 0;
    priv->dev->mode_config.min_height = 0;
    priv->dev->mode_config.max_width = MAX_WIDTH;
    priv->dev->mode_config.max_height = MAX_HEIGHT;

    priv->dev->mode_config.fb_base = priv->fb_base;
    priv->dev->mode_config.preferred_depth = PERFERRED_DEPTH;
    priv->dev->mode_config.prefer_shadow = 1;

    priv->dev->mode_config.funcs = (void *)&hibmc_mode_funcs;

    ret = hibmc_de_init(priv);
    if (ret) {
        drm_err(priv->dev, "failed to init de: %d\n", ret);
        return ret;
    }

    ret = hibmc_lvds_init(priv);
    if (ret) {
        drm_err(priv->dev, "failed to init lvds: %d\n", ret);
        goto err;
    }

    return 0;
err:
    drm_atomic_helper_shutdown(priv->dev);
    return ret;
}

static void hibmc_kms_fini(struct hibmc_drm_private *priv)
{
    if (priv->mode_config_initialized) {
        drm_mode_config_cleanup(priv->dev);
        priv->mode_config_initialized = false;
    }
}

/*
* It can operate in one of three modes: 0, 1 or Sleep.
*/
void hibmc_set_power_mode(struct hibmc_drm_private *priv, unsigned int power_mode)
{
    unsigned int control_value = 0;
    void __iomem   *mmio = priv->mmio;
    unsigned int input = 1;

    if (power_mode > HIBMC_PW_MODE_CTL_MODE_SLEEP) {
        return;
    }

    if (power_mode == HIBMC_PW_MODE_CTL_MODE_SLEEP) {
        input = 0;
    }

    control_value = readl(mmio + HIBMC_POWER_MODE_CTRL);
    control_value &= ~(HIBMC_PW_MODE_CTL_MODE_MASK |
            HIBMC_PW_MODE_CTL_OSC_INPUT_MASK);
    control_value |= HIBMC_FIELD(HIBMC_PW_MODE_CTL_MODE, power_mode);
    control_value |= HIBMC_FIELD(HIBMC_PW_MODE_CTL_OSC_INPUT, input);
    writel(control_value, mmio + HIBMC_POWER_MODE_CTRL);
}

void hibmc_set_current_gate(struct hibmc_drm_private *priv, unsigned int gate)
{
    unsigned int gate_reg;
    unsigned int mode;
    void __iomem   *mmio = priv->mmio;

    /* Get current power mode. */
    mode = (readl(mmio + HIBMC_POWER_MODE_CTRL) & HIBMC_PW_MODE_CTL_MODE_MASK) >> HIBMC_PW_MODE_CTL_MODE_SHIFT;

    switch (mode) {
        case HIBMC_PW_MODE_CTL_MODE_MODE0:
            gate_reg = HIBMC_MODE0_GATE;
            break;

        case HIBMC_PW_MODE_CTL_MODE_MODE1:
            gate_reg = HIBMC_MODE1_GATE;
            break;

        default:
            gate_reg = HIBMC_MODE0_GATE;
            break;
    }

    writel(gate, mmio + gate_reg);
}

static void hibmc_hw_config(struct hibmc_drm_private *priv)
{
    unsigned int reg;

    /* On hardware reset, power mode 0 is default. */
    hibmc_set_power_mode(priv, HIBMC_PW_MODE_CTL_MODE_MODE0);

    /* Enable display power gate & LOCALMEM power gate */
    reg = readl(priv->mmio + HIBMC_CURRENT_GATE);
    reg &= ~HIBMC_CURR_GATE_DISPLAY_MASK;
    reg &= ~HIBMC_CURR_GATE_LOCALMEM_MASK;
    reg |= HIBMC_CURR_GATE_DISPLAY(1);
    reg |= HIBMC_CURR_GATE_LOCALMEM(1);

    hibmc_set_current_gate(priv, reg);

    /*
    * Reset the memory controller. If the memory controller
    * is not reset in chip,the system might hang when sw accesses
    * the memory.The memory should be resetted after
    * changing the MXCLK.
    */
    reg = readl(priv->mmio + HIBMC_MISC_CTRL);
    reg &= ~HIBMC_MSCCTL_LOCALMEM_RESET_MASK;
    reg |= HIBMC_MSCCTL_LOCALMEM_RESET(0);
    writel(reg, priv->mmio + HIBMC_MISC_CTRL);

    reg &= ~HIBMC_MSCCTL_LOCALMEM_RESET_MASK;
    reg |= HIBMC_MSCCTL_LOCALMEM_RESET(1);

    writel(reg, priv->mmio + HIBMC_MISC_CTRL);
}

int hibmc_hw_map(struct hibmc_drm_private *priv)
{
    struct drm_device *dev = priv->dev;
    struct platform_device *pdev = to_platform_device(dev->dev);
    struct resource *res;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        drm_err(dev, "failed to get memory resource\n");
        return -ENOMEM;
    }

    priv->mmio = devm_ioremap(dev->dev, res->start, resource_size(res));
    if (!priv->mmio) {
        drm_err(dev, "Cannot map mmio region\n");
        return -ENOMEM;
    }

    res = platform_get_resource(pdev, IORESOURCE_MEM, 1);

    priv->fb_map = devm_ioremap(dev->dev, res->start, resource_size(res));
    if (!priv->fb_map) {
        drm_err(dev, "Cannot map framebuffer\n");
        return -ENOMEM;
    }

    priv->fb_base = res->start;
    priv->fb_size = resource_size(res);

    return 0;
}


int hibmc_hw_init(struct hibmc_drm_private *priv)
{
    int ret;

    ret = hibmc_hw_map(priv);
    if (ret) {
        return ret;
    }

    hibmc_hw_config(priv);

    return 0;
}

static int hibmc_unload(struct drm_device *dev)
{
    struct hibmc_drm_private *priv = dev->dev_private;
    
    drm_atomic_helper_shutdown(dev);

    if (dev->irq_enabled) {
        drm_irq_uninstall(dev);
    }

    hibmc_kms_fini(priv);
    hibmc_mm_fini(priv);

    dev->dev_private = NULL;
    return 0;
}

int hibmc_load(struct drm_device *dev)
{
    struct hibmc_drm_private *priv = to_hibmc_drm_private(dev);
    struct platform_device *pdev;
    int ret;

    ret = hibmc_hw_init(priv);
    if (ret) {
        drm_err(dev, "failed to initialize hardware: %d\n", ret);
        goto err_alloc;
    }

    ret = hibmc_mm_init(priv);
    if (ret) {
        drm_err(dev, "failed to initialize mm: %d\n", ret);
        goto err_hw;
    }

    ret = hibmc_kms_init(priv);
    if (ret) {
        drm_err(dev, "failed to initialize kms: %d\n", ret);
        goto err_mm;
    }

    ret = drm_vblank_init(dev, dev->mode_config.num_crtc);
    if (ret) {
        drm_err(dev, "failed to initialize vblank: %d\n", ret);
        goto err_kms;
    }

    pdev = to_platform_device(priv->dev->dev);
    dev->irq = platform_get_irq(pdev, 0);
    ret = drm_irq_install(dev, dev->irq);
    if (ret) {
        drm_warn(dev, "install irq failed: %d\n", ret);
    }

    /* reset all the states of crtc/plane/encoder/connector */
    drm_mode_config_reset(dev);
    return 0;

err_kms:
    hibmc_kms_fini(priv);
err_mm:
    hibmc_mm_fini(priv);
err_hw:
err_alloc:
    dev->dev_private = NULL;

    return ret;
}

static int hibmc_probe(struct platform_device *pdev)
{
    struct drm_device *dev;
    struct apertures_struct *ap;
    struct resource *reg_res;
    struct hibmc_drm_private *priv;
    u32 idx;
    s32 ret;
    
    ap = alloc_apertures(1);
    if (!ap) {
        DRM_ERROR("failed to alloc apertures!\n");
        return -ENOMEM;
    }

    for (idx = 0; idx < PLAT_SOURCE_SIZE; idx++) {
        reg_res = platform_get_resource(pdev, IORESOURCE_MEM, idx);
        ap->ranges[idx].base = reg_res->start;
        ap->ranges[idx].size = resource_size(reg_res);
    }

    ret = drm_fb_helper_remove_conflicting_framebuffers(ap, "hibmcdrmfb", false);
    if (ret) {
        drm_err(dev, "remove congilicting fb failed\n");
        goto free_ap;
    }

    kfree(ap);

    dev = drm_dev_alloc(&hibmc_driver, &pdev->dev);
    if (IS_ERR(dev)) {
        drm_err(dev, "failed to allocate drm_device\n");
        ret = PTR_ERR(dev);
    }
    dev->dev = &pdev->dev;
    platform_set_drvdata(pdev, dev);

    priv = drmm_kzalloc(dev, sizeof(struct hibmc_drm_private), GFP_KERNEL);
    if (!priv) {
        drm_err(dev, "no memory to allocate for hibmc_drm_private\n");
        drm_dev_put(dev);
        return -ENOMEM;
    }
    dev->dev_private = priv;
    priv->dev = dev;

    ret = hibmc_load(dev);
    if (ret) {
        drm_err(dev, "failed to load hibmc: %d\n", ret);
    }

    ret = drm_dev_register(dev, 0);
    if (ret) {
        drm_err(dev, "failed to register drv for userspace access: %d\n", ret);
        goto unload;
    }

    /* 1. 缺少debugfs */

    drm_fbdev_generic_setup(dev, dev->mode_config.preferred_depth);

    return 0;

unload:
    hibmc_unload(dev);
    drm_dev_put(dev);
free_ap:
    kfree(ap);
    return ret;
}

static int hibmc_remove(struct platform_device *pdev)
{
    struct drm_device *dev = platform_get_drvdata(pdev);

    // 卸载drm设备
    drm_err(dev, "drm_dev_unregister\n");
    drm_dev_unregister(dev);
    hibmc_unload(dev);
    drm_dev_put(dev);

    return 0;
}

static const struct of_device_id hibmc_gpu_match[] = {
    {.compatible = "hisilicon, hisi-gpu"}, {}
};

static struct platform_driver hibmc_gpu_driver = {
    .driver = {
        .name = "gpu",
        .of_match_table = hibmc_gpu_match,
        .pm = &hibmc_pm_ops,
    },
    .probe =     hibmc_probe,
    .remove =    hibmc_remove,
};

module_platform_driver(hibmc_gpu_driver);

MODULE_DESCRIPTION("DRM Driver for Hisilicon Hibmc");
MODULE_LICENSE("GPL v2");
