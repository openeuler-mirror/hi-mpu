// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi module interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2025. All rights reserved.
 */

#include <linux/delay.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/spi/spi.h>

#include "comm_knl_api.h"
#include "spi_ctrl_ops.h"
#include "spi_hi3095.h"

static s32 hi3095_spi_parse_dts(struct platform_device *pdev, struct hi3095_spi *hispi)
{
    s32 ret;
    struct device_node *np = pdev->dev.of_node;

    ret = of_property_read_u32(np, "ctlid", &hispi->id);
    if (ret) {
        LOG(LOG_ERROR, "read ctl_id err %d", ret);
        return ret;
    }
    if (hispi->id >= DEFAULT_NUM_CS) {
        LOG(LOG_ERROR, "ctlr_id(%u), out of range(0~1)", hispi->id);
        return -EINVAL;
    }

    hispi->virt_base = devm_platform_ioremap_resource(pdev, 0);
    if (IS_ERR(hispi->virt_base)) {
        LOG(LOG_ERROR, "fail to remap spi(%u)'s virt address.", hispi->id);
        return PTR_ERR(hispi->virt_base);
    }

    hispi->v_irq = platform_get_irq(pdev, 0);
    if (hispi->v_irq < 0) {
        LOG(LOG_ERROR, "fail to get spi(%u)'s irq num.", hispi->id);
        return hispi->v_irq;
    }

    return 0;
}

static s32 hi3095_spi_ctlr_init(struct platform_device *pdev, struct hi3095_spi *hispi, struct spi_controller *ctlr)
{
    s32 ret = 0;

    ret = hi3095_spi_parse_dts(pdev, hispi);
    if (ret) {
        dev_err(&pdev->dev, "Failed to parse device tree node\n");
        return ret;
    }

    hispi->dev = &pdev->dev;
    hispi->ctlr = ctlr;

    hispi_disable(hispi->virt_base);

    return ret;
}

static s32 hisi_spi_register_controller(struct device *dev, struct spi_controller *ctlr)
{
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);
    s32 ret;

    ctlr->mode_bits = SPI_CPOL | SPI_CPHA | SPI_LOOP;
    ctlr->bits_per_word_mask = SPI_BPW_MASK(PER_FRAME_8BITS) |
                               SPI_BPW_MASK(PER_FRAME_16BITS) | SPI_BPW_MASK(PER_FRAME_32BITS);
    ctlr->bus_num = (s16)hispi->id;
    ctlr->num_chipselect = DEFAULT_NUM_CS;
    ctlr->max_speed_hz = SPI_MAX_SPEED;
    ctlr->min_speed_hz = SPI_MIN_SPEED;
    ctlr->setup = hi3095_spi_setup;
    ctlr->set_cs = hi3095_spi_set_cs;
    ctlr->transfer_one = hi3095_spi_transfer_one;

    ctlr->flags |= SPI_MASTER_GPIO_SS;
    ctlr->handle_err = hi3095_spi_handle_err;
    ctlr->dev.of_node = dev->of_node;
    ctlr->use_gpio_descriptors = true;

    ret = spi_register_controller(ctlr);
    if (ret) {
        dev_err(&ctlr->dev, "register spi ctrl err(%d)", ret);
        return ret;
    }

    return 0;
}

static s32 hi3095_spi_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    struct hi3095_spi *hispi;
    struct spi_controller *ctlr;
    s32 ret = 0;

    ctlr = devm_spi_alloc_master(dev, sizeof(*hispi));
    if (!ctlr) {
        return -ENOMEM;
    }

    platform_set_drvdata(pdev, ctlr);
    hispi = spi_controller_get_devdata(ctlr);

    ret = hi3095_spi_ctlr_init(pdev, hispi, ctlr);
    if (ret) {
        return ret;
    }

    init_mutex(&hispi->spi_bus_sem);

    ret = hisi_spi_register_controller(&pdev->dev, ctlr);

    return ret;
}

static s32 hi3095_spi_remove(struct platform_device *pdev)
{
    struct spi_controller *ctlr = platform_get_drvdata(pdev);
    struct hi3095_spi *hispi = spi_controller_get_devdata(ctlr);

    hispi_disable(hispi->virt_base);
    spi_unregister_controller(ctlr);

    return 0;
}

static struct of_device_id hi3095_spi_of_match[] = {
    { .compatible = "hisilicon,hisi-spi" },
    {}
};

static struct platform_driver hi3095_spi_driver = {
    .driver = {
        .name = "hisi-spi",
        .of_match_table = hi3095_spi_of_match,
    },
    .probe = hi3095_spi_probe,
    .remove = hi3095_spi_remove,
};

module_platform_driver(hi3095_spi_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("spi driver");
