// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * dfx misc gmac func code.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/cdev.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include "comm_knl_api.h"
#include "hp_subsys.h"
#include "gmac_csr_addr_define.h"
#include "pcu_csr_addr_define.h"
#include "hp_sub_c_union_define.h"
#include "hp_sub_csr_addr_define.h"
#include "dfx_callback_framework.h"
#include "dfx_module_api.h"
#include "dfx_usr_api.h"
#include "dfx_core.h"
#include "dfx_misc_gmac.h"

static const unsigned int map_base[] = {
    0x1d200000,  // gmac_0
    0x1d210000,  // gmac_1
    0x1d220000,  // gmac_2
    0x1d230000,  // gmac_3
};

static long dfx_get_gmac_err_status(u32 cmd, unsigned long arg)
{
    dfx_gmac_err_count_s gmac_err_status;
    void *map = NULL;
    static const unsigned int map_size = 0x10000;

    if (copy_from_user(&gmac_err_status, (void __user *)(uintptr_t)arg, sizeof(gmac_err_status))) {
        LOG(LOG_ERROR, "dfx copy_from_user failed!");
        return -EFAULT;
    }

    if (gmac_err_status.id >= ARRAY_SIZE(map_base)) {
        LOG(LOG_ERROR, "dfx invalid id %u!", gmac_err_status.id);
        return -EINVAL;
    }

    map = ioremap(map_base[gmac_err_status.id], map_size);
    if (!map) {
        LOG(LOG_ERROR, "dfx map error!");
        return -EFAULT;
    }

    gmac_err_status.rx_fcs_errors = ioread32(map + GMAC_CSR_RX_FCS_ERRORS_OFFSET_ADDR);
    gmac_err_status.rx_data_err = ioread32(map + GMAC_CSR_RX_DATA_ERR_OFFSET_ADDR);
    gmac_err_status.rx_short_err_cnt = ioread32(map + GMAC_CSR_RX_SHORT_ERR_CNT_OFFSET_ADDR);
    gmac_err_status.tx_excessive_length_drop = ioread32(map + GMAC_CSR_TX_EXCESSIVE_LENGTH_DROP_OFFSET_ADDR);
    gmac_err_status.tx_underrun = ioread32(map + GMAC_CSR_TX_UNDERRUN_OFFSET_ADDR);
    gmac_err_status.tx_crc_error = ioread32(map + GMAC_CSR_TX_CRC_ERROR_OFFSET_ADDR);

    iounmap(map);

    if (copy_to_user((void __user *)(uintptr_t)arg, &gmac_err_status, sizeof(gmac_err_status))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    } else {
        return 0;
    }
}

static long dfx_get_gmac_short_runts_thr(u32 cmd, unsigned long arg)
{
    dfx_gmac_short_runts_thr_s gmac_runts_thr;
    void *map = NULL;
    static const unsigned int map_size = 0x10000;

    if (copy_from_user(&gmac_runts_thr, (void __user *)(uintptr_t)arg, sizeof(gmac_runts_thr))) {
        LOG(LOG_ERROR, "dfx copy_from_user failed!");
        return -EFAULT;
    }

    if (gmac_runts_thr.id >= ARRAY_SIZE(map_base)) {
        LOG(LOG_ERROR, "dfx invalid id %u!", gmac_runts_thr.id);
        return -EINVAL;
    }

    map = ioremap(map_base[gmac_runts_thr.id], map_size);
    if (!map) {
        LOG(LOG_ERROR, "dfx map error!");
        return -EFAULT;
    }

    gmac_runts_thr.short_runts_thr.value = ioread32(map + GMAC_CSR_SHORT_RUNTS_THR_OFFSET_ADDR);

    iounmap(map);

    if (copy_to_user((void __user *)(uintptr_t)arg, &gmac_runts_thr, sizeof(gmac_runts_thr))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    } else {
        return 0;
    }
}

static long dfx_get_gmac_max_frame_size(u32 cmd, unsigned long arg)
{
    dfx_gmac_max_frm_size_s gmac_max_size;
    void *map = NULL;
    static const unsigned int map_size = 0x10000;

    if (copy_from_user(&gmac_max_size, (void __user *)(uintptr_t)arg, sizeof(gmac_max_size))) {
        LOG(LOG_ERROR, "dfx copy_from_user failed!");
        return -EFAULT;
    }

    if (gmac_max_size.id >= ARRAY_SIZE(map_base)) {
        LOG(LOG_ERROR, "dfx invalid id %u!", gmac_max_size.id);
        return -EINVAL;
    }

    map = ioremap(map_base[gmac_max_size.id], map_size);
    if (!map) {
        LOG(LOG_ERROR, "dfx map error!");
        return -EFAULT;
    }

    gmac_max_size.max_frm_size_u.value = ioread32(map + GMAC_CSR_MAX_FRM_SIZE_OFFSET_ADDR);

    iounmap(map);

    if (copy_to_user((void __user *)(uintptr_t)arg, &gmac_max_size, sizeof(gmac_max_size))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    } else {
        return 0;
    }
}

static long dfx_get_gmac_dfx_info(u32 cmd, unsigned long arg)
{
    static const unsigned int map_size = 0x10000;
    dfx_gmac_dfx_info_s gmac_dfx_info = {0};
    void *map = NULL;

    if (copy_from_user(&gmac_dfx_info, (void __user *)(uintptr_t)arg, sizeof(gmac_dfx_info))) {
        LOG(LOG_ERROR, "dfx copy_from_user failed!");
        return -EFAULT;
    }

    if (gmac_dfx_info.id >= ARRAY_SIZE(map_base)) {
        LOG(LOG_ERROR, "dfx invalid id %u!", gmac_dfx_info.id);
        return -EINVAL;
    }

    map = ioremap(map_base[gmac_dfx_info.id], map_size);
    if (!map) {
        LOG(LOG_ERROR, "dfx map error!");
        return -EFAULT;
    }

    gmac_dfx_info.an_neg_state_u.value = ioread32(map + GMAC_CSR_AN_NEG_STATE_OFFSET_ADDR);
    gmac_dfx_info.rx_fw_ctrl_frame_cnt = ioread32(map + GMAC_CSR_RX_PAUSE_MACCONTROL_FRAMCOUNTER_OFFSET_ADDR);
    gmac_dfx_info.tx_fw_ctrl_frame_cnt = ioread32(map + GMAC_CSR_TX_PAUSE_FRAMES_OFFSET_ADDR);
    gmac_dfx_info.cf_cff_data_num_u.value = ioread32(map + PCU_CSR_CF_CFF_DATA_NUM_OFFSET_ADDR);

    iounmap(map);

    if (copy_to_user((void __user *)(uintptr_t)arg, &gmac_dfx_info, sizeof(gmac_dfx_info))) {
        LOG(LOG_ERROR, "dfx copy_to_user failed!");
        return -EFAULT;
    } else {
        return 0;
    }
}

static void hp_ecc_irq_enable(bool enabled)
{
    u32 enabled_bit = enabled ? HP_GMAC_ECC_ERR_MASK : 0;

    hp_subsys_reg_write(HP_SUB_CSR_HP_ECC_INT_EN_OFFSET_ADDR, enabled_bit);
}

static irqreturn_t dfx_misc_hp_gmac_ecc_err_handle(s32 irq, void *data)
{
    u_hp_gmac_mem_ecc ecc_state = {};

    hp_ecc_irq_enable(false);
    hp_subsys_reg_read(HP_SUB_CSR_HP_GMAC_MEM_ECC_OFFSET_ADDR, &ecc_state.val);

    if (ecc_state.bits.gmac_mem_uerr != 0) {
        LOG(LOG_PRINT, "gmac 2bit ecc error: 0x%x", ecc_state.bits.gmac_mem_uerr);
    } else if (ecc_state.bits.gmac_mem_err != 0) {
        LOG(LOG_PRINT, "gmac 1bit ecc error: 0x%x", ecc_state.bits.gmac_mem_err);
    }

    /* 写1表示清空ecc错误, 否则会持续报中断 */
    hp_subsys_reg_write(HP_SUB_CSR_HP_GMAC_MEM_ECC_OFFSET_ADDR, ecc_state.val);
    hp_ecc_irq_enable(true);
    return IRQ_HANDLED;
}

static gmac_module_reg_info_s g_gmac_global_table[] = {
    {"DUPLEX_TYPE", 0x0008},
    {"MAX_FRM_SIZE", 0x003C},
    {"PORT_MODE", 0x0040},
    {"AN_NEG_STATE", 0x0058},
    {"RX_PAUSE_COUNTER", 0x00C8},
    {"TX_PAUSE_FRAMES", 0x015C},
    {"CF_INTRPT_STAT", 0x0434},
    {"CF_CFF_DATA_NUM", 0x045C},
    {"CF_IND_TXINT_MSK", 0x0694},
    {"CF_IND_TXINT_STAT", 0x0698},
    {"CF_IND_RXINT_MSK", 0x06A0},
    {"CF_IND_RXINT_STAT", 0x06A4},
};

static void gmac_reg_dump(u32 gmac_id)
{
    void __iomem *base_addr;
    u32 i, reg_val;
    void *map = NULL;
    static const unsigned int map_size = 0x10000;

    map = ioremap(map_base[gmac_id], map_size);
    if (!map) {
        LOG(LOG_ERROR, "dfx map error!");
    }

    for (i = 0; i < ARRAY_SIZE(g_gmac_global_table); i++) {
        base_addr = map + g_gmac_global_table[i].offset;
        reg_val = readl(base_addr);
        KBOX_MSG(KBOX_DUMP, "gmac %u: offset(0x%04x) reg_val = 0x%08x\n",
                 gmac_id, g_gmac_global_table[i].offset, reg_val);
    }

    iounmap(map);
}

void gmac_register_dump(void *arg)
{
    u32 gmac_id;

    for (gmac_id = 0; gmac_id < MAX_GMAC_NUM; gmac_id++) {
        gmac_reg_dump(gmac_id);
    }
    (void)arg; /* for code check */
}

dfx_user_func_s g_gmac_func_table[] = {
    {DFX_CMD_GET_GMAC_ERR_STATUS, dfx_get_gmac_err_status},
    {DFX_CMD_GET_GMAC_SHORT_RUNTS_THR, dfx_get_gmac_short_runts_thr},
    {DFX_CMD_GET_GMAC_MAX_FRM_SIZE, dfx_get_gmac_max_frame_size},
    {DFX_CMD_GET_GMAC_DFX_INFO, dfx_get_gmac_dfx_info},
};

static s32 dfx_core_register_gmac_irq(dfx_core_priv_s *priv)
{
    s32 ret;
    u32 irq_num;
    struct device_node *node = priv->pdev->dev.of_node;

    /* 获取中断号 */
    irq_num = irq_of_parse_and_map(node, 0);
    if (!irq_num) {
        LOG(LOG_ERROR, "dfx core irq_of_parse_and_map failed");
        return -EPERM;
    }

    ret = request_irq(irq_num, dfx_misc_hp_gmac_ecc_err_handle, 0, "hp_gmac_ecc_error", priv);
    if (ret) {
        LOG(LOG_ERROR, "hp_gmac_ecc_error irq request_irq failed, ret = %d", ret);
        return ret;
    }

    priv->gmac_ecc_irq_num = irq_num;
    hp_ecc_irq_enable(true);
    return 0;
}

s32 dfx_misc_gmac_init(dfx_core_priv_s *priv)
{
    s32 ret;

    ret = dfx_core_register_gmac_irq(priv);
    if (ret) {
        LOG(LOG_ERROR, "hp gmac ecc error request_irq failed: %d", ret);
        return ret;
    }

    ret = dfx_dump_register("gmac", DFX_DUMP_IDX_HP_GMAC, gmac_register_dump, NULL);
    if (ret) {
        LOG(LOG_ERROR, "dfx dump register gmac failed!");
        dfx_misc_gmac_free_irq(priv);
        return ret;
    }

    ret = dfx_core_register_user_func(g_gmac_func_table, ARRAY_SIZE(g_gmac_func_table));
    if (ret) {
        LOG(LOG_ERROR, "dfx gmac register user func failed.\n");
        dfx_misc_gmac_exit(priv);
    }

    return ret;
}

void dfx_misc_gmac_free_irq(dfx_core_priv_s *priv)
{
    if (priv->gmac_ecc_irq_num) {
        free_irq(priv->gmac_ecc_irq_num, priv);
        priv->gmac_ecc_irq_num = 0;
    }
}

void dfx_misc_gmac_exit(dfx_core_priv_s *priv)
{
    dfx_dump_unregister(DFX_DUMP_IDX_HP_GMAC);
    dfx_misc_gmac_free_irq(priv);
}