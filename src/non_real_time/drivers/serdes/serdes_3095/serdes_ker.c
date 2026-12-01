// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: msg secure m3 files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */


#include "comm_knl_api.h"
#include "chip_data.h"
#include "hilink_software_init.h"
#include "hilink_cmd_parse.h"
#include "chip_subctrl_reg_data_comm.h"
#include "hilink_api.h"
#include "hilink_fw_data_h10.h"
#include "hilink_fw_data_h25.h"
#include "serdes_ker.h"

static serdes_device_info_s *g_serdes_device_info = NULL;
void __iomem *g_chip_serdes_base_addr[CHIP_SERDES_ALL_MACRO_NUM];
/* save memory define */
void __iomem *g_host_subctrl_base = NULL;
void __iomem *g_hp_subctrl_base = NULL;
void __iomem *g_sysctrl_base = NULL;
void __iomem *g_hp_usb_pcs_base = NULL;
void __iomem *g_host_usb_pcs_base = NULL;
u32 g_serdes_probe_status = 0;

static s32 serdes_user_data_check(SERDES_MODULE_CMD_S *user_cmd)
{
    if (user_cmd->s_buff == NULL) {
        LOG(LOG_ERROR, "tx_buffer NULL error");
        return -EFAULT;
    }

    if (user_cmd->r_buff == NULL) {
        LOG(LOG_ERROR, "rx_buffer NULL error");
        return -EFAULT;
    }

    if (user_cmd->s_len != sizeof(hilink_cmd_in_s)) {
        LOG(LOG_ERROR, "serdes cmd s_len error:%u", user_cmd->s_len);
        return -EFAULT;
    }

    if (user_cmd->r_len < sizeof(hilink_out_s)) {
        LOG(LOG_ERROR, "serdes cmd r_len error:%u", user_cmd->r_len);
        return -EFAULT;
    }

    return 0;
}

static long serdes_ioctl(struct file *file, u32 cmd, unsigned long buf)
{
    SERDES_MODULE_CMD_S serdes_cmd = { 0 };
    hilink_cmd_in_s data_in = { 0 };
    hilink_out_s *data_out;
    s32 ret = 0;

    if (!g_serdes_probe_status) {
        LOG(LOG_ERROR, "serdes driver probe fail!");
        return -EIO;
    }

    mutex_lock(&g_serdes_device_info->lock);
    if (copy_from_user(&serdes_cmd, (void *)(uintptr_t)buf, sizeof(SERDES_MODULE_CMD_S))) {
        LOG(LOG_ERROR, "serdes_module_cmd copy_from_user err");
        ret = -EFAULT;
        goto unlock_exit;
    }

    ret = serdes_user_data_check(&serdes_cmd);
    if (ret != 0) {
        goto unlock_exit;
    }

    if (copy_from_user(&data_in, (void *)(serdes_cmd.s_buff), serdes_cmd.s_len)) {
        LOG(LOG_ERROR, "hilink_cmd_in copy_from_user err");
        ret = -EFAULT;
        goto unlock_exit;
    }

    data_out = (hilink_out_s *)kzalloc(sizeof(hilink_out_s), GFP_KERNEL);
    if (!data_out) {
        LOG(LOG_ERROR, "serdes data_out kzalloc err");
        ret = -ENOMEM;
        goto unlock_exit;
    }

    if (copy_from_user(data_out, (void *)(serdes_cmd.r_buff), SERDES_OUT_HEADER_SIZE)) {
        LOG(LOG_ERROR, "hilink_out header copy_from_user err");
        ret = -EFAULT;
        goto err_exit;
    }

    ret = hilink_cmd_process(&data_in, data_out);
    if (ret != 0) {
        LOG(LOG_ERROR, "hilink_cmd_process exec err:%d", ret);
        data_out->ret_val = ret;
    }

    if (data_out->result_offset > sizeof(data_out->out_str)) {
        LOG(LOG_ERROR, "result_offset oversize:%u", data_out->result_offset);
        ret = -EFAULT;
        goto err_exit;
    }

    if (copy_to_user((void *)(serdes_cmd.r_buff), data_out, SERDES_OUT_HEADER_SIZE + data_out->result_offset) != 0) {
        LOG(LOG_ERROR, "hilink_out header copy_to_user err");
        ret = -EFAULT;
        goto err_exit;
    }

err_exit:
    kfree(data_out);
unlock_exit:
    mutex_unlock(&g_serdes_device_info->lock);
    return ret;
}

static const struct file_operations g_serdes_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = serdes_ioctl,
};

static void serdes_iounmap(void)
{
    u32 i;

    for (i = 0; i < CHIP_SERDES_ALL_MACRO_NUM; i++) {
        if (g_chip_serdes_base_addr[i]) {
            iounmap(g_chip_serdes_base_addr[i]);
            g_chip_serdes_base_addr[i] = NULL;
        }
    }

    if (g_host_subctrl_base) {
        iounmap(g_host_subctrl_base);
        g_host_subctrl_base = NULL;
    }

    if (g_hp_subctrl_base) {
        iounmap(g_hp_subctrl_base);
        g_hp_subctrl_base = NULL;
    }

    if (g_sysctrl_base) {
        iounmap(g_sysctrl_base);
        g_sysctrl_base = NULL;
    }

    if (g_hp_usb_pcs_base) {
        iounmap(g_hp_usb_pcs_base);
        g_hp_usb_pcs_base = NULL;
    }

    if (g_host_usb_pcs_base) {
        iounmap(g_host_usb_pcs_base);
        g_host_usb_pcs_base = NULL;
    }

    return;
}

static s32 serdes_iomap(struct device_node *node)
{
    u32 i;

    for (i = 0; i < CHIP_SERDES_ALL_MACRO_NUM; i++) {
        g_chip_serdes_base_addr[i] = of_iomap(node, i);
        if (!g_chip_serdes_base_addr[i]) {
            LOG(LOG_ERROR, "macro[%u] base addr ioremap failed", i);
            goto err_exit;
        }
    }

    g_host_subctrl_base = ioremap(HOST_SUBCTRL_BASE, HOST_REG_SIZE);
    if (g_host_subctrl_base == NULL) {
        LOG(LOG_ERROR, "g_host_subctrl_base ioremap failed");
        goto err_exit;
    }

    g_hp_subctrl_base = ioremap(HP_SUBCTRL_BASE, HP_REG_SIZE);
    if (g_hp_subctrl_base == NULL) {
        LOG(LOG_ERROR, "g_hp_subctrl_base ioremap failed");
        goto err_exit;
    }

    g_sysctrl_base = ioremap(SYSCTRL_BASE, SYS_REG_SIZE);
    if (g_sysctrl_base == NULL) {
        LOG(LOG_ERROR, "g_sysctrl_base ioremap failed");
        goto err_exit;
    }

    g_hp_usb_pcs_base = ioremap(HP_USB3_PCS_BASE, USB3_PCS_REG_SIZE);
    if (g_hp_usb_pcs_base == NULL) {
        LOG(LOG_ERROR, "g_hp_usb_pcs_base ioremap failed");
        goto err_exit;
    }

    g_host_usb_pcs_base = ioremap(HOST_USB3_PCS_BASE, USB3_PCS_REG_SIZE);
    if (g_host_usb_pcs_base == NULL) {
        LOG(LOG_ERROR, "g_host_usb_pcs_base ioremap failed");
        goto err_exit;
    }

    return 0;

err_exit:
    serdes_iounmap();
    return -EIO;
}

static s32 serdes_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    s32 ret;

    g_serdes_device_info = (serdes_device_info_s *)kzalloc(sizeof(serdes_device_info_s), GFP_KERNEL);
    if (g_serdes_device_info == NULL) {
        LOG(LOG_ERROR, "g_serdes_device_infokzalloc failed.");
        return -ENOMEM;
    }

    mutex_init(&g_serdes_device_info->lock);

    ret = serdes_iomap(node);
    if (ret) {
        goto exit1;
    }

    chip_serdes_software_init(0x1);

    ret = comm_init_dev(&g_serdes_device_info->serdes_dev, &g_serdes_fops, DEV_SERDES_NAME);
    if (ret != 0) {
        LOG(LOG_ERROR, "serdes comm_init failed(%d)!", ret);
        goto exit2;
    }

    g_serdes_probe_status = 1; /* probe success, export symbol function is valid */

    return 0;

exit2:
    serdes_iounmap();

exit1:
    if (g_serdes_device_info) {
        kfree(g_serdes_device_info);
        g_serdes_device_info = NULL;
    }

    return ret;
}

static int serdes_remove(struct platform_device *pdev)
{
    if (g_serdes_device_info) {
        /* 字符设备清除 */
        comm_cleanup_dev(&g_serdes_device_info->serdes_dev);

        kfree(g_serdes_device_info);
        g_serdes_device_info = NULL;
    }

    serdes_iounmap();

    LOG(LOG_INFO, "serdes remove ok!");

    return 0;
}

static const struct of_device_id g_serdes_match[] = {
    { .compatible = "hisilicon, hisi-serdes" }, {}
};

static struct platform_driver g_serdes_driver = {
    .driver = {
        .name = SERDES_MODULE_DEVNAME,
        .of_match_table = g_serdes_match,
    },

    .probe = serdes_probe,
    .remove = serdes_remove,
};
module_platform_driver(g_serdes_driver);

EXPORT_SYMBOL(chip_serdes_set_loopback);
EXPORT_SYMBOL(chip_serdes_macro_init);
EXPORT_SYMBOL(chip_serdes_lane_reset);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("serdes driver");