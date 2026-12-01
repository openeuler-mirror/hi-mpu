// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Public module disp_subsys header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __disp_subsys_H__
#define __disp_subsys_H__

typedef struct disp_subsys_mgr {
    atomic_t init_flag;
    spinlock_t lock;
    unsigned long virt_base;
} disp_subsys_mgr_s;

extern s32 disp_subsys_init(void);
extern s32 disp_subsys_exit(void);
/*
 * disp_subsys_reg_read/write uses spin_lock_irqsave/spin_unlock_irqrestor
 * to protect from racing conditions
 */
extern s32 disp_subsys_reg_read(u32 offset, u32 *reg_val);
extern s32 disp_subsys_reg_write(u32 offset, u32 reg_val);
extern s32 disp_subsys_reg_read_write(u32 reg_offset, u32 reg_mask, u32 val);
extern s32 disp_subsys_reg_set_bits(u32 reg_offset, u32 reg_mask, u32 set_bit);
extern s32 disp_subsys_ready(void);

#endif /* __disp_subsys_H__ */
