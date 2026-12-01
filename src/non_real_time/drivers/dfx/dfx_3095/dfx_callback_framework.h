// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx callback framework interface header.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */
#ifndef DFX_CALLBACK_FRAMEWORK_H
#define DFX_CALLBACK_FRAMEWORK_H

#define DFX_MODULE_NAME_SIZE 32
#define DFX_MODULE_SIZE 128

typedef enum {
    DFX_LASTWORD_TPYE,
    DFX_INFODUMP_TYPE,
    DFX_TYPE_SIZE,
} dfx_callback_type_e;

typedef struct {
    char module_name[DFX_MODULE_NAME_SIZE];
    u32 registered;
    void (*callback)(void *);
    void *arg;
} dfx_callback_info_s;

typedef struct {
    dfx_callback_info_s callback_info[DFX_MODULE_SIZE];
} dfx_callback_mgn_s;

/* 内部注册/解注册/回调函数均不加锁, 由内部使用者根据场景加锁, 保证并发安全 */
s32 dfx_callback_register(u32 dfx_type, const char *module_name, u32 module_idx, void (*dfx_func)(void *), void *arg);
void dfx_callback_unregister(u32 dfx_type, u32 module_idx);
void dfx_callback_process(u32 dfx_type, u32 module_idx);
#endif