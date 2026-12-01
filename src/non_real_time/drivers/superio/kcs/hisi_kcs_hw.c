// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: KCS driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "hisi_kcs_hw.h"

void kcs_init(kcs_dev_s *kcs_dev, u32 id)
{
    u_kcs_status kcs_status;
    unsigned long flag = 0;

    spin_lock_irqsave(&kcs_dev->kcs_priv[id].reg_lock, flag);
    kcs_dev->kcs_priv[id].buf.xfer_len = 0;
    kcs_dev->kcs_priv[id].buf.xfer_cnt = 0;
    kcs_dev->kcs_priv[id].buf.xfer_state = KCS_RX_STATE_IDLE;

    kcs_status.val = readl(kcs_dev->kcs_priv[id].base + KCS_CSR_STATUS_OFFSET_ADDR);
    kcs_status.bits.s1_s0 = KCS_IF_STATE_IDLE;
    writel(kcs_status.val, kcs_dev->kcs_priv[id].base + KCS_CSR_STATUS_OFFSET_ADDR);
    spin_unlock_irqrestore(&kcs_dev->kcs_priv[id].reg_lock, flag);
}

static void kcs_close(kcs_dev_s *kcs_dev, u32 id)
{
    return;
}

static void kcs_set_atn(kcs_dev_s *kcs_dev, u32 id, u32 flag)
{
    unsigned long flag_reg = 0;
    u_kcs_status kcs_status;

    spin_lock_irqsave(&kcs_dev->kcs_priv[id].reg_lock, flag_reg);
    kcs_status.val = readl(kcs_dev->kcs_priv[id].base + KCS_CSR_STATUS_OFFSET_ADDR);
    kcs_status.bits.kcs_sms_ant = flag ? 1 : 0;
    writel(kcs_status.val, kcs_dev->kcs_priv[id].base + KCS_CSR_STATUS_OFFSET_ADDR);
    spin_unlock_irqrestore(&kcs_dev->kcs_priv[id].reg_lock, flag_reg);
}

static s32 kcs_send_data(kcs_dev_s *kcs_dev, u32 id, const u8 *buf, u32 len, u32 timeout)
{
    u8 tmp_buf[KCS_BUF_SIZE] = { 0 };
    u_kcs_status kcs_status;
    unsigned long flag = 0;
    s32 ret;

    if (down_interruptible(&kcs_dev->kcs_priv[id].write_access_sem)) {
        return -EINTR;
    }

    if (copy_from_user(tmp_buf, (void *)buf, len)) {
        LOG(LOG_ERROR, "copy_from_user failed!");
        up(&kcs_dev->kcs_priv[id].write_access_sem);
        return -EFAULT;
    }

    spin_lock_irqsave(&kcs_dev->kcs_priv[id].reg_lock, flag);
    if (kcs_dev->kcs_priv[id].buf.xfer_state != KCS_RX_STATE_WRESP) {
        LOG(LOG_ERROR, "kcs(%u) xfer_state(%u) isn't KCS_RX_STATE_WRESP", id, kcs_dev->kcs_priv[id].buf.xfer_state);
        spin_unlock_irqrestore(&kcs_dev->kcs_priv[id].reg_lock, flag);
        up(&kcs_dev->kcs_priv[id].write_access_sem);
        return -EBADFD;
    }

    (void)memcpy_s(kcs_dev->kcs_priv[id].buf.xfer_buf, KCS_BUF_SIZE, tmp_buf, len);
    kcs_status.val = readl(kcs_dev->kcs_priv[id].base + KCS_CSR_STATUS_OFFSET_ADDR) & 0xff;
    kcs_status.bits.s1_s0 = KCS_IF_STATE_READ;
    writel(kcs_status.val, kcs_dev->kcs_priv[id].base + KCS_CSR_STATUS_OFFSET_ADDR);

    kcs_dev->kcs_priv[id].buf.xfer_cnt = 1;
    kcs_dev->kcs_priv[id].buf.xfer_len = (u8)len;
    kcs_dev->kcs_priv[id].buf.xfer_state = KCS_RX_STATE_RESP;
    writel(kcs_dev->kcs_priv[id].buf.xfer_buf[0], kcs_dev->kcs_priv[id].base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
    spin_unlock_irqrestore(&kcs_dev->kcs_priv[id].reg_lock, flag);

    ret = wait_event_interruptible_timeout(kcs_dev->kcs_priv[id].wwait_queue,
                                           (kcs_dev->kcs_priv[id].buf.xfer_state != KCS_RX_STATE_RESP),
                                           (long)timeout);
    if (ret < 0) {
        up(&kcs_dev->kcs_priv[id].write_access_sem);
        LOG(LOG_ERROR, "kcs(%u) write wait event interruptible timeout!", id);
        return -EINTR;
    } else if (!ret && (kcs_dev->kcs_priv[id].buf.xfer_state == KCS_RX_STATE_RESP)) {
        up(&kcs_dev->kcs_priv[id].write_access_sem);
        LOG(LOG_ERROR, "kcs(%u) write wait event interruptible timeout!", id);
        return -ETIMEDOUT;
    }

    up(&kcs_dev->kcs_priv[id].write_access_sem);

    return (s32)len;
}

void kcs_command(kcs_priv_s *priv_kcs)
{
    u_kcs_status kcs_status;
    u_kcs_commmand kcs_commmand;

    kcs_status.val = 0;
    kcs_commmand.val = 0;

    /* ipmi KCS spec: set i/f state to write before read control code from input buffer */
    kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
    kcs_status.bits.s1_s0 = KCS_IF_STATE_WRITE;
    writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);

    kcs_commmand.val = readl(priv_kcs->base + KCS_CSR_COMMMAND_OFFSET_ADDR);
    switch (kcs_commmand.bits.command) {
        case KCS_IF_CONTROL_GET_STATUS_ABORT:
            priv_kcs->buf.xfer_state = KCS_RX_STATE_IDLE;

            kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            kcs_status.bits.s1_s0 = KCS_IF_STATE_WRITE;
            writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);

            writel(0x00, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
            break;

        case KCS_IF_CONTROL_WRITE_START:
            priv_kcs->buf.xfer_len = 0;
            priv_kcs->buf.xfer_state = KCS_RX_STATE_START;
            writel(KCS_IF_CONTROL_WRITE_START, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
            break;

        case KCS_IF_CONTROL_WRITE_END:
            priv_kcs->buf.xfer_state = KCS_RX_STATE_END;
            writel(KCS_IF_CONTROL_WRITE_END, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
            break;

        case KCS_IF_CONTROL_READ:
            kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            kcs_status.bits.s1_s0 = KCS_IF_STATE_READ;
            writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            break;

        default:
            break;
    }

    return;
}

static void kcs_data_read(kcs_priv_s *priv_kcs, u_kcs_data_in *kcs_data_in)
{
    u_kcs_status kcs_status;

    /* 变量初始化 */
    kcs_status.val = 0;

    /* send data to host */
    /* BMC should enter idel state before read KCS_IF_CONTROL_CMD */
    if ((priv_kcs->buf.xfer_state == KCS_RX_STATE_RESP) &&
        (priv_kcs->buf.xfer_cnt == priv_kcs->buf.xfer_len)) {
        kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
        kcs_status.bits.s1_s0 = KCS_IF_STATE_IDLE;
        writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
    }

    if (priv_kcs->buf.xfer_state != KCS_RX_STATE_RESP) {
        kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
        kcs_status.bits.s1_s0 = KCS_IF_STATE_IDLE;
        writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
    }

    kcs_data_in->val = readl(priv_kcs->base + KCS_CSR_DATA_IN_OFFSET_ADDR);
    if (kcs_data_in->bits.data_in == KCS_IF_CONTROL_READ) {
        if (priv_kcs->buf.xfer_state == KCS_RX_STATE_RESP) {
            if (priv_kcs->buf.xfer_cnt < priv_kcs->buf.xfer_len) {
                /* sending data to host one byte by one */
                writel(priv_kcs->buf.xfer_buf[priv_kcs->buf.xfer_cnt],
                       priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
                priv_kcs->buf.xfer_cnt++;
            } else {
                /* finish sending data and set if_state idle */
                writel(0x00, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
                priv_kcs->buf.xfer_state = KCS_TX_STATE_IDLE;
                wake_up_interruptible(&priv_kcs->wwait_queue);
            }
        } else {
            /* error */
            kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            kcs_status.bits.s1_s0 = KCS_IF_STATE_IDLE;
            writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);

            writel(0x00, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
        }
    } else {
        /* printf some info to inform user */
        writel(KCS_IF_STATUS_NOERROR, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
        LOG(LOG_ERROR, "can not receive KCS_IF_CONTROL_READ from host");
    }
}

static void kcs_data_write(kcs_priv_s *priv_kcs, u_kcs_data_in *kcs_data_in)
{
    u_kcs_status kcs_status;
    kcs_dev_s *kcs_dev = container_of(priv_kcs, kcs_dev_s, kcs_priv[priv_kcs->kcs_id]);

    /* 变量初始化 */
    kcs_status.val = 0;

    if (priv_kcs->buf.xfer_state == KCS_RX_STATE_START) {
        /* read rx data */
        kcs_data_in->val = readl(priv_kcs->base + KCS_CSR_DATA_IN_OFFSET_ADDR);

        if (priv_kcs->buf.xfer_len >= KCS_BUF_SIZE) {
            kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            kcs_status.bits.s1_s0 = KCS_IF_STATE_ERROR;
            writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
        } else {
            priv_kcs->buf.xfer_buf[priv_kcs->buf.xfer_len] = kcs_data_in->bits.data_in;
            priv_kcs->buf.xfer_len++;
            writel(kcs_data_in->bits.data_in, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
        }
    } else if (priv_kcs->buf.xfer_state == KCS_RX_STATE_END) {
        /* ipmi KCS spec:
          set i/f state to read before read last data from input buffer */
        kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
        kcs_status.bits.s1_s0 = KCS_IF_STATE_READ;
        writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);

        kcs_data_in->val = readl(priv_kcs->base + KCS_CSR_DATA_IN_OFFSET_ADDR);
        if (priv_kcs->buf.xfer_len >= KCS_BUF_SIZE) {
            kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            kcs_status.bits.s1_s0 = KCS_IF_STATE_ERROR;
            writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
        } else {
            priv_kcs->buf.xfer_buf[priv_kcs->buf.xfer_len] = kcs_data_in->bits.data_in;
            priv_kcs->buf.xfer_len++;
            priv_kcs->buf.xfer_state = KCS_RX_STATE_READY;

            wake_up_interruptible(&priv_kcs->rwait_queue);
            wake_up_interruptible(&kcs_dev->check_queue);
        }
    } else {
        /* abnormal state */
        kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
        kcs_status.bits.s1_s0 = KCS_IF_STATE_READ;
        writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);

        kcs_data_in->val = readl(priv_kcs->base + KCS_CSR_DATA_IN_OFFSET_ADDR);
        if (kcs_data_in->bits.data_in == 0x00) {
            kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            kcs_status.bits.s1_s0 = KCS_IF_STATE_READ;
            writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);

            writel(0x00, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
        } else if (kcs_data_in->bits.data_in == KCS_IF_CONTROL_READ) {
            kcs_status.val = readl(priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);
            kcs_status.bits.s1_s0 = KCS_IF_STATE_IDLE;
            writel(kcs_status.val, priv_kcs->base + KCS_CSR_STATUS_OFFSET_ADDR);

            writel(0x00, priv_kcs->base + KCS_CSR_DATA_OUT_OFFSET_ADDR);
        }
    }
}

void kcs_data(kcs_priv_s *priv_kcs, const u_kcs_status *kcs_status)
{
    u_kcs_data_in kcs_data_in;

    /* 变量初始化 */
    kcs_data_in.val = 0;

    switch (kcs_status->bits.s1_s0) {
        /* send data to host */
        case KCS_IF_STATE_READ:
            kcs_data_read(priv_kcs, &kcs_data_in);
            break;

        /* receive data from host,copy data to buffer */
        case KCS_IF_STATE_WRITE:
            kcs_data_write(priv_kcs, &kcs_data_in);
            break;

        case KCS_IF_STATE_IDLE:
        case KCS_IF_STATE_ERROR:
        default:
            /* read rx data */
            kcs_data_in.val = readl(priv_kcs->base + KCS_CSR_DATA_IN_OFFSET_ADDR) & 0xff;
            break;
    }

    return;
}

s32 kcs_ioctl_init(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg)
{
    u32 id;
    u32 value;

    if (copy_from_user(&value, (void __user *)(uintptr_t)arg, sizeof(value))) {
        LOG(LOG_ERROR, "copy_from_user failed!");
        return -EFAULT;
    }

    id = (value & KCS_MASK_ID_IN_INIT);
    kcs_init(kcs_dev, id);

    return 0;
}

s32 kcs_ioctl_close(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg)
{
    u32 id;
    u32 value;

    if (copy_from_user(&value, (void __user *)(uintptr_t)arg, sizeof(value))) {
        LOG(LOG_ERROR, "Copy user_file failed");
        return -EFAULT;
    }

    id = (value & KCS_MASK_ID_IN_CLOSE);
    kcs_close(kcs_dev, id);

    return 0;
}

static s32 kcs_recv_data(kcs_dev_s *kcs_dev, u32 id, u8 __user *buf, size_t count, u32 timeout)
{
    u8 tmp_buf[KCS_BUF_SIZE] = { 0 };
    unsigned long flag = 0;
    u32 length = 0;
    s32 ret = 0;

    /* assert kcs read sem4 */
    if (down_interruptible(&kcs_dev->kcs_priv[id].read_access_sem)) {
        return -EINTR;
    }

    /* check data ready, other sleep */
    ret = wait_event_interruptible_timeout(kcs_dev->kcs_priv[id].rwait_queue,
                                           (kcs_dev->kcs_priv[id].buf.xfer_state == KCS_RX_STATE_READY), (long)timeout);
    if (ret < 0) {
        ret = -EINTR;
        goto wait_exit;
    } else if (!ret && (kcs_dev->kcs_priv[id].buf.xfer_state != KCS_RX_STATE_READY)) {
        ret = -ETIMEDOUT;
        goto wait_exit;
    }

    spin_lock_irqsave(&kcs_dev->kcs_priv[id].reg_lock, flag);
    if (kcs_dev->kcs_priv[id].buf.xfer_len > count) {
        LOG(LOG_ERROR, "xfer_len is larger than count");
        ret = -EINVAL;
        goto recv_exit;
    }

    if (memcpy_s(tmp_buf, KCS_BUF_SIZE, kcs_dev->kcs_priv[id].buf.xfer_buf, kcs_dev->kcs_priv[id].buf.xfer_len)) {
        ret = -EINVAL;
        goto recv_exit;
    }

    length = kcs_dev->kcs_priv[id].buf.xfer_len;
    kcs_dev->kcs_priv[id].buf.xfer_state = KCS_RX_STATE_WRESP;

recv_exit:
    spin_unlock_irqrestore(&kcs_dev->kcs_priv[id].reg_lock, flag);
wait_exit:
    up(&kcs_dev->kcs_priv[id].read_access_sem);
    if (ret < 0) {
        return ret;
    }

    if (copy_to_user(buf, tmp_buf, length)) {
        LOG(LOG_ERROR, "Copy user_file failed");
        return -EFAULT;
    }

    return (s32)length;
}

static int process_transfer(kcs_dev_s *kcs_dev, u32 cmd, kcs_buffer_info_s *kbi)
{
    s32 ret;

    if (!kbi->buffer) {
        LOG(LOG_ERROR, "buf is NULL");
        return -EINVAL;
    }

    if (kbi->timeout > KCS_MAX_TRANS_TIMEOUT) {
        LOG(LOG_ERROR, "kcs(%u) timeout(%u) is invalid", kbi->id, kbi->timeout);
        return -EINVAL;
    }

    if (kbi->id >= MAX_KCS_NUM) {
        LOG(LOG_ERROR, "kcs(%u) id is invalid", kbi->id);
        return -EINVAL;
    }

    if (!kbi->len || kbi->len > KCS_BUF_SIZE) {
        LOG(LOG_ERROR, "read len error(%u)", kbi->len);
        return -EINVAL;
    }

    switch (cmd) {
        case KCS_CMD_READ:
            ret = kcs_recv_data(kcs_dev, kbi->id, kbi->buffer, kbi->len, kbi->timeout);
            break;
        case KCS_CMD_WRITE:
            ret = kcs_send_data(kcs_dev, kbi->id, kbi->buffer, kbi->len, kbi->timeout);
            break;
        default:
            ret = -EINVAL;
            break;
    }

    if (ret < 0) {
        LOG(LOG_ERROR, "transfer data failed(%d)", ret);
    }

    return ret;
}

s32 kcs_ioctl_transfer(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg)
{
    kcs_buffer_info_s kbi;
    s32 ret;

    if (copy_from_user(&kbi, (void __user *)(uintptr_t)arg, sizeof(kcs_buffer_info_s))) {
        LOG(LOG_ERROR, "Copy user_file failed");
        return -EFAULT;
    }

    ret = process_transfer(kcs_dev, cmd, &kbi);
    if (ret < 0) {
        return ret;
    }

    kbi.len = (u32)ret;
    if (copy_to_user((void __user *)(uintptr_t)arg, &kbi, sizeof(kcs_buffer_info_s))) {
        LOG(LOG_ERROR, "Copy user_file failed");
        return -EFAULT;
    }

    return 0;
}

s32 kcs_ioctl_setatn(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg)
{
    u32 id;
    u32 value;
    u32 atn;

    if (copy_from_user(&value, (void __user *)(uintptr_t)arg, sizeof(value))) {
        LOG(LOG_ERROR, "Copy user_file failed");
        return -EFAULT;
    }

    id = ((value & KCS_MASK_ID_IN_SETATN) >> KCS_SHIFT_ID_IN_SETATN);
    atn = (value & KCS_MASK_ATN_IN_SETATN);
    kcs_set_atn(kcs_dev, id, atn);

    return 0;
}

static s32 kcs_condition_checkrecv(kcs_dev_s *kcs_dev, const kcs_check_info_s *pkci)
{
    s32 id;
    s32 flag = 0;

    for (id = 0; id < MAX_KCS_NUM; id++) {
        if (pkci->mask_read[id] == 1) {
            if (kcs_dev->kcs_priv[id].buf.xfer_state == KCS_RX_STATE_READY) {
                flag = 1;
                break;
            }
        }
    }

    return flag;
}

static void kcs_update_checkrecv(kcs_dev_s *kcs_dev, kcs_check_info_s *pkci)
{
    s32 id;

    for (id = 0; id < MAX_KCS_NUM; id++) {
        if (pkci->mask_read[id] == 0) {
            pkci->data_ready[id] = 0;
        } else if (kcs_dev->kcs_priv[id].buf.xfer_state == KCS_RX_STATE_READY) {
            pkci->data_ready[id] = 1;
        } else {
            pkci->data_ready[id] = 0;
        }
    }
}

static s32 kcs_recv_check(kcs_dev_s *kcs_dev, kcs_check_info_s *pkci)
{
    s32 ret;

    ret = wait_event_interruptible_timeout(kcs_dev->check_queue, kcs_condition_checkrecv(kcs_dev, pkci),
                                           (long)pkci->timeout);
    if (ret < 0) {
        LOG(LOG_ERROR, "wait event interruptible timeout.");
        return -EINTR;
    } else if (!ret && !kcs_condition_checkrecv(kcs_dev, pkci)) {
        LOG(LOG_ERROR, "wait event interruptible timeout.");
        return -ETIMEDOUT;
    }

    kcs_update_checkrecv(kcs_dev, pkci);

    return 0;
}

s32 kcs_ioctl_check(kcs_dev_s *kcs_dev, u32 cmd, unsigned long arg)
{
    kcs_check_info_s kci;
    s32 ret;

    if (copy_from_user(&kci, (void __user *)(uintptr_t)arg, sizeof(kcs_check_info_s))) {
        LOG(LOG_ERROR, "Copy user_file failed");
        return -EFAULT;
    }

    ret = kcs_recv_check(kcs_dev, &kci);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &kci, sizeof(kcs_check_info_s))) {
        LOG(LOG_ERROR, "Copy user_file failed");
        return -EFAULT;
    }

    return 0;
}