// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - /dev/ipmb character device.
 * write() sends one frame, read() returns one frame; no private ioctls.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/poll.h>
#include <linux/uaccess.h>
#include <linux/miscdevice.h>
#include <linux/sched.h>
#include <linux/wait.h>

#include "log_api.h"
#include "ipmb_general.h"
#include "ipmb_mux_core.h"

/* ---------------- per-channel node: /dev/ipmb-<bus> ---------------- */

static int ipmb_ch_open(struct inode *p_inode, struct file *p_file)
{
	struct miscdevice *p_misc = p_file->private_data;
	struct ipmb_channel_s *p_ch = container_of(p_misc, struct ipmb_channel_s, miscdev);
	struct ipmb_general_s *p_ipmb = p_ch->p_owner;
	s32 ret;

	(void)p_inode;
	if (p_ipmb == NULL)
		return -ENODEV;

	if ((p_ipmb->auto_mux_mask & BIT(p_ch->bus)) != 0) {
		ret = ipmb_pinmux_acquire(p_ch->bus);
		if (ret != 0)
			return ret;
		ipmb_hw_init(p_ch, p_ipmb->speed);
		p_ch->enabled = true;
	}

	return 0;
}

static int ipmb_ch_release(struct inode *p_inode, struct file *p_file)
{
	struct miscdevice *p_misc = p_file->private_data;
	struct ipmb_channel_s *p_ch = container_of(p_misc, struct ipmb_channel_s, miscdev);
	struct ipmb_general_s *p_ipmb = p_ch->p_owner;

	(void)p_inode;
	if (p_ipmb != NULL && (p_ipmb->auto_mux_mask & BIT(p_ch->bus)) != 0) {
		ipmb_pinmux_release(p_ch->bus);
		p_ch->enabled = false;
	}

	return 0;
}

static ssize_t ipmb_ch_read(struct file *p_file, char __user *p_buf, size_t count, loff_t *p_pos)
{
	struct miscdevice *p_misc = p_file->private_data;
	struct ipmb_channel_s *p_ch = container_of(p_misc, struct ipmb_channel_s, miscdev);
	struct ipmb_usr_msg_s msg;
	s32 ret;

	(void)p_pos;
	if (count < sizeof(msg))
		return -EINVAL;

	for (;;) {
		ret = ipmb_ch_ring_pop(p_ch, &msg);
		if (ret > 0)
			break;
		if ((p_file->f_flags & O_NONBLOCK) != 0)
			return -EAGAIN;
		if (signal_pending(current) != 0)
			return -ERESTARTSYS;
		ret = wait_event_interruptible(p_ch->rx_wait, p_ch->ring_cnt != 0);
		if (ret != 0)
			return ret;
	}

	if (copy_to_user(p_buf, &msg, sizeof(msg)) != 0)
		return -EFAULT;

	return sizeof(msg);
}

static ssize_t ipmb_ch_write(struct file *p_file, const char __user *p_buf, size_t count, loff_t *p_pos)
{
	struct miscdevice *p_misc = p_file->private_data;
	struct ipmb_channel_s *p_ch = container_of(p_misc, struct ipmb_channel_s, miscdev);
	struct ipmb_usr_msg_s msg;
	s32 ret;

	(void)p_pos;
	if (count < sizeof(msg))
		return -EINVAL;
	if (copy_from_user(&msg, p_buf, sizeof(msg)) != 0)
		return -EFAULT;
	if (msg.len == 0 || p_ch->base == NULL)
		return -EINVAL;

	ret = ipmb_hw_send(p_ch, msg.len, msg.data);
	if (ret != 0)
		return ret;

	return sizeof(msg);
}

static __poll_t ipmb_ch_poll(struct file *p_file, struct poll_table_struct *p_wait)
{
	struct miscdevice *p_misc = p_file->private_data;
	struct ipmb_channel_s *p_ch = container_of(p_misc, struct ipmb_channel_s, miscdev);
	__poll_t mask = 0;

	poll_wait(p_file, &p_ch->rx_wait, p_wait);

	if (p_ch->ring_cnt != 0)
		mask |= EPOLLIN | EPOLLRDNORM;
	mask |= EPOLLOUT | EPOLLWRNORM;

	return mask;
}

static long ipmb_ch_ioctl(struct file *p_file, unsigned int cmd, unsigned long arg)
{
	(void)p_file;
	(void)cmd;
	(void)arg;
	return -ENOTTY;
}

static const struct file_operations g_ipmb_ch_fops = {
	.owner = THIS_MODULE,
	.open = ipmb_ch_open,
	.release = ipmb_ch_release,
	.read = ipmb_ch_read,
	.write = ipmb_ch_write,
	.poll = ipmb_ch_poll,
	.unlocked_ioctl = ipmb_ch_ioctl,
};



s32 ipmb_chrdev_register(struct ipmb_general_s *p_ipmb)
{
	s32 ret;
	u32 i;

		/* per-channel nodes: /dev/ipmb-<bus> */
	for (i = 0; i < p_ipmb->channels; i++) {
		struct ipmb_channel_s *p_ch = &p_ipmb->ch[i];
		char *p_name = NULL;

		if (p_ch->base == NULL)
			continue;
		p_name = devm_kasprintf(p_ipmb->p_dev, GFP_KERNEL, "%s-%u", IPMB_GENERAL_DEV_NAME, i);
		if (p_name == NULL)
			continue;
		p_ch->miscdev.minor = MISC_DYNAMIC_MINOR;
		p_ch->miscdev.name = p_name;
		p_ch->miscdev.fops = &g_ipmb_ch_fops;
		p_ch->miscdev.parent = p_ipmb->p_dev;
		ret = misc_register(&p_ch->miscdev);
		if (ret != 0) {
			LOG(LOG_WARN, "bus%u: misc_register(%s) failed %d", i, p_name, ret);
			continue;
		}
		p_ch->node_registered = true;
	}

	return 0;
}

void ipmb_chrdev_unregister(struct ipmb_general_s *p_ipmb)
{
	u32 i;

	for (i = 0; i < p_ipmb->channels; i++) {
		if (p_ipmb->ch[i].node_registered) {
			misc_deregister(&p_ipmb->ch[i].miscdev);
			p_ipmb->ch[i].node_registered = false;
		}
	}
}
