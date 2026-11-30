// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Header file of the firmware_loader driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */


#ifndef __FIRMWARE_LOADER_H__
#define __FIRMWARE_LOADER_H__

#include <linux/mutex.h>
#include <linux/ioctl.h>

#define FIRMWARE_LOADER_MODULE_NAME   \
    ((comm_hibmc_get_chip_version() == CHIP_HI1712) ? "[linx170_loader]" : "[m3_loader]")
#define FIRMWARE_LOADER_DEV_NAME_LEN  32
#define FIRMWARE_PHYS_LOAD_ADDR       ((comm_hibmc_get_chip_version() == CHIP_HI1712) ? 0x84c00000 : 0x08100000)
#define FIRMWARE_LOAD_SIZE            0x30000
#define FIRMWARE_BIN_MAX_SIZE         0x30000
#define FIRMWARE_DFX_DATA_SIZE        1024

#define FIRMWARE_LOADER_IOC_MAGIC     ((comm_hibmc_get_chip_version() == CHIP_HI1712) ? 'l' : 'm')
#define FIRMWARE_LOADER_IOCTL         _IOW(FIRMWARE_LOADER_IOC_MAGIC, 0, struct firmware_loader_ctrl)

#define M3_START           0
#define M3_STOP            1
#define M3_DFX             2
#define M3_RESET           3
#define M3_SRST_REQ        4
#define M3_RESET_DREQ      5
#define LINX170_START      6
#define LINX170_RESET      7

struct firmware_firmware {
    u8 *firmware_data; /* firmware binary data */
    u32 firmware_len;    /* firmware len */
};

struct firmware_dfx {
    u32 dfx_code;
    u32 dfx_code_ret;
    u8 dfx_data[FIRMWARE_DFX_DATA_SIZE];
};

typedef union {
    struct firmware_firmware firmware;
    struct firmware_dfx dfx;
} firmware_ioctl_args;

struct firmware_loader_ctrl {
    u32 opcode; /* 0: start 1: stop 2: dfx */
    firmware_ioctl_args args;
};

struct firmware_loader {
    cdev_st *cdev;
    u8 cdev_name[FIRMWARE_LOADER_DEV_NAME_LEN];
    u32 phys_load_addr;
    u8 *virt_load_addr;
    u32 load_len;
    struct mutex lock;
};

#endif