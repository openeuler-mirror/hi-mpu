// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: Block Transfer adapter Driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef BT_ADAPTER_H
#define BT_ADAPTER_H

typedef struct {
    s32 (*init) (void *);
    s32 (*exit) (void *);
    s32 (*read) (void *, char __user *, size_t, u32);
    s32 (*write) (void *, const char *, u32, u32);
    void (*set_atn) (void *, u8);
} bt_adapter_ops_s;

#pragma pack(1)
typedef struct {
    u32 timeout;
    char *buffer;
    u32 len;
    u32 id;
} bt_xfer_buf_s;
#pragma pack()

typedef struct {
    u32 group_id;
    u32 bt_type;
    struct device *dev;
    cdev_st bt_cdev;
    bt_adapter_ops_s ops;
    u32 priv_count;
    void **priv; /* BT private */
    void *bus;   /* BT bus */
} bt_dev_s;

/* User API */
s32 bt_adapter_init(bt_dev_s *dev, unsigned long arg);
s32 bt_adapter_exit(bt_dev_s *dev, unsigned long arg);
s32 bt_adapter_write(bt_dev_s *dev, unsigned long arg);
s32 bt_adapter_read(bt_dev_s *dev, unsigned long arg);
s32 bt_adapter_async_notify(bt_dev_s *dev, unsigned long arg);
#endif