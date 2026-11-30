// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: host sata dfx dump.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "scene_mgmt_sata.h"

#define SATA_REG_BASE           0x1f200000
#define SATA_PORT_BASE          0x100
#define SATA_PORT_OFF           0x80
#define SATA_PORT_MAX           2
#define SATA_REG_SIZE           0x1000
#define SATA_GLOBAL_REG_MAX     64
#define SATA_PORT_REG_MAX       32 /* 必须是4的整数倍， 否则.sata_port_reg_dump 中存在越界风险 */
#define SATA_REG_OFFSET         0x4
#define SATA_REG_OFFSET_0       0
#define SATA_REG_OFFSET_1       1
#define SATA_REG_OFFSET_2       2
#define SATA_REG_OFFSET_3       3

struct host_dfx_sata {
    void __iomem *virt_base;
};

static struct host_dfx_sata g_hostsata = {0};

static void sata_global_reg_dump(void)
{
    u32 tmp[SATA_GLOBAL_REG_MAX];
    u32 i;

    for (i = 0; i < SATA_GLOBAL_REG_MAX; i++) {
        tmp[i] = readl(g_hostsata.virt_base + i * SATA_REG_OFFSET);
    }

    for (i = 0; i < SATA_GLOBAL_REG_MAX; i += SATA_REG_OFFSET) {
        KBOX_LOG(KBOX_DUMP, "sata: (%x) 0x%08x 0x%08x 0x%08x 0x%08x",
                 i / SATA_REG_OFFSET, tmp[SATA_REG_OFFSET_0 + i], tmp[SATA_REG_OFFSET_1 + i],
                 tmp[SATA_REG_OFFSET_2 + i], tmp[SATA_REG_OFFSET_3 + i]);
    }
}

static void sata_port_reg_dump(void)
{
    u32 tmp[SATA_PORT_REG_MAX];
    void __iomem *port_base;
    u32 port_no;
    u32 i;

    for (port_no = 0; port_no < SATA_PORT_MAX; port_no++) {
        port_base = g_hostsata.virt_base + SATA_PORT_BASE + (port_no * SATA_PORT_OFF);

        for (i = 0; i < SATA_PORT_REG_MAX; i++) {
            tmp[i] = readl(port_base + i * SATA_REG_OFFSET);
        }

        for (i = 0; i < SATA_PORT_REG_MAX; i += SATA_REG_OFFSET) {
            KBOX_LOG(KBOX_DUMP, "ata%u: (%x) 0x%08x 0x%08x 0x%08x 0x%08x",
                     port_no, i / SATA_REG_OFFSET, tmp[SATA_REG_OFFSET_0 + i], tmp[SATA_REG_OFFSET_1 + i],
                     tmp[SATA_REG_OFFSET_2 + i], tmp[SATA_REG_OFFSET_3 + i]);
        }
    }
}

void host_sata_dump(struct scene_mgmt_priv *priv)
{
    if (!scene_mgmt_get_host0_reset_done()) {
        return;
    }

    g_hostsata.virt_base = ioremap(SATA_REG_BASE, SATA_REG_SIZE);
    if (!g_hostsata.virt_base) {
        return;
    }

    sata_global_reg_dump();
    sata_port_reg_dump();

    iounmap(g_hostsata.virt_base);
    g_hostsata.virt_base = NULL;
}
