// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb user api - Common definitions
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef _IPMB_USR_API_COMMON_H_
#define _IPMB_USR_API_COMMON_H_

#define DEV_IPMB_NAME "/dev/ipmb"

#define IPMB_MIN_CHANNEL 0
#define MAX_MSG_LEN      255

#define IPMB_IOC_MAGIC      'i'
#define IPMB_CMD_INIT       _IOW(IPMB_IOC_MAGIC, 0, int)
#define IPMB_CMD_READ       _IOR(IPMB_IOC_MAGIC, 1, int)
#define IPMB_CMD_WRITE      _IOWR(IPMB_IOC_MAGIC, 2, int)
#define IPMB_CMD_GET_ADDR   _IOR(IPMB_IOC_MAGIC, 3, int)
#define IPMB_CMD_SET_ADDR   _IOW(IPMB_IOC_MAGIC, 4, int)
#define IPMB_CMD_GET_STATUS _IOR(IPMB_IOC_MAGIC, 5, int)
#define IPMB_CMD_CHECK      _IOR(IPMB_IOC_MAGIC, 6, int)
#define IPMB_CMD_RESET      _IOW(IPMB_IOC_MAGIC, 7, int)
#define IPMB_CMD_SET_ENABLE _IOW(IPMB_IOC_MAGIC, 8, int)
#define IPMB_CMD_GET_ENABLE _IOR(IPMB_IOC_MAGIC, 9, int)

typedef struct {
    u32 bus;
    u32 len;
    u32 timeout_count;
    u8 *buf;
} ipmb_msg_s, *pipmb_msg;

typedef struct {
    u32 bus;
    u32 speed;
    u32 slave_addr;
} ipmb_init_s, *pipmb_init_s;

typedef struct {
    u32 bus;
    u32 slave_addr;
} ipmb_addr_s, *pipmb_addr_s;

typedef struct {
    u32 bus;
    u8 status;
} ipmb_status_s, *pipmb_status_s;

typedef struct {
    u32 bus;
    u32 enable;
} ipmb_enable_s, *pipmb_enable_s;

#endif /* _IPMB_USR_API_COMMON_H_ */