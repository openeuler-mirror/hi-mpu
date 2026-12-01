// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport user api
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#ifndef __HISPORT_USR_API_H__
#define __HISPORT_USR_API_H__

#define DEV_HISPORT_NAME "hisport"
#define HIS_IOC_MAGIC  'b'
#define HIS_CMD_INIT              _IOW(HIS_IOC_MAGIC, 0x00, hisport_init_s)
#define HIS_CMD_I2C_STREAM_READ   _IOWR(HIS_IOC_MAGIC, 0x01, hisport_i2c_info)
#define HIS_CMD_I2C_STREAM_WRITE  _IOWR(HIS_IOC_MAGIC, 0x02, hisport_i2c_info)
#define HIS_CMD_SPI_STREAM_READ   _IOWR(HIS_IOC_MAGIC, 0x03, hisport_spi_info)
#define HIS_CMD_SPI_STREAM_WRITE  _IOWR(HIS_IOC_MAGIC, 0x04, hisport_spi_info)
#define HIS_CMD_OEM_STREAM_READ   _IOWR(HIS_IOC_MAGIC, 0x05, hisport_oem_info)
#define HIS_CMD_OEM_STREAM_WRITE  _IOWR(HIS_IOC_MAGIC, 0x06, hisport_oem_info)
#define HIS_CMD_JTAG_SAMPLE_READ  _IOWR(HIS_IOC_MAGIC, 0x07, hisport_jtag_r_info)
#define HIS_CMD_JTAG_SAMPLE_WRITE _IOWR(HIS_IOC_MAGIC, 0x08, hisport_jtag_w_info)
#define HIS_CMD_GPIO_SAMPLE_READ  _IOWR(HIS_IOC_MAGIC, 0x09, hisport_gpio_r_info)
#define HIS_CMD_GPIO_SAMPLE_WRITE _IOWR(HIS_IOC_MAGIC, 0x0A, hisport_gpio_w_info)
#define HIS_CMD_INT_READ          _IOWR(HIS_IOC_MAGIC, 0x0B, int_message)
#define HIS_CMD_INIT_CONNECT      _IOWR(HIS_IOC_MAGIC, 0x0C, u32)
#define HIS_CMD_MCTP_STREAM_READ  _IOWR(HIS_IOC_MAGIC, 0x0D, hisport_mctp_info)
#define HIS_CMD_MCTP_STREAM_WRITE _IOWR(HIS_IOC_MAGIC, 0x0E, hisport_mctp_info)

#endif // __HISPORT_USR_API_H__