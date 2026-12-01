// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Definitions for i2c API.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __I2C_API_H__
#define __I2C_API_H__

#include "i2c_usr_api.h"
#include "i2c_platform.h"

#define I2C_MAX_DEV_COUNT 1024

#define I2C_HZ_TO_KHZ 1000

#define I2C_7BIT_MAX_ADDR 0x7F
#define I2C_7BIT_ADDR_MASK I2C_7BIT_MAX_ADDR
#define I2C_10BIT_MAX_ADDR 0x3FF
#define I2C_10BIT_ADDR_MASK I2C_10BIT_MAX_ADDR

#define I2C_RX_FIFO_DEPTH_MAX  128
#define I2C_RSERVED_EXTERN_LEN 4 /* 读写buffer的扩展保留长度(4*u8), 目前使用了1个u8长度用于smbus的crc校验 */

#define I2C_SLAVE_RD_WAITTIME_MIN      3000  /* ms */
#define I2C_SLAVE_CLK_STRECH_TIME_MIN  10    /* ms */
#define I2C_SLAVE_CLK_STRECH_TIME_MAX  3000  /* ms */
#define I2C_SLAVE_WAIT_STOP_TIME_MAX   3000  /* ms */
#define I2C_DEPLOY_SLAVE_LEN_MAX       0x100000
#define I2C_HANGUP_HANDLE_CLK_COUNT    10

#define I2C_SS_SCL_HCNT_MIN_WIDTH    0xFA0
#define I2C_SS_SCL_LCNT_MIN_WIDTH    0x125C
#define I2C_FS_SCL_HCNT_MIN_WIDTH    0x258
#define I2C_FS_SCL_LCNT_MIN_WIDTH    0x514
#define I2C_SS_SCL_HCNT_TF    0xFA
#define I2C_SS_SCL_LCNT_TF    0xDC
#define I2C_FS_SCL_HCNT_TF    0x10E
#define I2C_FS_SCL_LCNT_TF    0xE6

enum i2c_error_type {
    I2C_EDEFAULT = 1000,
    I2C_EDIINVAL,
    I2C_ENOALGO,
    I2C_EMEMSET,
    I2C_EMEMCPY,
    I2C_EREVOCATION,
    I2C_EFORCE,
    I2C_ENOSLAVEMEM,
    I2C_ESLAVESCOPE,
    I2C_ENOADAP,
    I2C_EMSG,
    I2C_EMSGATTR,
    I2C_EMSGWORBUF,
    I2C_EMSGNORBUF,
    I2C_EMSGRCVLEN,
    I2C_ECPYTOUSR,
    I2C_ECPYFROMUSR,
    I2C_EBADCMDSIZE,
    I2C_ENOTSUPSPEED,
    I2C_EDMAMAP,
    I2C_EDMACONFIG,
    I2C_EDMAWAIT,
    I2C_EDMAZEROWRITE,
    I2C_ENOSLAVETYPE,
    I2C_ENOSLAVE,
    I2C_EIRQ,
    I2C_EIOCONFIG,
    I2C_ECRC,
    I2C_EUNSUPSMBUSPROTO,
    I2C_EMSGSMBUS,
    I2C_EXFER,
    I2C_EADDRESS,
    I2C_ENONEWMSG,
    I2C_EMSGEXISTED,
    I2C_ESLAVENAME,
};

enum {
    I2C_SMBUS_KM_WRITE_QUICK = 0,
    I2C_SMBUS_KM_READ_QUICK,
    I2C_SMBUS_KM_SEND_BYTE,
    I2C_SMBUS_KM_RECEIVE_BYTE,
    I2C_SMBUS_KM_WRITE_BYTE,
    I2C_SMBUS_KM_READ_BYTE,
    I2C_SMBUS_KM_WRITE_WORD,
    I2C_SMBUS_KM_READ_WORD,
    I2C_SMBUS_KM_WRITE_BLOCK,
    I2C_SMBUS_KM_READ_BLOCK,
    I2C_SMBUS_KM_PROC_CALL,
    I2C_SMBUS_KM_BLK_PROC_CALL,
    I2C_SMBUS_KM_MAX,
};

#define I2C_KMSG_RD       0x0001 /* 需要从总线接收消息 */
#define I2C_KMSG_SMBUS    0x0002 /* 发送的消息是SMBus消息 */
#define I2C_KMSG_TEN      0x0010 /* 消息目的地址是10bit地址 */
#define I2C_KMSG_RECV_LEN 0x0400 /* 接收消息的长度需要由从器件返回 */
#define I2C_KMSG_PEC      0x0800 /* 需要驱动执行PEC错误检测 */
#define I2C_KMSG_DMA      0x8000 /* 使用DMA方式传输数据 */

struct i2c_kmsg {
    unsigned short addr;    /* 消息目的地址 */
    unsigned short flags;   /* 消息属性 */
    unsigned char protocol; /* SMBus消息协议号，仅smbus消息时该字段有效 */
    unsigned char recvd_crc;
    unsigned char quick_cmd;
    unsigned char quick_write;
    unsigned int retries;  /* 通信失败后，若具备重传条件，重传次数 */
    unsigned long timeout; /* 消息收发超时时间，以jiffies为单位 */
    unsigned int cmd_len;
    unsigned int outstanding;
    unsigned int rcnt;
    unsigned int wcnt;
    unsigned int wlen;   /* 消息发送长度 */
    unsigned char *wbuf; /* 消息发送缓存 */
    unsigned int rlen;   /* 具有I2C_KMSG_RECV_LEN标识时表示消息接收buffer长度，
                            否则表示想要接收的消息的长度 */
    unsigned char *rbuf; /* 消息接收缓存 */
    unsigned char recv_len_wait_cnt; /* I2C_KMSG_RECV_LEN模式下等待收到长度的次数 */
};

#define I2C_KDEPLOY_SLAVE           BIT(0) /* 总线初始化为Slave */
#define I2C_KDEPLOY_MASTER          BIT(1) /* 总线初始化为Master */
#define I2C_KDEPLOY_SM_MASK         (I2C_KDEPLOY_SLAVE | I2C_KDEPLOY_MASTER)
#define I2C_KDEPLOY_SPEED_MODE_STD  BIT(2) /* 总线初始化为标准速率模式(100k) */
#define I2C_KDEPLOY_SPEED_MODE_FAST BIT(3) /* 总线初始化为快速速率模式(400k) */
#define I2C_KDEPLOY_SPEED_MODE_HIGH BIT(4) /* 总线初始化为高速速率模式(3400k) */
#define I2C_KDEPLOY_SPEED_MODE_MASK (I2C_KDEPLOY_SPEED_MODE_STD |  \
                                     I2C_KDEPLOY_SPEED_MODE_FAST | I2C_KDEPLOY_SPEED_MODE_HIGH)
#define I2C_KDEPLOY_SLV_ADDR_MODE_10BIT BIT(6) /* 总线初始化为slave时，使用10bit地址 */
#define I2C_KDEPLOY_SLV_TYPE_EEPROM     BIT(7) /* 总线初始化为slave时，将控制器初始化为eeprom slave */
#define I2C_KDEPLOY_SMBUS           BIT(8) /* 总线初始化时，初始化为支持smbus的模式 */
#define I2C_KDEPLOY_FORCE           BIT(9) /* 强制初始化总线，不管之前是否初始化过 */
#define I2C_KDEPLOY_SLV_TYPE_SMBUS  I2C_KDEPLOY_SMBUS
#define I2C_KDEPLOY_SLV_TYPE_MASK   (I2C_KDEPLOY_SLV_TYPE_EEPROM | I2C_KDEPLOY_SLV_TYPE_SMBUS)

struct i2c_kdepl {
    unsigned long flags;          /* 初始化属性 */
    unsigned int sda_hold;        /* SDA信号hold延迟周期数 */
    unsigned int sda_hold_ratio;  /* SDA信号hold延迟周期数对低电平周期数的百分比 */
    unsigned int scl_high;        /* SCL 高电平周期数 */
    unsigned int scl_low;         /* SCL 低电平周期数 */
    unsigned int scl_low_timeout; /* SCL 低电平周期数 */
    unsigned int sda_low_timeout; /* SDL 低电平超时周期数 */
    unsigned long slave_dlen;     /* 总线初始化为slave时，控制器使用的内存的长度，单位字节，必须是8的整数倍 */
    unsigned short clk_strech_timeout; /* slave时钟延展最长时间 */
    unsigned short slave_address; /* 总线初始化为slave时，控制器的地址 */
};

extern void i2c_destroy(void *arg);
extern int i2c_reset(unsigned int drv_id);
extern int i2c_clk_operate(unsigned int drv_id, unsigned int code);
extern int i2c_revocation(unsigned int drv_id);
extern void i2c_revocation_all(void);
extern int i2c_deploy(unsigned int drv_id, const char *algo_name, struct i2c_kdepl *deploy);
extern int i2c_transaction(unsigned int drv_id, struct i2c_kmsg *msg);
extern int i2c_acquire_mode(unsigned int drv_id, unsigned int *mode);
extern int i2c_slave_write_cache(i2c_slave_cache_rdwr *rdwr);
extern int i2c_slave_read_cache(i2c_slave_cache_rdwr *rdwr);
extern int i2c_slave_set_err_code(struct i2c_slave_err_code *err_code);
extern unsigned int i2c_random(void);

extern int i2c_platdrv_init(void *arg, unsigned int *i2c_index);
extern void i2c_platdrv_part_destroy(struct platform_device *pdev, unsigned int i2c_index);
extern void i2c_platdrv_destroy(void *arg);
extern unsigned int i2c_platdrv_random(void);
extern void *i2c_platdrv_mem_calloc(unsigned int mtype, int len);
extern void i2c_platdrv_mem_free(unsigned int mtype, const void *ptr);
extern unsigned long i2c_platdrv_clk_hz(void);
extern void i2c_platdrv_udelay(unsigned int delay);

#endif /* __I2C_API_H__ */
