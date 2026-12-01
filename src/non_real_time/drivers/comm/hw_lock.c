// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hardware lock module interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/rtc.h>
#include <linux/clk.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/module.h>

#include "log_api.h"
#include "hwlock_com_api.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl.h"
#include "comm_knl_api.h"
#include "hw_lock.h"

static struct hw_lock g_hwlock = {0};

s32 hw_query_lock_status(u32 lock_id)
{
    u32 reg = 0;

    if (lock_id >= HW_LOCK_NUM) {
        LOG(LOG_ERROR, "hw_query_lock_status lock_id(0x%x) must be 0~15!", lock_id);
        return -EINVAL;
    }

    sysctrl_reg_read(SYSCTRL_CSR_LOCK_CORE_ST_OFFSET_ADDR, &reg);

    return ((reg >> (HWLOCK_BIT_NUM * lock_id)) & STATUS_MASK);
}
EXPORT_SYMBOL(hw_query_lock_status);

static s32 hw_get_hard_lock(u32 lock_id)
{
    u32 lock_mask = (LOCK_REQ << lock_id);
    u32 lock_req = (LOCK_REQ << lock_id);
    s32 status;

    status = hw_query_lock_status(lock_id);
    /* 若这个硬件锁本身已经由M3锁定，则直接返回获取锁失败 */
    if (status == M3_LOCKED) {
        LOG(LOG_ERROR, "hw_lock(0x%x) is locked by hiss", lock_id);
        return -ENOLCK;
    }

    /* 若这个硬件锁本身已经由A55锁定，则直接使用，无需再次发起请求 */
    if (status == A55_LOCKED) {
        return 0;
    }

    /* 1: 发起硬件锁请求; 0: 未发起硬件锁请求 */
    sysctrl_reg_read_write(SYSCTRL_CSR_A55_LOCK_REQ_OFFSET_ADDR, lock_mask, lock_req);
    wmb();

    /* 查询硬件锁使用状态 */
    status = hw_query_lock_status(lock_id);
    if (status != A55_LOCKED) {
        LOG(LOG_ERROR, "hw_lock(0x%x) status check failed(%d)!", lock_id, status);
        /* 取消硬件锁请求 */
        if (g_hwlock.lock_count[lock_id] == 0) {
            sysctrl_reg_read_write(SYSCTRL_CSR_A55_LOC_DREQ_OFFSET_ADDR, lock_mask, lock_req);
        }

        return -EFAULT;
    }

    return 0;
}

s32 hw_acquire_hard_lock(u32 lock_id)
{
    unsigned long flags = 0;
    s32 ret;

    if (lock_id >= HW_LOCK_NUM) {
        LOG(LOG_ERROR, "hw_acquire_hard_lock lock_id(%u) must be 0~15!", lock_id);
        return -EINVAL;
    }

    spin_lock_irqsave(&(g_hwlock.hw_lock[lock_id]), flags);
    ret = hw_get_hard_lock(lock_id);
    if (ret) {
        LOG(LOG_ERROR, "hardware lock(%u) is't locked by A55(%d)", lock_id, ret);
        spin_unlock_irqrestore(&(g_hwlock.hw_lock[lock_id]), flags);
        return -ENOLCK;
    }

    (g_hwlock.lock_count[lock_id])++;
    spin_unlock_irqrestore(&(g_hwlock.hw_lock[lock_id]), flags);

    return 0;
}
EXPORT_SYMBOL(hw_acquire_hard_lock);

void hw_release_hard_lock(u32 lock_id)
{
    u32 realease_req, lock_mask;
    unsigned long flags = 0;

    if (lock_id >= HW_LOCK_NUM) {
        LOG(LOG_ERROR, "hw_release_hard_lock lock_id(0x%x) must be 0~15!", lock_id);
        return;
    }

    spin_lock_irqsave(&(g_hwlock.hw_lock[lock_id]), flags);
    if (!g_hwlock.lock_count[lock_id]) {
        LOG(LOG_ERROR, "No one is using the lock(0x%x), no need to release it!", lock_id);
        goto exit;
    }

    lock_mask = (RELEASE_REQ << lock_id);
    realease_req = (RELEASE_REQ << lock_id);

    g_hwlock.lock_count[lock_id]--;
    if (!g_hwlock.lock_count[lock_id]) {
        sysctrl_reg_read_write(SYSCTRL_CSR_A55_LOC_DREQ_OFFSET_ADDR, lock_mask, realease_req);
    }

exit:
    spin_unlock_irqrestore(&(g_hwlock.hw_lock[lock_id]), flags);

    return;
}
EXPORT_SYMBOL(hw_release_hard_lock);

s32 hw_query_exclusive_lock_status(u32 lock_id)
{
    u32 lock_offset;
    u32 reg;

    if (lock_id >= EX_LOCK_NUM) {
        LOG(LOG_ERROR, "hw_query_exclusive_lock_status lock_id(0x%x) must be 0~7!", lock_id);
        return -EINVAL;
    }

    sysctrl_reg_read(SYSCTRL_CSR_RW_EXCLUSIVE_OFFSET_ADDR, &reg);

    lock_offset = lock_id * EXLOCK_BIT_NUM;

    return ((reg >> lock_offset) & EXCLUSIVE_LOCK_MASK);
}

s32 hw_acquire_exclusive_lock(u32 lock_id, u32 value)
{
    u32 lock_value = 0xFFFFFFFF;        /* 写 0xf，默认不生效 */
    u32 lock_offset;
    unsigned long flags = 0;
    s32 ret, status;

    if (lock_id >= EX_LOCK_NUM) {
        LOG(LOG_ERROR, "hw_acquire_exclusive_lock lock_id(0x%x) must be 0~7!", lock_id);
        return -EINVAL;
    }

    if ((value == EXCLUSIVE_LOCK_IDLE) || (value >= 0xF)) {
        LOG(LOG_ERROR, "hw_acquire_exclusive_lock value(%u) must not be 0 or greater than 0xF!", value);
        return -EINVAL;
    }

    lock_offset = lock_id * EXLOCK_BIT_NUM;
    spin_lock_irqsave(&(g_hwlock.ex_lock[lock_id]), flags);
    status = hw_query_exclusive_lock_status(lock_id);
    if (status != EXCLUSIVE_LOCK_IDLE) {
        LOG(LOG_ERROR, "exclusive lock(%u) status(%d) is not idel.", lock_id, status);
        ret = -EFAULT;
        goto leave;
    }

    lock_value &= ~(EXCLUSIVE_LOCK_MASK << lock_offset);
    lock_value |= ((EXCLUSIVE_LOCK_MASK & value) << lock_offset);
    sysctrl_reg_write(SYSCTRL_CSR_RW_EXCLUSIVE_OFFSET_ADDR, lock_value);
    wmb();

    status = hw_query_exclusive_lock_status(lock_id);
    if ((u32)status != (value & EXCLUSIVE_LOCK_MASK)) {
        LOG(LOG_ERROR, "acquire exclusive lock(0x%x) failed", lock_id);
        ret = -EFAULT;
        goto leave;
    }

    ret = 0;
leave:
    spin_unlock_irqrestore(&(g_hwlock.ex_lock[lock_id]), flags);

    return ret;
}

void hw_release_exclusive_lock(u32 lock_id)
{
    u32 lock_value = 0xFFFFFFFF;        /* 写 0xf，默认不生效 */
    u32 lock_offset;

    if (lock_id >= EX_LOCK_NUM) {
        LOG(LOG_ERROR, "hw_release_exclusive_lock lock_id(0x%x) must be 0~7!", lock_id);
        return;
    }

    lock_offset = lock_id * EXLOCK_BIT_NUM;
    lock_value &= ~(EXCLUSIVE_LOCK_MASK << lock_offset);

    sysctrl_reg_write(SYSCTRL_CSR_RW_EXCLUSIVE_OFFSET_ADDR, lock_value);
    return;
}

s32 hw_lock_init(void)
{
    s32 i;

    /* 初始化信号量 */
    for (i = 0; i < HW_LOCK_NUM; i++) {
        spin_lock_init(&(g_hwlock.hw_lock[i]));
    }

    for (i = 0; i < EX_LOCK_NUM; i++) {
        spin_lock_init(&(g_hwlock.ex_lock[i]));
    }

    /* A55侧硬件锁加载驱动时全部释放，需要时再获取(主要用于清除上一次异常复位保留的锁状态) */
    sysctrl_reg_write(SYSCTRL_CSR_A55_LOC_DREQ_OFFSET_ADDR, RELEASE_ALL_HWLOCK);

    return 0;
}

s32 hw_lock_remove(void)
{
    return 0;
}