// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * none
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef __DDR_MEMMAP_LEVEL1_BOOT_TIME_H__
#define __DDR_MEMMAP_LEVEL1_BOOT_TIME_H__

/***********************************************************************************************/
/***************                DDR ADDR DEFINE BOOT TIME                   ********************/
/***********************************************************************************************/
#define DDR_BOOT_ADDR               (0x8dc00000)
#define DDR_BOOT_SIZE               (0x38e00000) /* 0x8dc00000, 910MB, linux run space, boot time use this space */

/* BMC DATA IN DDR ADDR */
#define DDR_COPFW_CODE_DATA_ADDR    (DDR_BOOT_ADDR)
#define DDR_COPFW_CODE_DATA_SIZE    (0x00FF0000) /* 0x8dc00000, 16MB, saving code data and header, */
#define DDR_COPFW_HDR_SIZE          (0x00010000) /* for l1fw verify coprocessor fw and boot */

#define DDR_OS_DTB_DATA_ADDR        (DDR_RTOS_ADDR)
#define DDR_OS_DTB_DATA_SIZE        (0x00080000) /* 0x98400000, 512KB, saving dtb data, l1fw not care */

#define DDR_OS_KERNEL_DATA_ADDR     (DDR_OS_DTB_DATA_ADDR + DDR_OS_DTB_DATA_SIZE)
#define DDR_OS_KERNEL_DATA_SIZE     (0x01200000) /* 0x98480000, 18MB, saving kernel data, l1fw not care */

#define DDR_OS_INITRD_RSV_DATA_ADDR (DDR_OS_KERNEL_DATA_ADDR + DDR_OS_KERNEL_DATA_SIZE)
#define DDR_OS_INITRD_RSV_DATA_SIZE (0x3c00000) /* 0x99680000, 60MB, saving initrd uncompress data, l1fw not care */

#define DDR_OS_INITRD_DATA_ADDR     (DDR_OS_INITRD_RSV_DATA_ADDR + DDR_OS_INITRD_RSV_DATA_SIZE)
#define DDR_OS_INITRD_DATA_SIZE     (0x01C00000) /* 0x9d280000, 28MB, saving initrd data, l1fw not care */

#define DDR_EXT4_IMG_ADDR           (0xc0000000) /* 0xc0000000, 782M, saving ext4 rootfs, uses to l1fw verify */
#define DDR_EXT4_IMG_SIZE           (0x30E00000)

#define DDR_EXT4_IMG_RSV_ADDR       (0xa4000000) /* 0xc0000000 - 64M - 384M */
#define DDR_EXT4_IMG_RSV_SIZE       (0x18000000) /* 0xa4000000, 384M */

/* bmc data reserved before bmc run, for l0/l1/hiboot/rootfs upgrade verify & recovery & sync */
#define DDR_L0FW_ADDR               (DDR_OS_INITRD_DATA_ADDR)
#define DDR_L0FW_SIZE               (0x00040000) /* 256KB for L0FW */
#define DDR_L0FW_HDR_SIZE           (0x8000)

#define DDR_L1FW_ADDR               (DDR_L0FW_ADDR + DDR_L0FW_SIZE)
#define DDR_L1FW_SIZE               (0x00140000) /* 1280KB for L1FW */
#define DDR_L1FW_HDR_SIZE           (0xa4000)    /* include extend section size */

#define DDR_HIBOOT_HDR_ADDR         (DDR_L1FW_ADDR + DDR_L1FW_SIZE)
#define DDR_BOOT_RECOVERY_SIZE      (0x00200000) /* 2MB for hiboot, verify only use hdr; recovery use whole space */
#define DDR_HIBOOT_HDR_SIZE         (0x00010000)

#define DDR_ROOTFS_HDR_ADDR         (DDR_HIBOOT_HDR_ADDR + DDR_BOOT_RECOVERY_SIZE)
#define DDR_ROOTFS_HDR_SIZE         (0x00040000) /* 256KB for rootfs header */

#define DDR_GUEST_INFO_ADDR         (DDR_ROOTFS_HDR_ADDR + DDR_ROOTFS_HDR_SIZE)
#define DDR_GUEST_INFO_SIZE         (0x00040000) /* 256KB for guest info */
#define DDR_GUEST_INFO_HDR_SIZE     (0x00008000)

#define DDR_RECOVERY_ADDR           (DDR_EXT4_IMG_ADDR)
#define DDR_RECOVERY_SIZE           (DDR_EXT4_IMG_SIZE)

#define DDR_MEMMAP_LEVEL1_BOOT_TIME_END 1

#endif // __DDR_MEMMAP_LEVEL1_BOOT_TIME_H__