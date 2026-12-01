// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb module interrupt header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#ifndef _HISI_IPMB_INTERRUPT_H_
#define _HISI_IPMB_INTERRUPT_H_

extern irqreturn_t ipmb_irq_handler(s32 irq, void *dev_id);
void ipmb_dfx_dump(void *arg);

#endif
