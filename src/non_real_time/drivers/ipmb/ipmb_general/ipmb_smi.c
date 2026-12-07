// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - optional IPMI SMI integration (empty stubs when disabled).
 * Only transports IPMI messages; never synthesizes BMC responses; registration is async.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/string.h>
#include <linux/spinlock.h>
#include <linux/kthread.h>
#include <linux/semaphore.h>
#include <linux/sched.h>

#include "ipmb_general.h"

#if IS_ENABLED(CONFIG_IPMI_HANDLER)

#include <linux/ipmi_smi.h>

static u8 ipmb_calc_csum(const u8 *p_data, u32 len)
{
	u32 sum = 0;
	u32 i;

	for (i = 0; i < len; i++)
		sum += p_data[i];

	return (u8)(0x100 - (sum & 0xFF));
}

/*
 * Build an IPMB frame from an IPMI message (same layout as kernel 6.6
 * ipmi_ipmb.c format_for_xmit):
 *	 [dst, NetFn/LUN, csum1, src, rqSeq, Cmd, Data..., csum2]
 * Returns the frame length.
 */
static u32 ipmb_smi_build_frame(struct ipmb_channel_s *p_ch, const struct ipmi_smi_msg *p_msg,
								u8 *p_frame)
{
	u32 payload_len = (u32)p_msg->data_size - 1;
	u32 len;

		/* address is used as-is (8-bit frame byte, same as SLVADDR; do not shift) */
	p_frame[0] = (u8)p_ch->peer_addr;
	p_frame[1] = p_msg->data[0];
	p_frame[2] = ipmb_calc_csum(p_frame, 2);
	p_frame[3] = (u8)p_ch->slave_addr_a;
	p_frame[4] = (u8)((p_ch->seq & 0x3F) << 2);
	memcpy(&p_frame[5], &p_msg->data[1], payload_len);
	len = 5 + payload_len;
	p_frame[len] = ipmb_calc_csum(&p_frame[3], len - 3);

	return len + 1;
}

/*
 * return an error completion code; may run under the IPMI stack lock, so no printing
 */
static void ipmb_smi_fail(struct ipmb_channel_s *p_ch, struct ipmi_smi_msg *p_msg, u8 cc)
{
	p_msg->rsp[0] = (u8)(p_msg->data[0] | 0x04);
	p_msg->rsp[1] = cc;
	p_msg->rsp_size = 2;

	/*
	 * A failed send is not a received message: use the done callback, otherwise
	 * registration (holding the IPMI stack lock) would self-deadlock.
	 */
	if (p_msg->done != NULL)
		p_msg->done(p_msg);
	else if (p_ch->p_smi != NULL)
		ipmi_smi_msg_received(p_ch->p_smi, p_msg);
}

static int ipmb_smi_start_processing(void *p_send_info, struct ipmi_smi *p_intf)
{
	struct ipmb_channel_s *p_ch = p_send_info;

	p_ch->p_smi = p_intf;
	return 0;
}

static void ipmb_smi_shutdown(void *p_send_info)
{
	struct ipmb_channel_s *p_ch = p_send_info;

	p_ch->p_smi = NULL;
}

static void ipmb_smi_request_events(void *p_send_info)
{
		/* may run under lock/atomic context: nothing to do */
	(void)p_send_info;
}

static void ipmb_smi_xmit(struct ipmb_channel_s *p_ch, struct ipmi_smi_msg *p_msg)
{
	u8 frame[IPMB_SMI_FRAME_MAX];
	unsigned long flags;
	u32 len;
	s32 ret;

	if (p_msg->data_size < 2 || p_msg->data_size > IPMB_GENERAL_FIFO_LEN ||
		p_ch->peer_addr == 0 || p_ch->slave_addr_a == 0) {
		ipmb_smi_fail(p_ch, p_msg, 0xFF);
		return;
	}

	spin_lock_irqsave(&p_ch->smi_lock, flags);
	len = ipmb_smi_build_frame(p_ch, p_msg, frame);
	p_ch->p_pending = p_msg;
	p_ch->seq = (u8)((p_ch->seq + 1) & 0x3F);
	spin_unlock_irqrestore(&p_ch->smi_lock, flags);

	ret = ipmb_hw_send(p_ch, len, frame);
	if (ret == 0)
		return;

	spin_lock_irqsave(&p_ch->smi_lock, flags);
	p_ch->p_pending = NULL;
	spin_unlock_irqrestore(&p_ch->smi_lock, flags);
	ipmb_smi_fail(p_ch, p_msg, 0xFF);
}

/*
 * TX thread: the sender callback only queues; actual send happens here (may sleep)
 */
static int ipmb_smi_thread(void *p_data)
{
	struct ipmb_channel_s *p_ch = p_data;
	struct ipmi_smi_msg *p_msg = NULL;
	unsigned long flags;
	unsigned int got;

	while (!kthread_should_stop()) {
		if (down_interruptible(&p_ch->wake_thread) != 0) {
			if (kthread_should_stop())
				break;
			continue;
		}
		if (p_ch->stopping)
			break;

				/* drain the whole queue per wakeup to cut context switches */
		for (;;) {
			spin_lock_irqsave(&p_ch->smi_lock, flags);
			got = kfifo_out(&p_ch->smi_fifo, &p_msg, sizeof(p_msg));
			spin_unlock_irqrestore(&p_ch->smi_lock, flags);

			if (got != sizeof(p_msg))
				break;
			ipmb_smi_xmit(p_ch, p_msg);
		}
	}

	return 0;
}

static void ipmb_smi_sender(void *p_send_info, struct ipmi_smi_msg *p_msg)
{
	struct ipmb_channel_s *p_ch = p_send_info;
	unsigned long flags;
	unsigned int got;

	spin_lock_irqsave(&p_ch->smi_lock, flags);
	got = kfifo_in(&p_ch->smi_fifo, &p_msg, sizeof(p_msg));
	spin_unlock_irqrestore(&p_ch->smi_lock, flags);

	if (got != sizeof(p_msg)) {
		/*
		 * Inside an IPMI stack RCU section: cannot call ipmi_smi_msg_received (may sleep).
		 * Queue full is defensive; return the message and count it.
		 */
		p_ch->smi_drop++;
		if (p_msg->done != NULL)
			p_msg->done(p_msg);
		return;
	}

	up(&p_ch->wake_thread);
}

/*
 * RX parse: checksum -> response vs request -> hand to the IPMI stack.
 * HW filters by SLVADDR_A/B and the FIFO starts at NetFn, so csum1 needs
 * the local address prepended.
 */
void ipmb_smi_rx_frame(struct ipmb_channel_s *p_ch, const u8 *p_buf, u32 len)
{
	struct ipmi_smi_msg *p_msg = NULL;
	unsigned long flags;
	u8 netfn;
	u32 body_len;
	bool chk_ok = false;

	if (p_ch->p_smi == NULL || len < 6)
		return;

	if ((((u32)p_ch->slave_addr_a + p_buf[0] + p_buf[1]) & 0xFF) == 0 ||
		(((u32)p_ch->slave_addr_b + p_buf[0] + p_buf[1]) & 0xFF) == 0) {
		chk_ok = (ipmb_calc_csum(p_buf + 2, len - 2) == 0);
	}
	if (!chk_ok) {
		p_ch->rx_bad++;
		return;
	}

	netfn = p_buf[0];
	body_len = len - 5;		/* Cmd + Data */

	if (((netfn >> 2) & 1) != 0) {
				/* response: match the pending request */
		spin_lock_irqsave(&p_ch->smi_lock, flags);
		p_msg = p_ch->p_pending;
		p_ch->p_pending = NULL;
		spin_unlock_irqrestore(&p_ch->smi_lock, flags);
		if (p_msg == NULL)
			return;
		p_msg->rsp[0] = netfn;
		memcpy(&p_msg->rsp[1], &p_buf[4], body_len);
		p_msg->rsp_size = (int)body_len + 1;
	} else {
				/* request: deliver as a new message */
		p_msg = ipmi_alloc_smi_msg();
		if (p_msg == NULL)
			return;
		p_msg->data[0] = netfn;
		memcpy(&p_msg->data[1], &p_buf[4], body_len);
		p_msg->data_size = (int)body_len + 1;
		p_msg->rsp_size = 0;
	}

	ipmi_smi_msg_received(p_ch->p_smi, p_msg);
}

static const struct ipmi_smi_handlers g_ipmb_smi_handlers = {
	.owner = THIS_MODULE,
	.start_processing = ipmb_smi_start_processing,
	.shutdown = ipmb_smi_shutdown,
	.sender = ipmb_smi_sender,
	.request_events = ipmb_smi_request_events,
};

void ipmb_smi_register_all(struct ipmb_general_s *p_ipmb)
{
	struct ipmb_channel_s *p_ch = NULL;
	unsigned char addr;
	u32 i;
	s32 ret;

	if (!p_ipmb->smi_enable) {
		dev_info(p_ipmb->p_dev, "SMI disabled by DTS, only /dev/%s-<bus>\n",
				 IPMB_GENERAL_DEV_NAME);
		return;
	}

	for (i = 0; i < p_ipmb->channels; i++) {
		if ((p_ipmb->smi_mask & BIT(i)) == 0)
			continue;
		p_ch = &p_ipmb->ch[i];
		if (p_ch->base == NULL)
			continue;

		p_ch->p_thread = kthread_run(ipmb_smi_thread, p_ch, "ipmb%d", i);
		if (IS_ERR(p_ch->p_thread)) {
			dev_err(p_ipmb->p_dev, "bus%u: create smi thread failed\n", i);
			p_ch->p_thread = NULL;
			continue;
		}

		addr = (unsigned char)(p_ch->slave_addr_a != 0 ?
							   p_ch->slave_addr_a : p_ch->slave_addr_b);
		ret = ipmi_add_smi(THIS_MODULE, &g_ipmb_smi_handlers, p_ch, p_ipmb->p_dev, addr);
		if (ret != 0) {
			dev_err(p_ipmb->p_dev, "bus%u: ipmi_add_smi failed %d\n", i, ret);
			p_ch->stopping = true;
			up(&p_ch->wake_thread);
			kthread_stop(p_ch->p_thread);
			p_ch->p_thread = NULL;
			continue;
		}
		p_ipmb->smi_count++;
	}

	dev_info(p_ipmb->p_dev, "IPMI SMI registered on %u channel(s)\n", p_ipmb->smi_count);
}

static void ipmb_smi_register_work(struct work_struct *p_work)
{
	struct ipmb_general_s *p_ipmb = container_of(p_work, struct ipmb_general_s,
												 smi_work.work);

	ipmb_smi_register_all(p_ipmb);
}

void ipmb_smi_schedule(struct ipmb_general_s *p_ipmb)
{
	if (!p_ipmb->smi_enable) {
		dev_info(p_ipmb->p_dev, "SMI disabled by DTS, only /dev/%s-<bus>\n",
				 IPMB_GENERAL_DEV_NAME);
		return;
	}

	INIT_DELAYED_WORK(&p_ipmb->smi_work, ipmb_smi_register_work);
	schedule_delayed_work(&p_ipmb->smi_work,
						  msecs_to_jiffies(IPMB_SMI_REGISTER_DELAY_MS));
}

void ipmb_smi_cancel(struct ipmb_general_s *p_ipmb)
{
	cancel_delayed_work_sync(&p_ipmb->smi_work);
}

void ipmb_smi_unregister_all(struct ipmb_general_s *p_ipmb)
{
	struct ipmb_channel_s *p_ch = NULL;
	struct ipmi_smi_msg *p_drop = NULL;
	unsigned long flags;
	u32 i;

	for (i = 0; i < p_ipmb->channels; i++) {
		p_ch = &p_ipmb->ch[i];
		if (p_ch->p_smi != NULL) {
			ipmi_unregister_smi(p_ch->p_smi);
			p_ch->p_smi = NULL;
		}
		if (p_ch->p_thread != NULL) {
			p_ch->stopping = true;
			up(&p_ch->wake_thread);
			kthread_stop(p_ch->p_thread);
			p_ch->p_thread = NULL;
		}

				/* drop unsent messages to avoid a leak */
		for (;;) {
			spin_lock_irqsave(&p_ch->smi_lock, flags);
			if (kfifo_out(&p_ch->smi_fifo, &p_drop, sizeof(p_drop)) != sizeof(p_drop))
				p_drop = NULL;
			spin_unlock_irqrestore(&p_ch->smi_lock, flags);
			if (p_drop == NULL)
				break;
			if (p_drop->done != NULL)
				p_drop->done(p_drop);
		}
	}
	p_ipmb->smi_count = 0;
}

#else /* !CONFIG_IPMI_HANDLER */

void ipmb_smi_register_all(struct ipmb_general_s *p_ipmb)
{
	dev_info(p_ipmb->p_dev, "CONFIG_IPMI_HANDLER off, only /dev/%s-<bus> available\n",
			 IPMB_GENERAL_DEV_NAME);
}

void ipmb_smi_unregister_all(struct ipmb_general_s *p_ipmb)
{
	(void)p_ipmb;
}

void ipmb_smi_schedule(struct ipmb_general_s *p_ipmb)
{
	(void)p_ipmb;
}

void ipmb_smi_cancel(struct ipmb_general_s *p_ipmb)
{
	(void)p_ipmb;
}

void ipmb_smi_rx_frame(struct ipmb_channel_s *p_ch, const u8 *p_buf, u32 len)
{
	(void)p_ch;
	(void)p_buf;
	(void)len;
}

#endif /* CONFIG_IPMI_HANDLER */
