// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon I3C master user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef I3C_USR_API_H
#define I3C_USR_API_H

#define I3C_CMD_MAGIC 'i'
#define I3C_CMD_INIT          _IOW(I3C_CMD_MAGIC, 0, dev_i3c_ioctl_init)
#define I3C_CMD_MSG_XFER      _IOW(I3C_CMD_MAGIC, 1, dev_i3c_ioctl_msg_xfer)
#define I2C_CMD_MSG_XFER      _IOW(I3C_CMD_MAGIC, 3, dev_i2c_ioctl_msg_xfer)
#define I3C_CMD_CCC_XFER      _IOW(I3C_CMD_MAGIC, 4, dev_ccc_ioctl_xfer)
#define I3C_CMD_QUERY         _IOW(I3C_CMD_MAGIC, 5, dev_i3c_ioctl_query)
#define I3C_CMD_DEL_PID_ADDR  _IOW(I3C_CMD_MAGIC, 6, dev_i3c_ioctl_del)

#define I3C_CMD_CCC_ENTDAA        0x7
#define I3C_CMD_CCC_SETAASA       0x29
#define I3C_CMD_CCCDIRECT_GETPID  0x8d
#define I3C_CMD_CCC_CPLD_WRITE    0x96
#define RDRW_IOCTL_MAX_MSGS       128

#define I3C_MASTER_NUM 12
#define I3C_MAX_DEVS 11        /* 一个I3C master最多支持11个slave设备 */

enum i3c_ccc_rw {
    I3C_CCC_RW_WRITE,
    I3C_CCC_RW_READ
};

typedef struct {
    u8 dev_id;
    u8 i2c_flag;            /* 是否包含i2c设备 */
    u32 i2c_scl_rate;       /* i2c频率 */
    u32 i3c_scl_od_rate;    /* i3c的od频率 */
    u32 i3c_scl_od_hcnt;    /* i3c od高电平count数 */
    u32 i3c_scl_pp_rate;    /* i3c的pp频率 */
    u32 i3c_scl_pp_hcnt;    /* i3c pp高电平count数 */
} dev_i3c_ioctl_init;

typedef struct {
    u32 dev_id;
    u16 addr;
    u16 resv;
    u32 nxfer;                  /* number of i3c_priv_xfer */
    struct i3c_priv_xfer *xfer; /* pointers to i3c_priv_xfer */
} dev_i3c_ioctl_msg_xfer;

typedef struct {
    struct i2c_msg *msgs;   /* pointers to i2c_msgs */
    u32 nmsgs;              /* number of i2c_msgs */
    u32 dev_id;             /* I3C 设备id */
} dev_i2c_ioctl_msg_xfer;

typedef struct {
    u32 dev_id;
    u32 cmd;
    u32 len;
    u8 rw;
    u8 addr;
    u8 resv[2];
    void *data;
} dev_ccc_ioctl_xfer;

typedef struct {
    u32 wlen;
    u32 rlen;
    u8 *wdata;
    u8 *rdata;
} dev_i3c_ccc_cpld_info;

typedef struct {
    u8 dev_id;
    u8 num;                    /* 返回查询到的个数 */
    u8 dyn_addr[I3C_MAX_DEVS]; /* 一个I3C master最多支持11个slave设备 */
    u8 resv[3];
    u64 pid[I3C_MAX_DEVS];
} dev_i3c_ioctl_query;

typedef struct {
    u32 dev_id;
    u32 addr;
} dev_i3c_ioctl_del;

typedef struct i3c_entdaa_info {
    u8 assign_addr;  /* 用户需要分配的地址，为0时表示驱动自定义 */
    u8 rsp_code;     /* 表示动态地址分配的结果，成功 or NACK, NACK的时候api也返回0，表示器件都已分配完成 */
    u8 rsv[2];
    u64 pid;         /* 分配动态地址的pid */
} i3c_entdaa_info_s;

/* i3c_entdaa_info_s的resp_code枚举 */
enum {
    I3C_ENTDAA_SUCCESS = 0,
    I3C_ENTDAA_NACK = 1,
};
#endif /* I3C_USR_API_H */
