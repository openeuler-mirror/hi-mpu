// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "can_drv_core.h"

#include <linux/module.h>
#include <linux/clk.h>
#include <linux/of_device.h>
#include <linux/securec.h>
#include <linux/of_gpio.h>
#include <linux/mutex.h>
#include <linux/pinctrl/consumer.h>
#include <linux/sockios.h>

#include "log_api.h"
#include "can_drv_interrupt.h"
#include "can_drv_default_cfg.h"
#include "can_drv_fault_mgr.h"
#include "mttcan_usr_api.h"
#include "can_drv_reg.h"
#include "can_drv_dfx.h"
#include "can_drv_ioctl.h"

#define SID_FILTER_SIZE (sizeof(mttcan_cmd_sid_filter_u))
#define XID_FILTER_SIZE (sizeof(mttcan_cmd_xid_filter_u))

static void mttcan_private_data_reset(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    mttcan_init_perf_record(priv);

    priv->multi_frame = 0;
    priv->can.bittiming.bitrate = 0;
    priv->can.data_bittiming.bitrate = 0;
}

static s32 mttcan_cmd_reset(struct net_device *ndev)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    s32 ret = 0;

    mutex_lock(&priv->reset_lock);
    if (priv->can.state != CAN_STATE_STOPPED) {
        mutex_unlock(&priv->reset_lock);
        LOG(LOG_ERROR, "%s not stopped", ndev->name);
        return -EBUSY;
    }

    mttcan_private_data_reset(ndev);

    ret = mttcan_init(ndev, priv->cfg.mttcan_id);
    if (ret) {
        LOG(LOG_ERROR, "init %s failed, ret: %d", ndev->name, ret);
    }
    mutex_unlock(&priv->reset_lock);

    return ret;
}

static s32 mttcan_filter_check_cfg_type(u32 cfg, u32 type, u32 id1, u32 id2)
{
    if ((cfg != MTTCAN_FLT_CFG_DIS) && (cfg != MTTCAN_FLT_CFG_ACC) && (cfg != MTTCAN_FLT_CFG_REJ)) {
        LOG(LOG_ERROR, "cfg(%u) invalid", cfg);
        return -EINVAL;
    }

    if ((type != MTTCAN_FLT_TYPE_RANGE) && (type != MTTCAN_FLT_TYPE_DUAL) && (type != MTTCAN_FLT_TYPE_MASK)) {
        LOG(LOG_ERROR, "type(%u) invalid", type);
        return -EINVAL;
    }

    if ((cfg != MTTCAN_FLT_CFG_DIS) && (type == MTTCAN_FLT_TYPE_RANGE) && (id1 > id2)) {
        LOG(LOG_ERROR, "cfg(%u) type(%u), id1(%u) > id2(%u)", cfg, type, id1, id2);
        return -EINVAL;
    }

    return 0;
}

static s32 mttcan_write_sid_filter(struct mttcan_priv *priv, void *buf, u32 len, u32 idx)
{
    void __iomem *element_addr = priv->addr.mram_base + priv->elmt_param[ELMT_SIDF].off;
    mttcan_cmd_sid_filter_u *uflt = (mttcan_cmd_sid_filter_u *)buf;
    mttcan_sid_filter_u flt;
    s32 ret;

    ret = mttcan_filter_check_cfg_type(uflt->cfg, uflt->type, uflt->id1, uflt->id2);
    if (ret) {
        LOG(LOG_ERROR, "invalid cfg %u or type %u, id1: %u, id2: %u", uflt->cfg, uflt->type, uflt->id1, uflt->id2);
        return ret;
    }

    flt.val = 0;
    flt.sfid1 = uflt->id1;
    flt.sfid2 = uflt->id2;
    flt.sfec = uflt->cfg;
    flt.sft = uflt->type;
    writel(flt.val, element_addr + (idx * ELMT_SIZE_SIDF));

    return 0;
}

static s32 mttcan_write_xid_filter(struct mttcan_priv *priv, void *buf, u32 len, u32 idx)
{
    void __iomem *element_addr = priv->addr.mram_base + priv->elmt_param[ELMT_XIDF].off;
    mttcan_cmd_xid_filter_u *uflt = (mttcan_cmd_xid_filter_u *)buf;
    mttcan_xid_filter_u flt;
    s32 ret;

    ret = mttcan_filter_check_cfg_type(uflt->cfg, uflt->type, uflt->id1, uflt->id2);
    if (ret) {
        LOG(LOG_ERROR, "invalid cfg %u or type %u, id1: %u, id2: %u", uflt->cfg, uflt->type, uflt->id1, uflt->id2);
        return ret;
    }

    flt.val = 0;
    flt.efid1 = uflt->id1;
    flt.efid2 = uflt->id2;
    flt.efec = uflt->cfg;
    flt.eft = uflt->type;
    writel(flt.f0, element_addr + (idx * ELMT_SIZE_XIDF));
    writel(flt.f1, element_addr + (idx * ELMT_SIZE_XIDF + BYTES_OF_WORD));

    return 0;
}

static void mttcan_get_elmt_info(u32 *elmt_type, u32 *elmt_size, mttcan_cmd_header_s *header)
{
    if ((header->cmd == MTTCAN_CMD_GET_SIDFC) || (header->cmd == MTTCAN_CMD_SET_SIDFC)) {
        *elmt_type = ELMT_SIDF;
        *elmt_size = SID_FILTER_SIZE;
    } else {
        *elmt_type = ELMT_XIDF;
        *elmt_size = XID_FILTER_SIZE;
    }
}

static s32 mttcan_cmd_set_filters(struct net_device *ndev, mttcan_cmd_header_s *header)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u8 buf[XID_FILTER_SIZE] = {0};
    u32 elmt_type, elmt_size;
    u32 flt_idx;
    s32 ret = 0;

    mttcan_get_elmt_info(&elmt_type, &elmt_size, header);

    flt_idx = header->flt_idx;
    if (flt_idx >= priv->elmt_param[elmt_type].num) {
        LOG(LOG_ERROR, "filter index %u should in range [0, %u]", flt_idx, priv->elmt_param[elmt_type].num - 1);
        return -EINVAL;
    }

    if (copy_from_user(buf, header->buf, elmt_size)) {
        LOG(LOG_ERROR, "copy filters from user failed");
        return -EFAULT;
    }

    mutex_lock(&priv->flt_lock);
    if (elmt_type == ELMT_SIDF) {
        ret = mttcan_write_sid_filter(priv, buf, sizeof(buf), flt_idx);
    } else {
        ret = mttcan_write_xid_filter(priv, buf, sizeof(buf), flt_idx);
    }
    mutex_unlock(&priv->flt_lock);

    return ret;
}

static void mttcan_read_sid_filter(struct mttcan_priv *priv, void *buf, u32 flt_num)
{
    void __iomem *element_addr = priv->addr.mram_base + priv->elmt_param[ELMT_SIDF].off;
    mttcan_cmd_sid_filter_u *flts = (mttcan_cmd_sid_filter_u *)buf;
    mttcan_sid_filter_u flt;
    u32 i;

    for (i = 0; i < flt_num; i++) {
        flt.val = readl(element_addr + (i * ELMT_SIZE_SIDF));
        flts[i].id1 = flt.sfid1;
        flts[i].id2 = flt.sfid2;
        flts[i].cfg = flt.sfec;
        flts[i].type = flt.sft;
    }
}

static void mttcan_read_xid_filter(struct mttcan_priv *priv, void *buf, u32 flt_num)
{
    void __iomem *element_addr = priv->addr.mram_base + priv->elmt_param[ELMT_XIDF].off;
    mttcan_cmd_xid_filter_u *flts = (mttcan_cmd_xid_filter_u *)buf;
    mttcan_xid_filter_u flt;
    u32 i;

    for (i = 0; i < flt_num; i++) {
        flt.f0 = readl(element_addr + (i * ELMT_SIZE_XIDF));
        flt.f1 = readl(element_addr + (i * ELMT_SIZE_XIDF) + BYTES_OF_WORD);
        flts[i].id1 = flt.efid1;
        flts[i].id2 = flt.efid2;
        flts[i].cfg = flt.efec;
        flts[i].type = flt.eft;
    }
}

static int mttcan_cmd_get_filters(struct net_device *ndev, struct ifreq *ifr, mttcan_cmd_header_s *header)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    u32 usr_num, flt_num, flt_size;
    u32 elmt_type, elmt_size;
    void *buf = NULL;
    s32 ret = 0;

    mttcan_get_elmt_info(&elmt_type, &elmt_size, header);

    usr_num = header->flt_num;
    flt_num = priv->elmt_param[elmt_type].num;
    if (usr_num != flt_num) {
        LOG(LOG_ERROR, "get filters num(%u) should be %u", usr_num, flt_num);
        return -EINVAL;
    }

    flt_size = elmt_size * flt_num;
    buf = kzalloc(flt_size, GFP_KERNEL);
    if (!buf) {
        LOG(LOG_ERROR, "malloc filters buffer failed");
        return -ENOMEM;
    }

    mutex_lock(&priv->flt_lock);
    if (elmt_type == ELMT_SIDF) {
        mttcan_read_sid_filter(priv, buf, flt_num);
    } else {
        mttcan_read_xid_filter(priv, buf, flt_num);
    }
    mutex_unlock(&priv->flt_lock);

    if (copy_to_user(header->buf, buf, flt_size)) {
        LOG(LOG_ERROR, "copy filters data to user failed");
        ret = -EFAULT;
    }

    kfree(buf);
    return ret;
}

static s32 mttcan_cmd_get_multif(struct net_device *ndev, struct ifreq *ifr, mttcan_cmd_header_s *header)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    header->multi = priv->multi_frame;

    if (copy_to_user(ifr->ifr_data, header, sizeof(*header))) {
        LOG(LOG_ERROR, "copy cmd header to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 mttcan_cmd_set_multif(struct net_device *ndev, mttcan_cmd_header_s *header)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    priv->multi_frame = !!header->multi;
    mttcan_rcvq_reset(priv);

    return 0;
}

static s32 mttcan_cmd_fill_recv_buf(frame_queue_s *rcvq, struct canfd_frame *frames,
                                    mttcan_cmd_header_s *header)
{
    u32 buf_size, rcv_count, rcv_size, end_count, end_size;
    s32 ret;

    spin_lock_bh(&rcvq->lock);
    rcv_count = (rcvq->tail + rcvq->total - rcvq->head) % rcvq->total;
    rcv_count = min_t(u32, rcv_count, header->fnum);
    rcv_size = sizeof(struct canfd_frame) * rcv_count;
    buf_size = sizeof(struct canfd_frame) * header->fnum;

    /* 处理翻圈 */
    if ((rcvq->tail < rcvq->head) && (rcvq->head + rcv_count + 1 > rcvq->total)) {
        end_count = rcvq->total - rcvq->head;
        end_size = sizeof(struct canfd_frame) * end_count;

        ret = memcpy_s((void *)frames, buf_size, (void *)&rcvq->frames[rcvq->head], end_size);
        if (ret) {
            LOG(LOG_ERROR, "memcpy_s failed, bsize: %u, esize: %u, head: %u", buf_size, end_size, rcvq->head);
            goto leave;
        }

        ret = memcpy_s((void *)&frames[end_count], buf_size - end_size, (void *)&rcvq->frames[0], rcv_size - end_size);
        if (ret) {
            LOG(LOG_ERROR, "memcpy_s failed, dst_len: %u, src_len: %u", buf_size - end_size, rcv_size - end_size);
            goto leave;
        }
        rcvq->head = rcv_count - end_count;
    } else {
        ret = memcpy_s((void *)frames, buf_size, (void *)&rcvq->frames[rcvq->head], rcv_size);
        if (ret) {
            LOG(LOG_ERROR, "memcpy_s failed, buf_size: %u, rcv_size: %u", buf_size, rcv_size);
            goto leave;
        }
        rcvq->head = (rcvq->head + rcv_count) % rcvq->total;
    }
    header->fnum = rcv_count;

leave:
    spin_unlock_bh(&rcvq->lock);
    return ret;
}

static s32 mttcan_cmd_receive(struct net_device *ndev, struct ifreq *ifr, mttcan_cmd_header_s *header)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    frame_queue_s *rcvq = priv->rcv_queue;
    struct canfd_frame *frames = NULL;
    s32 ret = -EFAULT;

    if (priv->multi_frame == 0) {
        LOG(LOG_ERROR, "multi frame read not enabled");
        return -EFAULT;
    }

    if ((header->fnum > MTTCAN_MULTI_RECV_MAX) || (header->fnum == 0)) {
        LOG(LOG_ERROR, "read num %u out range [1, %u]", header->fnum, MTTCAN_MULTI_RECV_MAX);
        return -EINVAL;
    }

    /* 可能阻塞，需要放在锁外面 */
    frames = kzalloc(sizeof(struct canfd_frame) * header->fnum, GFP_KERNEL);
    if (frames == NULL) {
        LOG(LOG_ERROR, "kzalloc %u bytes failed", sizeof(struct canfd_frame) * header->fnum);
        return -ENOMEM;
    }

    ret = mttcan_cmd_fill_recv_buf(rcvq, frames, header);
    if (ret) {
        goto err_leave;
    }

    if (copy_to_user(ifr->ifr_data, header, sizeof(*header))) {
        LOG(LOG_ERROR, "copy cmd header to user failed");
        ret = -EFAULT;
        goto err_leave;
    }

    /* 没有可读数据 */
    if (header->fnum == 0) {
        goto succ_leave;
    }

    if (copy_to_user(header->buf, frames, sizeof(struct canfd_frame) * header->fnum)) {
        LOG(LOG_ERROR, "copy frames to user failed");
        ret = -EFAULT;
        goto err_leave;
    }

succ_leave:
    ret = 0;

err_leave:
    kfree(frames);
    return ret;
}

static s32 mttcan_cmd_send(struct net_device *ndev, struct ifreq *ifr, mttcan_cmd_header_s *header)
{
    struct mttcan_priv *priv = netdev_priv(ndev);
    mttcan_send_frame_s *frames = NULL;
    unsigned long log_jiffies = 0;
    u32 fsize, fcount;
    s32 ret = -EFAULT;
    u32 i = 0;

    if (priv->multi_frame == 0) {
        if (time_after(jiffies, log_jiffies)) {
            log_jiffies = jiffies + msecs_to_jiffies(10);  /* 10ms打印一次 */
            LOG(LOG_ERROR, "multi frame write not enabled");
        }
        return -EFAULT;
    }

    fcount = header->fnum;
    if ((fcount == 0) || (fcount > MTTCAN_MULTI_SEND_MAX)) {
        if (time_after(jiffies, log_jiffies)) {
            log_jiffies = jiffies + msecs_to_jiffies(10);  /* 10ms打印一次 */
            LOG(LOG_ERROR, "multi frame write num %u out range [1, %u]", fcount, MTTCAN_MULTI_SEND_MAX);
        }
        return -EINVAL;
    }

    fsize = header->fnum * sizeof(mttcan_send_frame_s);
    frames = kzalloc(fsize, GFP_KERNEL);
    if (frames == NULL) {
        LOG(LOG_ERROR, "kzalloc %ubytes failed", fsize);
        return -ENOMEM;
    }

    if (copy_from_user(frames, header->buf, fsize)) {
        LOG(LOG_ERROR, "copy from user failed");
        goto leave;
    }

    for (i = 0; i < fcount; i++) {
        ret = mttcan_cmd_send_one(ndev, &frames[i]);
        if (ret != 0) {
            /* 数据路径，防止频繁打印 */
            LOG(LOG_INFO, "send frame%u failed, ret: %d", i, ret);
            goto leave;
        }
    }

    ret = 0;

leave:
    header->fnum = i;
    ret = (i == 0) ? ret : 0;
    if (copy_to_user(ifr->ifr_data, header, sizeof(*header))) {
        LOG(LOG_ERROR, "copy cmd header to user failed");
        ret = -EFAULT;
    }
    kfree(frames);
    return ret;
}

static s32 mttcan_cmd_get_status(struct net_device *ndev, mttcan_cmd_header_s *header)
{
    struct mttcan_priv *priv = netdev_priv(ndev);

    if (copy_to_user(header->buf, &priv->status_cnt, sizeof(mttcan_status_cnt_s))) {
        LOG(LOG_ERROR, "copy status cnt to user failed");
        return -EFAULT;
    }

    return 0;
}


s32 mttcan_cmd_handler(struct net_device *ndev, struct ifreq *ifr)
{
    struct mttcan_priv *priv = NULL;
    mttcan_cmd_header_s cmd_header;
    s32 ret;

    if (ndev == NULL || ifr == NULL) {
        LOG(LOG_ERROR, "%s is NULL", (ndev == NULL) ? "net ndev" : "ifr");
        return -EINVAL;
    }

    if (copy_from_user(&cmd_header, ifr->ifr_data, sizeof(mttcan_cmd_header_s))) {
        LOG(LOG_ERROR, "copy mttcan cmd header from user failed");
        return -EFAULT;
    }

    priv = netdev_priv(ndev);

    switch (cmd_header.cmd) {
        case MTTCAN_CMD_RESET:
            ret = mttcan_cmd_reset(ndev);
            break;
        case MTTCAN_CMD_GET_SIDFC:
        case MTTCAN_CMD_GET_XIDFC:
            ret = mttcan_cmd_get_filters(ndev, ifr, &cmd_header);
            break;
        case MTTCAN_CMD_SET_SIDFC:
        case MTTCAN_CMD_SET_XIDFC:
            ret = mttcan_cmd_set_filters(ndev, &cmd_header);
            break;
        case MTTCAN_CMD_GET_MULTIF:
            ret = mttcan_cmd_get_multif(ndev, ifr, &cmd_header);
            break;
        case MTTCAN_CMD_SET_MULTIF:
            ret = mttcan_cmd_set_multif(ndev, &cmd_header);
            break;
        case MTTCAN_CMD_RECEIVE:
            ret = mttcan_cmd_receive(ndev, ifr, &cmd_header);
            break;
        case MTTCAN_CMD_SEND:
            ret = mttcan_cmd_send(ndev, ifr, &cmd_header);
            break;
        case MTTCAN_CMD_GET_STATUS:
            ret = mttcan_cmd_get_status(ndev, &cmd_header);
            break;
        default:
            LOG(LOG_ERROR, "unsupported cmd 0x%x", cmd_header.cmd);
            ret = -EINVAL;
            break;
    }

    return ret;
}
