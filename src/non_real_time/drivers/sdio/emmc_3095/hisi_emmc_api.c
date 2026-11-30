// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisilicon MMC Host driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/freezer.h>
#include <linux/mm.h>
#include <linux/mmc/mmc.h>
#include <linux/mmc/card.h>
#include <linux/module.h>
#include <linux/spinlock_types.h>
#include <linux/uaccess.h>
#include <linux/../../drivers/mmc/core/mmc_ops.h>
#include "comm_knl_api.h"
#include "hwlock_com_api.h"
#include "lp_subsys_csr_addr_define.h"
#include "lp_subsys.h"
#include "hisi_emmc_init.h"
#include "hisi_emmc_api.h"

static s32 hisi_mmc_get_ext_csd_reg(struct mmc_host_priv_info *host, u32 offset, u32 count, u8 __user *buf)
{
    u8 *ext_csd;
    s32 ret;
    u32 safe_count;

    if (count == 0 || count > EXT_CSD_COUNT) {
        hisi_mmc_pr_err("count(%u) is invalid", count);
        return -EINVAL;
    }
    if (offset > EXT_CSD_COUNT - count) {
        hisi_mmc_pr_err("offset(%u) or count(%u) is invalid", offset, count);
        return -EINVAL;
    }

    mmc_claim_host(host->mmc);
    ret = mmc_get_ext_csd(host->mmc->card, &ext_csd);
    mmc_release_host(host->mmc);
    if (ret) {
        hisi_mmc_pr_err("get ext_csd reg failed(%d)", ret);
        return ret;
    }

    safe_count = min_t(u32, count, EXT_CSD_COUNT - offset);
    if (copy_to_user(buf, &ext_csd[offset], safe_count)) {
        hisi_mmc_pr_err("copy to user failed");
        ret = -EFAULT;
    }

    kfree(ext_csd);

    return ret;
}

static s32 hisi_mmc_get_cid_reg(struct mmc_host_priv_info *host, u32 offset, u32 count, u8 __user *buf)
{
    u32 safe_count;

    if (count == 0 || count > CID_COUNT) {
        hisi_mmc_pr_err("count(%u) is invalid", count);
        return -EINVAL;
    }
    if (offset > CID_COUNT - count) {
        hisi_mmc_pr_err("offset(%u) or count(%u) is invalid", offset, count);
        return -EINVAL;
    }

    safe_count = min_t(u32, count, CID_COUNT - offset);
    if (copy_to_user(buf, (u8 *)host->mmc->card->raw_cid + offset, safe_count)) {
        hisi_mmc_pr_err("copy to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 hisi_mmc_get_csd_reg(struct mmc_host_priv_info *host, u32 offset, u32 count, u8 __user *buf)
{
    u32 safe_count;

    if (count == 0 || count > CSD_COUNT) {
        hisi_mmc_pr_err("count(%u) is invalid", count);
        return -EINVAL;
    }
    if (offset > CSD_COUNT - count) {
        hisi_mmc_pr_err("offset(%u) or count(%u) is invalid", offset, count);
        return -EINVAL;
    }

    safe_count = min_t(u32, count, CSD_COUNT - offset);
    if (copy_to_user(buf, (u8 *)host->mmc->card->raw_csd + offset, safe_count)) {
        hisi_mmc_pr_err("copy to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 hisi_mmc_get_regs(struct mmc_host_priv_info *host, u64 arg)
{
    struct mmc_reg_info mmc_opt_s;
    s32 ret;

    if (copy_from_user(&mmc_opt_s, (void __user *)(uintptr_t)arg, sizeof(struct mmc_reg_info))) {
        hisi_mmc_pr_err("copy from user failed");
        return -EFAULT;
    }

    if (!mmc_opt_s.buf) {
        hisi_mmc_pr_err("mmc_opt_s buf is NULL");
        return -EINVAL;
    }

    switch (mmc_opt_s.reg_type) {
        case MMC_EXT_CSD:
            ret = hisi_mmc_get_ext_csd_reg(host, mmc_opt_s.reg_offset, mmc_opt_s.length, mmc_opt_s.buf);
            break;
        case MMC_CID:
            ret = hisi_mmc_get_cid_reg(host, mmc_opt_s.reg_offset, mmc_opt_s.length, mmc_opt_s.buf);
            break;
        case MMC_CSD:
            ret = hisi_mmc_get_csd_reg(host, mmc_opt_s.reg_offset, mmc_opt_s.length, mmc_opt_s.buf);
            break;
        default:
            hisi_mmc_pr_err("type(%d) is invalid", mmc_opt_s.reg_type);
            ret = -EINVAL;
    }

    return ret;
}

static s32 hisi_mmc_get_write_info(struct mmc_host_priv_info *host, u64 arg)
{
    struct mmc_write_info write_info;
    ulong flags;

    if (copy_from_user(&write_info, (void __user *)(uintptr_t)arg, sizeof(struct mmc_write_info))) {
        hisi_mmc_pr_err("copy from user failed");
        return -EFAULT;
    }

    spin_lock_irqsave(&host->lock, flags);
    write_info.write_bytes = host->write_total_bytes;
    write_info.write_time = (jiffies - host->write_total_time) / HZ;

    if (write_info.clear_flag) {
        host->write_total_bytes = 0;
        host->write_total_time = jiffies;
    }
    spin_unlock_irqrestore(&host->lock, flags);

    if (copy_to_user((void __user *)(uintptr_t)arg, &write_info, sizeof(struct mmc_write_info))) {
        hisi_mmc_pr_err("copy to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 hisi_mmc_config_tmp_protect(struct mmc_host_priv_info *host, u8 enable, u32 addr)
{
    struct mmc_command cmd = {0};
    unsigned long timeout = jiffies + msecs_to_jiffies(500);
    s32 ret;

    cmd.opcode = ((enable != 0) ? MMC_SET_WRITE_PROT : MMC_CLR_WRITE_PROT);

    cmd.arg = addr;
    cmd.flags = MMC_RSP_R1B;
    ret = mmc_wait_for_cmd(host->mmc, &cmd, MMC_CMD_RETRIES);
    if (ret) {
        hisi_mmc_pr_err("wait cmd(%u) failed, ret = %d", cmd.opcode, ret);
        return ret;
    }

    do {
        (void)memset_s(&cmd, sizeof(struct mmc_command), 0, sizeof(struct mmc_command));
        cmd.opcode = MMC_SEND_STATUS;
        cmd.flags = MMC_RSP_R1;
        cmd.arg = host->mmc->card->rca << 16; /* RCA地址需左移16位 */
        ret = mmc_wait_for_cmd(host->mmc, &cmd, 0);
        if (ret || R1_STATUS(cmd.resp[0])) {
            hisi_mmc_pr_err("wait cmd failed, ret(%d), resp(0x%x)", ret, cmd.resp[0]);
            return -EIO;
        }

        if ((cmd.resp[0] & R1_READY_FOR_DATA) && R1_CURRENT_STATE(cmd.resp[0]) != R1_STATE_PRG) {
            break;
        }

        if (time_after(jiffies, timeout)) {
            hisi_mmc_pr_err("Error: wait cmd timeout");
            return -EIO;
        }

        usleep_range(10, 20); /* 休眠10-20us */
    } while (1);

    return ret;
}

static int hisi_mmc_config_gpp_protect(struct mmc_host_priv_info *host, u8 type, u8 area)
{
    u32 timeout = host->mmc->card->ext_csd.part_time;
    u32 wp_gp_size, wp_gp_count;
    u32 blk_off, i;
    u8 gpp_id, cur_area;
    u8 *ext_csd;
    s32 ret;

    if (area > MMC_AREA_MAX_NUM || area < GPP0_AREA_INDEX) {
        hisi_mmc_pr_err("area(%u) is invalid", area);
        return -EINVAL;
    }

    ret = mmc_get_ext_csd(host->mmc->card, &ext_csd);
    if (ret) {
        hisi_mmc_pr_err("get ext_csd reg failed(%d)", ret);
        return ret;
    }
    cur_area = ext_csd[EXT_CSD_PART_CONFIG];

    ret = mmc_switch(host->mmc->card, EXT_CSD_CMD_SET_NORMAL, EXT_CSD_PART_CONFIG, area, timeout);
    if (ret) {
        hisi_mmc_pr_err("switch area(%u) failed, ret = %d", area, ret);
        goto exit;
    }

    gpp_id = area - GPP0_AREA_INDEX;
    wp_gp_count = ext_csd[EXT_CSD_GP_SIZE_MULT + 0 + GPP_BASE_OFFSET * gpp_id] +
                  (ext_csd[EXT_CSD_GP_SIZE_MULT + 1 + GPP_BASE_OFFSET * gpp_id] << SHIFT_8BIT) +
                  (ext_csd[EXT_CSD_GP_SIZE_MULT + 0x2 + GPP_BASE_OFFSET * gpp_id] << SHIFT_16BIT);

    /* Group size: wp_grp_size * erase_frp_size * 1024 */
    wp_gp_size = ext_csd[EXT_CSD_HC_WP_GRP_SIZE] * ext_csd[EXT_CSD_HC_ERASE_GRP_SIZE] * 1024;

    for (i = 0; i < wp_gp_count; i++) {
        blk_off = i * wp_gp_size;
        ret = hisi_mmc_config_tmp_protect(host, type, blk_off);
        if (ret) {
            hisi_mmc_pr_err("type(%u) blk_off(%u) wr-protect failed", type, blk_off);
            goto exit;
        }
    }

    ret = mmc_switch(host->mmc->card, EXT_CSD_CMD_SET_NORMAL, EXT_CSD_PART_CONFIG, cur_area, timeout);
    if (ret) {
        hisi_mmc_pr_err("switch area(%u) failed, ret = %d\n", cur_area, ret);
    }

exit:
    kfree(ext_csd);

    return ret;
}

static int hisi_mmc_config_protect(struct mmc_host_priv_info *host, u64 arg)
{
    struct mmc_protect_info area_info;
    int ret;

    if (copy_from_user(&area_info, (void __user *)(uintptr_t)arg, sizeof(struct mmc_protect_info))) {
        hisi_mmc_pr_err("copy from user failed");
        return -EFAULT;
    }

    mmc_claim_host(host->mmc);
    ret = hisi_mmc_config_gpp_protect(host, area_info.type, area_info.area_index);
    mmc_release_host(host->mmc);

    return ret;
}

static s32 hisi_mmc_download_data(struct mmc_host *mmc, struct mmc_ffu_info *ffu)
{
    struct mmc_command cmd = {0};
    struct mmc_data data = {0};
    struct mmc_request mrq = {0};
    struct scatterlist sg = {0};
    u8 *ker_buf = NULL;
    s32 page_order;
    s32 ret = 0;

    page_order = get_order(ffu->blk_num * MMC_MAX_BLOCK_SIZE);
    ker_buf = (unsigned char *)(uintptr_t)__get_free_pages(GFP_KERNEL, page_order);
    if (!ker_buf) {
        hisi_mmc_pr_err("get free pages failed");
        return -ENOMEM;
    }

    if (copy_from_user(ker_buf, (void __user *)ffu->fw_buf, MMC_MAX_BLOCK_SIZE * ffu->blk_num)) {
        hisi_mmc_pr_err("copy from user failed");
        free_pages((uintptr_t)ker_buf, page_order);
        return -EFAULT;
    }

    sg_init_one(&sg, ker_buf, MMC_MAX_BLOCK_SIZE * ffu->blk_num);

    data.blksz = MMC_MAX_BLOCK_SIZE;
    data.blocks = ffu->blk_num;
    data.flags = MMC_DATA_WRITE;
    data.sg = &sg;
    data.sg_len = 1;

    cmd.opcode = MMC_WRITE_MULTIPLE_BLOCK;
    cmd.arg = ffu->wr_cmd_arg;
    cmd.flags = MMC_RSP_R1 | MMC_CMD_ADTC;
    mrq.cmd = &cmd;
    mrq.data = &data;

    mmc_set_data_timeout(&data, mmc->card);
    mmc_wait_for_req(mmc, &mrq);
    if (cmd.error || data.error) {
        hisi_mmc_pr_err("cmd or data response error(%d %d)", cmd.error, data.error);
        ret = -EIO;
    }

    free_pages((uintptr_t)ker_buf, page_order);

    return ret;
}

static int hisi_emmc_check_support_ffu(struct mmc_card *card, u8 *ext_csd)
{
    int ret;

    /* 判断是否支持FFU功能 */
    if ((ext_csd[MMC_EXT_CSD_FFU_SUPPORTED_MODES] & BIT(0)) == 0) {
        hisi_mmc_pr_err("The emmc not support FFU");
        return -EFAULT;
    }

    /* FFU升级功能如果被禁止，需要激活 */
    if (ext_csd[MMC_EXT_CSD_FFU_FW_CONFIG] & BIT(0)) {
        ret = mmc_switch(card, EXT_CSD_CMD_SET_NORMAL, MMC_EXT_CSD_FFU_FW_CONFIG, 0x0, card->ext_csd.part_time);
        if (ret) {
            hisi_mmc_pr_err("set ffu fw config failed(%d)", ret);
            return -EFAULT;
        }
    }

    return 0;
}

static int hisi_mmc_upgrade_firmware(struct mmc_host_priv_info *host, struct mmc_ffu_info *ffu)
{
    struct mmc_card *card = host->mmc->card;
    u8 *ext_csd = NULL;
    int ret, ret1;

    ret = mmc_get_ext_csd(card, &ext_csd);
    if (ret) {
        hisi_mmc_pr_err("get ext csd failed(%d)", ret);
        return ret;
    }

    ret = hisi_emmc_check_support_ffu(card, ext_csd);
    if (ret) {
        goto free_csd;
    }

    ret = mmc_switch(card, EXT_CSD_CMD_SET_NORMAL, MMC_EXT_CSD_MODE_CONFIG, 0x1, card->ext_csd.part_time);
    if (ret) {
        hisi_mmc_pr_err("set ffu mode failed(%d)", ret);
        goto free_csd;
    }

    mdelay(1);
    ret = hisi_mmc_download_data(host->mmc, ffu);
    if (ret) {
        hisi_mmc_pr_err("download data failed(%d)", ret);
        goto exit;
    }

    ret = mmc_send_status(card, NULL);
    if (ret) {
        hisi_mmc_pr_err("send status failed(%d)", ret);
        goto exit;
    }

    /* 判断是否支持自动安装 */
    if (ext_csd[MMC_EXT_CSD_FFU_FEATURES] & BIT(0)) {
        ret = mmc_switch(card, EXT_CSD_CMD_SET_NORMAL, MMC_EXT_CSD_MODE_OPERATION_CODES, 0x1, card->ext_csd.part_time);
        if (ret) {
            goto exit;
        }
        kfree(ext_csd);
        return ret;
    }

exit:
    /* 退出ffu模式 */
    ret1 = mmc_switch(card, EXT_CSD_CMD_SET_NORMAL, MMC_EXT_CSD_MODE_CONFIG, 0x0, card->ext_csd.part_time);
    if (ret1) {
        hisi_mmc_pr_err("exit ffu mode failed(%d)", ret1);
    }

free_csd:
    kfree(ext_csd);

    return ret;
}

static int hisi_mmc_fw_update(struct mmc_host_priv_info *host, u64 arg)
{
    struct mmc_ffu_info ffu = {0};
    int ret;

    if (copy_from_user(&ffu, (void __user *)(uintptr_t)arg, sizeof(struct mmc_ffu_info))) {
        hisi_mmc_pr_err("copy from user failed");
        return -EFAULT;
    }

    if (!ffu.fw_buf || !ffu.blk_num || ffu.blk_num > MMC_MAX_BLOCK_COUNT) {
        hisi_mmc_pr_err("parameter error blk_num(%u)", ffu.blk_num);
        return -EINVAL;
    }

    if (!host->mmc->card || !host->mmc->card->ext_csd.ffu_capable) {
        hisi_mmc_pr_err("card is NULL or ffu is not support");
        return -EINVAL;
    }

    mmc_claim_host(host->mmc);
    ret = hisi_mmc_upgrade_firmware(host, &ffu);
    mmc_release_host(host->mmc);

    return ret;
}

static int check_erase_parameters(struct mmc_host_priv_info *host, u64 arg, struct mmc_do_erase_info *erase_info)
{
    if (copy_from_user(erase_info, (void __user *)(uintptr_t)arg, sizeof(*erase_info))) {
        hisi_mmc_pr_err("copy from user failed");
        return -EFAULT;
    }

    hisi_mmc_pr_info("erase addr:0x%x blk_num:%u arg:%u erase_area:%u card_type:%u card_erasesize:%u",
        erase_info->start_addr_arg, erase_info->blk_num, erase_info->erase_arg, erase_info->erase_area,
        host->mmc->card->type, host->mmc->card->erase_size);

    if ((erase_info->erase_area > MMC_AREA_MAX_NUM || erase_info->erase_area < GPP0_AREA_INDEX) &&
        (erase_info->erase_area != 0)) {
        hisi_mmc_pr_err("area(%u) is invalid", erase_info->erase_area);
        return -EINVAL;
    }

    if (erase_info->erase_arg != EMMC_ERASE_GROUP_MODE &&
        erase_info->erase_arg != EMMC_ERASE_TRIM_MODE &&
        erase_info->erase_arg != EMMC_ERASE_DISCARD_MODE) {
        hisi_mmc_pr_err("erase_arg(%u) is invalid", erase_info->erase_arg);
        return -EINVAL;
    }

    if (!mmc_can_erase(host->mmc->card)) {
        hisi_mmc_pr_err("mmc can't erase");
        return -EAGAIN;
    }

    return 0;
}

static int prepare_erase_area(struct mmc_card *card, struct mmc_do_erase_info *erase_info, u32 *area_size, u8 *cur_area)
{
    u8 *ext_csd = NULL;
    u32 temp_size;
    int ret;

    ret = mmc_get_ext_csd(card, &ext_csd);
    if (ret) {
        hisi_mmc_pr_err("get ext csd failed");
        return ret;
    }

    *cur_area = ext_csd[EXT_CSD_PART_CONFIG];

    ret = mmc_switch(card, EXT_CSD_CMD_SET_NORMAL, EXT_CSD_PART_CONFIG,
                     erase_info->erase_area, card->ext_csd.part_time);
    if (ret) {
        hisi_mmc_pr_err("mmc switch area(%u) failed", erase_info->erase_area);
        goto out;
    }

    if (erase_info->erase_area == 0) {
        temp_size = ext_csd[EXT_CSD_SEC_CNT] +
                    (ext_csd[EXT_CSD_SEC_CNT + SEC_CNT_OFFSET_1] << SHIFT_8BIT) +
                    (ext_csd[EXT_CSD_SEC_CNT + SEC_CNT_OFFSET_2] << SHIFT_16BIT) +
                    (ext_csd[EXT_CSD_SEC_CNT + SEC_CNT_OFFSET_3] << SHIFT_24BIT);
    } else {
        temp_size = HISI_EMMC_ERASE_GPP_SIZE;
    }

    if ((erase_info->start_addr_arg > temp_size) ||
        (erase_info->blk_num > temp_size - erase_info->start_addr_arg)) {
        hisi_mmc_pr_err("mmc erase out of range, max block is %u, block num is %u",
                        temp_size, erase_info->blk_num);
        ret = -ERANGE;
        goto out;
    }

    *area_size = temp_size;
    kfree(ext_csd);
    return 0;

out:
    kfree(ext_csd);
    return ret;
}

static int do_erase_operation(struct mmc_card *card, struct mmc_do_erase_info *erase_info)
{
    int ret;

    ret = mmc_erase(card, erase_info->start_addr_arg, erase_info->blk_num, erase_info->erase_arg);
    if (ret) {
        hisi_mmc_pr_err("mmc erase failed, ret[%d]", ret);
    }
    return ret;
}

static int restore_erase_area(struct mmc_card *card, u8 cur_area)
{
    int ret = mmc_switch(card, EXT_CSD_CMD_SET_NORMAL, EXT_CSD_PART_CONFIG, cur_area, card->ext_csd.part_time);
    if (ret) {
        hisi_mmc_pr_err("mmc switch area(%u) failed", cur_area);
    }
    return ret;
}

static int hisi_mmc_erase(struct mmc_host_priv_info *host, u64 arg)
{
    struct mmc_do_erase_info erase_info;
    struct mmc_card *card = host->mmc->card;
    u32 area_size;
    u8 cur_area;
    int ret;

    ret = check_erase_parameters(host, arg, &erase_info);
    if (ret) {
        return ret;
    }

    mmc_claim_host(host->mmc);

    ret = prepare_erase_area(card, &erase_info, &area_size, &cur_area);
    if (ret) {
        goto release_host;
    }

    ret = do_erase_operation(card, &erase_info);

    ret = restore_erase_area(card, cur_area);
    if (ret)
        ret = -EFAULT;

release_host:
    mmc_release_host(host->mmc);
    return ret;
}

static s32 hisi_mmc_get_statistic(struct mmc_host_priv_info *host, u64 arg)
{
    struct mmc_statistics_info mmc_statistics = {0};

    if (copy_from_user(&mmc_statistics, (void __user *)(uintptr_t)arg, sizeof(struct mmc_statistics_info))) {
        hisi_mmc_pr_err("copy from user failed");
        return -EFAULT;
    }

    mutex_lock(&host->mmc_stat_lock);
    if (mmc_statistics.clr_flag) {
        (void)memset_s(&host->stat, sizeof(struct mmc_error_statistics), 0, sizeof(struct mmc_error_statistics));
        mutex_unlock(&host->mmc_stat_lock);
        return 0;
    }

    (void)memcpy_s(&mmc_statistics.stat, sizeof(struct mmc_error_statistics),
                   &host->stat, sizeof(struct mmc_error_statistics));
    mutex_unlock(&host->mmc_stat_lock);

    if (copy_to_user((void __user *)(uintptr_t)arg, &mmc_statistics, sizeof(struct mmc_statistics_info))) {
        hisi_mmc_pr_err("copy to user failed");
        return -EFAULT;
    }

    return 0;
}

static s32 hisi_mmc_get_jbl_health_req(struct mmc_host *mmc, struct mmc_health_info *health_info)
{
    struct mmc_command cmd = {0};
    struct mmc_request mrq = {0};
    struct scatterlist sg = {0};
    struct mmc_data data = {0};
    u8 *buf = NULL;
    s32 ret = 0;

    buf = (u8 *)kzalloc(MMC_MAX_BLOCK_SIZE, GFP_KERNEL);
    if (!buf) {
        LOG(LOG_ERROR, "kzalloc buf failed");
        return -ENOMEM;
    }

    sg_init_one(&sg, buf, MMC_MAX_BLOCK_SIZE);

    data.blksz = MMC_MAX_BLOCK_SIZE;
    data.blocks = 1;
    data.flags = MMC_DATA_READ;
    data.sg = &sg;
    data.sg_len = 1;

    cmd.opcode = health_info->cmd;
    cmd.arg = health_info->arg;
    cmd.flags = MMC_RSP_R1;
    mrq.cmd = &cmd;
    mrq.data = &data;

    mmc_set_data_timeout(&data, mmc->card);
    mmc_wait_for_req(mmc, &mrq);
    if (cmd.error || data.error) {
        LOG(LOG_ERROR, "cmd or data response error(%d %d)", cmd.error, data.error);
        kfree(buf);
        return -EIO;
    }

    if (copy_to_user(health_info->user_buf, buf, MMC_MAX_BLOCK_SIZE)) {
        LOG(LOG_ERROR, "copy jbl health info to user failed");
        ret = -EFAULT;
    }

    kfree(buf);

    return ret;
}

static s32 hisi_mmc_check_cmd_arg_valid(struct mmc_health_info *health_info)
{
    if (health_info->user_buf == NULL) {
        LOG(LOG_ERROR, "user buf is null!");
        return -EINVAL;
    }

    if (health_info->user_buf_len < MMC_MAX_BLOCK_SIZE) {
        LOG(LOG_ERROR, "buf_len(%u) is invalid", health_info->user_buf_len);
        return -EINVAL;
    }

    if (health_info->cmd != CMD56 || health_info->arg != JBL_CMD56_ARG) {
        LOG(LOG_ERROR, "cmd(%u) not support or arg(0x%x) invalid", health_info->cmd, health_info->arg);
        return -EINVAL;
    }

    return 0;
}

static s32 hisi_mmc_get_jbl_health_report(struct mmc_host_priv_info *host, u64 arg)
{
    struct mmc_health_info health_info = { 0 };
    s32 ret;

    if (copy_from_user(&health_info, (void __user *)(uintptr_t)arg, sizeof(struct mmc_health_info))) {
        LOG(LOG_ERROR, "copy from user failed");
        return -EFAULT;
    }

    ret = hisi_mmc_check_cmd_arg_valid(&health_info);
    if (ret) {
        return ret;
    }

    mmc_claim_host(host->mmc);

    ret = hisi_mmc_get_jbl_health_req(host->mmc, &health_info);
    if (ret) {
        LOG(LOG_ERROR, "mmc get jbl health repoort failed");
    }

    mmc_release_host(host->mmc);

    return ret;
}

long hisi_mmc_ioctl(struct file *pfile, u32 cmd, unsigned long arg)
{
    struct mmc_host_priv_info *host = container_of(pfile->private_data, struct mmc_host_priv_info, miscdev);

    switch (cmd) {
        case MMC_CMD_GET_REG:
            return hisi_mmc_get_regs(host, arg);
        case MMC_CMD_GET_WRITE_INFO:
            return hisi_mmc_get_write_info(host, arg);
        case MMC_CMD_CONFIG_PROTECT:
            return hisi_mmc_config_protect(host, arg);
        case MMC_CMD_FW_UPDATE:
            return hisi_mmc_fw_update(host, arg);
        case MMC_CMD_ERASE_DATA:
            return hisi_mmc_erase(host, arg);
        case MMC_CMD_ERR_STATISTIC:
            return hisi_mmc_get_statistic(host, arg);
        case MMC_GET_JBL_HEALTH_REPORT:
            return hisi_mmc_get_jbl_health_report(host, arg);
        default:
            hisi_mmc_pr_err("cmd(%u) is invalid", _IOC_NR(cmd));
            return -EINVAL;
    }
}
