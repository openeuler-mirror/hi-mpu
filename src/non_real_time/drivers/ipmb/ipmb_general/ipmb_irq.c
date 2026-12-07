// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - interrupt handler (RX ring, wakeup, SMI, TX completion).
 * RX frames are checksum-verified; bad frames are dropped and counted in rx_bad.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>
#include <linux/wait.h>
#include <linux/completion.h>

#include "log_api.h"
#include "ipmb_general.h"

/*
 * Validate both checksums of an IPMB frame.
 * Frame: [dst][netfn|lun][csum1][src][seq|lun][cmd][data...][csum2]
 *	 csum1 = -(dst + netfn), csum2 = -(src + seq + cmd + data...)
 */
static bool ipmb_frame_csum_ok(const u8 *p_buf, u32 len)
{
	u32 sum1 = 0;
	u32 sum2 = 0;
	u32 i;

	if (len < 7)
		return false;

	sum1 = (u32)p_buf[0] + (u32)p_buf[1] + (u32)p_buf[2];
	for (i = 3; i < len; i++)
		sum2 += (u32)p_buf[i];

	return ((sum1 & 0xFF) == 0) && ((sum2 & 0xFF) == 0);
}

irqreturn_t ipmb_irq_handler(int irq, void *p_data)
{
	struct ipmb_channel_s *p_ch = p_data;
	struct ipmb_general_s *p_ipmb = NULL;
	u8 buf[IPMB_GENERAL_FIFO_LEN];
	u32 len;
	u32 sr;
	u32 i;

	if (p_ch == NULL || p_ch->base == NULL)
		return IRQ_NONE;

	sr = ipmb_reg_read(p_ch, IPMB_REG_SR);
	if (sr == 0)
		return IRQ_NONE;

	p_ipmb = p_ch->p_owner;

	/*
	 * RX: read FRM_LEN first, then drain exactly that many bytes (leftovers block the next frame)
	 */
	if ((sr & IPMB_SR_RCV_FLG) != 0) {
		len = ipmb_reg_read(p_ch, IPMB_REG_FRM_LEN) & 0xFF;
		if (len > IPMB_GENERAL_FIFO_LEN)
			len = IPMB_GENERAL_FIFO_LEN;
		for (i = 0; i < len; i++)
			buf[i] = readb(p_ch->base + IPMB_REG_RXR);
		/*
		 * same policy for both paths (/dev/ipmb and SMI): drop and count bad frames
		 */
		if (!ipmb_frame_csum_ok(buf, len)) {
			p_ch->rx_bad++;
		} else {
			p_ch->rx_ok++;
			ipmb_ch_ring_push(p_ch, buf, len);
			wake_up_interruptible(&p_ch->rx_wait);
						/* buf[0] is the destination address; the SMI layer parses from netfn on */
			ipmb_smi_rx_frame(p_ch, buf + 1, len - 1);
		}
	}

		/* TX completion/timeout/exception: hand the SR snapshot to the sender */
	if ((sr & (IPMB_SR_TRANS_FLG | IPMB_SR_TIME_OUT | IPMB_SR_STO_EXCEPT)) != 0) {
		p_ch->tx_status = sr;
		complete(&p_ch->tx_done);
	}

	ipmb_reg_write(p_ch, IPMB_REG_CR, IPMB_CR_CLR_INT);

	return IRQ_HANDLED;
}

/*
 * Request the channel IRQ. Without an IRQ resource the driver degrades to
 * polling and TX timeout detection.
 */
s32 ipmb_irq_setup(struct platform_device *p_pdev, struct ipmb_channel_s *p_ch)
{
	s32 irq;
	s32 ret;

	irq = platform_get_irq(p_pdev, p_ch->bus);
	if (irq <= 0) {
		LOG(LOG_WARN, "bus%u: no irq resource, tx will rely on polling", p_ch->bus);
		return 0;
	}

	ret = devm_request_irq(&p_pdev->dev, (u32)irq, ipmb_irq_handler, 0,
						   dev_name(&p_pdev->dev), p_ch);
	if (ret != 0) {
		LOG(LOG_ERROR, "bus%u: request irq %d failed %d", p_ch->bus, irq, ret);
		return ret;
	}

	p_ch->irq = irq;
	return 0;
}
