// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hi3095 IPMB pin mux manager.
 *
 * Responsibilities:
 *   - reference counting per channel
 *   - delayed switch-back after the last close
 *   - I2C bus lock around both switch directions, so an in-flight transfer
 *     is never interrupted (i2c_transfer() takes the same lock)
 *
 * The pad switching itself is delegated to the driver via ipmb_pinmux_ops.

 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/workqueue.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/i2c.h>
#include <linux/slab.h>
#include <linux/string.h>

#include "ipmb_mux_core.h"

#define IPMB_PINMUX_LOCK_RETRY	10
#define IPMB_PINMUX_LOCK_MS	10

struct ipmb_pinmux_state {
	struct device *dev;
	struct ipmb_pinmux_cfg cfg;
	const struct ipmb_pinmux_ops *ops;
	void *priv;
	struct mutex lock;
	struct delayed_work restore_work;
	u32 refcnt;
	bool registered;
};

static struct ipmb_pinmux_state g_pinmux[IPMB_PINMUX_MAX_CH];
static DEFINE_MUTEX(g_pinmux_global);

static bool pinmux_cfg_valid(const struct ipmb_pinmux_cfg *cfg)
{
	if (!cfg || cfg->ch >= IPMB_PINMUX_MAX_CH)
		return false;

	if (cfg->exit > 1)
		return false;

	if (cfg->idle_ms == 0)
		return false;

	return true;
}

static int pinmux_lock_i2c(u32 bus, struct i2c_adapter **out)
{
	struct i2c_adapter *adap;
	int i;

	if (bus == IPMB_PINMUX_BUS_NONE)
		return 0;

	adap = i2c_get_adapter(bus);
	if (!adap)
		return -ENODEV;

	for (i = 0; i < IPMB_PINMUX_LOCK_RETRY; i++) {
		if (i2c_trylock_bus(adap, I2C_LOCK_SEGMENT)) {
			*out = adap;
			return 0;
		}
		msleep(IPMB_PINMUX_LOCK_MS);
	}

	i2c_put_adapter(adap);
	return -EBUSY;
}

static void pinmux_unlock_i2c(struct i2c_adapter *adap)
{
	if (!adap)
		return;

	i2c_unlock_bus(adap, I2C_LOCK_SEGMENT);
	i2c_put_adapter(adap);
}

static int pinmux_switch_to_ipmb(struct ipmb_pinmux_state *st)
{
	struct i2c_adapter *adap = NULL;
	int ret;

	ret = pinmux_lock_i2c(st->cfg.i2c_bus, &adap);
	if (ret)
		return ret;

	ret = st->ops->to_ipmb(st->priv, st->cfg.ch, st->cfg.exit);
	pinmux_unlock_i2c(adap);

	return ret;
}

static int pinmux_switch_to_i2c(struct ipmb_pinmux_state *st)
{
	struct i2c_adapter *adap = NULL;
	int ret;

	ret = pinmux_lock_i2c(st->cfg.i2c_bus, &adap);
	if (ret)
		return ret;

	ret = st->ops->to_i2c(st->priv, st->cfg.ch, st->cfg.i2c_bus);
	pinmux_unlock_i2c(adap);

	return ret;
}

static void pinmux_restore_work(struct work_struct *work)
{
	struct delayed_work *dwork = to_delayed_work(work);
	struct ipmb_pinmux_state *st;
	int ret;

	st = container_of(dwork, struct ipmb_pinmux_state, restore_work);

	mutex_lock(&st->lock);
	if (st->registered && st->refcnt == 0) {
		ret = pinmux_switch_to_i2c(st);
		if (ret)
			dev_warn(st->dev, "pinmux ch%u: restore failed %d\n",
				 st->cfg.ch, ret);
	}
	mutex_unlock(&st->lock);
}

int ipmb_pinmux_register(struct device *dev, const struct ipmb_pinmux_cfg *cfg,
			 const struct ipmb_pinmux_ops *ops, void *priv)
{
	struct ipmb_pinmux_state *st;
	int ret = 0;

	if (!dev || !ops || !ops->to_ipmb || !ops->to_i2c)
		return -EINVAL;

	if (!pinmux_cfg_valid(cfg))
		return -EINVAL;

	mutex_lock(&g_pinmux_global);
	st = &g_pinmux[cfg->ch];
	if (st->registered) {
		ret = -EBUSY;
		goto out;
	}

	memset(st, 0, sizeof(*st));
	mutex_init(&st->lock);
	INIT_DELAYED_WORK(&st->restore_work, pinmux_restore_work);
	st->dev = dev;
	st->cfg = *cfg;
	st->ops = ops;
	st->priv = priv;
	st->registered = true;
out:
	mutex_unlock(&g_pinmux_global);

	return ret;
}

int ipmb_pinmux_acquire(u32 ch)
{
	struct ipmb_pinmux_state *st;
	bool need_switch = false;
	int ret = 0;

	if (ch >= IPMB_PINMUX_MAX_CH)
		return -EINVAL;

	st = &g_pinmux[ch];
	mutex_lock(&st->lock);
	if (!st->registered) {
		ret = -ENODEV;
		goto out;
	}

	if (st->refcnt == 0)
		need_switch = true;
	st->refcnt++;
out:
	mutex_unlock(&st->lock);

	/*
	 * cancel 必须在 st->lock 之外：pinmux_restore_work() 自身要拿 st->lock，
	 * 持锁 cancel_delayed_work_sync() 会与它互相等待 → 整机卡死
	 * （ping/ssh 全断，必须断电恢复）。refcnt 已在锁内 +1，
	 * restore_work 看到 refcnt != 0 不会回切到 I2C。
	 */
	if (need_switch) {
		cancel_delayed_work_sync(&st->restore_work);
		ret = pinmux_switch_to_ipmb(st);
		if (ret != 0) {
			mutex_lock(&st->lock);
			st->refcnt--;
			mutex_unlock(&st->lock);
		}
	}

	return ret;
}

void ipmb_pinmux_release(u32 ch)
{
	struct ipmb_pinmux_state *st;

	if (ch >= IPMB_PINMUX_MAX_CH)
		return;

	st = &g_pinmux[ch];
	mutex_lock(&st->lock);
	if (!st->registered || st->refcnt == 0)
		goto out;

	st->refcnt--;
	if (st->refcnt == 0)
		schedule_delayed_work(&st->restore_work,
				      msecs_to_jiffies(st->cfg.idle_ms));
out:
	mutex_unlock(&st->lock);
}

void ipmb_pinmux_unregister(void)
{
	u32 i;

	mutex_lock(&g_pinmux_global);
	for (i = 0; i < IPMB_PINMUX_MAX_CH; i++) {
		struct ipmb_pinmux_state *st = &g_pinmux[i];

		if (!st->registered)
			continue;

		cancel_delayed_work_sync(&st->restore_work);
		st->registered = false;
		st->refcnt = 0;
	}
	mutex_unlock(&g_pinmux_global);
}
