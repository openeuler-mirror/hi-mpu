// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/jiffies.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>

#include "comm_knl_api.h"
#include "log_api.h"
#include "hisport_hw.h"
#include "hisport_core.h"
#include "hisport_sample.h"

static hisport_sample_s *g_hisport_samples[HISPORT_MAX_NUM] = { NULL };

s32 sample_resource_init(void *dev)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_sample_s *sample = NULL;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return -EINVAL;
    }

    sample = devm_kzalloc(hisport_dev->dev, sizeof(hisport_sample_s), GFP_KERNEL);
    if (!sample) {
        LOG(LOG_ERROR, "hisport sample kzalloc failed");
        return -ENOMEM;
    }

    sample->jtag0_addr = hisport_dev->base + SAMPLE_JTAG1;
    sample->jtag1_addr = hisport_dev->base + SAMPLE_JTAG2;
    sample->gpio_addr = hisport_dev->base + SAMPLE_GPIO;
    sample->rsv_addr = hisport_dev->base + SAMPLE_RESERVE;
    sample->state_addr = hisport_dev->base + SAMPLE_STATE;
    sample->fifo_int = hisport_dev->base + HIS_FIFO_OF_INT(16); /* 16: sample fifo index */
    sample->int_status = hisport_dev->base + HIS_COMMON_INT;
    mutex_init(&sample->write_lock);
    hisport_dev->sample = sample;
    g_hisport_samples[hisport_dev->id] = sample;

    return 0;
}

static bool check_sample_state_idle(hisport_sample_s *sample)
{
    sample_state_u state;

    state.reg32 = readl(sample->state_addr);
    if ((state.bits.sample_remain_num < SAMPLE_TX_FRAME_LEN) || (state.bits.sample_end != 0)) {
        return false;
    }

    return true;
}

static s32 wait_sample_wr_done(hisport_sample_s *sample, u32 timeout)
{
    u32 i, int_st;

    /* polling for xfer completion */
    for (i = 0; i < timeout; i++) {
        int_st = readl(sample->int_status);
        if (int_st & INT_SAMPLE_WR_DONE) {
            writel(INT_SAMPLE_WR_DONE, sample->fifo_int);
            return 0;
        } else {
            udelay(1);
        }
    }

    return -ETIMEDOUT;
}

static bool check_jtag_write_param(u32 hisport_id, hisport_jtag_w_info *w_info)
{
    u8 i, cnt = 0;

    if (hisport_id >= HISPORT_MAX_NUM) {
        LOG(LOG_ERROR, "param invalid hisport_id:%u", hisport_id);
        return false;
    }

    if (!w_info) {
        LOG(LOG_ERROR, "w_info is null");
        return false;
    }

    if (w_info->sel_dev != SAMPLE_JTAG0_DEV && w_info->sel_dev != SAMPLE_JTAG1_DEV) {
        LOG(LOG_ERROR, "param invalid sel_dev:%u", w_info->sel_dev);
        return false;
    }

    for (i = 0; i < JTAG_DATA_NUM; i++) {
        if (w_info->jtag_data.reg32 & BIT(i)) {
            cnt++;
        }
    }

    if (cnt != 1) {
        LOG(LOG_ERROR, "param invalid jtag cnt:%u", cnt);
        return false;
    }

    /* sample interrupt happened till data from reg to fifo.
       so 100us~5000us timeout is enough.
     */
    if (w_info->timeout < TIMEOUT_MIN) {
        LOG(LOG_WARN, "timeout: %u less than TIMEOUT_MIN: %u, set to TIMEOUT_MIN", w_info->timeout, TIMEOUT_MIN);
        w_info->timeout = TIMEOUT_MIN;
    } else if (w_info->timeout > TIMEOUT_MAX) {
        LOG(LOG_WARN, "timeout: %u more than TIMEOUT_MAX: %u, set to TIMEOUT_MAX", w_info->timeout, TIMEOUT_MAX);
        w_info->timeout = TIMEOUT_MAX;
    }

    return true;
}

static void fill_jtag_sample_buffer(hisport_sample_s *sample, hisport_jtag_w_info *w_info)
{
    u32 i;

    for (i = 0; i < JTAG_DATA_NUM; i++) {
        if (w_info->jtag_data.reg32 & BIT(i)) {
            HISPORT_MODIFY_REG(w_info->sel_dev == SAMPLE_JTAG0_DEV ? sample->jtag0_addr : sample->jtag1_addr, BIT(i),
                (w_info->jtag_data.reg32 & BIT(i + USER_JTAG_DATA_OFFSET)) >> USER_JTAG_DATA_OFFSET);
            break;
        }
    }

    return;
}

s32 hisport_jtag_sample_write_kernel(u32 hisport_id, hisport_jtag_w_info *w_info)
{
    hisport_sample_s *sample = NULL;
    sample_state_u state;
    s32 ret = 0;

    if (!check_jtag_write_param(hisport_id, w_info)) {
        return -EINVAL;
    }

    sample = g_hisport_samples[hisport_id];
    if (!sample) {
        LOG(LOG_ERROR, "can not find hisport_dev sample");
        return -EINVAL;
    }

    mutex_lock(&sample->write_lock);
    if (!check_sample_state_idle(sample)) {
        ret = -EBUSY;
        goto exit;
    }
    fill_jtag_sample_buffer(sample, w_info);
    state.reg32 = readl(sample->state_addr);
    state.bits.sample_end = 1;
    writel(state.reg32, sample->state_addr);
    ret = wait_sample_wr_done(sample, w_info->timeout);
exit:
    mutex_unlock(&sample->write_lock);
    return ret;
}
EXPORT_SYMBOL(hisport_jtag_sample_write_kernel);

s32 hisport_jtag_sample_write(void *dev, unsigned long arg)
{
    hisport_jtag_w_info w_info = {0};
    hisport_dev_s *hisport_dev = dev;
    s32 ret = 0;

    if (copy_from_user(&w_info, (void __user*)(uintptr_t)arg, sizeof(hisport_jtag_w_info))) {
        LOG(LOG_ERROR, "copy from user failed.");
        return -EFAULT;
    }

    ret = hisport_jtag_sample_write_kernel(hisport_dev->id, &w_info);
    if (ret) {
        LOG(LOG_ERROR, "hisport_jtag_sample_write_kernel failed %d", ret);
    }

    return ret;
}

static bool check_gpio_write_param(hisport_gpio_w_info *w_info)
{
    u8 i, cnt = 0;

    for (i = 0; i < GPIO_DATA_NUM; i++) {
        if (w_info->gpio_data.reg32 & BIT(i)) {
            cnt++;
        }
    }
    if (cnt == 0) {
        LOG(LOG_ERROR, "param invalid gpio cnt:%u", cnt);
        return false;
    }

    if (w_info->timeout < TIMEOUT_MIN) {
        LOG(LOG_WARN, "timeout: %u less than TIMEOUT_MIN: %u, set to TIMEOUT_MIN", w_info->timeout, TIMEOUT_MIN);
        w_info->timeout = TIMEOUT_MIN;
    } else if (w_info->timeout > TIMEOUT_MAX) {
        LOG(LOG_WARN, "timeout: %u more than TIMEOUT_MAX: %u, set to TIMEOUT_MAX", w_info->timeout, TIMEOUT_MAX);
        w_info->timeout = TIMEOUT_MAX;
    }

    return true;
}

static void fill_gpio_sample_buffer(hisport_sample_s *sample, hisport_gpio_w_info *w_info)
{
    u32 i;

    for (i = 0; i < GPIO_DATA_NUM; i++) {
        if (w_info->gpio_data.reg32 & BIT(i)) {
            /* multi gpio transfer is valid */
            HISPORT_MODIFY_REG(sample->gpio_addr, BIT(i),
                (w_info->gpio_data.reg32 & BIT(i + USER_GPIO_DATA_OFFSET))
                >> USER_GPIO_DATA_OFFSET);
        }
    }
}

s32 hisport_gpio_sample_write(void *dev, unsigned long arg)
{
    hisport_gpio_w_info w_info = {0};
    hisport_dev_s *hisport_dev = dev;
    hisport_sample_s *sample = NULL;
    sample_state_u state;
    s32 ret = 0;

    if (!hisport_dev->sample) {
        LOG(LOG_ERROR, "can not find hisport_dev sample");
        return -EINVAL;
    }
    sample = (hisport_sample_s *)hisport_dev->sample;

    if (copy_from_user(&w_info, (void __user*)(uintptr_t)arg, sizeof(hisport_gpio_w_info))) {
        LOG(LOG_ERROR, "copy from user failed.");
        return -EFAULT;
    }

    if (!check_gpio_write_param(&w_info)) {
        return -EINVAL;
    }

    mutex_lock(&sample->write_lock);
    if (!check_sample_state_idle(sample)) {
        ret = -EBUSY;
        goto exit;
    }
    fill_gpio_sample_buffer(sample, &w_info);
    state.reg32 = readl(sample->state_addr);
    state.bits.sample_end = 1;
    writel(state.reg32, sample->state_addr);
    ret = wait_sample_wr_done(sample, w_info.timeout);
exit:
    mutex_unlock(&sample->write_lock);
    return ret;
}

static void read_jtag_sample_buffer(hisport_sample_s *sample, hisport_jtag_r_info *r_info)
{
    if (r_info->sel_dev == SAMPLE_JTAG0_DEV) {
        r_info->jtag_data.reg4 = (readl(sample->jtag0_addr) >> RX_JTAG_DATA_OFFSET) & 0x0F;
    } else {
        r_info->jtag_data.reg4 = (readl(sample->jtag1_addr) >> RX_JTAG_DATA_OFFSET) & 0x0F;
    }
}

static bool check_jtag_read_param(u32 hisport_id, hisport_jtag_r_info *r_info)
{
    if (hisport_id >= HISPORT_MAX_NUM) {
        LOG(LOG_ERROR, "param invalid hisport_id:%u", hisport_id);
        return false;
    }

    if (!r_info) {
        LOG(LOG_ERROR, "r_info is null");
        return false;
    }

    if (r_info->sel_dev != SAMPLE_JTAG0_DEV && r_info->sel_dev != SAMPLE_JTAG1_DEV) {
        LOG(LOG_ERROR, "param invalid jtag dev:%u", r_info->sel_dev);
        return false;
    }

    return true;
}

s32 hisport_jtag_sample_read_kernel(u32 hisport_id, hisport_jtag_r_info *r_info)
{
    hisport_sample_s *sample = NULL;

    if (!check_jtag_read_param(hisport_id, r_info)) {
        return -EINVAL;
    }

    sample = g_hisport_samples[hisport_id];
    if (!sample) {
        LOG(LOG_ERROR, "can not find hisport_dev sample");
        return -EINVAL;
    }

    read_jtag_sample_buffer(sample, r_info);

    return 0;
}
EXPORT_SYMBOL(hisport_jtag_sample_read_kernel);

s32 hisport_jtag_sample_read(void *dev, unsigned long arg)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_jtag_r_info r_info = {0};
    s32 ret = 0;

    if (copy_from_user(&r_info, (void __user*)(uintptr_t)arg, sizeof(hisport_jtag_r_info))) {
        LOG(LOG_ERROR, "copy from user failed.");
        return -EFAULT;
    }

    ret = hisport_jtag_sample_read_kernel(hisport_dev->id, &r_info);
    if (ret) {
        LOG(LOG_ERROR, "hisport_jtag_sample_read_kernel failed %d", ret);
        return ret;
    }

    if (copy_to_user((void __user*)(uintptr_t)arg, &r_info, sizeof(hisport_jtag_r_info))) {
        LOG(LOG_ERROR, "hisport stream rx tmp value copy to user failed.");
        return -EAGAIN;
    }

    return 0;
}

static void read_gpio_sample_buffer(hisport_sample_s *sample, hisport_gpio_r_info *r_info)
{
    r_info->gpio_data.reg8 = (readl(sample->gpio_addr) >> RX_GPIO_DATA_OFFSET) & 0xFF;
}

s32 hisport_gpio_sample_read(void *dev, unsigned long arg)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_gpio_r_info r_info = {0};
    hisport_sample_s *sample = NULL;

    if (!hisport_dev->sample) {
        LOG(LOG_ERROR, "can not find hisport_dev sample");
        return -EINVAL;
    }
    sample = (hisport_sample_s *)hisport_dev->sample;

    if (copy_from_user(&r_info, (void __user*)(uintptr_t)arg, sizeof(hisport_gpio_r_info))) {
        LOG(LOG_ERROR, "copy from user failed.");
        return -EFAULT;
    }

    read_gpio_sample_buffer(sample, &r_info);

    if (copy_to_user((void __user*)(uintptr_t)arg, &r_info, sizeof(hisport_gpio_r_info))) {
        LOG(LOG_ERROR, "hisport stream rx tmp value copy to user failed.");
        return -EAGAIN;
    }

    return 0;
}