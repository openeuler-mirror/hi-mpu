// SPDX-License-Identifier: GPL-2.0-or-later

/*
 * Hi3095 IPMB driver - internal shared header.
 *
 * Layers:
 *   ipmb_core.c    platform driver: probe/remove, resources, lifetime
 *   ipmb_dt.c      device tree parsing and validation
 *   ipmb_chrdev.c  /dev/ipmb char device (read/write/poll)
 *   ipmb_smi.c     optional kernel IPMI SMI integration (CONFIG_IPMI_HANDLER)
 *   ipmb_mux.c     pin path arbitration (reuses io_config tables)
 *   ipmb_irq.c     interrupt handling
 *   ipmb_ring.c    software RX ring
 *   ipmb_hw.c      register access layer (enable/init/send)
 *
 * Rules:
 *   1. all board differences (channels, speed, slave addresses, pin path,
 *      peer address, SMI switch) come from DT; nothing board-specific in code;
 *   2. /dev/ipmb exposes open/read/write/poll only, no private ioctl (-ENOTTY);
 *   3. the driver never synthesizes IPMI responses; the IPMI stack or
 *      userspace owns that.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */


#ifndef _IPMB_GENERAL_H_
#define _IPMB_GENERAL_H_

#include <linux/types.h>
#include <linux/bits.h>
#include <linux/io.h>
#include <linux/spinlock.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/completion.h>
#include <linux/semaphore.h>
#include <linux/kthread.h>
#include <linux/interrupt.h>
#include <linux/kfifo.h>
#include <linux/miscdevice.h>
#include <linux/platform_device.h>
#include <linux/device.h>

#include "compat.h"

#define IPMB_MUX_IDLE_DEFAULT_MS 1000
#define IPMB_MUX_BUS_NONE 0xffffffff

#define IPMB_GENERAL_MAX_CHANNELS 8
#define IPMB_GENERAL_FIFO_LEN 256
#define IPMB_GENERAL_RING_DEPTH 16
#define IPMB_GENERAL_DEV_NAME "ipmb"

/* TX completion timeout (ms) */
#define IPMB_GENERAL_TX_TIMEOUT_MS 1000
/* max wait for bus idle (SR.trans_busy), ms */
#define IPMB_GENERAL_BUSY_WAIT_MS 10

/* ---- register offsets (TRM ch.45 / UG ch.16) ---- */
#define IPMB_REG_CTR 0x00
#define IPMB_REG_TXR 0x04
#define IPMB_REG_RXR 0x04
#define IPMB_REG_CR 0x08
#define IPMB_REG_SR 0x0C
#define IPMB_REG_FRM_LEN 0x10
#define IPMB_REG_RCV_NUM 0x14
#define IPMB_REG_TRANS_LEN 0x18
#define IPMB_REG_PRER 0x20
#define IPMB_REG_SLVADDR_A 0x24
#define IPMB_REG_SLVADDR_B 0x28
/* diagnostic registers (read-only, exposed via debugfs) */
#define IPMB_REG_DISCARD_CNT 0x34
#define IPMB_REG_RCV_CNT 0x38

/* CTR */
#define IPMB_CTR_CORE_EN BIT(0)
#define IPMB_CTR_IEN BIT(1)
#define IPMB_CTR_TRAN_IEN BIT(2)

/* CR */
#define IPMB_CR_TRANS BIT(0)
#define IPMB_CR_CLR_INT BIT(1)
#define IPMB_CR_CLR_TXFIFO BIT(3)

/* SR */
#define IPMB_SR_TRANS_FLG BIT(0)
#define IPMB_SR_RCV_FLG BIT(1)
#define IPMB_SR_TRANS_BUSY BIT(2)
#define IPMB_SR_STO_EXCEPT BIT(3)
#define IPMB_SR_SCL_LO BIT(4)
#define IPMB_SR_SDA_LO BIT(5)
#define IPMB_SR_SCL_HI BIT(6)
#define IPMB_SR_SDA_HI BIT(7)
#define IPMB_SR_TIME_OUT BIT(8)

/* PRER: Tscl = 29 * (N + 1) * Tclk, module clock 100 MHz */
#define IPMB_PRER_100K 0x21
#define IPMB_PRER_400K 0x08

#define IPMB_SPEED_100K 100000
#define IPMB_SPEED_400K 400000

/* pin path (DT: hisilicon,pins-path) */
#define IPMB_PINS_DEFAULT 0
#define IPMB_PINS_MUX 1
#define IPMB_PINS_KEEP 2

/* slave address sits in bit[7:1]; bit0 is fixed 0 (UG 16:128) */
#define IPMB_ADDR_MASK 0xFE
#define IPMB_ADDR_MAX 0xFE

/* minimal /dev/ipmb ABI (no ioctl) */
struct ipmb_usr_msg_s {
    __u8 bus;
    __u8 len;
    __u8 data[IPMB_GENERAL_FIFO_LEN];
};

struct ipmb_general_s;
struct ipmi_smi;
struct ipmi_smi_msg;

/* pending SMI queue depth (one pointer per message) */
#define IPMB_SMI_QUEUE_DEPTH 8

/* max IPMB frame: 256-byte message + addr + two checksums + seq */
#define IPMB_SMI_FRAME_MAX (IPMB_GENERAL_FIFO_LEN + 8)

struct ipmb_frame_s {
    u8 bus;
    u8 len;
    u8 data[IPMB_GENERAL_FIFO_LEN];
};

/*
 * Per-channel state. SMI fields stay resident so the struct does not change
 * with config; they are only touched when CONFIG_IPMI_HANDLER is enabled.
 */
struct ipmb_channel_s {
    struct ipmb_general_s *p_owner;
    void __iomem *base;
    s32 irq;
    bool enabled;

        /* from DT */
    u32 bus;
    u32 pins_path;
    u32 slave_addr_a;
    u32 slave_addr_b;
    u32 peer_addr;

        /* TX path */
    struct mutex tx_lock;        /* serialize TX on this channel */
    struct completion tx_done;   /* completed by IRQ */
    u32 tx_status;               /* SR snapshot taken in IRQ */

        /* monotonic counters for debugging */
    u64 tx_ok;
    u64 tx_timeout;
    u64 tx_except;
    u64 rx_ok;
    u64 rx_drop;
    u64 rx_bad;

        /*
     * SMI registration delay: ipmi_add_smi() blocks on a BMC reply, so run it in the background
     */
#define IPMB_SMI_REGISTER_DELAY_MS  2000

/* IPMI SMI (CONFIG_IPMI_HANDLER) */
    u8 seq;                      /* request sequence 0..0x3F */
    spinlock_t smi_lock;         /* protects p_pending / fifo / seq */
    struct ipmi_smi_msg *p_pending;   /* request sent, waiting for the response */
    struct kfifo smi_fifo;            /* pending SMI messages (pointers) */
    struct task_struct *p_thread;     /* TX thread */
    struct semaphore wake_thread;
    bool stopping;
    struct ipmi_smi *p_smi;
    u64 smi_drop;

        /* per-channel device node: /dev/ipmb-<bus> */
    struct miscdevice miscdev;
    bool node_registered;
    wait_queue_head_t rx_wait;
    spinlock_t ring_lock;
    struct ipmb_frame_s ring[IPMB_GENERAL_RING_DEPTH];
    u32 ring_head;
    u32 ring_tail;
    u32 ring_cnt;
};

struct ipmb_general_s {
    struct device *p_dev;
    struct platform_device *p_pdev;
    struct ipmb_channel_s ch[IPMB_GENERAL_MAX_CHANNELS];
    u32 channels;
    u32 speed;
    u32 smi_mask;
    bool smi_enable;
    u32 auto_mux_mask;
    u32 mux_idle_ms;
    u32 i2c_bus[IPMB_GENERAL_MAX_CHANNELS];
    u32 ipmb_exit[IPMB_GENERAL_MAX_CHANNELS];
    u32 smi_count;
    struct delayed_work smi_work;     /* async SMI registration (keeps probe non-blocking) */

        /* serialize pin path switches */
    struct mutex mux_lock;

        /* debugfs stats node */
    struct dentry *p_debugfs_dir;
};

/* ---------------- ipmb_hw.c ---------------- */
u32 ipmb_reg_read(struct ipmb_channel_s *p_ch, u32 offset);
void ipmb_reg_write(struct ipmb_channel_s *p_ch, u32 offset, u32 val);
void ipmb_hw_set_enable(struct ipmb_channel_s *p_ch, bool enable);
void ipmb_hw_init(struct ipmb_channel_s *p_ch, u32 speed);
s32 ipmb_hw_send(struct ipmb_channel_s *p_ch, u32 len, const u8 *p_data);

/* ---------------- ipmb_ring.c ---------------- */
void ipmb_ch_ring_push(struct ipmb_channel_s *p_ch, const u8 *p_buf, u32 len);
s32 ipmb_ch_ring_pop(struct ipmb_channel_s *p_ch, struct ipmb_usr_msg_s *p_msg);

/* ---------------- ipmb_irq.c ---------------- */
irqreturn_t ipmb_irq_handler(int irq, void *p_data);
s32 ipmb_irq_setup(struct platform_device *p_pdev, struct ipmb_channel_s *p_ch);

/* ---------------- ipmb_mux.c ---------------- */
s32 ipmb_mux_apply(struct ipmb_general_s *p_ipmb, u32 bus, u32 path);
s32 ipmb_mux_switch_path(struct ipmb_general_s *p_ipmb, u32 bus, u32 path);
s32 ipmb_mux_init_i2c_baseline(struct ipmb_general_s *p_ipmb, u32 bus, u32 i2c_bus);
s32 ipmb_mux_switch_i2c(struct ipmb_general_s *p_ipmb, u32 bus, u32 i2c_bus);
const char *ipmb_mux_path_name(u32 path);

/* ---------------- ipmb_dt.c ---------------- */
s32 ipmb_dt_parse(struct platform_device *p_pdev, struct ipmb_general_s *p_ipmb);

/* ---------------- ipmb_chrdev.c ---------------- */
s32 ipmb_chrdev_register(struct ipmb_general_s *p_ipmb);
void ipmb_chrdev_unregister(struct ipmb_general_s *p_ipmb);

/* ---------------- ipmb_debugfs.c ---------------- */
s32 ipmb_debugfs_register(struct ipmb_general_s *p_ipmb);
void ipmb_debugfs_unregister(struct ipmb_general_s *p_ipmb);

/* ---- ipmb_smi.c (empty stubs when CONFIG_IPMI_HANDLER is off) ---- */
void ipmb_smi_register_all(struct ipmb_general_s *p_ipmb);
void ipmb_smi_unregister_all(struct ipmb_general_s *p_ipmb);
void ipmb_smi_schedule(struct ipmb_general_s *p_ipmb);
void ipmb_smi_cancel(struct ipmb_general_s *p_ipmb);
void ipmb_smi_rx_frame(struct ipmb_channel_s *p_ch, const u8 *p_buf, u32 len);

#endif /* _IPMB_GENERAL_H_ */
