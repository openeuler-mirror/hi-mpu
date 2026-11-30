// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/jiffies.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/uaccess.h>
#include <linux/wait.h>

#include "comm_knl_api.h"
#include "log_api.h"
#include "hisport_hw.h"
#include "hisport_core.h"
#include "hisport_stream.h"

s32 stream_resource_init(void *dev)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_stream_s *stream = NULL;
    u32 i, j;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return -EINVAL;
    }

    stream = devm_kzalloc(hisport_dev->dev, sizeof(hisport_stream_s), GFP_KERNEL);
    if (!stream) {
        LOG(LOG_ERROR, "stream kzalloc failed");
        return -ENOMEM;
    }

    for (i = 0; i < STREAM_TYPE_MAX; i++) {
        for (j = 0; j < STREAM_MAX_BUS_SIZE; j++) {
            mutex_init(&stream->bus_sem[i][j]);
        }
    }

    for (i = 0; i < STREAM_CHANNEL_NUM; i++) {
        stream->stream_pool[i].rx_addr = hisport_dev->base + I2C_SPI_DATA_CHm(i);
        stream->stream_pool[i].tx_addr = hisport_dev->base + I2C_SPI_DATA_CHm(i);
        stream->stream_pool[i].rx_cnt_addr = hisport_dev->base + I2C_RX_CNT_CHm(i);
        stream->stream_pool[i].cmd1_addr = hisport_dev->base + I2C_SPI_CMD1_CHm(i);
        stream->stream_pool[i].cmd2_addr = hisport_dev->base + I2C_SPI_CMD2_CHm(i);
        stream->stream_pool[i].cmd3_addr = hisport_dev->base + I2C_SPI_CMD3_CHm(i);
        mutex_init(&stream->stream_pool[i].state_lock);
        init_waitqueue_head(&stream->stream_pool[i].rwait_queue);
        init_waitqueue_head(&stream->stream_pool[i].wwait_queue);
        stream->stream_pool[i].state = STREAM_FIFO_IDLE;
        stream->stream_pool[i].fifo_id = i;
    }
    hisport_dev->stream = stream;

    return 0;
}

static hisport_stream_buf_s *get_stream_resource(hisport_dev_s *hisport_dev)
{
    hisport_stream_s *stream = (hisport_stream_s *)hisport_dev->stream;
    u32 i = 0;

    for (i = 0; i < STREAM_CHANNEL_NUM; i++) {
        mutex_lock(&stream->stream_pool[i].state_lock);
        if (stream->stream_pool[i].state == STREAM_FIFO_IDLE) {
            if (!(readl(hisport_dev->base + I2C_SPI_CH_BUSYS) & BIT(i))) {
                stream->stream_pool[i].state = STREAM_FIFO_BUSY;
                mutex_unlock(&stream->stream_pool[i].state_lock);
                return &stream->stream_pool[i];
            }
        }
        mutex_unlock(&stream->stream_pool[i].state_lock);
    }

    return NULL;
}

static s32 trans_frame_sem_idx(u8 frame_type)
{
    switch (frame_type) {
        case FRAME_I2C_TYPE:
            return 0;
        case FRAME_SPI_TYPE:
            return 1;
        case FRAME_OEM_TYPE:
            return 2;   /* 2: oem lock array's id */
        default:
            LOG(LOG_ERROR, "invalid frametype:0x%x in stream xfer", frame_type);
    }

    return -EINVAL;
}

static s32 hisport_stream_bus_down(hisport_stream_s *stream, u8 frame_type, u8 channel)
{
    s32 type = trans_frame_sem_idx(frame_type);
    if (type < 0) {
        return type;
    }
    /* channel is u8, so the value is less than 256 */
    mutex_lock(&stream->bus_sem[type][channel]);

    return 0;
}

static s32 hisport_stream_bus_up(hisport_stream_s *stream, u8 frame_type, u8 channel)
{
    s32 type = trans_frame_sem_idx(frame_type);
    if (type < 0) {
        return type;
    }

    mutex_unlock(&stream->bus_sem[type][channel]);

    return 0;
}

static void free_stream_resource(hisport_dev_s *hisport_dev, hisport_stream_buf_s *stream_buf)
{
    u32 busy_state;

    mutex_lock(&stream_buf->state_lock);
    stream_buf->state = STREAM_FIFO_IDLE;
    busy_state = readl(hisport_dev->base + I2C_SPI_CH_BUSYS);
    if (busy_state & BIT(stream_buf->fifo_id)) {
        writel((busy_state & (~BIT(stream_buf->fifo_id))), hisport_dev->base + I2C_SPI_CH_BUSYS);
    }
    mutex_unlock(&stream_buf->state_lock);

    return;
}

static s32 stream_fifo_fill(hisport_stream_buf_s *stream_buf, u8 *data, u32 max_len, u32 len)
{
    u32 i;

    if (len > max_len) {
        LOG(LOG_ERROR, "invalid len:%u, max_len:%u", len, max_len);
        return -EINVAL;
    }

    for (i = 0; i < len; i++) {
        writel(data[i], stream_buf->tx_addr);
    }

    return 0;
}

static s32 stream_fifo_get(hisport_stream_buf_s *stream_buf, u8 *data, u32 data_size, u32 len)
{
    u32 rx_cnt;
    u32 i;

    if (len > data_size) {
        LOG(LOG_ERROR, "invalid length:%d\n", len);
        return -EINVAL;
    }

    rx_cnt = readl(stream_buf->rx_cnt_addr);
    if (len > (rx_cnt + 1)) {
        LOG(LOG_ERROR, "hisport stream fifo get fail, len: %u, rx_cnt: %u.\n", len, rx_cnt + 1);
        return -EFAULT;
    }

    for (i = 0; i < len; i++) {
        data[i] = readl(stream_buf->rx_addr);
    }

    return 0;
}

static s32 stream_write_complete(hisport_stream_buf_s *stream_buf)
{
    return !stream_buf->write_pending;
}

static s32 stream_read_complete(hisport_stream_buf_s *stream_buf)
{
    return !stream_buf->read_pending;
}

static void stream_cmd_prepare(u8 div, stream_cmd *cmd, his_tx_cmd *tx_cmd, u32 cur_len, u32 total_len)
{
    u32 frame_base_size;
    u32 offset;

    if (tx_cmd->frame_type == FRAME_I2C_TYPE || tx_cmd->frame_type == FRAME_SPI_TYPE) {
        frame_base_size = FRAME_I2C_SPI_SIZE;
    } else {
        frame_base_size = FRAME_OEM_SIZE;
    }

    cmd->cmd1.reg32 = 0;
    cmd->cmd2.reg32 = 0;
    cmd->cmd3.reg32 = 0;

    cmd->cmd1.standard_cmd.frame_type = tx_cmd->frame_type;
    if (div == STREAM_WRITE_DIV) {
        cmd->cmd1.standard_cmd.frame_len = cur_len + frame_base_size;
    } else {
        cmd->cmd1.standard_cmd.frame_len = frame_base_size;
    }

    cmd->cmd1.standard_cmd.channel = tx_cmd->channel;
    cmd->cmd1.standard_cmd.cmd = tx_cmd->cmd;

    if (tx_cmd->frame_type == FRAME_I2C_TYPE) {
        offset = tx_cmd->cmd2.i2c_cmd2.offset + total_len;
        cmd->cmd2.standard_cmd.sladdr = (u8)tx_cmd->cmd2.i2c_cmd2.addr;
        cmd->cmd2.standard_cmd.offset_byte0 = offset & 0xff; /* offset bit[7:0] */
        cmd->cmd2.standard_cmd.offset_byte1 = (offset >> 0x8) & 0xff; /* offset bit[15:8] */
        cmd->cmd2.standard_cmd.offset_byte2 = (offset >> 0x10) & 0xff; /* offset bit[23:16] */
    }

    if (tx_cmd->frame_type == FRAME_SPI_TYPE) {
        cmd->cmd2.spi_cmd2.rw_flag = tx_cmd->cmd2.spi_cmd2.spi_rw_flag;
        cmd->cmd2.spi_cmd2.spi_w_len = tx_cmd->cmd2.spi_cmd2.spi_w_len;
        cmd->cmd2.spi_cmd2.spi_r_len = tx_cmd->cmd2.spi_cmd2.spi_r_len;
    }
}

static void i2c_stream_frame_division(stream_cmd *cmd, u32 remain_data_len, u32 user_data_len)
{
    bool eof, sof, division;

    division = (user_data_len > STREAM_MAX_FIFO_SIZE); /* 用户下发的数据长度超过32，需要分帧 */
    sof = (division && (remain_data_len == user_data_len)); /* 分帧场景下，当前是第一次传输 */
    eof = (division && (remain_data_len <= STREAM_MAX_FIFO_SIZE)); /* 分帧场景下，当前是最后一次传输 */
    /* TS9: user_data_len[7:0] */
    cmd->cmd3.standard_cmd.num_l = user_data_len & 0xFF;
    /* TS4[4]: user_data_len[8] */
    cmd->cmd1.standard_cmd.cmd |= (((user_data_len >> ONE_BYTE_SHIFT) & 0x1) << BIT_4_SHIFT);

    if (sof) {
        cmd->cmd1.standard_cmd.cmd |= 0x04; /* TS4: bit[3:2]: 2'b01 分帧时首帧 */
        return;
    }

    if (eof) {
        cmd->cmd1.standard_cmd.cmd |= 0x08; /* TS4: bit[3:2]: 2'b10 分帧时尾帧 */
        return;
    }

    if (division) {
        cmd->cmd1.standard_cmd.cmd |= 0x0C; /* TS4: bit[3:2]: 2'b11 分帧时其他帧 */
        return;
    }
    /* TS4: bit[3:2]: 2'b00 不分帧 */
    return;
}

static void i2c_stream_frame_mctp(stream_cmd *cmd, u32 user_data_len, hisport_i2c_adapter* adpt)
{
    /* TS9: 传递用户下发的总数据长度 0-32 */
    cmd->cmd3.standard_cmd.num_l = user_data_len & 0xFF;

    if (adpt->sof) {
        cmd->cmd1.standard_cmd.cmd |= 0x06; /* TS4: bit[3:2]: 2'b01 分帧时首帧, bit1 MCTP标志 */
        return;
    }

    if (adpt->eof) {
        cmd->cmd1.standard_cmd.cmd |= 0x0A; /* TS4: bit[3:2]: 2'b10 分帧时尾帧, bit1 MCTP标志 */
        return;
    }

    return;
}

static void i2c_stream_frame_adapter(stream_cmd *cmd, u32 remain_len, u32 user_data_len, hisport_i2c_adapter* adpt)
{
    if (adpt->mctp) {
        i2c_stream_frame_mctp(cmd, user_data_len, adpt);
    } else {
        i2c_stream_frame_division(cmd, remain_len, user_data_len);
    }

    return;
}

static s32 i2c_stream_r_liner(hisport_stream_buf_s *stream_buf, hisport_i2c_info *i2c_info, hisport_i2c_adapter *adpt)
{
    /* TS4: bit[7:5] offset_width, bit[0] rw_flag */
    his_tx_cmd tx_cmd = {.cmd = (i2c_info->offset_width << I2C_OFFSET_WIDTH_SHIFT) | 0x1, .channel = i2c_info->channel,
                         .frame_type = FRAME_I2C_TYPE, .cmd2.i2c_cmd2.addr = i2c_info->addr,
                         .cmd2.i2c_cmd2.offset = i2c_info->offset};
    u8 read_buf[STREAM_MAX_DATA_SIZE] = { 0 };
    u8 *read_buf_ptr = read_buf;
    u32 data_len = i2c_info->r_len;
    stream_cmd cmd = {0};
    u32 current_len, total_len = 0;
    s64 wait_st;
    s32 ret;

    stream_buf->state = STREAM_FIFO_RX_STATE;
    while (data_len > 0) {
        stream_buf->read_pending = 1;
        current_len = (data_len <= STREAM_MAX_FIFO_SIZE) ? data_len : STREAM_MAX_FIFO_SIZE;
        stream_cmd_prepare(STREAM_READ_DIV, &cmd, &tx_cmd, current_len, total_len);
        i2c_stream_frame_adapter(&cmd, data_len, i2c_info->r_len, adpt);
        writel(cmd.cmd1.reg32, stream_buf->cmd1_addr);
        writel(cmd.cmd2.reg32, stream_buf->cmd2_addr);
        writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
        cmd.cmd3.standard_cmd.ch_end = 1;
        writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
        wait_st = wait_event_interruptible_timeout(stream_buf->rwait_queue, stream_read_complete(stream_buf),
                                                   (long)msecs_to_jiffies(i2c_info->timeout));
        if (wait_st < 0) {
            LOG(LOG_ERROR, "hisport i2c stream_buf read wait err: %lld", wait_st);
            return -EINTR;
        } else if (!wait_st) {
            LOG(LOG_ERROR, "hisport i2c stream_buf read wait timeout");
            return -ETIMEDOUT;
        }
        ret = stream_fifo_get(stream_buf, read_buf + total_len, STREAM_MAX_DATA_SIZE - total_len, current_len);
        if (ret) {
            LOG(LOG_ERROR, "hisport i2c stream_buf get error");
            return ret;
        }
        data_len -= current_len;
        total_len += current_len;
        /* delay_time is u8，max delay time is 255ms */
        if (i2c_info->delay_time) {
            msleep(i2c_info->delay_time);
        }
    }

    if (copy_to_user(i2c_info->r_buf, read_buf_ptr, i2c_info->r_len)) {
        return -EFAULT;
    }

    return 0;
}

static s32 i2c_stream_w_liner(hisport_stream_buf_s *stream_buf, hisport_i2c_info *i2c_info, hisport_i2c_adapter *adpt)
{
    /* TS4: bit[7:5] offset_width, bit[0] rw_flag */
    his_tx_cmd tx_cmd = {.cmd = (i2c_info->offset_width << I2C_OFFSET_WIDTH_SHIFT) | 0x0, .channel = i2c_info->channel,
                         .frame_type = FRAME_I2C_TYPE, .cmd2.i2c_cmd2.addr = i2c_info->addr,
                         .cmd2.i2c_cmd2.offset = i2c_info->offset};
    u32 data_len = i2c_info->w_len, total_len = 0, current_len;
    u8 write_buf[STREAM_MAX_DATA_SIZE] = { 0 };
    u8 *write_buf_ptr = write_buf;
    stream_cmd cmd = {0};
    s64 wait_st;
    s32 ret;

    if (copy_from_user(write_buf_ptr, i2c_info->w_buf, i2c_info->w_len)) {
        return -EFAULT;
    }

    stream_buf->state = STREAM_FIFO_TX_STATE;
    while (data_len > 0) {
        stream_buf->write_pending = 1;
        current_len = (data_len <= STREAM_MAX_FIFO_SIZE) ? data_len : STREAM_MAX_FIFO_SIZE;
        stream_cmd_prepare(STREAM_WRITE_DIV, &cmd, &tx_cmd, current_len, total_len);
        i2c_stream_frame_adapter(&cmd, data_len, i2c_info->w_len, adpt);
        writel(cmd.cmd1.reg32, stream_buf->cmd1_addr);
        writel(cmd.cmd2.reg32, stream_buf->cmd2_addr);
        writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
        ret = stream_fifo_fill(stream_buf, write_buf + total_len, sizeof(write_buf) - total_len, current_len);
        if (ret) {
            LOG(LOG_ERROR, "hisport i2c write stream_buf fill error: %d", ret);
            return ret;
        }
        cmd.cmd3.standard_cmd.ch_end = 1;
        writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
        wait_st = wait_event_interruptible_timeout(stream_buf->wwait_queue,
                                                   stream_write_complete(stream_buf),
                                                   (long)msecs_to_jiffies(i2c_info->timeout));
        if (wait_st < 0) {
            LOG(LOG_ERROR, "hisport i2c stream_buf write wait err: %lld", wait_st);
            return -EINTR;
        } else if (!wait_st) {
            LOG(LOG_ERROR, "hisport i2c stream_buf write wait timeout");
            return -ETIMEDOUT;
        }
        data_len -= current_len;
        total_len += current_len;
        /* delay_time is u8，max delay time is 255ms */
        if (i2c_info->delay_time > 0) {
            msleep(i2c_info->delay_time);
        }
    }

    return 0;
}

static s32 check_i2c_param(hisport_i2c_info *i2c_info)
{
    /* channel is u8, so the value is less than 256 */
    if (i2c_info->offset_width > I2C_OFFSET_WIDTH_MAX) {
        LOG(LOG_ERROR, "invalid i2c offset width:%u, max(%u)", i2c_info->offset_width, I2C_OFFSET_WIDTH_MAX);
        return -EINVAL;
    }

    if (i2c_info->retry_cnt > I2C_RETRY_MAX) {
        LOG(LOG_ERROR, "invalid retry_cnt:%d", i2c_info->retry_cnt);
        return -EINVAL;
    }
    /* delay_time is u8，max delay time is 255ms */
    /* addr and offset is relayed by the user, so we do not check it */
    /* rwbuf and rwlen check in it's function */
    if (i2c_info->timeout < TIMEOUT_MIN) {
        LOG(LOG_WARN, "timeout: %u less than TIMEOUT_MIN: %u, set to TIMEOUT_MIN", i2c_info->timeout, TIMEOUT_MIN);
        i2c_info->timeout = TIMEOUT_MIN;
    } else if (i2c_info->timeout > TIMEOUT_MAX) {
        LOG(LOG_WARN, "timeout: %u more than TIMEOUT_MAX: %u, set to TIMEOUT_MAX", i2c_info->timeout, TIMEOUT_MAX);
        i2c_info->timeout = TIMEOUT_MAX;
    }

    return 0;
}

static s32 hisport_i2c_stream(void *dev, hisport_i2c_info *i2c_info, hisport_i2c_adapter *adapter, u8 rw_type)
{
    hisport_stream_buf_s *stream_buf = NULL;
    hisport_dev_s *hisport_dev = dev;
    hisport_stream_s *stream = NULL;
    s32 ret = 0;

    if (!hisport_dev->stream) {
        LOG(LOG_ERROR, "can not find hisport_dev stream");
        return -EINVAL;
    }
    stream = (hisport_stream_s *)hisport_dev->stream;

    if (check_i2c_param(i2c_info)) {
        LOG(LOG_ERROR, "hisport i2c param check error");
        return -EINVAL;
    }

    if (hisport_stream_bus_down(stream, FRAME_I2C_TYPE, i2c_info->channel)) {
        return -EINVAL;
    }

    stream_buf = get_stream_resource(hisport_dev);
    if (!stream_buf) {
        ret = -ENODEV;
        goto exit_up;
    }
    /* send cmd */
    if (rw_type == STREAM_READ_DIV) {
        do {
            ret = i2c_stream_r_liner(stream_buf, i2c_info, adapter);
        } while (ret && (i2c_info->retry_cnt--));
    } else {
        ret = i2c_stream_w_liner(stream_buf, i2c_info, adapter);
    }

    free_stream_resource(hisport_dev, stream_buf);
exit_up:
    (void)hisport_stream_bus_up(stream, FRAME_I2C_TYPE, i2c_info->channel);

    return ret;
}

static s32 spi_stream_r_liner(hisport_stream_buf_s *stream_buf, hisport_spi_info *spi_info)
{
    his_tx_cmd tx_cmd = {.cmd = spi_info->cs, .channel = spi_info->channel,
                         .frame_type = FRAME_SPI_TYPE, .cmd2.spi_cmd2.spi_rw_flag = 0,
                         .cmd2.spi_cmd2.spi_w_len = spi_info->w_len, .cmd2.spi_cmd2.spi_r_len = spi_info->r_len};
    u8 response[STREAM_MAX_FIFO_SIZE] = { 0 };
    u8 request[STREAM_MAX_FIFO_SIZE] = { 0 };
    u32 data_len = spi_info->w_len;
    stream_cmd cmd = {0};
    s64 wait_st;
    s32 ret;

    if (spi_info->w_len > STREAM_MAX_FIFO_SIZE || spi_info->r_len > STREAM_MAX_FIFO_SIZE) {
        LOG(LOG_ERROR, "invalid length:%u, %u", spi_info->w_len, spi_info->r_len);
        return -EINVAL;
    }

    if (copy_from_user(request, spi_info->w_buf, spi_info->w_len)) {
        return -EFAULT;
    }

    stream_buf->state = STREAM_FIFO_RX_STATE;
    stream_buf->read_pending = 1;
    stream_cmd_prepare(STREAM_WRITE_DIV, &cmd, &tx_cmd, data_len, data_len);
    writel(cmd.cmd1.reg32, stream_buf->cmd1_addr);
    writel(cmd.cmd2.reg32, stream_buf->cmd2_addr);
    writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
    ret = stream_fifo_fill(stream_buf, request, sizeof(request), data_len);
    if (ret) {
        LOG(LOG_ERROR, "hisport spi stream_buf fill error: %d", ret);
        return ret;
    }
    cmd.cmd3.standard_cmd.ch_end = 1;
    writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
    wait_st = wait_event_interruptible_timeout(stream_buf->rwait_queue,
                                               stream_read_complete(stream_buf),
                                               (long)msecs_to_jiffies(spi_info->timeout));
    if (wait_st < 0) {
        LOG(LOG_ERROR, "hisport spi stream_buf read wait err: %lld", wait_st);
        return -EINTR;
    } else if (!wait_st) {
        LOG(LOG_ERROR, "hisport spi stream_buf read wait timeout");
        return -ETIMEDOUT;
    }

    ret = stream_fifo_get(stream_buf, response, STREAM_MAX_FIFO_SIZE, spi_info->r_len);
    if (ret) {
        LOG(LOG_ERROR, "hisport spi stream_buf get error");
        return ret;
    }

    if (copy_to_user(spi_info->r_buf, response, spi_info->r_len)) {
        return -EFAULT;
    }

    return 0;
}

static s32 spi_stream_w_liner(hisport_stream_buf_s *stream_buf, hisport_spi_info *spi_info)
{
    his_tx_cmd tx_cmd = {.cmd = spi_info->cs,
                         .channel = spi_info->channel,
                         .frame_type = FRAME_SPI_TYPE,
                         .cmd2.spi_cmd2.spi_rw_flag = 1,
                         .cmd2.spi_cmd2.spi_w_len = spi_info->w_len,
                         .cmd2.spi_cmd2.spi_r_len = spi_info->r_len};
    u8 request[STREAM_MAX_FIFO_SIZE] = { 0 };
    u32 data_len = spi_info->w_len;
    stream_cmd cmd = {0};
    s64 wait_st;
    s32 ret;

    if (spi_info->w_len > STREAM_MAX_FIFO_SIZE || spi_info->r_len > STREAM_MAX_FIFO_SIZE) {
        LOG(LOG_ERROR, "invalid length:%u, %u", spi_info->w_len, spi_info->r_len);
        return -EINVAL;
    }

    if (copy_from_user(request, spi_info->w_buf, spi_info->w_len)) {
        return -EFAULT;
    }

    stream_buf->state = STREAM_FIFO_TX_STATE;
    stream_buf->write_pending = 1;
    stream_cmd_prepare(STREAM_WRITE_DIV, &cmd, &tx_cmd, data_len, data_len);
    writel(cmd.cmd1.reg32, stream_buf->cmd1_addr);
    writel(cmd.cmd2.reg32, stream_buf->cmd2_addr);
    writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
    ret = stream_fifo_fill(stream_buf, request, sizeof(request), data_len);
    if (ret) {
        LOG(LOG_ERROR, "hisport spi write stream_buf fill error: %d", ret);
        return ret;
    }
    cmd.cmd3.standard_cmd.ch_end = 1;
    writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);
    wait_st = wait_event_interruptible_timeout(stream_buf->wwait_queue,
                                               stream_write_complete(stream_buf),
                                               (long)msecs_to_jiffies(spi_info->timeout));
    if (wait_st < 0) {
        LOG(LOG_ERROR, "hisport spi stream_buf write wait err: %lld", wait_st);
        return -EINTR;
    } else if (!wait_st) {
        LOG(LOG_ERROR, "hisport spi stream_buf write wait timeout");
        return -ETIMEDOUT;
    }

    return 0;
}

static void check_spi_param(hisport_spi_info *spi_info)
{
    /* channel is u8, so the value is less than 256 */
    if (spi_info->timeout < TIMEOUT_MIN) {
        LOG(LOG_WARN, "timeout: %u less than TIMEOUT_MIN: %u, set to TIMEOUT_MIN", spi_info->timeout, TIMEOUT_MIN);
        spi_info->timeout = TIMEOUT_MIN;
    } else if (spi_info->timeout > TIMEOUT_MAX) {
        LOG(LOG_WARN, "timeout: %u more than TIMEOUT_MAX: %u, set to TIMEOUT_MAX", spi_info->timeout, TIMEOUT_MAX);
        spi_info->timeout = TIMEOUT_MAX;
    }

    return;
}

static s32 hisport_spi_stream(void *dev, unsigned long arg, u8 rw_type)
{
    hisport_stream_buf_s *stream_buf = NULL;
    hisport_dev_s *hisport_dev = dev;
    hisport_stream_s *stream = NULL;
    hisport_spi_info spi_info = {0};
    s32 ret = 0;

    if (!hisport_dev->stream) {
        LOG(LOG_ERROR, "can not find hisport_dev stream");
        return -EINVAL;
    }
    stream = (hisport_stream_s *)hisport_dev->stream;

    if (copy_from_user(&spi_info, (void __user *)(uintptr_t)arg, sizeof(hisport_spi_info))) {
        return -EFAULT;
    }

    check_spi_param(&spi_info);

    if (hisport_stream_bus_down(stream, FRAME_SPI_TYPE, spi_info.channel)) {
        return -EINVAL;
    }

    stream_buf = get_stream_resource(hisport_dev);
    if (!stream_buf) {
        LOG(LOG_ERROR, "No Stream source!");
        ret = -ENODEV;
        goto exit_up;
    }

    if (rw_type == STREAM_READ_DIV) {
        ret = spi_stream_r_liner(stream_buf, &spi_info);
    } else {
        ret = spi_stream_w_liner(stream_buf, &spi_info);
    }

    if (ret) {
        goto exit_free;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &spi_info, sizeof(hisport_spi_info))) {
        ret = -EFAULT;
    }

exit_free:
    free_stream_resource(hisport_dev, stream_buf);
exit_up:
    (void)hisport_stream_bus_up(stream, FRAME_SPI_TYPE, spi_info.channel);

    return ret;
}

static s32 oem_stream_prepare_tx(hisport_stream_buf_s *stream_buf,
                                 his_tx_cmd tx_cmd,
                                 u8 *request,
                                 u32 request_len,
                                 u32 data_len)
{
    int ret = 0;
    stream_cmd cmd = {0};

    stream_buf->state = STREAM_FIFO_RX_STATE;
    stream_buf->read_pending = 1;
    stream_cmd_prepare(STREAM_WRITE_DIV, &cmd, &tx_cmd, data_len, data_len);
    writel(cmd.cmd1.reg32, stream_buf->cmd1_addr);
    ret = stream_fifo_fill(stream_buf, request, request_len, data_len);
    if (ret) {
        LOG(LOG_ERROR, "hisport oem stream_buf fill error: %d", ret);
        return ret;
    }
    cmd.cmd3.standard_cmd.ch_end = 1;
    writel(cmd.cmd3.reg32, stream_buf->cmd3_addr);

    return 0;
}

static int oem_stream_process_response(hisport_stream_buf_s *stream_buf,
                                       u8 *response,
                                       u32 response_size,
                                       hisport_oem_info *oem_info)
{
    int ret;
    oem_info->resp_len = OEM_RSP_LEN_OFFSET;

    /* TS4:bit0:0-read 1-write */
    if (!(response[0] & BIT(0))) {
        oem_info->resp_len += response[1];
        if (oem_info->resp_len > response_size) {
            LOG(LOG_ERROR, "invalid length:%d", oem_info->resp_len);
            return -EINVAL;
        }
        ret = stream_fifo_get(stream_buf, response + OEM_RSP_LEN_OFFSET,
                              response_size - OEM_RSP_LEN_OFFSET, response[1]);
        if (ret) {
            LOG(LOG_ERROR, "hisport oem stream_buf get error\n");
            return ret;
        }
    }

    return 0;
}

static s32 oem_stream_rw_liner(u8 rw_type, hisport_stream_buf_s *stream_buf, hisport_oem_info *oem_info)
{
    his_tx_cmd tx_cmd = {.cmd = (rw_type == STREAM_READ_DIV) ? 0x40 : 0x0,
                         .channel = oem_info->channel,
                         .frame_type = FRAME_OEM_TYPE};
    u8 response[STREAM_MAX_FIFO_SIZE] = { 0 };
    u8 request[STREAM_MAX_FIFO_SIZE] = { 0 };
    u32 data_len = oem_info->req_len;
    s64 wait_st;
    s32 ret;

    if (oem_info->req_len > STREAM_MAX_FIFO_SIZE || oem_info->resp_len > STREAM_MAX_FIFO_SIZE) {
        LOG(LOG_ERROR, "invalid length:%u, %u", oem_info->req_len, oem_info->resp_len);
        return -EINVAL;
    }

    if (copy_from_user(request, oem_info->req, oem_info->req_len)) {
        return -EFAULT;
    }

    ret = oem_stream_prepare_tx(stream_buf, tx_cmd, request, STREAM_MAX_FIFO_SIZE, data_len);
    if (ret) {
        return ret;
    }

    wait_st = wait_event_interruptible_timeout(stream_buf->rwait_queue,
                                               stream_read_complete(stream_buf),
                                               (long)msecs_to_jiffies(oem_info->timeout));
    if (wait_st < 0) {
        LOG(LOG_ERROR, "hisport oem stream_buf write wait err: %lld", wait_st);
        return -EINTR;
    } else if (!wait_st) {
        LOG(LOG_ERROR, "hisport oem stream_buf write wait timeout");
        return -ETIMEDOUT;
    }

    ret = stream_fifo_get(stream_buf, response, STREAM_MAX_FIFO_SIZE, OEM_RSP_LEN_OFFSET);
    if (ret) {
        LOG(LOG_ERROR, "hisport oem stream_buf get error");
        return ret;
    }

    ret = oem_stream_process_response(stream_buf, response, STREAM_MAX_FIFO_SIZE, oem_info);
    if (ret) {
        return ret;
    }

    if (copy_to_user(oem_info->resp, response, oem_info->resp_len)) {
        return -EFAULT;
    }

    return 0;
}

static void check_oem_param(hisport_oem_info *oem_info)
{
    /* channel is u8, so the value is less than 256 */
    if (oem_info->timeout < TIMEOUT_MIN) {
        LOG(LOG_WARN, "timeout: %u less than TIMEOUT_MIN: %u, set to TIMEOUT_MIN", oem_info->timeout, TIMEOUT_MIN);
        oem_info->timeout = TIMEOUT_MIN;
    } else if (oem_info->timeout > TIMEOUT_MAX) {
        LOG(LOG_WARN, "timeout: %u more than TIMEOUT_MAX: %u, set to TIMEOUT_MAX", oem_info->timeout, TIMEOUT_MAX);
        oem_info->timeout = TIMEOUT_MAX;
    }

    return ;
}

static s32 hisport_oem_stream(void *dev, unsigned long arg, u8 rw_type)
{
    hisport_stream_buf_s *stream_buf = NULL;
    hisport_dev_s *hisport_dev = dev;
    hisport_stream_s *stream = NULL;
    hisport_oem_info oem_info = {0};
    s32 ret = 0;

    if (!hisport_dev->stream) {
        LOG(LOG_ERROR, "can not find hisport_dev stream");
        return -EINVAL;
    }
    stream = (hisport_stream_s *)hisport_dev->stream;

    if (copy_from_user(&oem_info, (void __user *)(uintptr_t)arg, sizeof(hisport_oem_info))) {
        return -EFAULT;
    }

    check_oem_param(&oem_info);

    if (hisport_stream_bus_down(stream, FRAME_OEM_TYPE, oem_info.channel)) {
        return -EINVAL;
    }

    stream_buf = get_stream_resource(hisport_dev);
    if (!stream_buf) {
        LOG(LOG_ERROR, "No Stream source!");
        ret = -ENODEV;
        goto exit_up;
    }

    ret = oem_stream_rw_liner(rw_type, stream_buf, &oem_info);
    if (ret) {
        goto exit_free;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &oem_info, sizeof(hisport_oem_info))) {
        ret = -EFAULT;
    }

exit_free:
    free_stream_resource(hisport_dev, stream_buf);
exit_up:
    (void)hisport_stream_bus_up(stream, FRAME_OEM_TYPE, oem_info.channel);

    return ret;
}

s32 hisport_i2c_stream_read(void *dev, unsigned long arg)
{
    hisport_i2c_adapter adapter = {0};
    hisport_i2c_info i2c_info = {0};
    s32 ret;

    if (copy_from_user(&i2c_info, (void __user *)(uintptr_t)arg, sizeof(hisport_i2c_info))) {
        return -EFAULT;
    }

    if (i2c_info.r_len > STREAM_MAX_DATA_SIZE || i2c_info.r_len == 0) {
        LOG(LOG_ERROR, "invalid i2c over hisport read length:%u", i2c_info.r_len);
        return -EINVAL;
    }

    ret = hisport_i2c_stream(dev, &i2c_info, &adapter, STREAM_READ_DIV);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &i2c_info, sizeof(hisport_i2c_info))) {
        return -EFAULT;
    }

    return 0;
}

s32 hisport_i2c_stream_write(void *dev, unsigned long arg)
{
    hisport_i2c_adapter adapter = {0};
    hisport_i2c_info i2c_info = {0};
    s32 ret;

    if (copy_from_user(&i2c_info, (void __user *)(uintptr_t)arg, sizeof(hisport_i2c_info))) {
        return -EFAULT;
    }

    if (i2c_info.w_len > STREAM_MAX_DATA_SIZE || i2c_info.w_len == 0) {
        LOG(LOG_ERROR, "invalid i2c over hisport write length:%u", i2c_info.w_len);
        return -EINVAL;
    }

    ret = hisport_i2c_stream(dev, &i2c_info, &adapter, STREAM_WRITE_DIV);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &i2c_info, sizeof(hisport_i2c_info))) {
        return -EFAULT;
    }

    return 0;
}

s32 hisport_spi_stream_read(void *dev, unsigned long arg)
{
    return hisport_spi_stream(dev, arg, STREAM_READ_DIV);
}

s32 hisport_spi_stream_write(void *dev, unsigned long arg)
{
    return hisport_spi_stream(dev, arg, STREAM_WRITE_DIV);
}

s32 hisport_oem_stream_read(void *dev, unsigned long arg)
{
    return hisport_oem_stream(dev, arg, STREAM_READ_DIV);
}

s32 hisport_oem_stream_write(void *dev, unsigned long arg)
{
    return hisport_oem_stream(dev, arg, STREAM_WRITE_DIV);
}

s32 hisport_mctp_stream_read(void *dev, unsigned long arg)
{
    hisport_i2c_adapter adapter = {0};
    hisport_mctp_info mctp_info = {0};
    hisport_i2c_info *i2c_info = NULL;
    s32 ret;

    if (copy_from_user(&mctp_info, (void __user *)(uintptr_t)arg, sizeof(hisport_mctp_info))) {
        return -EFAULT;
    }
    i2c_info = &mctp_info.i2c_info;
    if (i2c_info->r_len > STREAM_MCTP_MAX_DATA_SIZE || i2c_info->r_len == 0) {
        LOG(LOG_ERROR, "invalid mctp over hisport-i2c read length:%u", i2c_info->r_len);
        return -EINVAL;
    }
    adapter.mctp = 1; /* MCTP data flag */
    adapter.sof = mctp_info.sof;
    adapter.eof = mctp_info.eof;

    ret = hisport_i2c_stream(dev, i2c_info, &adapter, STREAM_READ_DIV);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &mctp_info, sizeof(hisport_mctp_info))) {
        return -EFAULT;
    }

    return 0;
}

s32 hisport_mctp_stream_write(void *dev, unsigned long arg)
{
    hisport_i2c_adapter adapter = {0};
    hisport_mctp_info mctp_info = {0};
    hisport_i2c_info *i2c_info = NULL;
    s32 ret;

    if (copy_from_user(&mctp_info, (void __user *)(uintptr_t)arg, sizeof(hisport_mctp_info))) {
        return -EFAULT;
    }
    i2c_info = &mctp_info.i2c_info;
    if (i2c_info->w_len > STREAM_MCTP_MAX_DATA_SIZE || i2c_info->w_len == 0) {
        LOG(LOG_ERROR, "invalid mctp over hisport-i2c write length:%u", i2c_info->w_len);
        return -EINVAL;
    }
    adapter.mctp = 1; /* MCTP data flag */
    adapter.sof = mctp_info.sof;
    adapter.eof = mctp_info.eof;

    ret = hisport_i2c_stream(dev, i2c_info, &adapter, STREAM_WRITE_DIV);
    if (ret) {
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &mctp_info, sizeof(hisport_mctp_info))) {
        return -EFAULT;
    }

    return 0;
}

void his_stream_interrupt_handler(void *dev, u32 channel)
{
    hisport_dev_s *hisport_dev = dev;
    hisport_stream_s *stream = NULL;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return;
    }

    stream = (hisport_stream_s *)hisport_dev->stream;
    if (!stream) {
        LOG(LOG_ERROR, "can not find hisport_stream");
        return;
    }

    if (stream->stream_pool[channel].state == STREAM_FIFO_RX_STATE) {
        stream->stream_pool[channel].read_pending = 0;
        wake_up_interruptible(&stream->stream_pool[channel].rwait_queue);
    } else if (stream->stream_pool[channel].state == STREAM_FIFO_TX_STATE) {
        stream->stream_pool[channel].write_pending = 0;
        wake_up_interruptible(&stream->stream_pool[channel].wwait_queue);
    } else {
        stream->stream_pool[channel].comm_int_err++;
    }
    writel(BIT(channel), hisport_dev->base + HIS_COMMON_INT);

    return;
}