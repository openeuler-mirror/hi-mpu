// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * hibmc pcie rc msi header file
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#ifndef __PCIE_RC_DRV_H__
#define __PCIE_RC_DRV_H__

#define MAX_WAIT_AP_IDLE_CNT        10000
#define MAX_WAIT_TL_PORT_IDLE_CNT   10000

#define PCIE1_RST_DOMAIN_MASK BIT(3)

#define PCIE0_TXRX_ICG_EN  (BIT(20) | BIT(21) | BIT(22))
#define PCIE1_TXRX_ICG_EN  (BIT(18) | BIT(19))

#define BUS_SHIFT 20

#define BIT_OPERATE_MOVE_32BIT 32

#define RC_TYPE_MDC 1
#define RC_TYPE_NORMAL 0
#define READ_STATUS_DELAY_TIME  100
#define LINK_UP 0x1
#define LTSSM_STATUS_L0 0x10

/* core0:x4/x2/x1 core1:x1 core2:x2 core3:x1 */
#define PCIE_CORE_NUM 2
#define PCIE_REG_OFFSET 0x100000
#define PCIE_REG_SIZE 0x100000

#define GEN1 0x1
#define GEN2 0x2
#define GEN3 0x3
#define GEN4 0x4

#define CFG_WX1  0x1
#define CFG_WX2  0x2

#define ENABLE  1
#define DISABLE 0

#define ATU_NUM_FOR_PF 2

#define MAX_MSI_IRQS 32

struct ltssm_cfg {
    u32 max_sup_width;
    u32 max_lk_spd;
    u32 target_speed;
};

typedef struct {
    u64 offset;
    u64 size;
} atu_cfg_for_pf_s;

typedef struct {
    u32 base_addr_h;
    u32 base_addr_l;
    u32 start_bus;
} ecam_space_cfg_s;

typedef struct {
    u32 core_id;
    void __iomem *apb_base;
    struct pci_host_bridge *bridge;
    struct device *dev;
    s32 msi_irq;
    struct page *msi_page;
    unsigned long msi_data;
    u32 num_vectors;
    struct irq_domain *irq_domain;
    struct irq_domain *msi_domain;
    DECLARE_BITMAP(msi_irq_in_use, MAX_MSI_IRQS);
    raw_spinlock_t lock;
    u32 irq_status;
    atu_cfg_for_pf_s atu_cfg[ATU_NUM_FOR_PF];
    ecam_space_cfg_s ecam_space;
} pcie_hibmc_rc_s;

void pcie_rc_ap_io_rx_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value);
u32 pcie_rc_ap_io_rx_read(pcie_hibmc_rc_s *rc, u32 reg);
void pcie_rc_ap_global_write(pcie_hibmc_rc_s *rc, u32 reg, u32 value);
u32 pcie_rc_ap_global_read(pcie_hibmc_rc_s *rc, u32 reg);

#endif
