// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * ipmb module ioctl interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <asm/io.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/spinlock.h>
#include <linux/slab.h>
#include <linux/fs.h>

#include "comm_knl_api.h"
#include "ipmb_usr_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys_c_union_define.h"
#include "lp_subsys.h"
#include "ipmb_addr_define.h"
#include "hisi_ipmb.h"
#include "hisi_ipmb_ioctl.h"

#define IPMB_SCL_TOTAL              29
#define IPMB_CTRL_CHL_PER_REG       4
#define IPMB_CTRL_BIT_PER_CHL       6
#define IPMB_SCL_DEFAULT            13
#define IPMB_SCL_400K               15

static s32 ipmb_set_clk(u32 bus_id, u32 speed)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 rate_num = IPMB_100K_DIV_NUM; /* 分频系数 */
    u32 scl = IPMB_SCL_DEFAULT;
    u32 scl_t1 = 0;
    u32 scl_t2 = 0;

    /* 总线工作时钟为100M */
    if (speed == IPMB_SPEED_100K) {
        rate_num = IPMB_100K_DIV_NUM;
    } else if (speed == IPMB_SPEED_400K) {
        /* 由于在产品使用400k速率进行数据传输过程中，Tlow默认值不满足可靠性要求，需要调整该场景下的默认值 */
        scl = IPMB_SCL_400K;
        rate_num = IPMB_400K_DIV_NUM;
    }

    /* 根据IPMB总线工作时钟和IPMB速率配置分频系数 */
    writel(rate_num, ipmb_mgr->infra_ipmb_map_addr[bus_id] + IPMB_PRER_OFFSET_ADDR);

    /* 0x2 尽量让高电平居中 */
    scl_t2 = scl / 0x2;
    scl_t1 = IPMB_SCL_TOTAL - scl + scl_t2;
    writel(scl_t1, ipmb_mgr->infra_ipmb_map_addr[bus_id] + IPMB_WR_TICK1_OFFSET_ADDR);
    writel(scl_t2, ipmb_mgr->infra_ipmb_map_addr[bus_id] + IPMB_WR_TICK2_OFFSET_ADDR);
    return 0;
}

static s32 ipmb_set_addr(const ipmb_addr_s *ipmb_addr_info)
{
    u32 slave_addr = ipmb_addr_info->slave_addr;
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus_id = ipmb_addr_info->bus;
    void __iomem *ipmb_base_addr;

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    writel(slave_addr, ipmb_base_addr + IPMB_SLVADDR_A_OFFSET_ADDR);
    writel(slave_addr, ipmb_base_addr + IPMB_SLVADDR_B_OFFSET_ADDR);

    return 0;
}

static s32 set_ipmb_initialize(const ipmb_init_s *ipmb_init_info)
{
    u32 ipmb_addr = ipmb_init_info->slave_addr;
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_addr_s ipmb_addr_info = {0};
    u32 speed = ipmb_init_info->speed;
    u32 bus_id = ipmb_init_info->bus;
    s32 ret;

    if ((speed != IPMB_SPEED_100K) && (speed != IPMB_SPEED_400K)) {
        LOG(LOG_ERROR, "ipmb speed(%u) out of range(100/400)", speed);
        return -EINVAL;
    }

    if ((ipmb_addr > IPMB_MAX_SLAVERADDR) || ((ipmb_addr & 0x1) == 1)) {
        LOG(LOG_ERROR, "invalid ipmb addr = 0x%x, must in range (0~255), and be odd", ipmb_addr);
        return -EINVAL;
    }

    ipmb_addr_info.bus = bus_id;
    ipmb_addr_info.slave_addr = ipmb_addr;
    (void)memset_s(&ipmb_mgr->ipmb_err_info[bus_id], sizeof(ipmb_err_info_s), 0, sizeof(ipmb_err_info_s));

    ipmb_interrupt_disable(bus_id);
    synchronize_irq(ipmb_mgr->ipmb_virq[bus_id]);

    ret = ipmb_set_clk(bus_id, speed);
    if (ret) {
        LOG(LOG_ERROR, "set ipmb speed error, ret = %d", ret);
        goto err_exit;
    }

    ret = ipmb_set_addr(&ipmb_addr_info);
    if (ret) {
        LOG(LOG_ERROR, "set ipmb addr error, ret = %d", ret);
        goto err_exit;
    }

    /* 初始化清空存放IPMB数据的buf */
    ret = ipmb_buf_init(bus_id);
    if (ret) {
        LOG(LOG_ERROR, "ipmb_buf_init fail, ret = %d", ret);
        goto err_exit;
    }

    ipmb_mgr->print_info_num[bus_id] = 0;

    /* 启动IPMB */
    ipmb_interrupt_enable(bus_id);
    ipmb_core_enable(bus_id);

    return 0;

err_exit:
    return ret;
}

static s32 ipmb_get_and_check_args_comm(void *buf, void __user *addr, u32 size)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 *bus_id = (u32 *)buf;

    if (copy_from_user(buf, addr, size)) {
        LOG(LOG_ERROR, "args copy_from_user fail");
        return -EFAULT;
    }

    if (*bus_id >= ipmb_mgr->max_ipmb_bus_num) {
        LOG(LOG_ERROR, "ipmb bus=(%u) out of range(0 -- %u)", *bus_id, IPMB_MAX_CHANNEL);
        return -EINVAL;
    }

    return 0;
}

static s32 ipmb_cmd_init(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_init_s ipmb_init_info;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_init_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_init_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_init_info.bus]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    ret = set_ipmb_initialize(&ipmb_init_info);
    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_init_info.bus]);
    if (ret) {
        LOG(LOG_ERROR, "ipmb_cmd_init ipmb init fail, ret = %d", ret);
    }

    return ret;
}

static s32 ipmb_para_check(const ipmb_msg_s *ipmb_msg)
{
    if (ipmb_msg->buf == NULL) {
        LOG(LOG_ERROR, "ipmb write buffer is null");
        return -EINVAL;
    }

    if ((ipmb_msg->timeout_count < IPMB_MIN_WAIT_TIME) || (ipmb_msg->timeout_count > IPMB_MAX_WAIT_TIME)) {
        LOG(LOG_ERROR, "timeout %u out of [%u, %u]", ipmb_msg->timeout_count, IPMB_MIN_WAIT_TIME, IPMB_MAX_WAIT_TIME);
        return -EINVAL;
    }

    if (ipmb_msg->len > MAX_MSG_LEN || ipmb_msg->len < MIN_MSG_LEN) {
        LOG(LOG_ERROR, "ipmb bus length(%u) out of range(6 -- 255)", ipmb_msg->len);
        return -EINVAL;
    }

    return 0;
}

static s32 ipmb_wait_read_data_status(u32 bus, u32 timeout_count)
{
    unsigned long timeout = msecs_to_jiffies(timeout_count);
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    s32 ret;

    if (ipmb_mgr->ipmb_data_buf.ipmb_msg_queue[bus].cnt == 0) {
        ret = wait_event_interruptible_timeout(ipmb_mgr->ipmb_devp.ipmb_r_wait[bus],
                                               ipmb_mgr->ipmb_data_buf.ipmb_msg_queue[bus].cnt != 0, (long)timeout);
        if (ret == -ERESTARTSYS) {
            ret = -EINTR;
            LOG(LOG_ERROR, "interrupted by other thread, ret = %d", ret);
        }
        if ((ret == 0) && (ipmb_mgr->ipmb_data_buf.ipmb_msg_queue[bus].cnt == 0)) {
            LOG(LOG_ERROR, " ipmb[%u] read time out no data to read", bus);
            return -ETIME;
        }
    }

    return 0;
}

static s32 ipmb_read(ipmb_msg_s *ipmb_msg)
{
    u32 timeout_count = ipmb_msg->timeout_count;
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u8 tmpbuf[IPMB_MAX_RD_LEN] = { 0 }; /* 先把需要读取的消息数据保存起来，防止copy_to_user过程中来中断修改缓冲区的数据 */
    pipmb_queue_s p_ipmb_msg_queue;
    u32 read_len = ipmb_msg->len;
    u32 bus = ipmb_msg->bus;
    unsigned long copy_len;
    unsigned long buf_len;
    s32 ret;

    ret = ipmb_para_check(ipmb_msg);
    if (ret) {
        LOG(LOG_ERROR, "ipmb bus%u para err, ret = %d", bus, ret);
        return ret;
    }

    ret = ipmb_wait_read_data_status(bus, timeout_count);
    if (ret) {
        LOG(LOG_ERROR, "ipmb wait read data status error(%d)", ret);
        return ret;
    }

    p_ipmb_msg_queue = &ipmb_mgr->ipmb_data_buf.ipmb_msg_queue[bus];
    spin_lock_irq(&ipmb_mgr->ipmb_devp.ipmb_r_lock[bus]);
    if (p_ipmb_msg_queue->vld == false) {
        spin_unlock_irq(&ipmb_mgr->ipmb_devp.ipmb_r_lock[bus]);
        LOG(LOG_ERROR, "msg queue[%u] is invld", bus);
        return -EFAULT;
    }
    buf_len = p_ipmb_msg_queue->ipmb_msg_buf[p_ipmb_msg_queue->tail].len;
    copy_len = buf_len;
    if (read_len < buf_len) {
        copy_len = read_len;
        LOG(LOG_WARN, "read_len %u less than buf_len %u", read_len, buf_len);
    }
    ret = memcpy_s(tmpbuf, sizeof(tmpbuf), p_ipmb_msg_queue->ipmb_msg_buf[p_ipmb_msg_queue->tail].buf, copy_len);
    if (ret) {
        LOG(LOG_WARN, "copy msg to temp buffer failed");
        spin_unlock_irq(&ipmb_mgr->ipmb_devp.ipmb_r_lock[bus]);
        return -EFAULT;
    }
    ipmb_msg->len = copy_len;
    p_ipmb_msg_queue->cnt--;
    p_ipmb_msg_queue->tail = (p_ipmb_msg_queue->tail + 1) % MAX_IPMB_MSG_NUM;
    spin_unlock_irq(&ipmb_mgr->ipmb_devp.ipmb_r_lock[bus]);

    if (copy_to_user((void __user *)ipmb_msg->buf, tmpbuf, copy_len)) { /* copy_to_user 可能休眠 */
        LOG(LOG_ERROR, "copy_to_user error");
        return -EFAULT;
    }

    return 0;
}

static s32 ipmb_cmd_read(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_msg_s ipmb_msg;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_msg, (void __user *)(uintptr_t)arg, sizeof(ipmb_msg_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_read_access_sem[ipmb_msg.bus]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get read bus(%u) access sem failed", ipmb_msg.bus);
        return ret;
    }

    ret = ipmb_read(&ipmb_msg);
    up(&ipmb_mgr->ipmb_devp.ipmb_read_access_sem[ipmb_msg.bus]);

    if (ret) {
        /* 如果是TIMEOUT，不打印错误日志 */
        if (ret != -ETIME) {
            LOG(LOG_ERROR, "ipmb read fail, ret = %d", ret);
        }

        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &ipmb_msg, sizeof(ipmb_msg_s))) {
        LOG(LOG_ERROR, "ipmb_cmd_read copy_to_user fail");
        return -EFAULT;
    }

    return 0;
}

static s32 ipmb_get_bus_busy(u32 bus_id)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    void __iomem *ipmb_base_addr;
    u32 ipmb_mtsr_test_reg;
    unsigned long deadline;
    u32 ipmb_status_reg;
    u32 ipmb_cr_reg;

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    ipmb_status_reg = readl(ipmb_base_addr + IPMB_SR_OFFSET_ADDR);
    ipmb_mtsr_test_reg = readl(ipmb_base_addr + IPMB_MTSR_TEST_OFFSET_ADDR);

    deadline = jiffies + msecs_to_jiffies(IPMB_BUSY_WAIT_TIME);
    while (((ipmb_status_reg & IPMB_SR_TRANS_BUSY) != 0) && ((ipmb_mtsr_test_reg & IPMB_MTSR_TEST_BUSY) != 0)) {
        /* bus busy */
        if (time_before(jiffies, deadline)) {
            schedule();
        } else {
            if (ipmb_mgr->print_info_num[bus_id] < MAX_PRINT_BUSY_INFO_NUM) {
                ipmb_mgr->print_info_num[bus_id]++;
                LOG(LOG_ERROR, "ipmb bus(%u) busy (status: 0x%x and mtsr tets: 0x%x)", bus_id,
                    ipmb_status_reg, ipmb_mtsr_test_reg);
            }
            return -EBUSY;
        }

        ipmb_status_reg = readl(ipmb_base_addr + IPMB_SR_OFFSET_ADDR);
        ipmb_mtsr_test_reg = readl(ipmb_base_addr + IPMB_MTSR_TEST_OFFSET_ADDR);
    }
    ipmb_mgr->print_info_num[bus_id] = 0;

    /* set bit1 and bit3 to clear intr and fifo */
    ipmb_cr_reg = readl(ipmb_base_addr + IPMB_CR_OFFSET_ADDR);
    ipmb_cr_reg = ipmb_cr_reg | 0x0a;
    writel(ipmb_cr_reg, ipmb_base_addr + IPMB_CR_OFFSET_ADDR);

    return 0;
}

static s32 ipmb_wait_write_data_completed(const ipmb_msg_s *ipmb_msg, u64 start_time)
{
    unsigned long timeout = msecs_to_jiffies(ipmb_msg->timeout_count);
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus = ipmb_msg->bus;
    u64 end_time;
    s32 ret;

    if (ipmb_mgr->ipmb_data_buf.w_flag[bus]) {
        return 0;
    }

    ret = wait_event_interruptible_timeout(ipmb_mgr->ipmb_devp.ipmb_w_wait[bus],
                                           ipmb_mgr->ipmb_data_buf.w_flag[bus] != 0, (long)timeout);

    end_time = jiffies;
    if (ret == 0) {
        LOG(LOG_INFO, "ipmb write time out:w_flag:0x%x,j1:%llu,j2:%llu,j3:%llu,t_count:%u",
            ipmb_mgr->ipmb_data_buf.w_flag[bus], start_time, end_time,
            ipmb_mgr->send_irq_time, ipmb_msg->timeout_count);
        return -ETIME;
    } else if (ret < 0) {
        if (ret == -ERESTARTSYS) {
            ret = -EINTR;
        }

        LOG(LOG_ERROR, "interrupted by other thread");
        return ret;
    }

    ipmb_mgr->ipmb_data_buf.w_flag[bus] = 0;
    return 0;
}

static void ipmb_result_dump(s32 ret, const ipmb_msg_s *ipmb_msg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    void __iomem *ipmb_base_addr;
    u32 bus = ipmb_msg->bus;
    u32 ipmb_mtsr_test_reg;
    u32 ipmb_status_reg;
    u32 ipmb_ctr_reg;

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus];
    ipmb_status_reg = readl(ipmb_base_addr + IPMB_SR_OFFSET_ADDR);
    ipmb_mtsr_test_reg = readl(ipmb_base_addr + IPMB_MTSR_TEST_OFFSET_ADDR);
    ipmb_ctr_reg = readl(ipmb_base_addr + IPMB_CTR_OFFSET_ADDR);
    LOG(LOG_ERROR,
        "[IPMB-%02u-RT<%d>] "
        "M<%u|%u> "
        "R<0x%x|0x%x|0x%x> ",
        bus, ret,
        ipmb_msg->len, ipmb_msg->timeout_count,
        ipmb_ctr_reg, ipmb_mtsr_test_reg, ipmb_status_reg);
    return;
}

static s32 ipmb_write(const ipmb_msg_s *ipmb_msg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 length = ipmb_msg->len;
    u32 bus = ipmb_msg->bus;
    char data[MAX_MSG_LEN];
    u64 start_time;
    s32 ret;
    u32 i;

    ret = ipmb_para_check(ipmb_msg);
    if (ret) {
        LOG(LOG_ERROR, "ipmb bus%u para err, ret = %d", bus, ret);
        return ret;
    }

    if (copy_from_user((void *)data, (void *)(ipmb_msg->buf), length)) {
        LOG(LOG_ERROR, "ipmb_write copy_from_user error");
        return -EFAULT;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_w_sem[bus]);
    if (ret) {
        LOG(LOG_ERROR, "get ipmb write sem failed, bus: %u", bus);
        return ret;
    }

    ret = ipmb_get_bus_busy(bus);
    if (ret) {
        up(&ipmb_mgr->ipmb_devp.ipmb_w_sem[bus]);
        return ret;
    }

    for (i = 0; i < length; i++) {
        writel(data[i], ipmb_mgr->infra_ipmb_map_addr[bus] + IPMB_TXR_OFFSET_ADDR);
    }

    /* 开始发送ipmb数据 */
    ipmb_mgr->ipmb_data_buf.sr_status[ipmb_msg->bus] = 0;
    ipmb_mgr->ipmb_data_buf.mtsr_test[ipmb_msg->bus] = 0;
    ipmb_mgr->ipmb_data_buf.w_flag[bus] = 0;
    start_time = jiffies;
    writel(0x01, ipmb_mgr->infra_ipmb_map_addr[bus] + IPMB_CR_OFFSET_ADDR);
    ret = ipmb_wait_write_data_completed(ipmb_msg, start_time);
    if (ret) {
        ipmb_result_dump(ret, ipmb_msg);
    }
    up(&ipmb_mgr->ipmb_devp.ipmb_w_sem[bus]);

    return ret;
}

static s32 ipmb_cmd_write(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_msg_s ipmb_msg = { 0 };
    u32 loop_num = 0;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_msg, (void __user *)(uintptr_t)arg, sizeof(ipmb_msg_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_write_access_sem[ipmb_msg.bus]);
    if (ret < 0) {
        return ret;
    }

    do {
        ret = ipmb_write(&ipmb_msg);

        if (!(ipmb_mgr->ipmb_data_buf.sr_status[ipmb_msg.bus] || ipmb_mgr->ipmb_data_buf.mtsr_test[ipmb_msg.bus])) {
            break;
        }

        loop_num++;
    } while (loop_num < MAX_IPMB_LOOP_NUM);

    if (loop_num == MAX_IPMB_LOOP_NUM) {
        LOG(LOG_ERROR, "ipmb has been sent %u times ", loop_num);
    }

    up(&ipmb_mgr->ipmb_devp.ipmb_write_access_sem[ipmb_msg.bus]);

    return ret;
}

static s32 ipmb_get_addr(ipmb_addr_s *ipmb_addr_info)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus_id = ipmb_addr_info->bus;
    void __iomem *ipmb_base_addr;

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    ipmb_addr_info->slave_addr = readl(ipmb_base_addr + IPMB_SLVADDR_A_OFFSET_ADDR);

    return 0;
}

static s32 ipmb_cmd_get_addr(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_addr_s ipmb_addr_info;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_addr_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_addr_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_addr_info.bus]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    ret = ipmb_get_addr(&ipmb_addr_info);
    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_addr_info.bus]);
    if (ret != 0) {
        LOG(LOG_ERROR, "ipmb get addr err, ret = %d", ret);
        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &ipmb_addr_info, sizeof(ipmb_addr_s))) {
        LOG(LOG_ERROR, "ipmb_cmd_get_addr copy_to_user err");
        return -EFAULT;
    }

    return 0;
}

static s32 ipmb_cmd_set_addr(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_addr_s ipmb_addr_info;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_addr_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_addr_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    if ((ipmb_addr_info.slave_addr > IPMB_MAX_SLAVERADDR) || ((ipmb_addr_info.slave_addr & 0x1) == 1)) {
        LOG(LOG_ERROR, "invalid ipmb addr = 0x%x, must in range (0~255), and be odd", ipmb_addr_info.slave_addr);
        return -EINVAL;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_addr_info.bus]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    ret = ipmb_set_addr(&ipmb_addr_info);
    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_addr_info.bus]);
    if (ret != 0) {
        LOG(LOG_ERROR, "ipmb_cmd_set_addr ipmb set addr err, ret = %d", ret);
    }

    return ret;
}

static void ipmb_set_prer(ipmb_prer_s *ipmb_prer_info)
{
    u32 prer = ipmb_prer_info->prer;
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus_id = ipmb_prer_info->bus_id;
    void __iomem *ipmb_base_addr;

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    writel(prer, ipmb_base_addr + IPMB_PRER_OFFSET_ADDR);
    LOG(LOG_INFO, "set ipmb(%u) prer = 0x%x succeed.", bus_id, prer);
    return;
}

static s32 ipmb_cmd_set_prer(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_prer_s ipmb_prer_info = {0};
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_prer_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_prer_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }
    if (ipmb_prer_info.prer > IPMB_100K_DIV_NUM || ipmb_prer_info.prer < IPMB_400K_DIV_NUM) {
        LOG(LOG_ERROR, "invalid ipmb(%u) prer = 0x%x, must in range (8~35)",
            ipmb_prer_info.bus_id, ipmb_prer_info.prer);
        return -EINVAL;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_prer_info.bus_id]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    ipmb_set_prer(&ipmb_prer_info);
    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_prer_info.bus_id]);
    return ret;
}

static s32 ipmb_cmd_get_prer(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_prer_s ipmb_prer_info = {0};
    u32 prer;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_prer_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_prer_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_prer_info.bus_id]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    prer = readl(ipmb_mgr->infra_ipmb_map_addr[ipmb_prer_info.bus_id] + IPMB_PRER_OFFSET_ADDR);

    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_prer_info.bus_id]);
    ipmb_prer_info.prer = prer;

    if (copy_to_user((void __user *)(uintptr_t)arg, &ipmb_prer_info, sizeof(ipmb_prer_info))) {
        LOG(LOG_ERROR, "copy prer to user failed");
        return -EFAULT;
    }

    return 0;
}

static void ipmb_get_status(ipmb_status_s *ipmb_status_info)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus_id = ipmb_status_info->bus;
    void __iomem *ipmb_base_addr;

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    ipmb_status_info->status = (u8)readl(ipmb_base_addr + IPMB_SR_OFFSET_ADDR);
}

static s32 ipmb_cmd_get_status(unsigned long arg)
{
    ipmb_status_s ipmb_status_info;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_status_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_status_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ipmb_get_status(&ipmb_status_info);

    if (copy_to_user((void __user *)(uintptr_t)arg, &ipmb_status_info, sizeof(ipmb_status_s))) {
        LOG(LOG_ERROR, "ipmb_cmd_get_status copy_to_user err");
        return -EFAULT;
    }

    return 0;
}

static s32 ipmb_cmd_get_mtsr_reg(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_mtsr_reg_s ipmb_mtsr_reg_info;
    void __iomem *ipmb_base_addr;
    u32 bus_id;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_mtsr_reg_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_mtsr_reg_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }
    bus_id = ipmb_mtsr_reg_info.bus;
    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    ipmb_mtsr_reg_info.mtsr_reg = readl(ipmb_base_addr + IPMB_MTSR_TEST_OFFSET_ADDR);

    if (copy_to_user((void __user *)(uintptr_t)arg, &ipmb_mtsr_reg_info, sizeof(ipmb_mtsr_reg_s))) {
        LOG(LOG_ERROR, "copy_to_user err");
        return -EFAULT;
    }

    return 0;
}

static bool ipmb_check_rx_data_ready(const ipmb_check_info_s *ipmb_check_info)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 id;

    for (id = 0; id < ipmb_mgr->max_ipmb_bus_num; id++) {
        if (ipmb_check_info->mask_read[id] == 1) {
            if (ipmb_mgr->ipmb_data_buf.ipmb_msg_queue[id].cnt != 0) {
                return true;
            }
        }
    }

    return false;
}

static void ipmb_update_rx_data_status(ipmb_check_info_s *ipmb_check_info)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 id;

    for (id = 0; id < ipmb_mgr->max_ipmb_bus_num; id++) {
        if (ipmb_check_info->mask_read[id] == 0) {
            ipmb_check_info->data_ready[id] = 0;
        } else if (ipmb_mgr->ipmb_data_buf.ipmb_msg_queue[id].cnt != 0) {
            ipmb_check_info->data_ready[id] = 1;
        } else {
            ipmb_check_info->data_ready[id] = 0;
        }
    }

    return;
}

static s32 ipmb_check_read(ipmb_check_info_s *ipmb_check_info)
{
    u32 timeout_count = ipmb_check_info->timeout;
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    s32 ret;
    u32 i;

    if ((timeout_count < IPMB_MIN_WAIT_TIME) || (timeout_count > IPMB_MAX_WAIT_TIME)) {
        LOG(LOG_ERROR, "timeout(%u) out range [%u, %u]", timeout_count, IPMB_MIN_WAIT_TIME, IPMB_MAX_WAIT_TIME);
        return -EINVAL;
    }

    for (i = 0; i < ipmb_mgr->max_ipmb_bus_num; i++) {
        if ((ipmb_check_info->mask_read[i] != 0) && (ipmb_check_info->mask_read[i] != 1)) {
            LOG(LOG_ERROR, "ipmb_check_info->mask_read[%u] = %u out of range(0~1)", i, ipmb_check_info->mask_read[i]);
            return -EINVAL;
        }
    }

    ret = wait_event_interruptible_timeout(ipmb_mgr->ipmb_check_wait, ipmb_check_rx_data_ready(ipmb_check_info),
                                           (long)msecs_to_jiffies(timeout_count));
    if (ret < 0) {
        if (ret == -ERESTARTSYS) {
            ret = -EINTR;
        }

        return ret;
    }

    if (!ret) {
        if (!ipmb_check_rx_data_ready(ipmb_check_info)) {
            return -ETIME;
        }
    }

    ipmb_update_rx_data_status(ipmb_check_info);

    return 0;
}

static s32 ipmb_cmd_check_data_readable(unsigned long arg)
{
    ipmb_check_info_s ipmb_check_info;
    s32 ret;

    if (copy_from_user(&ipmb_check_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_check_info_s))) {
        LOG(LOG_ERROR, "ipmb_cmd_check_data_readable copy_from_user fail");
        return -EFAULT;
    }

    ret = ipmb_check_read(&ipmb_check_info);
    if (ret != 0) {
        if (ret == -ETIME) {
            return 0;
        } else if (ret == -EINTR) {
            LOG(LOG_ERROR, "ipmb check read was interrupted, ret = %d", ret);
        } else {
            LOG(LOG_ERROR, "ipmb check read fail, ret = %d", ret);
        }

        return ret;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &ipmb_check_info, sizeof(ipmb_check_info_s))) {
        LOG(LOG_ERROR, "ipmb_cmd_check_data_readable copy_to_user err");
        return -EFAULT;
    }

    return 0;
}

static void ipmb_loop_output_scl_level(u32 bus_id, u32 count)
{
    u32 reg_sel_num = LP_SUBSYS_CSR_IPMB_CTRL0 + sizeof(u32) * (bus_id / IPMB_CTRL_CHL_PER_REG);
    u32 mask_offset = ((bus_id % IPMB_CTRL_CHL_PER_REG) * IPMB_CTRL_BIT_PER_CHL);
    u_lpsc_i2c_ctrl0 lpsc_ctrl0;
    u32 times = 0;
    u32 i;

    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_scl_cfg = 1;
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    /* 输出count个的scl时序 */
    /* count个高电平加count个低电平；加1用于控制最终为高电平,共2*count+1个时钟 */
    for (i = 0; i < (count * 2 + 1); i++) {
        while (times < IPMB_BUS_KEEP_TIME) {
            times++;

            if (i % 2 == 0) { /* %2==0: 系统控制器输出高电平的scl */
                lp_subsys_reg_set_bits(reg_sel_num, lpsc_ctrl0.val, 1);
            } else { /* 系统控制器输出低电平的scl */
                lp_subsys_reg_set_bits(reg_sel_num, lpsc_ctrl0.val, 0);
            }
        }

        times = 0;
    }
}

static void ipmb_reset_output_scl(u32 bus_id, u32 count) /* 输出时钟时,管脚复用关系影响? */
{
    /* 不同通道的i2c对应的寄存器序列号 */
    u32 reg_sel_num = LP_SUBSYS_CSR_IPMB_CTRL0 + sizeof(u32) * (bus_id / IPMB_CTRL_CHL_PER_REG);
    u32 mask_offset = ((bus_id % IPMB_CTRL_CHL_PER_REG) * IPMB_CTRL_BIT_PER_CHL);
    u_lpsc_i2c_ctrl0 lpsc_ctrl0;
    u32 oe_mask = 0x12;

    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_clk_mux_sel = 1;
    lpsc_ctrl0.bits.i2c0_dat_mux_sel = 1;
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    /* i2c 在挂死时，选择系统控制器信号来驱动SCL，高有效 */
    lp_subsys_reg_read_write(reg_sel_num, lpsc_ctrl0.val, lpsc_ctrl0.val);

    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_clk_oe_cfg = 1;
    lpsc_ctrl0.bits.i2c0_dat_oe_cfg = 0;
    oe_mask = (oe_mask << mask_offset);
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    lp_subsys_reg_read_write(reg_sel_num, oe_mask, lpsc_ctrl0.val);

    ipmb_loop_output_scl_level(bus_id, count);

    /* 驱动时钟线和数据线模拟一个stop信号 */
    udelay(500); /* 延时500us */
    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_scl_cfg = 1;
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    lp_subsys_reg_set_bits(reg_sel_num, lpsc_ctrl0.val, 0);             /* scl 0 */
    lp_subsys_reg_set_bits(reg_sel_num, (1UL << (5 + mask_offset)), 1); /* 5, sda 1 */
    lp_subsys_reg_set_bits(reg_sel_num, (1UL << (5 + mask_offset)), 0); /* 5,驱动数据线输出低电平 */
    udelay(500);                                                        /* 延时500us */
    lp_subsys_reg_set_bits(reg_sel_num, lpsc_ctrl0.val, 1);             /* 驱动时钟线输出高电平 */
    udelay(500);                                                        /* 延时500us */
    lp_subsys_reg_set_bits(reg_sel_num, (1UL << (5 + mask_offset)), 1); /* 5, 驱动数据线输出高电平 */

    /* 置系统控制器来输出scl使能为0 */
    /* 置系统控制器来输出sda使能为0 */
    lpsc_ctrl0.val = 0;
    lpsc_ctrl0.bits.i2c0_clk_mux_sel = 1;
    lpsc_ctrl0.bits.i2c0_dat_mux_sel = 1;
    lpsc_ctrl0.val = (lpsc_ctrl0.val << mask_offset);

    lp_subsys_reg_read_write(reg_sel_num, lpsc_ctrl0.val, 0);

    return;
}

static s32 ipmb_cmd_reset(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus_id = 0;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&bus_id, (void __user *)(uintptr_t)arg, sizeof(bus_id));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[bus_id]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    ret = ipmb_reset(bus_id);
    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[bus_id]);
    if (ret != 0) {
        LOG(LOG_ERROR, "ipmb reset err, ret = %d", ret);
        return ret;
    }
    /* 复位之后，输出9个时序的scl */
    ipmb_reset_output_scl(bus_id, 9);

    return 0;
}

static s32 ipmb_cmd_force_reset(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus_id = 0;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&bus_id, (void __user *)(uintptr_t)arg, sizeof(bus_id));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[bus_id]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    ret = ipmb_force_reset(bus_id);
    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[bus_id]);
    if (ret != 0) {
        LOG(LOG_ERROR, "ipmb reset err, ret = %d", ret);
        return ret;
    }
    /* 复位之后，输出9个时序的scl */
    ipmb_reset_output_scl(bus_id, 9);

    return 0;
}

static s32 ipmb_set_enable(const ipmb_enable_s *ipmb_enable_info)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 enable = ipmb_enable_info->enable;
    u32 bus = ipmb_enable_info->bus;

    if ((enable != 0) && (enable != 1)) {
        LOG(LOG_ERROR, "enable param %u is error", enable);
        return -EINVAL;
    }

    if (enable == 0) {
        ipmb_interrupt_disable(bus);
        synchronize_irq(ipmb_mgr->ipmb_virq[bus]);
        ipmb_core_disable(bus);
    } else {
        ipmb_interrupt_enable(bus);
        ipmb_core_enable(bus);
    }

    return 0;
}

static s32 ipmb_cmd_enable_int_core(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_enable_s ipmb_enable_info;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_enable_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_enable_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_enable_info.bus]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    ret = ipmb_set_enable(&ipmb_enable_info);
    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[ipmb_enable_info.bus]);
    if (ret != 0) {
        LOG(LOG_ERROR, "ipmb set enable fail, ret = %d", ret);
    }

    return ret;
}

static void ipmb_get_enable_status(ipmb_enable_s *ipmb_enable_info)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    u32 bus_id = ipmb_enable_info->bus;
    void __iomem *ipmb_base_addr;

    ipmb_base_addr = ipmb_mgr->infra_ipmb_map_addr[bus_id];
    ipmb_enable_info->enable = readl(ipmb_base_addr + IPMB_CTR_OFFSET_ADDR) & 0x1;
}

static s32 ipmb_cmd_get_enable_status(unsigned long arg)
{
    ipmb_enable_s ipmb_enable_info;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&ipmb_enable_info, (void __user *)(uintptr_t)arg, sizeof(ipmb_enable_s));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ipmb_get_enable_status(&ipmb_enable_info);

    if (copy_to_user((void __user *)(uintptr_t)arg, &ipmb_enable_info, sizeof(ipmb_enable_s))) {
        LOG(LOG_ERROR, "ipmb_cmd_get_enable_status copy to user fail");
        return -EFAULT;
    }

    return 0;
}

static s32 ipmb_cmd_set_scl(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_scl_s scl_info;
    u32 scl_t1, scl_t2;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&scl_info, (void __user *)(uintptr_t)arg, sizeof(scl_info));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    if ((scl_info.scl > IPMB_SCL_MAX) || (scl_info.scl < IPMB_SCL_MIN)) {
        LOG(LOG_ERROR, "scl %u out range [%u, %u]", scl_info.scl, IPMB_SCL_MIN, IPMB_SCL_MAX);
        return -EINVAL;
    }

    /* 0x2 尽量让高电平居中 */
    scl_t2 = scl_info.scl / 0x2;
    scl_t1 = IPMB_SCL_TOTAL - scl_info.scl + scl_t2;

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[scl_info.bus_id]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    writel(scl_t1, ipmb_mgr->infra_ipmb_map_addr[scl_info.bus_id] + IPMB_WR_TICK1_OFFSET_ADDR);
    writel(scl_t2, ipmb_mgr->infra_ipmb_map_addr[scl_info.bus_id] + IPMB_WR_TICK2_OFFSET_ADDR);

    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[scl_info.bus_id]);

    return 0;
}

static s32 ipmb_cmd_get_scl(unsigned long arg)
{
    ipmb_mgr_s *ipmb_mgr = ipmb_get_mgr();
    ipmb_scl_s scl_info;
    u32 scl_t1, scl_t2;
    s32 ret;

    ret = ipmb_get_and_check_args_comm(&scl_info, (void __user *)(uintptr_t)arg, sizeof(scl_info));
    if (ret) {
        LOG(LOG_ERROR, "get and check args failed, ret: %d", ret);
        return ret;
    }

    ret = down_interruptible(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[scl_info.bus_id]);
    if (ret < 0) {
        LOG(LOG_ERROR, "get sem failed");
        return ret;
    }

    scl_t1 = readl(ipmb_mgr->infra_ipmb_map_addr[scl_info.bus_id] + IPMB_WR_TICK1_OFFSET_ADDR);
    scl_t2 = readl(ipmb_mgr->infra_ipmb_map_addr[scl_info.bus_id] + IPMB_WR_TICK2_OFFSET_ADDR);

    up(&ipmb_mgr->ipmb_devp.ipmb_cfg_sem[scl_info.bus_id]);
    scl_info.scl = IPMB_SCL_TOTAL - (scl_t1 - scl_t2);

    if (copy_to_user((void __user *)(uintptr_t)arg, &scl_info, sizeof(scl_info))) {
        LOG(LOG_ERROR, "scl copy to user failed");
        return -EFAULT;
    }

    return 0;
}

typedef struct {
    u32 cmd;
    s32 (*func)(unsigned long arg);
} ipmb_ioctl_cmd_s;

static const ipmb_ioctl_cmd_s g_ipmb_cmds[] = {
    {IPMB_CMD_INIT, ipmb_cmd_init},
    {IPMB_CMD_READ, ipmb_cmd_read},
    {IPMB_CMD_WRITE, ipmb_cmd_write},
    {IPMB_CMD_GET_ADDR, ipmb_cmd_get_addr},
    {IPMB_CMD_SET_ADDR, ipmb_cmd_set_addr},
    {IPMB_CMD_GET_STATUS, ipmb_cmd_get_status},
    {IPMB_CMD_CHECK, ipmb_cmd_check_data_readable},
    {IPMB_CMD_RESET, ipmb_cmd_reset},
    {IPMB_CMD_SET_ENABLE, ipmb_cmd_enable_int_core},
    {IPMB_CMD_GET_ENABLE, ipmb_cmd_get_enable_status},
    {IPMB_CMD_SET_SCL, ipmb_cmd_set_scl},
    {IPMB_CMD_GET_SCL, ipmb_cmd_get_scl},
    {IPMB_CMD_SET_PRER, ipmb_cmd_set_prer},
    {IPMB_CMD_GET_PRER, ipmb_cmd_get_prer},
    {IPMB_CMD_GET_MTSR_REG, ipmb_cmd_get_mtsr_reg},
    {IPMB_CMD_FORCE_RESET, ipmb_cmd_force_reset},
};

long ipmb_ioctl(struct file *filp, u32 cmd, unsigned long arg)
{
    u32 i;

    for (i = 0; i < ARRAY_SIZE(g_ipmb_cmds); i++) {
        if (cmd == g_ipmb_cmds[i].cmd) {
            return g_ipmb_cmds[i].func(arg);
        }
    }

    LOG(LOG_ERROR, "ipmb cmd(0x%x-0x%x) isn't support!", cmd, _IOC_NR(cmd));

    return -EINVAL;
}
