// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * pcie_rc msi source file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/of_address.h>
#include <linux/of_pci.h>
#include <linux/pci-ecam.h>
#include <linux/delay.h>
#include <linux/mutex.h>
#include <linux/platform_device.h>
#include <linux/ioport.h>
#include <linux/pci.h>
#include <linux/pci_regs.h>
#include <linux/msi.h>
#include <linux/irqchip/chained_irq.h>
#include <linux/types.h>
#include "comm_knl_api.h"
#include "host_sub_csr_addr_define.h"
#include "host_subsys.h"
#include "sysctrl_csr_addr_define.h"
#include "sysctrl.h"
#include "log_api.h"
#include "pcie_rc_drv.h"
#include "pcie_rc_reg.h"
#include "pcie_rc_msi.h"

static void pcie_rc_msi_ack_irq(struct irq_data *data)
{
    irq_chip_ack_parent(data);
}

static void pcie_rc_msi_mask_irq(struct irq_data *data)
{
    pci_msi_mask_irq(data);
    irq_chip_mask_parent(data);
}

static void pcie_rc_msi_unmask_irq(struct irq_data *data)
{
    pci_msi_unmask_irq(data);
    irq_chip_unmask_parent(data);
}

static struct irq_chip g_pcie_rc_msi_irq_chip = {
    .name = "PCI-MSI",
    .irq_ack = pcie_rc_msi_ack_irq,
    .irq_mask = pcie_rc_msi_mask_irq,
    .irq_unmask = pcie_rc_msi_unmask_irq,
};

static struct msi_domain_info g_pcie_rc_msi_domain_info = {
    .flags = (MSI_FLAG_USE_DEF_DOM_OPS | MSI_FLAG_USE_DEF_CHIP_OPS | MSI_FLAG_MULTI_PCI_MSI),
    .chip = &g_pcie_rc_msi_irq_chip,
};

static void pcie_rc_bottom_ack(struct irq_data *data)
{
    pcie_hibmc_rc_s *rc  = irq_data_get_irq_chip_data(data);
    unsigned long flags;
    u32 bit;

    bit = data->hwirq % MAX_MSI_IRQS;

    raw_spin_lock_irqsave(&rc->lock, flags);
    pcie_rc_ap_global_write(rc, PCIE_MSI_STATUS, 1 << bit);
    raw_spin_unlock_irqrestore(&rc->lock, flags);
}

static void pcie_rc_setup_msi_msg(struct irq_data *data, struct msi_msg *msg)
{
    pcie_hibmc_rc_s *rc = irq_data_get_irq_chip_data(data);
    u64 msi_addr;

    msi_addr = (u64)rc->msi_data;
    msg->address_lo = lower_32_bits(msi_addr);
    msg->address_hi = upper_32_bits(msi_addr);
    msg->data = data->hwirq;
}

static s32 pcie_rc_msi_set_affinity(struct irq_data *irq_data, const struct cpumask *mask, bool force)
{
    return -EINVAL;
}

static void pcie_rc_bottom_mask(struct irq_data *data)
{
    pcie_hibmc_rc_s *rc = irq_data_get_irq_chip_data(data);
    unsigned long flags;
    u32 bit;

    raw_spin_lock_irqsave(&rc->lock, flags);
    bit = data->hwirq % MAX_MSI_IRQS;
    rc->irq_status &= ~(1 << bit);
    pcie_rc_ap_global_write(rc, PCIE_MSI_MASK, ~rc->irq_status);
    raw_spin_unlock_irqrestore(&rc->lock, flags);
}

static void pcie_rc_bottom_unmask(struct irq_data *data)
{
    pcie_hibmc_rc_s *rc = irq_data_get_irq_chip_data(data);
    unsigned long flags;
    u32 bit;

    raw_spin_lock_irqsave(&rc->lock, flags);
    bit = data->hwirq % MAX_MSI_IRQS;
    rc->irq_status |= 1 << bit;
    pcie_rc_ap_global_write(rc, PCIE_MSI_MASK, ~rc->irq_status);
    raw_spin_unlock_irqrestore(&rc->lock, flags);
}

static struct irq_chip g_hip_pci_msi_bottom_irq_chip = {
    .name = "HISI_PCI-MSI",
    .irq_ack = pcie_rc_bottom_ack,
    .irq_compose_msi_msg = pcie_rc_setup_msi_msg,
    .irq_set_affinity = pcie_rc_msi_set_affinity,
    .irq_mask = pcie_rc_bottom_mask,
    .irq_unmask = pcie_rc_bottom_unmask,
};

static s32 pcie_rc_irq_domain_alloc(struct irq_domain *domain, u32 virq, u32 nr_irqs, void *args)
{
    pcie_hibmc_rc_s *rc = domain->host_data;
    unsigned long flags;
    u32 irq_cnt;
    s32 bit;

    raw_spin_lock_irqsave(&rc->lock, flags);
    bit = bitmap_find_free_region(rc->msi_irq_in_use, rc->num_vectors, order_base_2(nr_irqs));
    raw_spin_unlock_irqrestore(&rc->lock, flags);

    if (bit < 0) {
        LOG(LOG_ERROR, "not find free region; bit: %d", bit);
        return -ENOSPC;
    }

    LOG(LOG_PRINT, "bit allocated %d, nr_irqs allocated %u", bit, nr_irqs);

    for (irq_cnt = 0; irq_cnt < nr_irqs; irq_cnt++) {
        irq_domain_set_info(domain, virq + irq_cnt, bit + irq_cnt, &g_hip_pci_msi_bottom_irq_chip,
                            rc, handle_edge_irq, NULL, NULL);
    }

    return 0;
}

static void pcie_rc_irq_domain_free(struct irq_domain *domain, u32 virq, u32 nr_irqs)
{
    pcie_hibmc_rc_s *rc;
    struct irq_data *data;
    unsigned long flags;

    data = irq_domain_get_irq_data(domain, virq);
    if (!data) {
        LOG(LOG_ERROR, "get irq data failed");
        return;
    }

    rc = irq_data_get_irq_chip_data(data);
    if (!rc) {
        LOG(LOG_ERROR, "get irq chip data failed");
        return;
    }

    raw_spin_lock_irqsave(&rc->lock, flags);
    bitmap_release_region(rc->msi_irq_in_use, data->hwirq, order_base_2(nr_irqs));
    raw_spin_unlock_irqrestore(&rc->lock, flags);
}

static const struct irq_domain_ops g_pcie_rc_msi_domain_ops = {
    .alloc = pcie_rc_irq_domain_alloc,
    .free = pcie_rc_irq_domain_free,
};

static s32 pcie_rc_allocate_domains(pcie_hibmc_rc_s *rc)
{
    struct fwnode_handle *fwnode = of_node_to_fwnode(rc->dev->of_node);

    rc->irq_domain = irq_domain_create_linear(fwnode, MAX_MSI_IRQS, &g_pcie_rc_msi_domain_ops, rc);
    if (!rc->irq_domain) {
        LOG(LOG_ERROR, "Failed to create IRQ domain");
        return -ENOMEM;
    }

    rc->msi_domain = pci_msi_create_irq_domain(fwnode, &g_pcie_rc_msi_domain_info, rc->irq_domain);
    if (!rc->msi_domain) {
        LOG(LOG_ERROR, "Failed to create MSI domain");
        irq_domain_remove(rc->irq_domain);
        return -ENOMEM;
    }

    return 0;
}

static s32 pcie_rc_msi_init(pcie_hibmc_rc_s *rc)
{
    struct device *dev = rc->dev;
    u32 virq;

    virq = irq_of_parse_and_map(rc->dev->of_node, 0);
    if (!virq) {
        LOG(LOG_ERROR, "irq_of_parse_and_map failed!");
        return -EFAULT;
    }

    rc->msi_irq = virq;
    rc->msi_page = alloc_page(GFP_KERNEL);
    if (!rc->msi_page) {
        LOG(LOG_ERROR, "alloc page failed!");
        return -ENOMEM;
    }
    rc->msi_data = dma_map_page(dev, rc->msi_page, 0, PAGE_SIZE, DMA_FROM_DEVICE);
    if (dma_mapping_error(dev, rc->msi_data)) {
        LOG(LOG_ERROR, "Failed to map MSI data");
        __free_page(rc->msi_page);
        rc->msi_page = NULL;
        return -ENOMEM;
    }

    return 0;
}

void pcie_rc_free_msi_data(pcie_hibmc_rc_s *rc)
{
    if (rc->msi_page) {
        dma_unmap_page(rc->dev, rc->msi_data, PAGE_SIZE, DMA_FROM_DEVICE);
        __free_page(rc->msi_page);
        rc->msi_page = NULL;
    }
}

static irqreturn_t pcie_rc_handle_msi_irq(pcie_hibmc_rc_s *rc)
{
    unsigned long val = 0;
    s32 pos = 0;
    s32 irq;

    val = pcie_rc_ap_global_read(rc, PCIE_MSI_STATUS);
    if (!val) {
        return IRQ_NONE;
    }

    while ((pos = find_next_bit(&val, MAX_MSI_IRQS, pos)) != MAX_MSI_IRQS) {
        irq = irq_find_mapping(rc->irq_domain, pos);
        if (!irq) {
            LOG(LOG_ERROR, "irq find mapping failed");
            continue;
        }
        generic_handle_irq(irq);
        pos++;
    }

    return IRQ_HANDLED;
}

/* Chained MSI interrupt service routine */
static void pcie_rc_chained_msi_isr(struct irq_desc *desc)
{
    struct irq_chip *chip = irq_desc_get_chip(desc);
    pcie_hibmc_rc_s *rc;
    s32 ret;

    chained_irq_enter(chip, desc);

    rc = irq_desc_get_handler_data(desc);

    ret = pcie_rc_handle_msi_irq(rc);
    if (!ret) {
        LOG(LOG_WARN, "Failed to handle MSI irq");
    }

    chained_irq_exit(chip, desc);
}

static void pcie_rc_set_msi_enable(pcie_hibmc_rc_s *rc)
{
    u64 msi_target = (u64)rc->msi_data;
    u32 val;

    pcie_rc_ap_io_rx_write(rc, IOB_RX_MSI_INT_ADDR_LOW, lower_32_bits(msi_target));
    pcie_rc_ap_io_rx_write(rc, IOB_RX_MSI_INT_ADDR_HIGH, upper_32_bits(msi_target));
    pcie_rc_ap_global_write(rc, PCIE_MSI_MASK, 0);
    val = pcie_rc_ap_io_rx_read(rc, IOB_RX_MSI_INT_CTRL);
    val |= (IOB_RX_MSI_INT_EN_BIT | IOB_RX_MSI_INT_PATH_BIT);
    pcie_rc_ap_io_rx_write(rc, IOB_RX_MSI_INT_CTRL, val);
}

s32 pcie_rc_init_msi_irq(pcie_hibmc_rc_s *rc)
{
    s32 ret;

    raw_spin_lock_init(&rc->lock);

    if (IS_ENABLED(CONFIG_PCI_MSI) && pci_msi_enabled()) {
        ret = pcie_rc_msi_init(rc);
        if (ret) {
            LOG(LOG_ERROR, "pcie rc msi init failed");
            return ret;
        }
        rc->num_vectors = MAX_MSI_IRQS;

        ret = pcie_rc_allocate_domains(rc);
        if (ret) {
            pcie_rc_free_msi_data(rc);
            return ret;
        }
        if (rc->msi_irq) {
            irq_set_chained_handler_and_data(rc->msi_irq, pcie_rc_chained_msi_isr, rc);
        }
    } else {
        LOG(LOG_ERROR, "pcie rc msi can't init");
        return -EFAULT;
    }

    pcie_rc_set_msi_enable(rc);

    return 0;
}