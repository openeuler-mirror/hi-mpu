// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * gpio interrupt header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026 All rights reserved.
 */

#ifndef _GPIO_INTTERRUPT_H_
#define _GPIO_INTTERRUPT_H_

typedef int (*gpio_isr)(void *);

irqreturn_t irq_handler(s32 irq, void *dev_id);
s32 gpio_isr_register(u32 pin, u8 flag, gpio_isr handler, void *data);
s32 gpio_isr_unregister(u32 pin);

#endif /* _GPIO_INTTERRUPT_H_ */