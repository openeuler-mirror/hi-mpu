// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C dev driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/miscdevice.h>
#include <linux/i3c/master.h>

#include "comm_knl_api.h"
#include "i3c_master_dev.h"
#include "i3c_master_core.h"
#include "i3c_master_ops.h"
#include "i3c_master_init.h"
#include "i3c_master_i2c.h"
#include "i3c_master_api.h"

static s32 i3c_check_init_param(dev_i3c_ioctl_init *init)
{
    if (init->dev_id >= I3C_MASTER_NUM) {
        LOG(LOG_ERROR, "dev_id(%u) is invalid", init->dev_id);
        return -EINVAL;
    }

    if (init->i2c_flag) {
        if (init->i2c_scl_rate != I3C_BUS_I2C_FM_SCL_RATE && init->i2c_scl_rate != I3C_BUS_I2C_FM_PLUS_SCL_RATE) {
            LOG(LOG_ERROR, "config dev_id(%u) speed(%u) is invalid", init->dev_id, init->i2c_scl_rate);
            return -EINVAL;
        }
    }

    if ((init->i3c_scl_od_rate > I3C_BUS_TYP_I3C_SCL_RATE) || (init->i3c_scl_pp_rate > I3C_BUS_TYP_I3C_SCL_RATE) ||
        (init->i3c_scl_od_rate == 0) || (init->i3c_scl_pp_rate == 0)) {
        LOG(LOG_ERROR, "od scl(%u) or pp scl(%u) is invalid", init->i3c_scl_od_rate, init->i3c_scl_pp_rate);
        return -EINVAL;
    }

    if (init->i3c_scl_od_hcnt && (init->i3c_scl_od_hcnt > MAX_I3C_OD_HCNT)) {
        LOG(LOG_ERROR, "config i3c_scl_od_hcnt(%u) is invalid", init->i3c_scl_od_hcnt);
        return -EINVAL;
    }

    if (init->i3c_scl_pp_hcnt && (init->i3c_scl_pp_hcnt > MAX_I3C_PP_HCNT)) {
        LOG(LOG_ERROR, "config i3c_scl_pp_hcnt(%u) is invalid", init->i3c_scl_pp_hcnt);
        return -EINVAL;
    }

    return 0;
}

static s32 i3c_dev_cmd_init(i3c_host_priv_info *priv, void *arg)
{
    dev_i3c_ioctl_init init;
    s32 ret;

    if (copy_from_user(&init, arg, sizeof(init))) {
        LOG(LOG_ERROR, "copy i3c init info from user failed");
        return -EFAULT;
    }

    ret = i3c_check_init_param(&init);
    if (ret) {
        LOG(LOG_ERROR, "check param failed(%d)", ret);
        return ret;
    }

    if (!priv->master[init.dev_id]) {
        LOG(LOG_ERROR, "master is null");
        return -EINVAL;
    }

    return i3c_master_dev_init(priv->master[init.dev_id], &init);
}

static int i3cdev_ioctl_rdwr(hibmc_i3c_master *master, struct i3c_priv_xfer *xfers, u32 nxfer, u16 addr)
{
    u8 __user **data_ptrs;
    s32 ret = 0;
    u32 i, j;

    data_ptrs = kmalloc_array(nxfer, sizeof(u8 __user *), GFP_KERNEL);
    if (data_ptrs == NULL) {
        LOG(LOG_ERROR, "malloc rdwr nxfer array failed");
        return -ENOMEM;
    }

    for (i = 0; i < nxfer; i++) {
        data_ptrs[i] = (u8 __user *)xfers[i].data.in;
        xfers[i].data.in = memdup_user(data_ptrs[i], xfers[i].len);
        if (IS_ERR(xfers[i].data.in)) {
            ret = PTR_ERR(xfers[i].data.in);
            LOG(LOG_ERROR, "rdwr process memdup user failed");
            break;
        }
    }

    if (ret < 0) {
        for (j = 0; j < i; ++j) {
            kfree(xfers[j].data.in);
        }

        goto exit;
    }

    ret = i3c_dev_do_priv_xfers_locked(master, xfers, nxfer, addr);
    while (i-- > 0) {
        if (ret == 0 && (xfers[i].rnw & I2C_M_RD)) {
            if (copy_to_user(data_ptrs[i], xfers[i].data.out, xfers[i].len)) {
                LOG(LOG_ERROR, "copy read data to user failed");
                ret = -EFAULT;
            }
        }
        kfree(xfers[i].data.in);
    }

exit:
    kfree(data_ptrs);
    return ret;
}

static int i3c_dev_cmd_msg_xfer(i3c_host_priv_info *priv, void *arg)
{
    struct i3c_priv_xfer *rdwr_xfer = NULL;
    dev_i3c_ioctl_msg_xfer i3c_msg = {0};
    u16 addr;
    s32 ret;
    u32 i;

    if (copy_from_user(&i3c_msg, arg, sizeof(i3c_msg))) {
        LOG(LOG_ERROR, "copy msg xfer from user failed");
        return -EFAULT;
    }

    if (!i3c_msg.xfer || i3c_msg.nxfer == 0 || i3c_msg.dev_id >= I3C_MASTER_NUM ||
        i3c_msg.nxfer > RDRW_IOCTL_MAX_MSGS) {
        LOG(LOG_ERROR, "invalid parm (%u)(%d)(%u)", i3c_msg.nxfer, !!i3c_msg.xfer, i3c_msg.dev_id);
        return -EINVAL;
    }

    if (!priv->master[i3c_msg.dev_id]) {
        LOG(LOG_ERROR, "master[%u] is null", i3c_msg.dev_id);
        return -EINVAL;
    }

    rdwr_xfer = memdup_user(i3c_msg.xfer, i3c_msg.nxfer * sizeof(struct i3c_priv_xfer));
    if (IS_ERR(rdwr_xfer)) {
        LOG(LOG_ERROR, "memdup user msg xfer failed");
        return PTR_ERR(rdwr_xfer);
    }

    for (i = 0; i < i3c_msg.nxfer; i++) {
        if (rdwr_xfer[i].len > I3C_MAX_TRANSMIT_LEN || rdwr_xfer[i].len == 0) {
            LOG(LOG_ERROR, "transmit len[0x%x] is too large or zero", rdwr_xfer[i].len);
            kfree(rdwr_xfer);
            return -EINVAL;
        }
    }

    addr = i3c_msg.addr;

    ret = i3cdev_ioctl_rdwr(priv->master[i3c_msg.dev_id], rdwr_xfer, i3c_msg.nxfer, addr);
    if (ret) {
        LOG(LOG_ERROR, "i3cdev ioctl rdwr failed(%d)", ret);
    }

    kfree(rdwr_xfer);

    return ret;
}

static int i2cdev_ioctl_rdwr(hibmc_i3c_master *master, u32 nmsgs, struct i2c_msg *msgs)
{
    u8 __user **data_ptrs;
    s32 ret = 0;
    u32 i, j;

    data_ptrs = kmalloc_array(nmsgs, sizeof(u8 __user *), GFP_KERNEL);
    if (data_ptrs == NULL) {
        LOG(LOG_ERROR, "malloc nmsgs array failed");
        return -ENOMEM;
    }

    for (i = 0; i < nmsgs; i++) {
        data_ptrs[i] = (u8 __user *)msgs[i].buf;
        msgs[i].buf = memdup_user(data_ptrs[i], msgs[i].len);
        if (IS_ERR(msgs[i].buf)) {
            LOG(LOG_ERROR, "msgs buf is NULL");
            ret = PTR_ERR(msgs[i].buf);
            break;
        }

        msgs[i].flags |= I2C_M_DMA_SAFE;
        if (msgs[i].flags & I2C_M_RECV_LEN) {
            if (!(msgs[i].flags & I2C_M_RD) || msgs[i].len < 1 || msgs[i].buf[0] < 1 ||
                msgs[i].len < msgs[i].buf[0] || (msgs[i].len - msgs[i].buf[0] < I2C_SMBUS_BLOCK_MAX)) {
                i++;
                LOG(LOG_ERROR, "msgs len 0x%x or msg_buf len 0x%x is error", msgs[i].len, msgs[i].buf[0]);
                ret = -EINVAL;
                break;
            }

            msgs[i].len = msgs[i].buf[0];
        }
    }

    if (ret < 0) {
        for (j = 0; j < i; ++j) {
            kfree(msgs[j].buf);
        }
        goto exit;
    }

    ret = i3c_master_i2c_adapter_xfer(master, msgs, nmsgs);
    while (i-- > 0) {
        if (ret == 0 && (msgs[i].flags & I2C_M_RD)) {
            if (copy_to_user(data_ptrs[i], msgs[i].buf, msgs[i].len)) {
                LOG(LOG_ERROR, "i2c msg buf copy to user failed");
                ret = -EFAULT;
            }
        }
        kfree(msgs[i].buf);
    }

exit:
    kfree(data_ptrs);
    return ret;
}

static s32 i2c_dev_cmd_msg_xfer(i3c_host_priv_info *priv, void *arg)
{
    dev_i2c_ioctl_msg_xfer user_xfer = {0};
    struct i2c_msg *rdwr_msg = NULL;
    s32 ret;
    u32 i;

    if (copy_from_user(&user_xfer, arg, sizeof(user_xfer))) {
        LOG(LOG_ERROR, "copy i2c msg xfer from user failed");
        return -EFAULT;
    }

    if (!user_xfer.msgs || user_xfer.nmsgs == 0 || user_xfer.dev_id >= I3C_MASTER_NUM ||
        user_xfer.nmsgs > RDRW_IOCTL_MAX_MSGS) {
        LOG(LOG_ERROR, "invalid parm (%u)(%d)(%u)", user_xfer.nmsgs, !!user_xfer.msgs, user_xfer.dev_id);
        return -EINVAL;
    }

    if (!priv->master[user_xfer.dev_id]) {
        LOG(LOG_ERROR, "master[%u] is null", user_xfer.dev_id);
        return -EINVAL;
    }

    rdwr_msg = memdup_user(user_xfer.msgs, user_xfer.nmsgs * sizeof(struct i2c_msg));
    if (IS_ERR(rdwr_msg)) {
        LOG(LOG_ERROR, "memdup i2c user msg xferfailed");
        return PTR_ERR(rdwr_msg);
    }

    for (i = 0; i < user_xfer.nmsgs; i++) {
        if (rdwr_msg[i].len > I3C_MAX_TRANSMIT_LEN || rdwr_msg[i].len == 0) {
            LOG(LOG_ERROR, "msg len[0x%x] is too large or zero", rdwr_msg[i].len);
            kfree(rdwr_msg);
            return -EINVAL;
        }
    }

    ret = i2cdev_ioctl_rdwr(priv->master[user_xfer.dev_id], user_xfer.nmsgs, rdwr_msg);
    if (ret) {
        LOG(LOG_ERROR, "i2cdev ioctl rdwr failed(%d)", ret);
    }

    kfree(rdwr_msg);

    return ret;
}

static s32 i3c_dev_ioctl_entdaa(struct i3c_master_controller *controller, dev_ccc_ioctl_xfer *ccc_xfer)
{
    struct i3c_entdaa_info info = {0};
    s32 ret;

    if (!ccc_xfer->data) {
        LOG(LOG_ERROR, "entdaa data is null");
        return -EINVAL;
    }

    if (copy_from_user(&info, ccc_xfer->data, sizeof(info))) {
        LOG(LOG_ERROR, "copy i3c ccc status from user failed");
        return -EFAULT;
    }

    i3c_bus_lock(&controller->bus);
    ret = i3c_master_endaa_locked(controller, &info);
    if (ret && (ret != -EIO)) {
        LOG(LOG_ERROR, "i3c endaa failed(%d)", ret);
        i3c_bus_unlock(&controller->bus);
        return ret;
    }

    info.rsp_code = I3C_ENTDAA_SUCCESS;
    if (ret == -EIO) {
        LOG(LOG_INFO, "i3c entdaa addr nack");
        info.rsp_code = I3C_ENTDAA_NACK; /* NACK表示没有需要分配地址的slave，返回0 */
    }

    i3c_bus_unlock(&controller->bus);

    if (copy_to_user(ccc_xfer->data, &info, sizeof(info))) {
        LOG(LOG_ERROR, "copy entdaa info to user failed");
        return -EFAULT;
    }

    return 0;
}

static void i3c_rstdaa_del_pid_addr(hibmc_i3c_master *master, u32 cmd, u32 addr)
{
    s32 i;

    if (cmd == I3C_CCC_RSTDAA(FALSE)) {
        master->pid[addr] = 0;
        i3c_bus_set_addr_slot_status(&master->base.bus, addr, I3C_ADDR_SLOT_FREE);
    } else {
        for (i = 0; i < I3C_MAX_ADDR; i++) {
            if (master->pid[i] != 0) {
                master->pid[i] = 0;
                i3c_bus_set_addr_slot_status(&master->base.bus, i, I3C_ADDR_SLOT_FREE);
            }
        }
    }
}

static s32 i3c_dev_cmd_ccc_xfer(i3c_host_priv_info *priv, void *arg)
{
    dev_ccc_ioctl_xfer ccc_xfer = {0};
    hibmc_i3c_master *master = NULL;
    s32 ret;

    if (copy_from_user(&ccc_xfer, arg, sizeof(ccc_xfer))) {
        LOG(LOG_ERROR, "copy ccc xfer from user failed");
        return -EFAULT;
    }

    if (ccc_xfer.dev_id >= I3C_MASTER_NUM) {
        LOG(LOG_ERROR, "dev_id(%u) is invalid", ccc_xfer.dev_id);
        return -EINVAL;
    }

    if (!priv->master[ccc_xfer.dev_id]) {
        LOG(LOG_ERROR, "master[%u] is null", ccc_xfer.dev_id);
        return -EINVAL;
    }

    if (ccc_xfer.len > I3C_MAX_TRANSMIT_LEN) {
        LOG(LOG_ERROR, "ccc_xfer len[%u] is err", ccc_xfer.len);
        return -EINVAL;
    }

    master = priv->master[ccc_xfer.dev_id];

    LOG(LOG_INFO, "cmd = 0x%x, dev_id = %u", _IOC_NR(ccc_xfer.cmd), ccc_xfer.dev_id);
    if (ccc_xfer.cmd == I3C_CMD_CCC_ENTDAA) {
        return i3c_dev_ioctl_entdaa(&master->base, &ccc_xfer);
    }

    if (ccc_xfer.rw == I3C_CCC_RW_READ) {
        /* 读取数据的大小端由调用者转换，getmwl/getmrl/getstatus：2字节 getbcr/getdcr：1字节 getpid：6字节 */
        ret = i3c_dev_ccc_read_locked(&master->base, &ccc_xfer, ccc_xfer.len);
    } else if (ccc_xfer.rw == I3C_CCC_RW_WRITE) {
        /* setmrl/setmwl 2字节  event 1字节 */
        ret = i3c_dev_ccc_write_locked(&master->base, &ccc_xfer, ccc_xfer.len);
    } else {
        LOG(LOG_ERROR, "rw(%u) is invalid", ccc_xfer.rw);
        return -EINVAL;
    }

    if (ret) {
        LOG(LOG_ERROR, "i3c ccc failed, cmd = 0x%x, dev_id = %u rw = %u",
            ccc_xfer.cmd, ccc_xfer.dev_id, ccc_xfer.rw);
    }

    /* 0x6和0x86重置动态地址时，需要删除表中的地址和pid关系 */
    if (!ret && (ccc_xfer.cmd == I3C_CCC_RSTDAA(FALSE) || ccc_xfer.cmd == I3C_CCC_RSTDAA(TRUE))) {
        i3c_rstdaa_del_pid_addr(master, ccc_xfer.cmd, ccc_xfer.addr);
    }

    return ret;
}

static s32 i3c_dev_cmd_query(i3c_host_priv_info *priv, void *arg)
{
    dev_i3c_ioctl_query query_info = {0};
    u32 j = 0;
    u32 i;

    if (copy_from_user(&query_info, arg, sizeof(dev_i3c_ioctl_query))) {
        LOG(LOG_ERROR, "copy query_info from user failed");
        return -EFAULT;
    }

    if (query_info.dev_id >= I3C_MASTER_NUM) {
        LOG(LOG_ERROR, "dev_id(%u) is invalid", query_info.dev_id);
        return -EINVAL;
    }

    if (!priv->master[query_info.dev_id]) {
        LOG(LOG_ERROR, "master[%u] is null", query_info.dev_id);
        return -EINVAL;
    }

    for (i = 0; i < I3C_MAX_ADDR; i++) {
        if (priv->master[query_info.dev_id]->pid[i] != 0) {
            query_info.pid[j] = priv->master[query_info.dev_id]->pid[i];
            query_info.dyn_addr[j++] = i;
        }
    }

    query_info.num = j;
    if (copy_to_user(arg, &query_info, sizeof(dev_i3c_ioctl_query))) {
        LOG(LOG_ERROR, "copy query info to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 i3c_dev_cmd_del_pid_addr(i3c_host_priv_info *priv, void *arg)
{
    hibmc_i3c_master *master = NULL;
    dev_i3c_ioctl_del del_info;
    s32 ret;

    if (copy_from_user(&del_info, arg, sizeof(dev_i3c_ioctl_del))) {
        LOG(LOG_ERROR, "copy del_info from user failed");
        return -EFAULT;
    }

    if (del_info.dev_id >= I3C_MASTER_NUM) {
        LOG(LOG_ERROR, "dev_id(%u) is invalid", del_info.dev_id);
        return -EINVAL;
    }

    if (del_info.addr >= I3C_MAX_ADDR || del_info.addr == 0) {
        LOG(LOG_ERROR, "del addr(%u) is invalid", del_info.addr);
        return -EINVAL;
    }

    if (!priv->master[del_info.dev_id]) {
        LOG(LOG_ERROR, "master[%u] is null", del_info.dev_id);
        return -EINVAL;
    }

    master = priv->master[del_info.dev_id];

    if (master->pid[del_info.addr] == 0) {
        LOG(LOG_ERROR, "the addr[%u] is not exist", del_info.addr);
        return -EINVAL;
    }

    /* 需要释放已经分配的地址 */
    ret = i3c_master_ccc_cmd(&master->base, del_info.addr, NULL, 0, I3C_CCC_WRITE, I3C_CCC_RSTDAA(FALSE));
    if (ret) {
        LOG(LOG_ERROR, "i3c rstdaa addr(0x%x) failed", del_info.addr);
        return -EINVAL;
    }

    /* 删除对应的pid信息和占用的地址 */
    master->pid[del_info.addr] = 0;
    i3c_bus_set_addr_slot_status(&master->base.bus, del_info.addr, I3C_ADDR_SLOT_FREE);

    return 0;
}

long i3c_dev_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    i3c_host_priv_info *host = container_of(pfile->private_data, i3c_host_priv_info, miscdev);
    s32 ret;

    switch (cmd) {
        case I3C_CMD_INIT:
            ret = i3c_dev_cmd_init(host, (void *)(uintptr_t)arg);
            break;
        case I3C_CMD_MSG_XFER:
            ret = i3c_dev_cmd_msg_xfer(host, (void *)(uintptr_t)arg);
            break;
        case I2C_CMD_MSG_XFER:
            ret = i2c_dev_cmd_msg_xfer(host, (void *)(uintptr_t)arg);
            break;
        case I3C_CMD_CCC_XFER:
            ret = i3c_dev_cmd_ccc_xfer(host, (void *)(uintptr_t)arg);
            break;
        case I3C_CMD_QUERY:
            ret = i3c_dev_cmd_query(host, (void *)(uintptr_t)arg);
            break;
        case I3C_CMD_DEL_PID_ADDR:
            ret = i3c_dev_cmd_del_pid_addr(host, (void *)(uintptr_t)arg);
            break;
        default:
            LOG(LOG_ERROR, "cmd(%u) is invalid", _IOC_NR(cmd));
            ret = -EINVAL;
            break;
    }

    return ret;
}