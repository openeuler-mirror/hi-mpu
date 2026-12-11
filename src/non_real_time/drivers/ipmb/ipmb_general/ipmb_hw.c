// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - hardware access layer (registers, enable, one-shot TX).
 * No DT parsing, no IRQ setup, no device node here.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/delay.h>
#include <linux/jiffies.h>
#include <linux/completion.h>

#include "log_api.h"
#include "ipmb_general.h"

u32 ipmb_reg_read(struct ipmb_channel_s *p_ch, u32 offset)
{
	return readl(p_ch->base + offset);
}

void ipmb_reg_write(struct ipmb_channel_s *p_ch, u32 offset, u32 val)
{
	writel(val, p_ch->base + offset);
}

/*
 * Enable/disable the controller.
 * TRM order: clear tran_ien/ien before clearing core_en, otherwise a stale
 * interrupt can storm.
 */
void ipmb_hw_set_enable(struct ipmb_channel_s *p_ch, bool enable)
{
	if (p_ch == NULL || p_ch->base == NULL)
		return;

	if (enable) {
		ipmb_reg_write(p_ch, IPMB_REG_CR, IPMB_CR_CLR_INT);
		ipmb_reg_write(p_ch, IPMB_REG_CTR,
					   IPMB_CTR_CORE_EN | IPMB_CTR_IEN | IPMB_CTR_TRAN_IEN);
		return;
	}

	ipmb_reg_write(p_ch, IPMB_REG_CTR, IPMB_CTR_CORE_EN);
	ipmb_reg_write(p_ch, IPMB_REG_CTR, 0);
}

/*
 * Controller init: clear FIFO -> set prescaler -> slave addresses -> enable core/IRQs.
 * Call only after the pin path switch (otherwise spurious RX frames).
 */
void ipmb_hw_init(struct ipmb_channel_s *p_ch, u32 speed)
{
	u32 prer = (speed >= IPMB_SPEED_400K) ? IPMB_PRER_400K : IPMB_PRER_100K;

	ipmb_reg_write(p_ch, IPMB_REG_CTR, 0);
	ipmb_reg_write(p_ch, IPMB_REG_CR, IPMB_CR_CLR_TXFIFO | IPMB_CR_CLR_INT);
	ipmb_reg_write(p_ch, IPMB_REG_PRER, prer);
	ipmb_reg_write(p_ch, IPMB_REG_SLVADDR_A, p_ch->slave_addr_a & IPMB_ADDR_MASK);
	ipmb_reg_write(p_ch, IPMB_REG_SLVADDR_B, p_ch->slave_addr_b & IPMB_ADDR_MASK);
	ipmb_hw_set_enable(p_ch, true);
}

static s32 ipmb_hw_wait_idle(struct ipmb_channel_s *p_ch)
{
	u32 waited;

	for (waited = 0; waited <= IPMB_GENERAL_BUSY_WAIT_MS; waited++) {
		if ((ipmb_reg_read(p_ch, IPMB_REG_SR) & IPMB_SR_TRANS_BUSY) == 0)
			return 0;
		usleep_range(1000, 2000);
	}

	return -EBUSY;
}

/* push one frame into the TX FIFO (byte 0 is the destination address) */
static void ipmb_hw_fill_fifo(struct ipmb_channel_s *p_ch, u32 len, const u8 *p_data)
{
	u32 i;

	for (i = 0; i < len; i++)
		writeb(p_data[i], p_ch->base + IPMB_REG_TXR);
}

/*
 * Decode the TX result from SR.
 * Check timeout/exception before completion: TRANS_FLG can be set together
 * with STO_EXCEPT, and the reverse order would report a NACK as success.
 */
static s32 ipmb_hw_check_result(struct ipmb_channel_s *p_ch)
{
	if ((p_ch->tx_status & IPMB_SR_TIME_OUT) != 0) {
		p_ch->tx_timeout++;
		return -ETIMEDOUT;
	}

	if ((p_ch->tx_status & IPMB_SR_STO_EXCEPT) != 0) {
		p_ch->tx_except++;
		return -EIO;
	}

	if ((p_ch->tx_status & IPMB_SR_TRANS_FLG) != 0) {
		p_ch->tx_ok++;
		return 0;
	}

	p_ch->tx_except++;
	return -EIO;
}

/*
 * Send one frame; blocks until completion IRQ or timeout.
 * Caller guarantees p_data[0] is the destination address and len is 1..256.
 */
s32 ipmb_hw_send(struct ipmb_channel_s *p_ch, u32 len, const u8 *p_data)
{
	s32 ret;

	if (p_ch == NULL || p_ch->base == NULL || p_data == NULL ||
		len == 0 || len > IPMB_GENERAL_FIFO_LEN) {
		return -EINVAL;
	}

	mutex_lock(&p_ch->tx_lock);

	ret = ipmb_hw_wait_idle(p_ch);
	if (ret != 0) {
		mutex_unlock(&p_ch->tx_lock);
		return ret;
	}

	reinit_completion(&p_ch->tx_done);
	p_ch->tx_status = 0;
	ipmb_reg_write(p_ch, IPMB_REG_CR, IPMB_CR_CLR_TXFIFO | IPMB_CR_CLR_INT);

	ipmb_hw_fill_fifo(p_ch, len, p_data);
	ipmb_reg_write(p_ch, IPMB_REG_CR, IPMB_CR_TRANS);

	if (wait_for_completion_timeout(&p_ch->tx_done,
									msecs_to_jiffies(IPMB_GENERAL_TX_TIMEOUT_MS)) == 0) {
		ipmb_reg_write(p_ch, IPMB_REG_CR, IPMB_CR_CLR_INT);
		p_ch->tx_timeout++;
		mutex_unlock(&p_ch->tx_lock);
		return -ETIMEDOUT;
	}

	ret = ipmb_hw_check_result(p_ch);
	ipmb_reg_write(p_ch, IPMB_REG_CR, IPMB_CR_CLR_INT);
	mutex_unlock(&p_ch->tx_lock);

	return ret;
}
