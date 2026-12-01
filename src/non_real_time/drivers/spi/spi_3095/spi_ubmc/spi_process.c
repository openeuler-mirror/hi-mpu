// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * spi module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "hispi_usr_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "lp_subsys.h"
#include "spi_drv.h"
#include "spi_api.h"

static s32 spi_cmd_std_init(unsigned long arg)
{
    dev_spi_ioctl_std_init std_init = { 0 };

    if (copy_from_user(&std_init, (void __user *)(uintptr_t)arg, sizeof(dev_spi_ioctl_std_init))) {
        LOG(LOG_ERROR, "copy_from_user spi_cmd_std_init failed");
        return -EFAULT;
    }

    return kernspi_init(&std_init);
}

static s32 spi_cmd_std_write(unsigned long arg)
{
    dev_spi_ioctl_std_write std_write = { 0 };
    u8 data_buf[TX_CMD_SIZE] = "";
    dev_spi_id spi_id;

    if (copy_from_user(&std_write, (void __user *)(uintptr_t)arg, sizeof(dev_spi_ioctl_std_write))) {
        LOG(LOG_ERROR, "copy_from_user std_write failed");
        return -EFAULT;
    }

    if ((std_write.cmd == NULL)) {
        LOG(LOG_ERROR, "cmd buf null err");
        return -EINVAL;
    }

    if ((std_write.cmd_len > TX_CMD_SIZE) || (!std_write.cmd_len)) {
        LOG(LOG_ERROR, "cmd len 0x%x err", std_write.cmd_len);
        return -EINVAL;
    }

    /* 放到异常处理完以后，避免没必要的拷贝 */
    if (copy_from_user(data_buf, std_write.cmd, std_write.cmd_len)) {
        LOG(LOG_ERROR, "spi_cmd_std_write copy_from_user data_buf failed");
        return -EFAULT;
    }

    spi_id.ctrl_id = std_write.ctrl_id;
    spi_id.cs_id = std_write.cs_id;

    return kernspi_write_data(&spi_id, data_buf, std_write.cmd_len);
}

static s32 spi_cmd_std_read(unsigned long arg)
{
    dev_spi_ioctl_std_read std_read = { 0 };
    u8 data_buf[RX_DATA_SIZE] = "";
    u8 *pdata_buf = &data_buf[0];
    u8 cmd_buf[TX_CMD_SIZE] = "";
    dev_spi_id spi_id;
    s32 ret;

    if (copy_from_user(&std_read, (void __user *)(uintptr_t)arg, sizeof(dev_spi_ioctl_std_read))) {
        LOG(LOG_ERROR, "copy_from_user std_read failed");
        return -EFAULT;
    }

    if ((std_read.cmd_len > TX_CMD_SIZE) || (!std_read.cmd_len)) {
        LOG(LOG_ERROR, "cmd len 0x%x err", std_read.cmd_len);
        return -EINVAL;
    }

    if (std_read.cmd == NULL) {
        LOG(LOG_ERROR, "cmd is null");
        return -EINVAL;
    }

    if (std_read.p_data == NULL) {
        LOG(LOG_ERROR, "p_data is null");
        return -EINVAL;
    }

    if (copy_from_user(cmd_buf, std_read.cmd, std_read.cmd_len)) {
        LOG(LOG_ERROR, "copy_from_user cmd_tmp failed");
        return -EFAULT;
    }

    spi_id.ctrl_id = std_read.ctrl_id;
    spi_id.cs_id = std_read.cs_id;

    ret = kernspi_read_data(&spi_id, &cmd_buf[0], std_read.cmd_len, pdata_buf, std_read.data_len);
    if (ret < 0) {
        LOG(LOG_ERROR, "kernspi_read_data bus 0x%x, cs 0x%x err", std_read.ctrl_id, std_read.cs_id);
        return ret;
    }

    if (copy_to_user(std_read.p_data, (void *)(&data_buf[0]), std_read.data_len)) {
        LOG(LOG_ERROR, "copy_to_user err");
        ret = -EFAULT;
    }

    return ret;
}

s32 spi_process(u32 cmd, unsigned long arg)
{
    s32 ret;

    switch (cmd) {
        case SPI_CMD_STD_INIT:
            ret = spi_cmd_std_init(arg);
            break;
        case SPI_CMD_STD_READ:
            ret = spi_cmd_std_read(arg);
            break;
        case SPI_CMD_STD_WRITE:
            ret = spi_cmd_std_write(arg);
            break;
        default:
            ret = -EINVAL;
            LOG(LOG_ERROR, "spi ioctl cmd(%u) invalid!", _IOC_NR(cmd));
            break;
    }

    return ret;
}
