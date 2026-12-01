// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * sata phy(dummy) module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2025. All rights reserved.
 */

#include <linux/io.h>
#include <linux/module.h>
#include <linux/phy/phy.h>
#include <linux/platform_device.h>
#include "sysctrl_csr_addr_define.h"
#include "comm_knl_api.h"
#include "sysctrl.h"

#define SERDES_REUSE_HLINK1_MASK 0x2000
#define SERDES_REUSE_HLINK2_MASK 0x1000

static int hisi_sata_phy_init(struct phy *phy)
{
    u32 reg_val;

    sysctrl_reg_read(SYSCTRL_CSR_SERDES_REUSE, &reg_val);
    if ((reg_val & (SERDES_REUSE_HLINK1_MASK | SERDES_REUSE_HLINK2_MASK)) == 0x1000) {
        LOG(LOG_ERROR, "Error: Sata0~1 PHY(Serdes) is not initialized. "
                       "Please reconfigure HILINK1 or HILINK2 to SATA.\n");
        return -ENXIO;
    }
    if ((reg_val & SERDES_REUSE_HLINK1_MASK) != 0) {
        LOG(LOG_PRINT, "Sata0 PHY(Serdes) interface has been initialized.\n");
    }
    if ((reg_val & SERDES_REUSE_HLINK2_MASK) == 0) {
        LOG(LOG_PRINT, "Sata1 PHY(Serdes) interface has been initialized.\n");
    }

    return 0;
}

static const struct phy_ops g_hisi_sata_phy_ops = {
    .init = hisi_sata_phy_init,
    .owner = THIS_MODULE,
};

static int sata_phy_probe(struct platform_device *pdev)
{
    struct phy_provider *phy_provider;
    struct device *dev = &pdev->dev;
    struct phy *phy;

    phy = devm_phy_create(dev, NULL, &g_hisi_sata_phy_ops);
    if (IS_ERR(phy)) {
        dev_err(dev, "failed to create PHY\n");
        return PTR_ERR(phy);
    }

    phy_provider = devm_of_phy_provider_register(dev, of_phy_simple_xlate);

    return PTR_ERR_OR_ZERO(phy_provider);
}

static const struct of_device_id g_sata_phy[] = {
    { .compatible = "hisilicon, hisi-sata-phy" }, {}
};

static struct platform_driver g_sata_phy_driver = {
    .driver = {
        .name = "sata-phy",
        .of_match_table = g_sata_phy,
    },

    .probe = sata_phy_probe,
};

module_platform_driver(g_sata_phy_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("sata phy driver");

