// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * mdio user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef _MDIO_USR_API_H_
#define _MDIO_USR_API_H_

#define MDIO_DEV_NAME "/dev/mdio"

#define MDIO_IOC_MAGIC 'm'

#define MDIO_CMD_WRITE _IOW(MDIO_IOC_MAGIC, 0, unsigned int)
#define MDIO_CMD_READ _IOW(MDIO_IOC_MAGIC, 1, unsigned int)
#define MDIO_CMD_WRITE45_32BIT _IOWR(MDIO_IOC_MAGIC, 2, mdio_rw45_s) /* mdio命令字, mdio写32bit数据 */
#define MDIO_CMD_READ45_32BIT _IOWR(MDIO_IOC_MAGIC, 3, mdio_rw45_s)  /* mdio命令字, mdio读32bit数据 */
#define MDIO_CMD_WRITE45 _IOWR(MDIO_IOC_MAGIC, 5, mdio_rw45_s)
#define MDIO_CMD_READ45 _IOWR(MDIO_IOC_MAGIC, 6, mdio_rw45_s)
#define MDIO_CMD_WRITE_EXT _IOWR(MDIO_IOC_MAGIC, 7, mdio_ioctl_write_ext_s)  /* mdio命令字, mdio写EXT数据 */
#define MDIO_CMD_READ_EXT _IOWR(MDIO_IOC_MAGIC, 8, mdio_ioctl_read_ext_s)  /* mdio命令字, mdio读EXT数据 */

/* Frequency configuration of the MDIO interface clock */
#define MDIO_FREQUENCE_0 0 /* 1MHz */
#define MDIO_FREQUENCE_1 1 /* 2.5MHz */
#define MDIO_FREQUENCE_2 2 /* 12.5MHz */
#define MDIO_FREQUENCE_3 3 /* 25MHz */

/* MDIO write data. The corresponding command word is MDIO_CMD_READ. */
typedef struct {
    u32 mdio_id;
    u32 phy_addr;
    u32 reg_addr;
    u32 value;
} mdio_ioctl_write_s;

/* MDIO read data. The corresponding command word is MDIO_CMD_WRITE. */
typedef struct {
    u32 mdio_id;
    u32 phy_addr;
    u32 reg_addr;
    u32 *value;
} mdio_ioctl_read_s;

/* mdio写EXT数据, 相应命令字为MDIO_CMD_WRITE_EXT */
typedef struct {
    u32 mdio_id;    /* 通道号 */
    u32 phy_addr;   /* PHY地址 */
    u32 rw_reg_1;   /* 第一次操作的寄存器地址。YT:ext_addr; RT/MAR:page_addr */
    u32 wr_value_1; /* 第一次操作写入的值。YT:reg_num; RT/MAR:page */
    u32 rw_reg_2;   /* 第二次操作的寄存器地址。YT:ext_data; RT/MAR:reg_num */
    u32 value;      /* 第二次操作写入的值，也是写入到扩展寄存器的值 */
} mdio_ioctl_write_ext_s;

/* mdio读EXT数据, 相应命令字为MDIO_CMD_READ_EXT */
typedef struct {
    u32 mdio_id;    /* 通道号 */
    u32 phy_addr;   /* PHY地址 */
    u32 rw_reg_1;   /* 第一次操作的寄存器地址。YT:ext_addr; RT/MAR:page_addr */
    u32 wr_value_1; /* 第一次操作写入的值。YT:reg_num; RT/MAR:page */
    u32 rw_reg_2;   /* 第二次操作的寄存器地址。YT:ext_data; RT/MAR:reg_num */
    u32 *value;     /* 第二次操作回读的值，也是从扩展寄存器读到的值 */
} mdio_ioctl_read_ext_s;

/* The mdio cluse45 reads and writes data. The corresponding command word is MDIO_CMD_READ. */
typedef struct {
    u32 mdio_id;
    u32 prt_addr;
    u32 dev_addr;
    u32 reg_addr;
    u32 value;
} mdio_rw45_s;

#endif