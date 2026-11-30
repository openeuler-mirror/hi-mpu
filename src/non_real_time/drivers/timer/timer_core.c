// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * timer driver core API header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include "timer_regs.h"
#include "comm_knl_api.h"
#include "timer_core.h"

static inline s32 hitimer_ready(const struct hisi_timer *hitimer)
{
    return (hitimer->init_magic == HISI_TIMER_INIT_MAGIC);
}

static s32 hitimer_basic_check(const struct hisi_timer *hitimer)
{
    if (!hitimer) {
        LOG(LOG_ERROR, "hitimer is null.");
        return -EINVAL;
    }

    if (unlikely(!hitimer_ready(hitimer))) {
        LOG(LOG_ERROR, "timer is not ready.");
        return -ENODEV;
    }
    return 0;
}

static s32 hitimer_set_load_value(const struct hisi_timer *hitimer, u32 load_l, u32 load_h)
{
    s32 ret;

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    writel(load_h, TIMER_REG_ADDR(hitimer, TIMER_LOAD_H_REG));
    writel(load_l, TIMER_REG_ADDR(hitimer, TIMER_LOAD_L_REG));

    return 0;
}

static s32 hitimer_get_cnt_value(const struct hisi_timer *hitimer, u32 *cnt_val_l, u32 *cnt_val_h)
{
    s32 ret;

    if (!cnt_val_l) {
        LOG(LOG_ERROR, "cnt_val_l is null.");
        return -EINVAL;
    }
    if (!cnt_val_h) {
        LOG(LOG_ERROR, "cnt_val_h is null.");
        return -EINVAL;
    }

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    *cnt_val_l = readl(TIMER_REG_ADDR(hitimer, TIMER_VALUE_L_REG));
    *cnt_val_h = readl(TIMER_REG_ADDR(hitimer, TIMER_VALUE_H_REG));

    return 0;
}

static u32 hitimer_get_mode_mask(u32 mode)
{
    if (mode == TIMER_FREE_RUN) {
        return 0;
    } else if (mode == TIMER_PERIODIC) {
        return TIMER_CTRL_MODE;
    } else if (mode == TIMER_ONESHOT) {
        return TIMER_CTRL_ONESHOT;
    } else {
        return TIMER_CTRL_INVAL;
    }
}

static s32 hitimer_set_timer_ctrl(const struct hisi_timer *hitimer, hisi_timer_mode mode, hisi_timer_prediv prediv,
    hisi_timer_cnt_sz cnt_sz)
{
    u32 mode_mask;
    u32 reg_val;
    s32 ret;

    if (mode >= TIMER_MODE_MAX || prediv >= TIMER_PREDIV_MAX || cnt_sz >= TIMER_CNT_SZ_MAX) {
        LOG(LOG_ERROR, "invalid value:mode(%d), prediv(%d), cnt_sz(%d).");
        return -EINVAL;
    }

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }
    reg_val = readl(TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));
    reg_val &= ~(TIMER_CTRL_MODE | TIMER_CTRL_PREDIV | TIMER_CTRL_SZ | TIMER_CTRL_ONESHOT);

    mode_mask = hitimer_get_mode_mask(mode);
    if (mode_mask == TIMER_CTRL_INVAL) {
        LOG(LOG_ERROR, "mode_mask is invalid.");
        return -EINVAL;
    }

    reg_val |= mode_mask;
    reg_val |= ((((u32)(prediv)) & 0x3U) << TIMER_CTRL_PREDIV_SHIFT);
    reg_val |= (cnt_sz == TIMER_CNT_32BIT) ? 0 : TIMER_CTRL_SZ;
    writel(reg_val, TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));

    return 0;
}

static s32 hitimer_register_irq_handler(struct hisi_timer *hitimer, hitimer_irq_handler_t handler, void *priv_data)
{
    unsigned long irqflag = 0;
    s32 ret;

    if (!handler) {
        LOG(LOG_ERROR, "handler is null.");
        return -EINVAL;
    }

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    disable_irq(hitimer->v_irq);
    spin_lock_irqsave(&hitimer->irq_lock, irqflag);
    hitimer->irq_handler = handler;
    hitimer->priv_data = priv_data;
    spin_unlock_irqrestore(&hitimer->irq_lock, irqflag);
    enable_irq(hitimer->v_irq);

    return 0;
}

static s32 hitimer_unregister_irq_handler(struct hisi_timer *hitimer)
{
    unsigned long irqflag = 0;
    s32 ret;

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    disable_irq(hitimer->v_irq);
    spin_lock_irqsave(&hitimer->irq_lock, irqflag);
    hitimer->irq_handler = NULL;
    hitimer->priv_data = NULL;
    spin_unlock_irqrestore(&hitimer->irq_lock, irqflag);
    enable_irq(hitimer->v_irq);

    return 0;
}

static s32 hitimer_enable_irq(const struct hisi_timer *hitimer)
{
    u32 reg_val;
    s32 ret;

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }
    reg_val = readl(TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));
    reg_val |= TIMER_CTRL_INTEN;
    writel(reg_val, TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));

    return 0;
}

static s32 hitimer_disable_irq(const struct hisi_timer *hitimer)
{
    u32 reg_val;
    s32 ret;

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    reg_val = readl(TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));
    reg_val &= ~TIMER_CTRL_INTEN;
    writel(reg_val, TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));

    return 0;
}

static s32 hitimer_start(const struct hisi_timer *hitimer)
{
    u32 reg_val;
    s32 ret;

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    reg_val = readl(TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));
    reg_val |= TIMER_CTRL_EN;
    writel(reg_val, TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));

    return 0;
}

static s32 hitimer_stop(const struct hisi_timer *hitimer)
{
    u32 reg_val;
    s32 ret;

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    reg_val = readl(TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));
    reg_val &= ~TIMER_CTRL_EN;
    writel(reg_val, TIMER_REG_ADDR(hitimer, TIMER_CTRL_REG));

    return 0;
}
static s32 hitimer_debug_on(struct hisi_timer *hitimer, s32 dbg_flag)
{
    s32 ret;

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    hitimer->dbg_flag = dbg_flag;

    return 0;
}

static irqreturn_t hitimer_default_interrupt_handler(s32 irq, void *dev_id)
{
    struct hisi_timer *hitimer = (struct hisi_timer *)dev_id;
    unsigned long irqflags = 0;

    if (!hitimer) {
        LOG(LOG_ERROR, "hitimer is null.");
        return IRQ_HANDLED;
    }

    /*
     * Clear int status: according to register description
     * write any value to clear timer interrupt
     */
    writel(1, TIMER_REG_ADDR(hitimer, TIMER_INTCLR_REG));

    spin_lock_irqsave(&hitimer->irq_lock, irqflags);
    if (hitimer->irq_handler) {
        hitimer->irq_handler(hitimer);
    }
    spin_unlock_irqrestore(&hitimer->irq_lock, irqflags);

    return IRQ_HANDLED;
}

static hisi_timer_operations g_hitimer_ops = {
    .set_load_value = hitimer_set_load_value,
    .get_cnt_value = hitimer_get_cnt_value,
    .set_timer_ctrl = hitimer_set_timer_ctrl,
    .register_irq_handler = hitimer_register_irq_handler,
    .unregister_irq_handler = hitimer_unregister_irq_handler,
    .enable_irq = hitimer_enable_irq,
    .disable_irq = hitimer_disable_irq,
    .start = hitimer_start,
    .stop = hitimer_stop,
    .debug_on = hitimer_debug_on,
};

s32 hitimer_init(struct hisi_timer *hitimer, u32 timer_id)
{
    s32 ret = 0;

    hitimer->id = timer_id;
    hitimer->init_magic = HISI_TIMER_INIT_MAGIC;
    hitimer->clock_sel = HISI_TIMER_CLKSEL_BUS_FREQ;
    hitimer->held = 0;
    hitimer->dbg_flag = 1;
    hitimer->ops = &g_hitimer_ops;

    ret = snprintf_s(hitimer->irq_name, HISI_TIMER_IRQ_NAME_LEN, HISI_TIMER_IRQ_NAME_LEN - 1, "hitmr_irq%u", timer_id);
    if (ret < 0) {
        LOG(LOG_ERROR, "timer%u name init failed(ret=%d).", timer_id, ret);
        return ret;
    }

    spin_lock_init(&hitimer->lock);
    spin_lock_init(&hitimer->irq_lock);

    return 0;
}

void hitimer_deinit(struct hisi_timer *hitimer)
{
    (void)memset_s(hitimer, sizeof(struct hisi_timer), 0, sizeof(struct hisi_timer));
}

s32 hitimer_setup_device(struct platform_device *pdev, struct hisi_timer *hitimer, struct hisi_timer_of_cfg *cfg)
{
    s32 ret;

    if (!cfg) {
        LOG(LOG_ERROR, "cfg is null");
        return -EINVAL;
    }
    if (cfg->v_irq < 0) {
        LOG(LOG_ERROR, "v_irq(%d) is invalid.", cfg->v_irq);
        return -EINVAL;
    }

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    hitimer->v_irq = (u32)cfg->v_irq;
    hitimer->virt_base = cfg->virt_base;

    ret = hitimer_disable_irq(hitimer);
    if (ret) {
        return ret;
    }

    ret = devm_request_irq(&pdev->dev, hitimer->v_irq, hitimer_default_interrupt_handler, 0,
                           hitimer->irq_name, (void *)hitimer);
    if (ret) {
        LOG(LOG_ERROR, "request irq(%u) failed.", hitimer->v_irq);
    }

    return ret;
}

s32 hitimer_close_device(struct hisi_timer *hitimer)
{
    s32 ret;

    if (!hitimer) {
        LOG(LOG_ERROR, "hitimer is null.");
        return -EINVAL;
    }

    if (unlikely(!hitimer_ready(hitimer))) {
        /* Timer is not initialized, may happen if timer is not defined in DTS, just return OK */
        return 0;
    }

    ret = hitimer_stop(hitimer);
    if (ret) {
        return ret;
    }

    ret = hitimer_disable_irq(hitimer);
    if (ret) {
        return ret;
    }

    hitimer->init_magic = 0;

    return 0;
}

s32 hitimer_reference(struct hisi_timer *hitimer, const char *module_name)
{
    s32 ret = 0;

    if (!module_name) {
        LOG(LOG_ERROR, "module_name is null.");
        return -EINVAL;
    }

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    spin_lock(&hitimer->lock);
    if (hitimer->held) {
        ret = -EBUSY;
        goto out_busy;
    }

    hitimer->held = 1;

    ret = strncpy_s(hitimer->held_module, sizeof(hitimer->held_module), module_name, MODULE_NAME_LEN);
    if (ret) {
        LOG(LOG_ERROR, "strncpy modulename(%s) failed.", module_name);
    }
    
out_busy:
    spin_unlock(&hitimer->lock);

    return ret;
}

s32 hitimer_unreference(struct hisi_timer *hitimer, const char *module_name)
{
    s32 ret = 0;

    if (!module_name) {
        LOG(LOG_ERROR, "module_name is null.");
        return -EINVAL;
    }

    ret = hitimer_basic_check(hitimer);
    if (ret) {
        return ret;
    }

    spin_lock(&hitimer->lock);
    if (hitimer->held) {
        /* Only the requested module itself can unreference the timer */
        if (strncmp(hitimer->held_module, module_name, MODULE_NAME_LEN)) {
            ret = -EPERM;
            goto out_noperm;
        }

        hitimer->held = 0;
        (void)memset_s(hitimer->held_module, sizeof(hitimer->held_module), 0, sizeof(hitimer->held_module));
    }

out_noperm:
    spin_unlock(&hitimer->lock);
    return ret;
}

s32 hitimer_query_reference(struct hisi_timer *hitimer, bool *is_held, char *held_module, u32 name_size)
{
    s32 ret = 0;

    if (hitimer == NULL || is_held == NULL || held_module == NULL) {
        LOG(LOG_ERROR, "ptr is null,%u %u %u", !!hitimer, !!is_held, !!held_module);
        return -EINVAL;
    }

    if (strlen(hitimer->held_module) >= MODULE_NAME_LEN) {
        LOG(LOG_ERROR, "the length(%u) of held_module is invalid.", strlen(hitimer->held_module));
        return -EINVAL;
    }

    *is_held = false;

    if (unlikely(!hitimer_ready(hitimer))) {
        /* If timer is not defined in DTS, this may happen, just return OK */
        return 0;
    }

    if (hitimer->held) {
        *is_held = true;
        ret = strncpy_s(held_module, MODULE_NAME_LEN, hitimer->held_module, strlen(hitimer->held_module));
        if (ret) {
            LOG(LOG_WARN, "strncpy modulename(%s) failed(ret=%d).", hitimer->held_module, ret);
            return ret;
        }
    }

    return 0;
}