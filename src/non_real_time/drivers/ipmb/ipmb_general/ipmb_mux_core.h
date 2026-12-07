/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Hi3095 IPMB pin mux manager - public interface.
 *
 * The manager owns reference counting, the delayed restore work and the I2C
 * bus lock. The actual pad switching is provided by the driver through ops.

 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __IPMB_MUX_CORE_H__
#define __IPMB_MUX_CORE_H__

#include <linux/types.h>
#include <linux/device.h>

#define IPMB_PINMUX_MAX_CH	8
#define IPMB_PINMUX_BUS_NONE	0xffffffff

/* exit: 0 = MUX output (J28), 1 = direct output (J9) */
struct ipmb_pinmux_cfg {
	u32 ch;
	u32 i2c_bus;
	u32 exit;
	u32 idle_ms;
};

struct ipmb_pinmux_ops {
	int (*to_ipmb)(void *priv, u32 ch, u32 exit);
	int (*to_i2c)(void *priv, u32 ch, u32 i2c_bus);
};

int ipmb_pinmux_register(struct device *dev, const struct ipmb_pinmux_cfg *cfg,
			 const struct ipmb_pinmux_ops *ops, void *priv);
int ipmb_pinmux_acquire(u32 ch);
void ipmb_pinmux_release(u32 ch);
void ipmb_pinmux_unregister(void);

#endif /* __IPMB_MUX_CORE_H__ */
