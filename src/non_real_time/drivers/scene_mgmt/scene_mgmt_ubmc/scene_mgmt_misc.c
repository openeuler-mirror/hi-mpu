// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: misc init
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "msg_scmi.h"
#include "msg_scm3_user_api.h"
#include "msg_mailbox.h"
#include "disp_subsys.h"
#include "disp_subsys_csr_addr_define.h"
#include "crc16.h"
#include "scene_mgmt_comm.h"
#include "scene_mgmt_mdio.h"
#include "scene_mgmt_ubmc_usr_api.h"
#include "scene_mgmt_misc.h"

static s32 scene_mgmt_msg_send(scene_mgmt_msg_s *msg, u8 opcode, scene_mgmt_resp_s *resp)
{
    scene_mgmt_resp_s *resp_tmp;
    u32 rcv_len;
    s32 ret;

    if (!resp) {
        resp_tmp = kzalloc(sizeof(scene_mgmt_resp_s), GFP_KERNEL);
        if (resp_tmp == NULL) {
            return -ENOMEM;
        }
    } else {
        resp_tmp = resp;
    }

    msg->sec_cmd_head.cmd = MSG_CMD_A55_SEC_FW;
    msg->sec_cmd_head.sub_cmd = SCENE_MGMT_MSG_CMD;
    msg->opcode = opcode;

    ret = msg_send_to_security_fw(msg, sizeof(*msg), resp_tmp, sizeof(*resp_tmp), &rcv_len);
    if (ret) {
        LOG(LOG_ERROR, "scene_mgmt send msg(opcode: %u) to r52 failed!, ret: %d", opcode, ret);
        goto failed;
    }

    ret = -resp_tmp->sec_comm_resp.resp_code;
    if (ret) {
        LOG(LOG_ERROR, "scene_mgmt msg(opcode: %u) exec fail, ret: %d", opcode, ret);
    }

failed:
    /* resp_tmp是resp为空时申请，所以释放也保持一致 */
    if (!resp) {
        kfree(resp_tmp);
    }
    return ret;
}

s32 scene_mgmt_serdes_loopback_enable(u32 macro_type, u32 enable)
{
    scene_mgmt_msg_s msg = {0};

    msg.serdes_loopback.macro_type = macro_type;
    msg.serdes_loopback.enable = enable;

    return scene_mgmt_msg_send(&msg, SCENE_MSG_OPCODE_SERDES_LOOPBACK, NULL);
}

static s32 scene_mgmt_gpu_ioctl(unsigned long arg)
{
    scene_mgmt_cmd_gpu_s scene_mgmt_gpu = {0};
    scene_mgmt_msg_s msg = {0};

    if (copy_from_user(&scene_mgmt_gpu, (void __user *)(uintptr_t)arg, sizeof(scene_mgmt_cmd_gpu_s))) {
        LOG(LOG_ERROR, "failed to copy gpu params from user");
        return -EFAULT;
    }

    msg.gpu.gpu_num = scene_mgmt_gpu.gpu_id;
    msg.gpu.mode = scene_mgmt_gpu.mode;
    return scene_mgmt_msg_send(&msg, SCENE_MSG_OPCODE_GPU, NULL);
}

static s32 scene_mgmt_gpu_direction_ioctl(unsigned long arg)
{
    u32 val = 0;

    disp_subsys_reg_read(DISP_SUBSYS_CSR_GPU_SWITCH_DIRECTION, &val);

    if (copy_to_user((void __user *)(uintptr_t)arg, &val, sizeof(u32))) {
        LOG(LOG_ERROR, "copy to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 scene_mgmt_gmac_ioctl(unsigned long arg)
{
    scene_mgmt_cmd_gmac_address_s scene_mgmt_gmc = {0};
    scene_mgmt_msg_s msg = {0};

    if (copy_from_user(&scene_mgmt_gmc, (void __user *)(uintptr_t)arg, sizeof(scene_mgmt_gmc))) {
        LOG(LOG_ERROR, "failed to copy gmac address params from user");
        return -EFAULT;
    }

    msg.gmac_address.mac_id = scene_mgmt_gmc.mac_id;
    msg.gmac_address.mac_addr= scene_mgmt_gmc.mac_addr;
    return scene_mgmt_msg_send(&msg, SCENE_MSG_OPCODE_GMAC_ADDRESS, NULL);
}

static s32 scene_mgmt_phy_read_ioctl(unsigned long arg)
{
    scene_mgmt_cmd_phy_s scene_mgmt_phy = {0};
    scene_mgmt_msg_s msg = {0};

    if (copy_from_user(&scene_mgmt_phy, (void __user *)(uintptr_t)arg, sizeof(scene_mgmt_phy))) {
        LOG(LOG_ERROR, "failed to copy phy read params from user");
        return -EFAULT;
    }

    msg.phy.mdio_id = scene_mgmt_phy.mdio_id;
    msg.phy.phy_addr = scene_mgmt_phy.phy_addr;
    msg.phy.regnum = scene_mgmt_phy.regnum;

    return scene_mgmt_msg_send(&msg, SCENE_MSG_OPCODE_PHY_READ, NULL);
}

static s32 scene_mgmt_phy_write_ioctl(unsigned long arg)
{
    scene_mgmt_cmd_phy_s scene_mgmt_phy = {0};
    scene_mgmt_msg_s msg = {0};

    if (copy_from_user(&scene_mgmt_phy, (void __user *)(uintptr_t)arg, sizeof(scene_mgmt_phy))) {
        LOG(LOG_ERROR, "failed to copy phy write params from user");
        return -EFAULT;
    }

    msg.phy.mdio_id = scene_mgmt_phy.mdio_id;
    msg.phy.phy_addr = scene_mgmt_phy.phy_addr;
    msg.phy.regnum = scene_mgmt_phy.regnum;
    msg.phy.value = scene_mgmt_phy.value;
    return scene_mgmt_msg_send(&msg, SCENE_MSG_OPCODE_PHY_WRITE, NULL);
}

static s32 scene_mgmt_mdio_check_param(scene_mgmt_cmd_mdio_settings_s *mdio_settings)
{
    if (mdio_settings->mdio_id != 0 && mdio_settings->mdio_id != 1) {
        return -EFAULT;
    }

    if (mdio_settings->phy_addr > 0x1f) {
        return -EFAULT;
    }

    return 0;
}

static s32 scene_mgmt_mdio_settings_ioctl(struct scene_mgmt_priv *priv, unsigned long arg)
{
    scene_mgmt_cmd_mdio_settings_s mdio_settings = {0};
    struct host_mdio_priv *mdio;
    scene_mgmt_msg_s *msg;
    s32 ret;

    if (copy_from_user(&mdio_settings, (void __user *)(uintptr_t)arg, sizeof(mdio_settings))) {
        LOG(LOG_ERROR, "failed to copy phy write params from user");
        return -EFAULT;
    }

    ret = scene_mgmt_mdio_check_param(&mdio_settings);
    if (ret) {
        LOG(LOG_ERROR, "wrong mdio parameters");
        return ret;
    }

    msg = kmalloc(sizeof(*msg), GFP_ATOMIC);
    if (!msg) {
        return -ENOMEM;
    }

    mdio = &priv->mdio_priv[mdio_settings.mdio_id];

    if (mdio_settings.opcode == SCENE_MGMT_MDIO_WRITE_REG) {
        mdio->status = SCENE_MGMT_MDIO_WRITE_REG;
        ret = scene_mgmt_mdio_add_reg(mdio, &mdio_settings.reg);
        if (ret) {
            LOG(LOG_ERROR, "scene mgmt mdio add reg error");
            kfree(msg);
            return ret;
        }
    } else if (mdio_settings.opcode == SCENE_MGMT_MDIO_WRITE_DONE) {
        mdio->mdio_id = mdio_settings.mdio_id;
        mdio->identifier = mdio_settings.identifier;
        mdio->phy_addr = mdio_settings.phy_addr;
        mdio->status = SCENE_MGMT_MDIO_WRITE_DONE;

        msg->mdio_settings.mdio_id = mdio_settings.mdio_id;
        msg->mdio_settings.identifier = mdio_settings.identifier;
        msg->mdio_settings.reg_num = mdio->reg_num;

        memcpy_s(&msg->mdio_settings.reg[0], sizeof(msg->mdio_settings.reg[0]) * mdio->reg_num,
                 &mdio->regs[0], sizeof(mdio->regs[0]) * mdio->reg_num);

        mdio->status = SCENE_MGMT_MDIO_WRITE_REG;
        ret = scene_mgmt_msg_send(msg, SCENE_MSG_OPCODE_MDIO_SETTING, NULL);
        if (ret) {
            kfree(msg);
            return ret;
        }

        /* 发送完一组mdio配置后，清除驱动保存的mdio配置，防止下次会继续累加发送 */
        (void)memset_s(mdio,  sizeof(struct host_mdio_priv), 0, sizeof(struct host_mdio_priv));
    }

    kfree(msg);
    return 0;
}

static s32 scene_mgmt_mdio_get_settings_ioctl(struct scene_mgmt_priv *priv, unsigned long arg)
{
    scene_mgmt_cmd_mdio_get_settings_s mdio_settings = {0};
    scene_mgmt_resp_s *resp;
    scene_mgmt_msg_s *msg;
    s32 ret;

    if (copy_from_user(&mdio_settings, (void __user *)(uintptr_t)arg, sizeof(mdio_settings))) {
        LOG(LOG_ERROR, "failed to copy phy read params from user");
        return -EFAULT;
    }

    msg = kmalloc(sizeof(*msg), GFP_ATOMIC);
    if (!msg) {
        return -ENOMEM;
    }

    resp = kmalloc(sizeof(*resp), GFP_ATOMIC);
    if (!resp) {
        kfree(msg);
        return -ENOMEM;
    }

    msg->mdio_settings.mdio_id = mdio_settings.mdio_id;

    ret = scene_mgmt_msg_send(msg, SCENE_MSG_OPCODE_MDIO_GET_SETTING, resp);
    if (ret) {
        goto ext;
    }

    if (resp->mdio_settings.reg_num > PHY_REG_MAX_NUM) {
        ret = -EFAULT;
        LOG(LOG_ERROR, "resp reg_num exceed max value");
        goto ext;
    }

    mdio_settings.reg_num = resp->mdio_settings.reg_num;
    memcpy_s(&mdio_settings.reg[0], sizeof(mdio_settings.reg[0]) * mdio_settings.reg_num,
             (scene_mgmt_cmd_mdio_phy_reg *)&resp->mdio_settings.reg[0],
             sizeof(mdio_settings.reg[0]) * mdio_settings.reg_num);

    if (copy_to_user((void __user *)(uintptr_t)arg, &mdio_settings, sizeof(mdio_settings))) {
        LOG(LOG_ERROR, "failed to copy phy read params from user");
        ret = -EFAULT;
    }

ext:
    kfree(msg);
    kfree(resp);
    return ret;
}

static long scene_mgmt_misc_ioctl(struct file *file, u32 cmd, unsigned long arg)
{
    struct scene_mgmt_priv *priv = file->private_data;
    s32 ret = -EOPNOTSUPP;

    switch (cmd) {
        case SCENE_MGMT_CMD_GPU:
            ret = scene_mgmt_gpu_ioctl(arg);
            break;
        case SCENE_MGMT_CMD_GPU_DIRECTION:
            ret = scene_mgmt_gpu_direction_ioctl(arg);
            break;
        case SCENE_MGMT_CMD_GMAC_ADDRESS:
            ret = scene_mgmt_gmac_ioctl(arg);
            break;
        case SCENE_MGMT_CMD_PHY_READ:
            ret = scene_mgmt_phy_read_ioctl(arg);
            break;
        case SCENE_MGMT_CMD_PHY_WRITE:
            ret = scene_mgmt_phy_write_ioctl(arg);
            break;
        case SCENE_MGMT_CMD_MDIO_SETTINGS:
            ret = scene_mgmt_mdio_settings_ioctl(priv, arg);
            break;
        case SCENE_MGMT_CMD_MDIO_GET_SETTINGS:
            ret = scene_mgmt_mdio_get_settings_ioctl(priv, arg);
            break;
        default:
            LOG(LOG_ERROR, "scene_mgmt cmd(%u) isn't support!", _IOC_NR(cmd));
    }

    return ret;
}

static const struct file_operations scene_mgmt_misc_ops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = scene_mgmt_misc_ioctl,
};

s32 host_misc_init(struct scene_mgmt_priv *priv)
{
    struct host_misc_priv *misc_priv = &priv->misc_priv;
    s32 ret;

    misc_priv->miscdev.minor = MISC_DYNAMIC_MINOR;
    misc_priv->miscdev.fops = &scene_mgmt_misc_ops;
    misc_priv->miscdev.name = DEV_SCENE_MGMT_KER_NAME;
    misc_priv->miscdev.parent = &priv->pdev->dev;
    misc_priv->priv = priv;

    ret = misc_register(&misc_priv->miscdev);
    if (ret) {
        LOG(LOG_ERROR, "misc register scene_mgmt failed, ret(%d)!", ret);
        return ret;
    }

    misc_priv->misc_registered = 1;
    return 0;
}

void host_misc_exit(struct scene_mgmt_priv *priv)
{
    struct host_misc_priv *misc_priv = &priv->misc_priv;

    if (misc_priv->misc_registered) {
        misc_priv->misc_registered = 0;
        misc_deregister(&misc_priv->miscdev);
    }
}
