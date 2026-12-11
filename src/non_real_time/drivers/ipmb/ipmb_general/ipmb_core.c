// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - platform driver core (probe/remove, resource mapping).
 * Layering: dt / hw / irq / ring / chrdev / mux / smi / debugfs.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/of.h>
#include <linux/ioport.h>
#include <linux/interrupt.h>
#include <linux/platform_device.h>

#include "ipmb_general.h"
#include "ipmb_mux_core.h"

#define IPMB_DRV_NAME "hi3095-ipmb-general"

static void ipmb_init_sw(struct ipmb_general_s *p_ipmb, struct platform_device *p_pdev)
{
	u32 i;

	p_ipmb->p_dev = &p_pdev->dev;
	p_ipmb->p_pdev = p_pdev;

	mutex_init(&p_ipmb->mux_lock);

	for (i = 0; i < IPMB_GENERAL_MAX_CHANNELS; i++) {
		p_ipmb->ch[i].p_owner = p_ipmb;
		p_ipmb->ch[i].bus = i;
		p_ipmb->ch[i].pins_path = IPMB_PINS_KEEP;
		mutex_init(&p_ipmb->ch[i].tx_lock);
		init_completion(&p_ipmb->ch[i].tx_done);
		spin_lock_init(&p_ipmb->ch[i].smi_lock);
		init_waitqueue_head(&p_ipmb->ch[i].rx_wait);
		spin_lock_init(&p_ipmb->ch[i].ring_lock);
		sema_init(&p_ipmb->ch[i].wake_thread, 0);

				/* pending SMI queue: kfifo of pointers, depth IPMB_SMI_QUEUE_DEPTH */
		if (kfifo_alloc(&p_ipmb->ch[i].smi_fifo,
						IPMB_SMI_QUEUE_DEPTH * sizeof(struct ipmi_smi_msg *),
						GFP_KERNEL) != 0) {
			dev_warn(&p_pdev->dev, "ch%u: kfifo alloc failed\n", i);
		}
	}
}

/* map reg resource i to channel i */
static s32 ipmb_map_channels(struct platform_device *p_pdev, struct ipmb_general_s *p_ipmb)
{
	struct resource *p_res = NULL;
	struct ipmb_channel_s *p_ch = NULL;
	u32 i;

	for (i = 0; i < p_ipmb->channels; i++) {
		p_ch = &p_ipmb->ch[i];

		p_res = platform_get_resource(p_pdev, IORESOURCE_MEM, i);
		if (p_res == NULL) {
			dev_err(&p_pdev->dev, "ch%u: missing reg resource\n", i);
			return -ENODEV;
		}

		p_ch->base = devm_ioremap(&p_pdev->dev, p_res->start, resource_size(p_res));
		if (p_ch->base == NULL) {
			dev_err(&p_pdev->dev, "ch%u: ioremap failed\n", i);
			return -ENOMEM;
		}
	}

	return 0;
}

/*
 * Init controller and enable IRQs.
 * Must run after the pin path switch: enabling IRQs while the pad is still
 * owned by another function causes spurious frames and an IRQ storm.
 */
static s32 ipmb_start_channels(struct platform_device *p_pdev, struct ipmb_general_s *p_ipmb)
{
	struct ipmb_channel_s *p_ch = NULL;
	u32 i;
	s32 ret;

	for (i = 0; i < p_ipmb->channels; i++) {
		p_ch = &p_ipmb->ch[i];
		if (p_ch->base == NULL)
			continue;

		if (!(p_ipmb->auto_mux_mask & BIT(i))) {
			ipmb_hw_init(p_ch, p_ipmb->speed);
			p_ch->enabled = true;
		}

		ret = ipmb_irq_setup(p_pdev, p_ch);
		if (ret != 0)
			return ret;
	}

	return 0;
}

/* apply the DT pin path per channel (0/1); 2 = leave untouched */
static void ipmb_apply_pins(struct ipmb_general_s *p_ipmb)
{
	struct ipmb_channel_s *p_ch = NULL;
	u32 i;
	s32 ret;

	for (i = 0; i < p_ipmb->channels; i++) {
		p_ch = &p_ipmb->ch[i];
		if (p_ch->base == NULL || p_ch->pins_path == IPMB_PINS_KEEP ||
			(p_ipmb->auto_mux_mask & BIT(i))) {
			continue;
		}
		ret = ipmb_mux_apply(p_ipmb, i, p_ch->pins_path);
		if (ret != 0)
			dev_warn(p_ipmb->p_dev, "ch%u: pin path apply failed %d\n", i, ret);
	}
}

static s32 ipmb_pinmux_to_ipmb(void *priv, u32 ch, u32 exit)
{
	struct ipmb_general_s *p_ipmb = priv;
	u32 path = exit ? IPMB_PINS_DEFAULT : IPMB_PINS_MUX;

	return ipmb_mux_switch_path(p_ipmb, ch, path);
}

static s32 ipmb_pinmux_to_i2c(void *priv, u32 ch, u32 i2c_bus)
{
	return ipmb_mux_switch_i2c(priv, ch, i2c_bus);
}

static const struct ipmb_pinmux_ops g_ipmb_pinmux_ops = {
	.to_ipmb = ipmb_pinmux_to_ipmb,
	.to_i2c = ipmb_pinmux_to_i2c,
};

static s32 ipmb_pinmux_setup(struct ipmb_general_s *p_ipmb)
{
	struct ipmb_pinmux_cfg cfg;
	u32 i;
	s32 ret;

	for (i = 0; i < p_ipmb->channels; i++) {
		if (!(p_ipmb->auto_mux_mask & BIT(i)))
			continue;

		cfg.ch = i;
		cfg.i2c_bus = p_ipmb->i2c_bus[i];
		cfg.exit = p_ipmb->ipmb_exit[i];
		cfg.idle_ms = p_ipmb->mux_idle_ms;

		ret = ipmb_pinmux_register(p_ipmb->p_dev, &cfg,
					   &g_ipmb_pinmux_ops, p_ipmb);
		if (ret != 0) {
			dev_err(p_ipmb->p_dev, "ch%u: pinmux register failed %d\n", i, ret);
			return ret;
		}
	}

	return 0;
}

static s32 ipmb_probe(struct platform_device *p_pdev)
{
	struct ipmb_general_s *p_ipmb = NULL;
	s32 ret;
	u32 i;

	p_ipmb = devm_kzalloc(&p_pdev->dev, sizeof(*p_ipmb), GFP_KERNEL);
	if (p_ipmb == NULL)
		return -ENOMEM;

	ipmb_init_sw(p_ipmb, p_pdev);
	platform_set_drvdata(p_pdev, p_ipmb);

	ret = ipmb_dt_parse(p_pdev, p_ipmb);
	if (ret != 0)
		return ret;

	ret = ipmb_map_channels(p_pdev, p_ipmb);
	if (ret != 0)
		return ret;

	ipmb_apply_pins(p_ipmb);

	ret = ipmb_start_channels(p_pdev, p_ipmb);
	if (ret != 0)
		return ret;

	ret = ipmb_pinmux_setup(p_ipmb);
	if (ret != 0)
		return ret;

		/* auto-mux channels are not initialized by ipmb_apply_pins(): give
		 * them an I2C baseline so the pads are on I2C right after probe.
		 */
	for (i = 0; i < p_ipmb->channels; i++) {
		if (!(p_ipmb->auto_mux_mask & BIT(i)))
			continue;
		ret = ipmb_mux_init_i2c_baseline(p_ipmb, i, p_ipmb->i2c_bus[i]);
		if (ret != 0)
			dev_warn(&p_pdev->dev, "ch%u: i2c baseline failed %d\n", i, ret);
	}

	ret = ipmb_chrdev_register(p_ipmb);
	if (ret != 0)
		return ret;

	ipmb_debugfs_register(p_ipmb);
	ipmb_smi_schedule(p_ipmb);

	dev_info(&p_pdev->dev, "ready: %u channel(s), %u Hz, /dev/%s-0..%u\n",
			 p_ipmb->channels, p_ipmb->speed, IPMB_GENERAL_DEV_NAME, p_ipmb->channels - 1);

	return 0;
}

static int ipmb_remove(struct platform_device *p_pdev)
{
	struct ipmb_general_s *p_ipmb = platform_get_drvdata(p_pdev);
	struct ipmb_channel_s *p_ch = NULL;
	u32 i;

	if (p_ipmb == NULL)
		return 0;

	ipmb_pinmux_unregister();
	ipmb_smi_cancel(p_ipmb);
	ipmb_smi_unregister_all(p_ipmb);
	ipmb_debugfs_unregister(p_ipmb);
	ipmb_chrdev_unregister(p_ipmb);

	for (i = 0; i < p_ipmb->channels; i++) {
		p_ch = &p_ipmb->ch[i];
		if (p_ch->base != NULL)
			ipmb_hw_set_enable(p_ch, false);
		kfifo_free(&p_ch->smi_fifo);
	}

	platform_set_drvdata(p_pdev, NULL);

	dev_info(&p_pdev->dev, "removed\n");
	return 0;
}

static void ipmb_remove_new(struct platform_device *p_pdev)
{
	(void)ipmb_remove(p_pdev);
}

static const struct of_device_id g_ipmb_of_match[] = {
	{ .compatible = "hisilicon,hi3095-ipmb-general" },
	{ }
};
MODULE_DEVICE_TABLE(of, g_ipmb_of_match);

static struct platform_driver g_ipmb_driver = {
	.probe = ipmb_probe,
	.remove_new = ipmb_remove_new,
	.driver = {
		.name = IPMB_DRV_NAME,
		.of_match_table = g_ipmb_of_match,
	},
};
module_platform_driver(g_ipmb_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Hi3095 IPMB general driver (/dev/ipmb + optional IPMI SMI)");
