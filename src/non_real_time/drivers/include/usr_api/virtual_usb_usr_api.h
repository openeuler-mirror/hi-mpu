/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: hiusbc module user interface
 * Create: 2025-06-28
 */
#ifndef _VIRTUAL_USB_USR_API_H_
#define _VIRTUAL_USB_USR_API_H_

/* Use 'u' as magic number */
#define USB_IOC_MAGIC      'u'
#define USB_CMD_CONNECT    _IOR(USB_IOC_MAGIC, 0x1, int)
#define USB_CMD_DISCONNECT _IOR(USB_IOC_MAGIC, 0x2, int)
#define USB_CMD_READ       _IOR(USB_IOC_MAGIC, 0x3, int)
#define USB_CMD_WRITE      _IOR(USB_IOC_MAGIC, 0x4, int)
#define USB_CMD_CONN_STA_GET _IOR(USB_IOC_MAGIC, 0x5, int)

#define USB_FUNC_NUM_MAX         8

#define USB_DEVICE_DISCONNECT    0
#define USB_DEVICE_CACHED        1
#define USB_DEVICE_CONNECT       2

typedef struct {
    unsigned int usb_id;    /* 复合设备USB控制器ID */
    unsigned int func_id;   /* 选择复合设备指定功能 */
    unsigned char *buf;     /* 读取/写入数据的缓冲区指针 */
    unsigned int len;       /* 读取/写入数据的长度 */
    unsigned int timeout;   /* 该次读/写请求对应的超时值，单位为us的等待时间，范围[100, 10000] */
    unsigned char overflow; /* 读取/写入数据溢出标记 */
    unsigned char splited;  /* 读取/写入数据分片标记 */
    unsigned short res1;    /* 保留字段，用于扩展 */
    int result;             /* 读取/写入操作结果返回值 */
} USB_COMP_BUFFER_S;

typedef struct {
    unsigned int usb_id;                    /* 复合设备USB控制器ID */
    unsigned int fn_cnt;                    /* 复合设备功能数，最多支持8个 */
    unsigned int fn_list[USB_FUNC_NUM_MAX]; /* 复合设备功能列表数组 */
} USB_COMP_CONNECT_S;

typedef struct {
    unsigned int usb_id;                    /* 复合设备USB控制器ID */
    unsigned int conn_state;                /* USB_DEVICE_xxx */
    unsigned int fn_cnt;                    /* 复合设备功能数，最多支持8个 */
    unsigned int fn_list[USB_FUNC_NUM_MAX]; /* 复合设备功能列表数组 */
} USB_DEV_STATE_S;

#endif
