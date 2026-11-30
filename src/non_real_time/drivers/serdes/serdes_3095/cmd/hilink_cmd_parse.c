// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: the process of hilink driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "hilink_cmd_parse.h"
#include "osal.h"

const hilink_cmd_fun g_hilink_cmd[MAX_CMD_CNT] = {
    [IOCTL_DUMP_REG] = cmd_dumpreg_process,
    [IOCTL_HILINK_INIT] = cmd_hilink_init_process,
    [IOCTL_LOOPBACK] = cmd_loopback_process,
    [IOCTL_PRBS] = cmd_prbs_process,
    [IOCTL_REG_READ_BY_ADDR] = cmd_read_reg_by_addr_process,
    [IOCTL_REG_READ_BY_NAME] = cmd_read_reg_by_name_process,
    [IOCTL_REG_WRITE_BY_ADDR] = cmd_write_reg_by_addr_process,
    [IOCTL_REG_WRITE_BY_NAME] = cmd_write_reg_by_name_process,
    [IOCTL_GET_FW_VERSION] = cmd_fw_process,
};

int hilink_cmd_process(hilink_cmd_in_s *data_in, hilink_out_s *data_out)
{
    hilink_cmd_fun cmd_fun;
    unsigned int iotype;

    if (data_in == NULL) {
        osal_printf("[hilink_cmd_process] input ptr is NULL\n");
        return -1;
    }

    iotype = data_in->cmd_type;
    if (iotype >= MAX_CMD_CNT) {
        osal_printf("%d unknown iotype[%u]\n", __LINE__, iotype);
        return -1;
    }
    cmd_fun = g_hilink_cmd[iotype];
    if (cmd_fun == NULL) {
        osal_printf("%d hilink_cmd[%u] is NULL\n", __LINE__, iotype);
        return -1;
    }
    return (int)cmd_fun(data_in, data_out);
}
