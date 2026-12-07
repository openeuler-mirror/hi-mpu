// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * IPMB general - pin arbitration via io_config (no hard-coded register values).
 * Direct path uses IO_MULTI_CFG_IPMBn, MUX path uses IO_MULTI_CFG_MUX_IPMBn.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#include <linux/module.h>
#include <linux/delay.h>
#include <linux/errno.h>

#include "log_api.h"
#include "io_cfg_api.h"
#include "ipmb_general.h"

struct ipmb_mux_entry_s {
	u32 module_id;
	const char *p_name;
};

/*
 * Two pin paths per channel:
 *	 [0] direct pads (IPMBn_scl/sda)
 *	 [1] MUX pads (mux_ipmbn_scl/sda)
 * Which one is wired is a board fact; DT pins-path selects it.
 */
static const struct ipmb_mux_entry_s g_ipmb_mux_tbl[IPMB_GENERAL_MAX_CHANNELS][2] = {
	{ { IO_MULTI_CFG_IPMB0, "ipmb0" }, { IO_MULTI_CFG_MUX_IPMB0, "mux_ipmb0" } },
	{ { IO_MULTI_CFG_IPMB1, "ipmb1" }, { IO_MULTI_CFG_MUX_IPMB1, "mux_ipmb1" } },
	{ { IO_MULTI_CFG_IPMB2, "ipmb2" }, { IO_MULTI_CFG_MUX_IPMB2, "mux_ipmb2" } },
	{ { IO_MULTI_CFG_IPMB3, "ipmb3" }, { IO_MULTI_CFG_MUX_IPMB3, "mux_ipmb3" } },
	{ { IO_MULTI_CFG_IPMB4, "ipmb4" }, { IO_MULTI_CFG_MUX_IPMB4, "mux_ipmb4" } },
	{ { IO_MULTI_CFG_IPMB5, "ipmb5" }, { IO_MULTI_CFG_MUX_IPMB5, "mux_ipmb5" } },
	{ { IO_MULTI_CFG_IPMB6, "ipmb6" }, { IO_MULTI_CFG_MUX_IPMB6, "mux_ipmb6" } },
	{ { IO_MULTI_CFG_IPMB7, "ipmb7" }, { IO_MULTI_CFG_MUX_IPMB7, "mux_ipmb7" } },
};

const char *ipmb_mux_path_name(u32 path)
{
	switch (path) {
	case IPMB_PINS_DEFAULT:
		return "direct";
	case IPMB_PINS_MUX:
		return "mux";
	case IPMB_PINS_KEEP:
		return "keep";
	default:
		return "invalid";
	}
}

static s32 ipmb_mux_wait_idle(struct ipmb_channel_s *p_ch)
{
	u32 waited;

	for (waited = 0; waited <= IPMB_GENERAL_BUSY_WAIT_MS; waited++) {
		if (!(ipmb_reg_read(p_ch, IPMB_REG_SR) & IPMB_SR_TRANS_BUSY))
			return 0;
		usleep_range(1000, 2000);
	}

	return -EAGAIN;
}

/*
 * Switch pads to the DT-selected path: stop the core, then switch the mux.
 * The caller re-initializes afterwards. path == IPMB_PINS_KEEP returns 0.
 */
s32 ipmb_mux_apply(struct ipmb_general_s *p_ipmb, u32 bus, u32 path)
{
	const struct ipmb_mux_entry_s *p_entry = NULL;
	struct ipmb_channel_s *p_ch = NULL;
	s32 ret;

	if (p_ipmb == NULL || bus >= p_ipmb->channels)
		return -EINVAL;

	if (path == IPMB_PINS_KEEP)
		return 0;

	if (path != IPMB_PINS_DEFAULT && path != IPMB_PINS_MUX) {
		LOG(LOG_ERROR, "bus%u: invalid pins path %u", bus, path);
		return -EINVAL;
	}

	p_ch = &p_ipmb->ch[bus];
	if (p_ch->base == NULL)
		return -ENODEV;

	ret = ipmb_mux_wait_idle(p_ch);
	if (ret != 0) {
		LOG(LOG_WARN, "bus%u: still busy, skip pins switch", bus);
		return ret;
	}

	mutex_lock(&p_ipmb->mux_lock);
	ipmb_hw_set_enable(p_ch, false);

	p_entry = &g_ipmb_mux_tbl[bus][path];
	ret = iocfg_handle_by_module_id(p_entry->module_id);
	if (ret != 0)
		LOG(LOG_ERROR, "bus%u: iocfg(%s) failed %d", bus, p_entry->p_name, ret);
	else
		LOG(LOG_INFO, "bus%u: pins -> %s", bus, p_entry->p_name);

	/*
	 * Do not re-enable the controller here: the pad function is not stable yet
	 * and enabling IRQs now can produce spurious frames. Caller re-runs hw_init.
	 */
	mutex_unlock(&p_ipmb->mux_lock);

	return ret;
}

s32 ipmb_mux_switch_path(struct ipmb_general_s *p_ipmb, u32 bus, u32 path)
{
	return ipmb_mux_apply(p_ipmb, bus, path);
}

s32 ipmb_mux_init_i2c_baseline(struct ipmb_general_s *p_ipmb, u32 bus, u32 i2c_bus)
{
	s32 ret;

	if (p_ipmb == NULL || bus >= p_ipmb->channels || i2c_bus >= 16)
		return -EINVAL;

	mutex_lock(&p_ipmb->mux_lock);
	/* default outlet first, then put the direct pad back to I2C */
	ret = iocfg_handle_by_module_id(g_ipmb_mux_tbl[bus][IPMB_PINS_MUX].module_id);
	if (ret == 0)
		ret = iocfg_handle_by_module_id((u32)IO_MULTI_CFG_I2C0 + i2c_bus);
	mutex_unlock(&p_ipmb->mux_lock);

	return ret;
}

s32 ipmb_mux_switch_i2c(struct ipmb_general_s *p_ipmb, u32 bus, u32 i2c_bus)
{
	struct ipmb_channel_s *p_ch = NULL;
	u32 module_id;
	s32 ret;

	if (p_ipmb == NULL || bus >= p_ipmb->channels || i2c_bus >= 16)
		return -EINVAL;

	p_ch = &p_ipmb->ch[bus];
	if (p_ch->base == NULL)
		return -ENODEV;

	ret = ipmb_mux_wait_idle(p_ch);
	if (ret != 0) {
		LOG(LOG_WARN, "bus%u: still busy, skip switch to i2c%u", bus, i2c_bus);
		return ret;
	}

	module_id = (u32)IO_MULTI_CFG_I2C0 + i2c_bus;

	/* restore the default MUX output first (takes mux_lock itself) */
	ret = ipmb_mux_apply(p_ipmb, bus, IPMB_PINS_MUX);
	if (ret != 0)
		return ret;

	mutex_lock(&p_ipmb->mux_lock);
	ipmb_hw_set_enable(p_ch, false);
	ret = iocfg_handle_by_module_id(module_id);
	if (ret != 0)
		LOG(LOG_ERROR, "bus%u: iocfg(i2c%u) failed %d", bus, i2c_bus, ret);
	mutex_unlock(&p_ipmb->mux_lock);

	return ret;
}
