// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - RX ring buffer (IRQ enqueue, read() dequeue, full => rx_drop++).
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/spinlock.h>

#include "ipmb_general.h"

/*
 * Enqueue one frame. Called from IRQ context: memory copy and counters only,
 * never sleeps.
 */
/*
 * Per-channel ring: one consumer per /dev/ipmb-<bus>.
 * Filled from IRQ context in parallel with the legacy global ring.
 */
void ipmb_ch_ring_push(struct ipmb_channel_s *p_ch, const u8 *p_buf, u32 len)
{
	struct ipmb_frame_s *p_frame = NULL;
	unsigned long flags;

	if (p_ch == NULL || p_buf == NULL || len == 0)
		return;

	spin_lock_irqsave(&p_ch->ring_lock, flags);

	if (p_ch->ring_cnt >= IPMB_GENERAL_RING_DEPTH) {
		p_ch->rx_drop++;
		spin_unlock_irqrestore(&p_ch->ring_lock, flags);
		return;
	}

	p_frame = &p_ch->ring[p_ch->ring_head];
	p_frame->bus = (u8)p_ch->bus;
	p_frame->len = (u8)len;
	memcpy(p_frame->data, p_buf, len);
	p_ch->ring_head = (p_ch->ring_head + 1) % IPMB_GENERAL_RING_DEPTH;
	p_ch->ring_cnt++;

	spin_unlock_irqrestore(&p_ch->ring_lock, flags);
}

s32 ipmb_ch_ring_pop(struct ipmb_channel_s *p_ch, struct ipmb_usr_msg_s *p_msg)
{
	struct ipmb_frame_s *p_frame = NULL;
	unsigned long flags;

	spin_lock_irqsave(&p_ch->ring_lock, flags);

	if (p_ch->ring_cnt == 0) {
		spin_unlock_irqrestore(&p_ch->ring_lock, flags);
		return 0;
	}

	p_frame = &p_ch->ring[p_ch->ring_tail];
	p_msg->bus = p_frame->bus;
	p_msg->len = p_frame->len;
	memcpy(p_msg->data, p_frame->data, p_frame->len);
	p_ch->ring_tail = (p_ch->ring_tail + 1) % IPMB_GENERAL_RING_DEPTH;
	p_ch->ring_cnt--;

	spin_unlock_irqrestore(&p_ch->ring_lock, flags);

	return 1;
}
