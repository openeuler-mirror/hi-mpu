// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hisport driver
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2026-2026. All rights reserved.
 */

#include <linux/securec.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include "comm_knl_api.h"
#include "log_api.h"
#include "hisport_hw.h"
#include "hisport_core.h"
#include "hisport_debugfs.h"

static s32 hisport_dfx_dump(struct seq_file *s, void *unused)
{
    hisport_dev_s *hisport_dev = (hisport_dev_s *)s->private;
    void __iomem *base = hisport_dev->base;
    u32 en_reg;

    en_reg = readl(base + HIS_ENABLE);

    seq_printf(s, "HISPort[%u] dfx info dump:\n", hisport_dev->id);
    seq_printf(s, "hisport_en:%u\n", (en_reg & BIT(0)) == BIT(0)); /* bit0: hisport_en */
    seq_printf(s, "speed_nego_en:%u, speed:%u\n", (en_reg & BIT(1)) == BIT(1), /* bit1: speed_nego_en */
        HIS_GET_VALUE(base, HIS_NEG_SPEED, HIS_NEG_SPEED_MASK, HIS_NEG_SPEED_SHIFT));
    seq_printf(s, "i2c_en:%u,    tx-package:%u, rx-package:%u\n", (en_reg & BIT(2)) == BIT(2), /* bit2: stream_en */
        readl(base + HIS_I2C_TX), readl(base + HIS_I2C_RX));
    seq_printf(s, "spi_en:%u,    tx-package:%u, rx-package:%u\n", (en_reg & BIT(2)) == BIT(2), /* bit2: stream_en */
        readl(base + HIS_SPI_TX), readl(base + HIS_SPI_RX));
    seq_printf(s, "oem_en:%u,    tx-package:%u, rx-package:%u\n", (en_reg & BIT(2)) == BIT(2), /* bit2: stream_en */
        readl(base + HIS_OEM_TX), readl(base + HIS_OEM_RX));
    seq_printf(s, "sample_en:%u, tx-package:%u, rx-package:%u\n", (en_reg & BIT(4)) == BIT(4), /* bit4: sample_en */
        readl(base + HIS_SAMPLE_TX), readl(base + HIS_SAMPLE_RX));
    seq_printf(s, "uart_en:%u,   tx-package:%u, rx-package:%u\n", (en_reg & BIT(5)) == BIT(5), /* bit5: uart_en */
        readl(base + HIS_UART_TX), readl(base + HIS_UART_RX));
    seq_printf(s, "ex_int_en:%u, tx-package:%u, rx-package:%u\n", (en_reg & BIT(6)) == BIT(6), /* bit6: ex_int_en */
        readl(base + HIS_EX_INT_TX), readl(base + HIS_EX_INT_RX));
    seq_printf(s, "total rx-gap-err:%u, rx-crc-err:%u, rx-loss-err:%u\n", readl(base + HIS_RX_GAP_ERR),
        readl(base + HIS_RX_CRC_ERR), readl(base + HIS_RX_LOSS_ERR));
    seq_printf(s, "RX[TS1-TS4]:   0x%x\n", readl(base + HIS_TS1_4));
    seq_printf(s, "RX[TS5-TS8]:   0x%x\n", readl(base + HIS_TS5_8));
    seq_printf(s, "RX[TS9-TS12]:  0x%x\n", readl(base + HIS_TS9_12));
    seq_printf(s, "RX[TS13-TS16]: 0x%x\n", readl(base + HIS_TS13_16));
    seq_printf(s, "RX[TS17-TS20]: 0x%x\n", readl(base + HIS_TS17_20));
    seq_printf(s, "RX[TS21-TS24]: 0x%x\n", readl(base + HIS_TS21_24));
    seq_printf(s, "RX[TS25-TS28]: 0x%x\n", readl(base + HIS_TS25_28));
    seq_printf(s, "RX[TS29-TS32]: 0x%x\n", readl(base + HIS_TS29_32));
    seq_printf(s, "RX[TS33-TS36]: 0x%x\n", readl(base + HIS_TS33_36));
    seq_printf(s, "RX[TS37-TS40]: 0x%x\n", readl(base + HIS_TS37_40));
    seq_printf(s, "RX[TS41]:      0x%x\n", readl(base + HIS_TS41));

    return 0;
}

static s32 hisport_dfx_dump_open(struct inode *inode, struct file *file)
{
    return single_open(file, hisport_dfx_dump, inode->i_private);
}

static const struct file_operations hisport_dfx_dump_fops = {
    .open       = hisport_dfx_dump_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

void hisport_debugfs_init(void *dev)
{
    hisport_dev_s *hisport_dev = (hisport_dev_s *)dev;
    static struct dentry *root = NULL;
    static struct dentry *file = NULL;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return;
    }
    
    root = debugfs_create_dir(hisport_dev->id ? HISPORT1_NAME : HISPORT0_NAME, NULL);
    if (IS_ERR(root)) {
        LOG(LOG_ERROR, "Failed to create hisport-%u debug root dir: %d", hisport_dev->id, PTR_ERR(root));
        return;
    }
    hisport_dev->root = root;
    file = debugfs_create_file(HISPORT_DFX_DUMP_NAME, HISPORT_DFX_DUMP_R, root, hisport_dev, &hisport_dfx_dump_fops);
    if (!file) {
        debugfs_remove_recursive(hisport_dev->root);
        hisport_dev->root = NULL;
        LOG(LOG_ERROR, "Can't create hisport-%u debugfs", hisport_dev->id);
    }

    return;
}

void hisport_debugfs_exit(void *dev)
{
    hisport_dev_s *hisport_dev = (hisport_dev_s *)dev;

    if (!hisport_dev) {
        LOG(LOG_ERROR, "can not find hisport_dev");
        return;
    }

    if (hisport_dev->root) {
        debugfs_remove_recursive(hisport_dev->root);
        hisport_dev->root = NULL;
    }

    return;
}