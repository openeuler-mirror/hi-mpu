// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Implemention of smbus based on i2c.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "i2c.h"
#include "i2c_core.h"
#include "i2c_api.h"

#define I2C_SMBUS_LEN_BYTE         1
#define I2C_SMBUS_LEN_WORD         2
#define I2C_SMBUS_LEN_CMD          1
#define I2C_SMBUS_LEN_CMD_BYTE     2
#define I2C_SMBUS_LEN_CMD_WORD     3
#define I2C_SMBUS_LEN_CMD_BLOCK    3
#define I2C_SMBUS_LEN_MAX          255
#define I2C_SMBUS_CRC_START        BIT(0)
#define I2C_SMBUS_CRC_RESTART      BIT(1)
#define I2C_SMBUS_CRC_COMMAND      BIT(4)
#define I2C_SMBUS_CRC_START_READ   BIT(5)
#define I2C_SMBUS_CRC_RESTART_READ BIT(6)

typedef int (*i2c_smbus_prepare_t)(struct i2c_kmsg *);
typedef int (*i2c_smbus_verify_t)(const struct i2c_kmsg *);

static unsigned char i2c_smbus_crc(unsigned char previous, unsigned char data)
{
    /* 在SMBUS中的PEC(CRC)的多项式为：左移CRC8=X8+X2+X1+1，即权值=0x07，故建立16字节的PEC表格 */
    static const unsigned char crc_table[16] = {
        0x00, 0x07, 0x0E, 0x09, 0x1C, 0x1B, 0x12, 0x15,
        0x38, 0x3F, 0x36, 0x31, 0x24, 0x23, 0x2A, 0x2D
    };
    unsigned char crc = 0;
    unsigned char current_data = data;

    current_data = previous ^ current_data;

    crc = (unsigned char)((crc << 4) ^ crc_table[((crc ^ current_data) >> 4) & 0x0F]); /* 位域,域宽4 */
    current_data <<= 4;                                                                /* 准备下一个位域,域宽4 */
    crc = (unsigned char)((crc << 4) ^ crc_table[((crc ^ current_data) >> 4) & 0x0F]); /* 位域,域宽4 */

    return crc;
}

static unsigned char i2c_smbus_pec(unsigned char address, unsigned char command, unsigned char flags,
                                   unsigned char old_crc, unsigned char *data, unsigned int dlen)
{
    unsigned int i;
    unsigned char crc = old_crc;

    if (flags & I2C_SMBUS_CRC_START) {
        if (flags & I2C_SMBUS_CRC_START_READ) {
            crc = i2c_smbus_crc(crc, ((unsigned char)(address << 1) | 0x1));
        } else {
            crc = i2c_smbus_crc(crc, ((unsigned char)(address << 1) | 0x0));
        }
    }

    if (flags & I2C_SMBUS_CRC_COMMAND) {
        crc = i2c_smbus_crc(crc, command);
    }

    if (flags & I2C_SMBUS_CRC_RESTART) {
        if (flags & I2C_SMBUS_CRC_RESTART_READ) {
            crc = i2c_smbus_crc(crc, ((unsigned char)(address << 1) | 0x1));
        } else {
            crc = i2c_smbus_crc(crc, ((unsigned char)(address << 1) | 0x0));
        }
    }

    for (i = 0; (i < dlen) && data; i++) {
        crc = i2c_smbus_crc(crc, data[i]);
    }

    return crc;
}

static int i2c_smbus_pec_prepare_read(struct i2c_kmsg *msg)
{
    if (!(msg->flags & I2C_KMSG_RECV_LEN)) {
        msg->rlen++;
    }

    return 0;
}

static int i2c_smbus_pec_prepare_sendbyte(struct i2c_kmsg *msg)
{
    unsigned char address = msg->addr & 0xFF;
    unsigned char flags;
    unsigned char val;

    flags = I2C_SMBUS_CRC_START;
    val = i2c_smbus_pec(address, 0x0, flags, 0x0, msg->wbuf, msg->wlen);
    msg->wbuf[msg->wlen++] = val;
    return 0;
}

static int i2c_smbus_pec_prepare_write(struct i2c_kmsg *msg)
{
    unsigned char address = msg->addr & 0xFF;
    unsigned char flags;
    unsigned char val;

    flags = I2C_SMBUS_CRC_START | I2C_SMBUS_CRC_COMMAND;
    val = i2c_smbus_pec(address, msg->wbuf[0], flags, 0x0, &msg->wbuf[1], msg->wlen - 1);
    msg->wbuf[msg->wlen++] = val;
    return 0;
}

static int i2c_smbus_pec_prepare(struct i2c_kmsg *msg)
{
    static const i2c_smbus_prepare_t routine[I2C_SMBUS_KM_MAX] = {
        NULL,                           /* quick write */
        NULL,                           /* quick read */
        i2c_smbus_pec_prepare_sendbyte, /* send byte */
        i2c_smbus_pec_prepare_read,     /* recieve byte */
        i2c_smbus_pec_prepare_write,    /* write byte */
        i2c_smbus_pec_prepare_read,     /* read byte */
        i2c_smbus_pec_prepare_write,    /* write word */
        i2c_smbus_pec_prepare_read,     /* read word */
        i2c_smbus_pec_prepare_write,    /* write block */
        i2c_smbus_pec_prepare_read,     /* read block */
        i2c_smbus_pec_prepare_read,     /* process call */
        i2c_smbus_pec_prepare_read,     /* block process call */
    };

    if (!(msg->flags & I2C_KMSG_PEC)) {
        return 0;
    }

    if (msg->protocol >= I2C_SMBUS_KM_MAX || !routine[msg->protocol]) {
        return -I2C_EUNSUPSMBUSPROTO;
    } else {
        return routine[msg->protocol](msg);
    }
}

static int i2c_smbus_pec_verify_recievebyte(const struct i2c_kmsg *msg)
{
    unsigned char address = msg->addr & 0xFF;
    unsigned char flags;
    unsigned char val;

    flags = I2C_SMBUS_CRC_START | I2C_SMBUS_CRC_START_READ;
    val = i2c_smbus_pec(address, 0x0, flags, 0x0, NULL, 0);
    val = i2c_smbus_pec(address, 0x0, 0x0, val, msg->rbuf, msg->rlen);
    return (val == msg->recvd_crc) ? 0 : -I2C_ECRC;
}

static int i2c_smbus_pec_verify_read(const struct i2c_kmsg *msg)
{
    unsigned char address = msg->addr & 0xFF;
    unsigned char flags;
    unsigned char val;

    flags = I2C_SMBUS_CRC_START | I2C_SMBUS_CRC_COMMAND |
            I2C_SMBUS_CRC_RESTART |
            I2C_SMBUS_CRC_RESTART_READ;
    val = i2c_smbus_pec(address, msg->wbuf[0], flags, 0x0, NULL, 0);
    val = i2c_smbus_pec(address, 0x0, 0x0, val, msg->rbuf, msg->rlen);
    return (val == msg->recvd_crc) ? 0 : -I2C_ECRC;
}

static int i2c_smbus_pec_verify_processcall(const struct i2c_kmsg *msg)
{
    unsigned char address = msg->addr & 0xFF;
    unsigned char flags;
    unsigned char val;

    flags = I2C_SMBUS_CRC_START | I2C_SMBUS_CRC_COMMAND;
    val = i2c_smbus_pec(address, msg->wbuf[0], flags, 0x0, &msg->wbuf[1], msg->wlen - 1);
    flags = I2C_SMBUS_CRC_RESTART | I2C_SMBUS_CRC_RESTART_READ;
    val = i2c_smbus_pec(address, 0x0, flags, val, NULL, 0);
    val = i2c_smbus_pec(address, 0x0, 0x0, val, msg->rbuf, msg->rlen);
    return (val == msg->recvd_crc) ? 0 : -I2C_ECRC;
}

static int i2c_smbus_pec_verify(struct i2c_kmsg *msg)
{
    static const i2c_smbus_verify_t routine[I2C_SMBUS_KM_MAX] = {
        NULL,                             /* quick write */
        NULL,                             /* quick read */
        NULL,                             /* send byte */
        i2c_smbus_pec_verify_recievebyte, /* recieve byte */
        NULL,                             /* write byte */
        i2c_smbus_pec_verify_read,        /* read byte */
        NULL,                             /* write word */
        i2c_smbus_pec_verify_read,        /* read word */
        NULL,                             /* write block */
        i2c_smbus_pec_verify_read,        /* read block */
        i2c_smbus_pec_verify_processcall, /* process call */
        i2c_smbus_pec_verify_processcall, /* block process call */
    };

    if (!(msg->flags & I2C_KMSG_PEC) ||
        !(msg->flags & I2C_KMSG_RD)) {
        return 0;
    }

    if (msg->protocol >= I2C_SMBUS_KM_MAX || !routine[msg->protocol]) {
        return -I2C_EUNSUPSMBUSPROTO;
    } else {
        return routine[msg->protocol](msg);
    }
}

static int i2c_smbus_prepare_quick(struct i2c_kmsg *msg)
{
    if (msg->flags & (I2C_KMSG_RD | I2C_KMSG_RECV_LEN | I2C_KMSG_PEC)) {
        return -I2C_EMSGATTR;
    }

    if (msg->wbuf || msg->wlen || msg->rbuf || msg->rlen) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_sendbyte(struct i2c_kmsg *msg)
{
    if (msg->flags & (I2C_KMSG_RD | I2C_KMSG_RECV_LEN)) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen != I2C_SMBUS_LEN_BYTE ||
        msg->rbuf || msg->rlen) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_recvbyte(struct i2c_kmsg *msg)
{
    if (!(msg->flags & I2C_KMSG_RD)) {
        return -I2C_EMSGATTR;
    }

    if (msg->flags & I2C_KMSG_RECV_LEN) {
        return -I2C_EMSGATTR;
    }

    if (msg->wbuf || msg->wlen || !msg->rbuf ||
        msg->rlen != I2C_SMBUS_LEN_BYTE) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_writebyte(struct i2c_kmsg *msg)
{
    if (msg->flags & (I2C_KMSG_RD | I2C_KMSG_RECV_LEN)) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen != I2C_SMBUS_LEN_CMD_BYTE ||
        msg->rbuf || msg->rlen) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_readbyte(struct i2c_kmsg *msg)
{
    if (!(msg->flags & I2C_KMSG_RD)) {
        return -I2C_EMSGATTR;
    }

    if (msg->flags & I2C_KMSG_RECV_LEN) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen != I2C_SMBUS_LEN_CMD ||
        !msg->rbuf || msg->rlen != I2C_SMBUS_LEN_BYTE) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_writeword(struct i2c_kmsg *msg)
{
    if (msg->flags & (I2C_KMSG_RD | I2C_KMSG_RECV_LEN)) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen != I2C_SMBUS_LEN_CMD_WORD || msg->rbuf || msg->rlen) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_readword(struct i2c_kmsg *msg)
{
    if (!(msg->flags & I2C_KMSG_RD)) {
        return -I2C_EMSGATTR;
    }

    if (msg->flags & I2C_KMSG_RECV_LEN) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen != I2C_SMBUS_LEN_CMD ||
        !msg->rbuf || msg->rlen != I2C_SMBUS_LEN_WORD) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_writeblock(struct i2c_kmsg *msg)
{
    if (msg->flags & (I2C_KMSG_RD | I2C_KMSG_RECV_LEN)) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen < I2C_SMBUS_LEN_CMD_BLOCK ||
        msg->rbuf || msg->rlen) {
        return -I2C_EMSGSMBUS;
    }

    if (msg->wlen - 2 != msg->wbuf[1]) { /* 发送消息长度减2, 对应值存放在wbuf[1] */
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_readblock(struct i2c_kmsg *msg)
{
    if (!(msg->flags & I2C_KMSG_RD)) {
        return -I2C_EMSGATTR;
    }

    if (!(msg->flags & I2C_KMSG_RECV_LEN)) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen != I2C_SMBUS_LEN_CMD ||
        !msg->rbuf || !msg->rlen) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_processcall(struct i2c_kmsg *msg)
{
    if (!(msg->flags & I2C_KMSG_RD)) {
        return -I2C_EMSGATTR;
    }

    if (msg->flags & I2C_KMSG_RECV_LEN) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen != I2C_SMBUS_LEN_CMD_WORD ||
        !msg->rbuf || msg->rlen != I2C_SMBUS_LEN_WORD) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_block_processcall(struct i2c_kmsg *msg)
{
    if (!(msg->flags & I2C_KMSG_RD)) {
        return -I2C_EMSGATTR;
    }

    if (!(msg->flags & I2C_KMSG_RECV_LEN)) {
        return -I2C_EMSGATTR;
    }

    if (!msg->wbuf || msg->wlen < I2C_SMBUS_LEN_CMD_BLOCK ||
        !msg->rbuf || !msg->rlen) {
        return -I2C_EMSGSMBUS;
    }

    if (msg->wlen - 2 != msg->wbuf[1]) { /* 发送消息长度减2, 对应值存放在wbuf[1] */
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_prepare(msg);
    }
}

static int i2c_smbus_prepare_msg(struct i2c_kmsg *msg)
{
    static const i2c_smbus_prepare_t routine[I2C_SMBUS_KM_MAX] = {
        i2c_smbus_prepare_quick,             /* quick write */
        i2c_smbus_prepare_quick,             /* quick read */
        i2c_smbus_prepare_sendbyte,          /* send byte */
        i2c_smbus_prepare_recvbyte,          /* recieve byte */
        i2c_smbus_prepare_writebyte,         /* write byte */
        i2c_smbus_prepare_readbyte,          /* read byte */
        i2c_smbus_prepare_writeword,         /* write word */
        i2c_smbus_prepare_readword,          /* read word */
        i2c_smbus_prepare_writeblock,        /* write block */
        i2c_smbus_prepare_readblock,         /* read block */
        i2c_smbus_prepare_processcall,       /* process call */
        i2c_smbus_prepare_block_processcall, /* block process call */
    };

    if (msg->flags & I2C_KMSG_DMA) {
        return -I2C_EMSGATTR;
    }

    if (!(msg->flags & I2C_KMSG_SMBUS)) {
        return -I2C_EMSGATTR;
    }

    if (msg->protocol >= I2C_SMBUS_KM_MAX || !routine[msg->protocol]) {
        return -I2C_EUNSUPSMBUSPROTO;
    }
    return (*routine[msg->protocol])(msg);
}

static int i2c_smbus_xfer_verify(struct i2c_kmsg *msg)
{
    unsigned char wlen = 0;
    unsigned char rlen = 0;

    switch (msg->protocol) {
        case I2C_SMBUS_KM_BLK_PROC_CALL:
            wlen = msg->wbuf[1];
            rlen = msg->rbuf[0];
            break;
        case I2C_SMBUS_KM_READ_BLOCK:
            rlen = msg->rbuf[0];
            break;
        default:
            break;
    }

    if (wlen + rlen > I2C_SMBUS_LEN_MAX) {
        return -I2C_EMSGSMBUS;
    } else {
        return i2c_smbus_pec_verify(msg);
    }
}

static int i2c_smbus_xfer_emulated(struct i2c_adapter *adap, struct i2c_kmsg *msg)
{
    int ret;

    ret = i2c_smbus_prepare_msg(msg);
    if (ret) {
        return ret;
    }

    ret = i2c_xfer(adap, msg);
    if (ret) {
        return ret;
    }

    return i2c_smbus_xfer_verify(msg);
}

int i2c_smbus_xfer(struct i2c_adapter *adap, struct i2c_kmsg *msg)
{
    unsigned int flags = I2C_KDEPLOY_SPEED_MODE_STD | I2C_KDEPLOY_SPEED_MODE_FAST;

    if (!(adap->deploy_flags & flags)) {
        return -EOPNOTSUPP;
    }

    if (!(adap->deploy_flags & I2C_KDEPLOY_SMBUS)) {
        return -EOPNOTSUPP;
    } else {
        return i2c_smbus_xfer_emulated(adap, msg);
    }
}
