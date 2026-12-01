// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * timer driver core API file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __TIMER_CORE_H__
#define __TIMER_CORE_H__

#include "timer.h"

#define TIMER_REG_ADDR(hitimer, offset) (void *)(((uintptr_t)((hitimer)->virt_base)) + (offset))
#define TIMER_DEFAULT_VAL 0xDEADBEEF

/* Timer core mgmt API */
extern s32 hitimer_init(struct hisi_timer *hitimer, u32 timer_id);
extern void hitimer_deinit(struct hisi_timer *hitimer);
extern s32 hitimer_setup_device(struct platform_device *pdev, struct hisi_timer *hitimer,
                                struct hisi_timer_of_cfg *cfg);
extern s32 hitimer_close_device(struct hisi_timer *hitimer);
extern s32 hitimer_reference(struct hisi_timer *hitimer, const char *module_name);
extern s32 hitimer_unreference(struct hisi_timer *hitimer, const char *module_name);
extern s32 hitimer_query_reference(struct hisi_timer *hitimer, bool *is_held, char *held_module, u32 name_size);

#endif /* __TIMER_CORE_H__ */
