// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Hisilicon I3C master internel header
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#ifndef I3C_MASTER_CORE_H
#define I3C_MASTER_CORE_H

#include <linux/spinlock.h>
#include <linux/workqueue.h>
#include "i3c_master_api.h"

#define I3C_CCC_READ  true
#define I3C_CCC_WRITE false
#define I3C_ADDR_BIT_POS(x) ((x) * 2)

#define I3C_MAX_RD_TURN 3
#define SHIFT_8BIT      8
#define SHIFT_16BIT     16

struct i3c_generic_ibi_slot {
    struct list_head node;
    struct i3c_ibi_slot base;
};

struct i3c_generic_ibi_pool {
    spinlock_t lock;
    u32 num_slots;
    struct i3c_generic_ibi_slot *slots;
    void *payload_buf;
    struct list_head free_slots;
    struct list_head pending;
};

typedef struct {
    struct work_struct hj_work;
    struct i3c_master_controller base;
    u16 maxdevs;
    struct {
        struct list_head list;
        struct hs_i3c_xfer *cur;
        spinlock_t lock;
    } xferqueue;
    void __iomem *regbase;
    s32 irq;
    u32 core_clk;
    u32 i2c_scl_hz;
    u32 i3c_scl_od_hz;
    u32 i3c_scl_pp_hz;

    u32 i3c_scl_od_hcnt;    /* i3c od高电平count数 */
    u32 i3c_scl_pp_hcnt;    /* i3c pp高电平count数 */
    u64 pid[I3C_MAX_ADDR + 1];
} hibmc_i3c_master;

s32 i3c_master_controller_init(struct i3c_master_controller *controller);
void i3c_bus_lock(struct i3c_bus *bus);
void i3c_bus_unlock(struct i3c_bus *bus);

s32 i3c_dev_do_priv_xfers_locked(hibmc_i3c_master *master, struct i3c_priv_xfer *xfers, u32 nxfer, u16 addr);
s32 i3c_master_endaa_locked(struct i3c_master_controller *controller, struct i3c_entdaa_info *entdaa_info);
enum i3c_addr_slot_status i3c_bus_get_addr_slot_status(struct i3c_bus *bus, u16 addr);
void i3c_bus_set_addr_slot_status(struct i3c_bus *bus, u16 addr, enum i3c_addr_slot_status status);
void hibmc_i3c_master_unregister(struct i3c_master_controller *controller);

s32 i3c_dev_ccc_read_locked(struct i3c_master_controller *controller, dev_ccc_ioctl_xfer *ccc_xfer, u32 len);
s32 i3c_dev_ccc_write_locked(struct i3c_master_controller *controller, dev_ccc_ioctl_xfer *ccc_xfer, u32 len);
s32 i3c_master_ccc_cmd(struct i3c_master_controller *controller, u8 addr, u8 *data, u32 len, bool rw, u8 id);
#endif /* I3C_MASTER_CORE_H */
