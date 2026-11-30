// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * public module comm external interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "lp_subsys.h"
#include "disp_subsys.h"
#include "io_cfg_api.h"
#include "io_cfg_drv.h"
#include "io_cfg_tbl.h"
#include "io_config_r_addr_define.h"
#include "io_cfg_hw.h"

static spinlock_t lock;
/* IO_CONFIG共控制148个GPIO脚的驱动力, 数组用于记录io管脚与pad的对应关系, 数组下标表示gpio管脚号, 数组值表示pad号 */
static u8 g_epad[IO_CFG_DRV_MAX_ID + 1] = {
    146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
    23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51,
    52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80,
    81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107,
    108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 128, 0, 0, 0, 0, 0,
    0, 0, 0, 138, 139, 140, 141, 142, 143, 144, 145
};

void iocfg_reg_read(u32 reg_offset, u32 *reg_val)
{
    if (reg_offset >= MAX_IOCFG_REG_OFFSET || reg_val == NULL) {
        LOG(LOG_ERROR, "io reg read reg_offset(%u) invalid!", reg_offset);
        return;
    }

    spin_lock(&lock);
    *reg_val = readl(get_iocfg_priv()->regbase + reg_offset);
    spin_unlock(&lock);

    return;
}
EXPORT_SYMBOL(iocfg_reg_read);

s32 iocfg_reg_read_write(u32 reg_offset, u32 reg_mask, u32 val)
{
    u32 reg_val;

    if (reg_offset >= MAX_IOCFG_REG_OFFSET) {
        LOG(LOG_ERROR, "io reg write reg_offset(%u) invalid!", reg_offset);
        return -EINVAL;
    }

    spin_lock(&lock);
    reg_val = readl(get_iocfg_priv()->regbase+ reg_offset);
    reg_val &= ~reg_mask;
    reg_val |= (val & reg_mask);
    writel(reg_val, (void *)(get_iocfg_priv()->regbase + reg_offset));
    spin_unlock(&lock);

    return 0;
}
EXPORT_SYMBOL(iocfg_reg_read_write);

s32 iocfg_drv_write(u32 pin_id, u32 val)
{
    u32 offset;

    if (pin_id > IO_CFG_DRV_MAX_ID || g_epad[pin_id] == 0) {
        LOG(LOG_ERROR, "pin_id%u out of range[0-131,140-147]", pin_id);
        return -EINVAL;
    }

    if (val > GRADE8_MAX_VAL) {
        LOG(LOG_ERROR, "pin_id%u exceeds the configurable(0--7) drive level(%u)", pin_id, val);
        return -EINVAL;
    }

    offset = BYTE_NUM * g_epad[pin_id] + IO_CONFIG_R_PADMG000_OFFSET_ADDR;
    val = (val << GRADE_BIT);
    return iocfg_reg_read_write(offset, GRADE8_MASK, val);
}
EXPORT_SYMBOL(iocfg_drv_write);

s32 iocfg_drv_read(u32 pin_id, u32 *val)
{
    u32 reg_val = 0;
    u32 offset;

    if (pin_id > IO_CFG_DRV_MAX_ID || g_epad[pin_id] == 0) {
        LOG(LOG_ERROR, "pin_id%u out of range[0-131,140-147]", pin_id);
        return -EINVAL;
    }

    if (!val) {
        LOG(LOG_ERROR, "pin_id%u val is null", pin_id);
        return -EINVAL;
    }

    offset = BYTE_NUM * g_epad[pin_id] + IO_CONFIG_R_PADMG000_OFFSET_ADDR;
    iocfg_reg_read(offset, &reg_val);
    *val = (reg_val & GRADE8_MASK) >> GRADE_BIT;

    return 0;
}
EXPORT_SYMBOL(iocfg_drv_read);

s32 iocfg_drv_read_all(char *buff, u32 len)
{
    char drv_item[IO_CFG_DRV_WORD_MAX_LEN] = {0};
    u32 pin, val;
    s32 ret;

    if (!buff || len < IO_CFG_DRV_BUF_SIZE) {
        LOG(LOG_ERROR, "invalid read all param, len=%u", len);
        return -EINVAL;
    }

    for (pin = 0; pin <= IO_CFG_DRV_MAX_ID; pin++) {
        if (g_epad[pin] == 0) {
            continue;
        }

        val = 0;
        ret = iocfg_drv_read(pin, &val);
        if (ret) {
            LOG(LOG_ERROR, "read pin=%u drv val failed!", pin);
            return ret;
        }

        ret = sprintf_s(drv_item, sizeof(drv_item), "%03u-%u\n", pin, val);
        if (ret < 0) {
            LOG(LOG_ERROR, "sprintf_s pin=%u drv data failed!", pin);
            return ret;
        }

        ret = strncat_s(buff, len, drv_item, IO_CFG_DRV_WORD_MAX_LEN);
        if (ret) {
            LOG(LOG_ERROR, "strncat pin=%u drv data failed!", pin);
            return ret;
        }
    }

    return 0;
}
