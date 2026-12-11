// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - device tree parsing (board differences live here only).
 * Property list: see ipmb_general.h; channel count 1..8.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/bitops.h>

#include "ipmb_general.h"


static void ipmb_dt_parse_addr(struct device_node *p_node, const char *p_name,
							   struct ipmb_general_s *p_ipmb, bool is_a)
{
	u32 val = 0;
	u32 i;

	for (i = 0; i < p_ipmb->channels; i++) {
		if (of_property_read_u32_index(p_node, p_name, i, &val) != 0)
			continue;
		if (is_a)
			p_ipmb->ch[i].slave_addr_a = val;
		else
			p_ipmb->ch[i].slave_addr_b = val;
	}
}

static s32 ipmb_dt_parse_mux(struct device_node *p_node,
				 struct ipmb_general_s *p_ipmb,
				 struct device *p_dev)
{
	u32 val = 0;
	u32 i;

	p_ipmb->mux_idle_ms = IPMB_MUX_IDLE_DEFAULT_MS;
	if (of_property_read_u32(p_node, "hisilicon,mux-idle-ms", &val) == 0)
		p_ipmb->mux_idle_ms = val;

	for (i = 0; i < IPMB_GENERAL_MAX_CHANNELS; i++) {
		p_ipmb->i2c_bus[i] = IPMB_MUX_BUS_NONE;
		p_ipmb->ipmb_exit[i] = 0;
	}

	if (of_property_read_u32(p_node, "hisilicon,auto-mux", &val) == 0)
		p_ipmb->auto_mux_mask = val;

	for (i = 0; i < p_ipmb->channels; i++) {
		if (of_property_read_u32_index(p_node, "hisilicon,i2c-bus", i, &val) == 0)
			p_ipmb->i2c_bus[i] = val;
		if (of_property_read_u32_index(p_node, "hisilicon,ipmb-exit", i, &val) == 0)
			p_ipmb->ipmb_exit[i] = val;
	}


	for (i = 0; i < p_ipmb->channels; i++) {
		if (!(p_ipmb->auto_mux_mask & BIT(i)))
			continue;
		if (p_ipmb->i2c_bus[i] == IPMB_MUX_BUS_NONE) {
			dev_err(p_dev, "ch%u: auto-mux requires i2c-bus\n", i);
			return -EINVAL;
		}
		if (p_ipmb->i2c_bus[i] > 15) {
			dev_err(p_dev, "ch%u: invalid i2c bus %u\n", i, p_ipmb->i2c_bus[i]);
			return -EINVAL;
		}
		if (p_ipmb->ipmb_exit[i] > 1) {
			dev_err(p_dev, "ch%u: invalid ipmb-exit %u\n", i, p_ipmb->ipmb_exit[i]);
			return -EINVAL;
		}
	}

	if (p_ipmb->smi_enable && p_ipmb->auto_mux_mask &&
		(p_ipmb->auto_mux_mask & p_ipmb->smi_mask)) {
		dev_err(p_dev, "auto-mux overlaps smi-channels\n");
		return -EINVAL;
	}

	return 0;
}

static void ipmb_dt_parse_smi(struct device_node *p_node, struct ipmb_general_s *p_ipmb)
{
	u32 val = 0;
	u32 i;

	if (of_property_read_u32(p_node, "hisilicon,smi-enable", &val) == 0)
		p_ipmb->smi_enable = (val != 0);

	if (of_property_read_u32(p_node, "hisilicon,smi-channels", &val) == 0) {
		p_ipmb->smi_mask = val;
		return;
	}

		/* default: register SMI only for channels with a slave address */
	for (i = 0; i < p_ipmb->channels; i++) {
		if (p_ipmb->ch[i].slave_addr_a != 0 || p_ipmb->ch[i].slave_addr_b != 0)
			p_ipmb->smi_mask |= BIT(i);
	}
}

/*
 * Slave address occupies bit[7:1]: even and <= 0xFE.
 * Invalid board data is fatal, so probe fails.
 */
static s32 ipmb_dt_check_addrs(struct ipmb_general_s *p_ipmb, struct device *p_dev)
{
	u32 addr_a;
	u32 addr_b;
	u32 i;

	for (i = 0; i < p_ipmb->channels; i++) {
		addr_a = p_ipmb->ch[i].slave_addr_a;
		addr_b = p_ipmb->ch[i].slave_addr_b;
		if (addr_a > IPMB_ADDR_MAX || (addr_a & 0x1) != 0 ||
			addr_b > IPMB_ADDR_MAX || (addr_b & 0x1) != 0) {
			dev_err(p_dev, "ch%u: invalid slave addr a=0x%02x b=0x%02x\n",
					i, addr_a, addr_b);
			return -EINVAL;
		}
	}

	return 0;
}

static s32 ipmb_dt_check_pins(struct ipmb_general_s *p_ipmb, struct device *p_dev)
{
	u32 i;

	for (i = 0; i < p_ipmb->channels; i++) {
		if (p_ipmb->ch[i].pins_path > IPMB_PINS_KEEP) {
			dev_err(p_dev, "ch%u: invalid pins-path %u\n", i, p_ipmb->ch[i].pins_path);
			return -EINVAL;
		}
	}

	return 0;
}

s32 ipmb_dt_parse(struct platform_device *p_pdev, struct ipmb_general_s *p_ipmb)
{
	struct device_node *p_node = p_pdev->dev.of_node;
	struct device *p_dev = &p_pdev->dev;
	u32 val = 0;
	u32 i;
	s32 ret;

	if (p_node == NULL) {
		dev_err(p_dev, "missing device node\n");
		return -EINVAL;
	}

	if (of_property_read_u32(p_node, "max-ipmb-bus-num", &val) != 0 &&
		of_property_read_u32(p_node, "max_ipmb_bus_num", &val) != 0) {
		val = IPMB_GENERAL_MAX_CHANNELS;
	}
	if (val == 0 || val > IPMB_GENERAL_MAX_CHANNELS) {
		dev_err(p_dev, "invalid channel count %u\n", val);
		return -EINVAL;
	}
	p_ipmb->channels = val;

	val = IPMB_SPEED_100K;
	if (of_property_read_u32(p_node, "clock-frequency", &val) == 0 &&
		val != IPMB_SPEED_100K && val != IPMB_SPEED_400K) {
		dev_err(p_dev, "unsupported clock-frequency %u\n", val);
		return -EINVAL;
	}
	p_ipmb->speed = val;

	ipmb_dt_parse_addr(p_node, "hisilicon,slave-addr-a", p_ipmb, true);
	ipmb_dt_parse_addr(p_node, "hisilicon,slave-addr-b", p_ipmb, false);

	for (i = 0; i < p_ipmb->channels; i++) {
		if (of_property_read_u32_index(p_node, "hisilicon,pins-path", i, &val) == 0)
			p_ipmb->ch[i].pins_path = val;
		if (of_property_read_u32_index(p_node, "hisilicon,peer-addr", i, &val) == 0)
			p_ipmb->ch[i].peer_addr = val;
	}

	ret = ipmb_dt_check_addrs(p_ipmb, p_dev);
	if (ret != 0)
		return ret;

	ret = ipmb_dt_check_pins(p_ipmb, p_dev);
	if (ret != 0)
		return ret;

	ipmb_dt_parse_smi(p_node, p_ipmb);

	ret = ipmb_dt_parse_mux(p_node, p_ipmb, p_dev);
	if (ret != 0)
		return ret;

	return 0;
}
