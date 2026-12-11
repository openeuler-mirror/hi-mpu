// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - debugfs stats (/sys/kernel/debug/ipmb/stats).
 * Per-channel SW counters plus RCV_CNT(0x38): primary link-health evidence.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/seq_file.h>
#include <linux/debugfs.h>

#include "ipmb_general.h"

#if IS_ENABLED(CONFIG_DEBUG_FS)

static int ipmb_stats_show(struct seq_file *p_seq, void *p_unused)
{
	struct ipmb_general_s *p_ipmb = p_seq->private;
	struct ipmb_channel_s *p_ch = NULL;
	u32 i;

	if (p_ipmb == NULL)
		return -ENODEV;

	seq_printf(p_seq, "channels: %u	 speed: %u Hz  smi_enable: %d  smi_count: %u\n",
			   p_ipmb->channels, p_ipmb->speed, p_ipmb->smi_enable, p_ipmb->smi_count);
	seq_puts(p_seq, "bus  pins  self  peer  en | tx_ok tx_to tx_ex | rx_ok rx_drop rx_bad ");
	seq_puts(p_seq, "smi_drop | CTR  SR  RCV_CNT  DISCARD\n");

	for (i = 0; i < p_ipmb->channels; i++) {
		p_ch = &p_ipmb->ch[i];

		if (p_ch->base == NULL) {
			seq_printf(p_seq, "%2u	 (no mmio)\n", i);
			continue;
		}

		seq_printf(p_seq, "%2u	  %-5s	0x%02x	0x%02x	%d	| %5llu %5llu %5llu | %5llu %7llu %6llu %8llu | 0x%08x 0x%08x %7u %8u\n",
				   i, ipmb_mux_path_name(p_ch->pins_path),
				   p_ch->slave_addr_a, p_ch->peer_addr, p_ch->enabled ? 1 : 0,
				   p_ch->tx_ok, p_ch->tx_timeout, p_ch->tx_except,
				   p_ch->rx_ok, p_ch->rx_drop, p_ch->rx_bad, p_ch->smi_drop,
				   ipmb_reg_read(p_ch, IPMB_REG_CTR),
				   ipmb_reg_read(p_ch, IPMB_REG_SR),
				   ipmb_reg_read(p_ch, IPMB_REG_RCV_CNT) & 0x3FF,
				   ipmb_reg_read(p_ch, IPMB_REG_DISCARD_CNT) & 0x3FF);
	}

	return 0;
}

static int ipmb_stats_open(struct inode *p_inode, struct file *p_file)
{
	return single_open(p_file, ipmb_stats_show, p_inode->i_private);
}

static const struct file_operations g_ipmb_stats_fops = {
	.owner = THIS_MODULE,
	.open = ipmb_stats_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

s32 ipmb_debugfs_register(struct ipmb_general_s *p_ipmb)
{
	p_ipmb->p_debugfs_dir = debugfs_create_dir(IPMB_GENERAL_DEV_NAME, NULL);
	if (IS_ERR_OR_NULL(p_ipmb->p_debugfs_dir)) {
		p_ipmb->p_debugfs_dir = NULL;
				/* debugfs is diagnostic only; failure must not break the driver */
		dev_warn(p_ipmb->p_dev, "debugfs create dir failed, stats unavailable\n");
		return 0;
	}

	if (IS_ERR_OR_NULL(debugfs_create_file("stats", 0400, p_ipmb->p_debugfs_dir,
										   p_ipmb, &g_ipmb_stats_fops))) {
		dev_warn(p_ipmb->p_dev, "debugfs create stats failed\n");
	}

	return 0;
}

void ipmb_debugfs_unregister(struct ipmb_general_s *p_ipmb)
{
	if (p_ipmb->p_debugfs_dir != NULL) {
		debugfs_remove_recursive(p_ipmb->p_debugfs_dir);
		p_ipmb->p_debugfs_dir = NULL;
	}
}

#else /* !CONFIG_DEBUG_FS */

s32 ipmb_debugfs_register(struct ipmb_general_s *p_ipmb)
{
	return 0;
}

void ipmb_debugfs_unregister(struct ipmb_general_s *p_ipmb)
{
	(void)p_ipmb;
}

#endif /* CONFIG_DEBUG_FS */
