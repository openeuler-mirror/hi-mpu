// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb_hal.c -- hardware layer for usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "comm_knl_api.h"
#include "usb_common.h"
#include "usb_hal.h"

/* Definitions used for the HP SUBSYS */
#define HP_SRST_ST2                  0x0004
#define HP_SRST_REQ2                 0x000C
#define HP_SRST_DIS2                 0x0014
#define HP_USBPCS_SRST               BIT(3)
#define HP_USBPCS_APB_SRST           BIT(2)
#define HP_USBC_SYS_U3_SRST          BIT(1)
#define HP_USBC_SYS_U2_SRST          BIT(0)

#define HP_USBC3_CTRL                0x0238
#define HP_USBC3_VBUSVALID           BIT(10)
#define HP_USBC3_UTMI8BIT_EN         BIT(6)
#define HP_USBC3_UTMI_ULPI_SEL       BIT(5)
#define HP_USBC3_U3_DISABLE          BIT(4)

#define HP_USBC2_CTRL                0x023C
#define HP_USBC2_VBUSVALID           BIT(10)
#define HP_USBC2_UTMI8BIT_EN         BIT(6)
#define HP_USBC2_UTMI_ULPI_SEL       BIT(5)

/* Definitions used for the HOST SUBSYS */
#define HOST_SRST_REQ0               0x0000
#define HOST_SRST_DIS0               0x0004
#define HOST_SRST_ST0                0x0008
#define HOST_USBPCS_SRST             BIT(3)
#define HOST_USBPCS_APB_SRST         BIT(2)
#define HOST_USBC_SYS_U3_SRST        BIT(1)
#define HOST_USBC_SYS_U2_SRST        BIT(0)

#define HOST_USBC3_CTRL              0x0238
#define HOST_USBC3_MSI_EN            BIT(11)
#define HOST_USBC3_VBUSVALID         BIT(10)
#define HOST_USBC3_UTMI8BIT_EN       BIT(6)
#define HOST_USBC3_UTMI_ULPI_SEL     BIT(5)

#define HOST_USBC2_CTRL              0x023C
#define HOST_USBC2_MSI_EN            BIT(11)
#define HOST_USBC2_VBUSVALID         BIT(10)
#define HOST_USBC2_UTMI8BIT_EN       BIT(6)
#define HOST_USBC2_UTMI_ULPI_SEL     BIT(5)

/* Definitions used for the UHUB SUBSYS */
#define UHUB_SRST_ST                 0x0074
#define UHUB_SRST_REQ                0x0078
#define UHUB_SRST_DIS                0x007C
#define UHUB_USBC23_SYS_SRST_REQ     BIT(8)
#define UHUB_USBC23_UTMI_SRST_REQ    BIT(7)
#define UHUB_USBC20_SYS_SRST_REQ     BIT(5)
#define UHUB_USBC20_UTMI_SRST_REQ    BIT(4)
#define UHUB_USBC21_SYS_SRST_REQ     BIT(3)
#define UHUB_USBC21_UTMI_SRST_REQ    BIT(2)
#define UHUB_USBC22_SYS_SRST_REQ     BIT(1)
#define UHUB_USBC22_UTMI_SRST_REQ    BIT(0)

#define UHUB_USBC23_CTRL             0x004C
#define UHUB_USBC23HST_MSI_EN        BIT(26)
#define UHUB_USBC23HST_VBUSVALID     BIT(25)
#define UHUB_USBC23HST_UTMI8BIT_EN   BIT(21)
#define UHUB_USBC23HST_UTMI_ULPI_SEL BIT(20)
#define UHUB_USBC23DRD_VBUSVALID     BIT(10)
#define UHUB_USBC23DRD_UTMI8BIT_EN   BIT(6)
#define UHUB_USBC23DRD_UTMI_ULPI_SEL BIT(5)

#define UHUB_USBC20_CTRL             0x0050
#define UHUB_USBC20HST_MSI_EN        BIT(26)
#define UHUB_USBC20HST_VBUSVALID     BIT(25)
#define UHUB_USBC20HST_UTMI8BIT_EN   BIT(21)
#define UHUB_USBC20HST_UTMI_ULPI_SEL BIT(20)
#define UHUB_USBC20DRD_VBUSVALID     BIT(10)
#define UHUB_USBC20DRD_UTMI8BIT_EN   BIT(6)
#define UHUB_USBC20DRD_UTMI_ULPI_SEL BIT(5)

#define UHUB_USBC21_CTRL             0x0054
#define UHUB_USBC21HST_MSI_EN        BIT(26)
#define UHUB_USBC21HST_VBUSVALID     BIT(25)
#define UHUB_USBC21HST_UTMI8BIT_EN   BIT(21)
#define UHUB_USBC21HST_UTMI_ULPI_SEL BIT(20)
#define UHUB_USBC21DRD_VBUSVALID     BIT(10)
#define UHUB_USBC21DRD_UTMI8BIT_EN   BIT(6)
#define UHUB_USBC21DRD_UTMI_ULPI_SEL BIT(5)

#define UHUB_USBC22_CTRL             0x0058
#define UHUB_USBC22HST_MSI_EN        BIT(26)
#define UHUB_USBC22HST_VBUSVALID     BIT(25)
#define UHUB_USBC22HST_UTMI8BIT_EN   BIT(21)
#define UHUB_USBC22HST_UTMI_ULPI_SEL BIT(20)
#define UHUB_USBC22DRD_VBUSVALID     BIT(10)
#define UHUB_USBC22DRD_UTMI8BIT_EN   BIT(6)
#define UHUB_USBC22DRD_UTMI_ULPI_SEL BIT(5)

#define UHUB_FIX_RST                 0x010c
#define UHUB_FIX_RST_EN              BIT(0)

/* Definitions used for the USB SYSCTL */
#define SYSCTRL_MISC_CTRL            0x200
#define SYSCTRL_USB3_UTMI_CLK_SEL    (12)
#define SYSCTRL_USB2_UTMI_CLK_SEL    (11)
#define SYSCTRL_USB1_UTMI_CLK_SEL    (10)
#define SYSCTRL_USB0_UTMI_CLK_SEL    (9)

#define SYSCTRL_SRST_REQ0            0x2F0
#define SYSCTRL_RESET_DREQ0          0x2F4
#define SYSCTRL_RESET_ST0            0x2F8
#define SRST_REQ_HT_USB31_PHY_APB    BIT(14)
#define SRST_REQ_HT_USB31_PHY_COM    BIT(13)
#define SRST_REQ_HT_USB31_PHY_POR    BIT(12)
#define SRST_REQ_HT_USB20_PHY_APB    BIT(11)
#define SRST_REQ_HT_USB20_PHY_COM    BIT(10)
#define SRST_REQ_HT_USB20_PHY_POR    BIT(9)
#define SRST_REQ_HP_USB31_PHY_APB    BIT(8)
#define SRST_REQ_HP_USB31_PHY_COM    BIT(7)
#define SRST_REQ_HP_USB31_PHY_POR    BIT(6)
#define SRST_REQ_HP_USB20_PHY_APB    BIT(5)
#define SRST_REQ_HP_USB20_PHY_COM    BIT(4)
#define SRST_REQ_HP_USB20_PHY_POR    BIT(3)

#define SYSCTRL_SERDES_CLKEN_CTRL1   0x0434
#define ICG_EN_HP_USBPCS_MCLKA       BIT(25)
#define ICG_EN_HP_USBPCS_RXCLK       BIT(23)
#define ICG_EN_HOST_USBPCS_MCLKA     BIT(18)
#define ICG_EN_HOST_USBPCS_RXCLK     BIT(16)

/* Definitions used for the USB PHY */
#define ANA_CFG1                     0x0004
#define ANA_CFG1_MSK                 (0xf << 24)
#define REG_PLL_ICP_CTRL_15UA        (0xa << 24)

#define ANA_CFG3                     0x000C
#define EOP                          BIT(31)

#define PHY_CRG0                     0x0100
#define PHY_REFCLK_FREQ_SEL(p)       (((p) & 0x3) << 8)
#define PHY_REFCLK_FREQ_SEL_MASK     (0x3 << 8)
#define RG_REFCLK_FREQ_24_MHZ        0x0
#define RG_REFCLK_FREQ_20_MHZ        0x1
#define RG_REFCLK_FREQ_19_2_MHZ      0x2

/* Definitions used for the USB PCS */
#define PCS_USB_CSR1                 0x0004
#define USB_CLK_EN				     BIT(11)
#define PCS_RX_CLK_EN			     BIT(9)
#define PCS_TX_CLK_EN			     BIT(7)

#define PCS_USB_CSR3                                0x000C
#define PCS_ADAP_RATE_GEN1                          0x0
#define PCS_ADAP_RATE(p)                            (((p) & 0x7) << 8)
#define PCS_ADAP_RATE_MASK                          (0x7 << 8)

#define PCS_ADAP_PCLKRATE_GEN1                      0x0
#define PCS_ADAP_PCLKRATE(p)                        (((p) & 0x7) << 3)
#define PCS_ADAP_PCLKRATE_MASK                      (0x7 << 3)

#define PCS_USB_CSR12                               0x0030
#define PCS_ADAP_PCS_HOLD_RESET                     BIT(23)

#define PCS_ADAP_RATE_RESET_VALUE_GEN1              0x0
#define PCS_ADAP_RATE_RESET_VALUE(p)                (((p) & 0x7) << 20)
#define PCS_ADAP_RATE_RESET_MASK                    (0x7 << 20)

#define PCS_ADAP_CURR_RATE_GEN1                     0x0
#define PCS_ADAP_CURR_RATE(p)                       (((p) & 0x7) << 17)
#define PCS_ADAP_CURR_RATE_MASK                     (0x7 << 17)

#define PCS_USB_CSR32                               0x0080
#define PCS_TX_FFE_0DB_DEFAULT                      0x0600

#define PCS_USB_CSR33                               0x0084
#define PCS_TX_FFE_3P5DB_DEFAULT                    0x45C0

#define PCS_USB_CSR34                               0x0088
#define PCS_TX_FFE_6DB_DEFAULT                      0x6480

#define PCS_USB_CSR5                                0x0014
#define PCS_USB_CSR5_INIT_VAL                       0xFFFF

#define PCS_USB_CSR30                               0x0078
#define PCS_USB_ERR_INT_MASK_VAL                    0xFFF

#define UBSC_PHY_SEL_MODE                           0x10628
#define USBC_PHY_MODE(p)                            ((p) & 0x3)
#define USBC_PHY_MODE_MASK                          0x3
#define PHY_MODE_U2                                 0x0
#define PHY_MODE_U3                                 0x1
#define PHY_MODE_U2_U3                              0x3

#define USBC_TRUP_CTRL_MODE                         0x3018
#define USBC_HOST_U3_PERT_MODE                      BIT(4)
#define USBC_HOST_U2_PERT_MODE                      BIT(3)

#define TRPU_HOST_HSBI_TRBNUM                       0x3004
#define TRPU_HOST_HSPRD_TRBNUM(p)                   ((u32)(((p) & 0x1FFF)) << 16)
#define TRPU_HOST_HSPRD_TRBNUM_MASK                 (0x1FFF << 16)
#define TRPU_HOST_HSNPRD_TRBNUM(p)                  ((p) & 0x1FFF)
#define TRPU_HOST_HSNPRD_TRBNUM_MASK                (0x1FFF)
#define TRPU_HOST_HSPRD_TRBNUM_VAL                  0x20
#define TRPU_HOST_HSNPRD_TRBNUM_VAL                 0xA8

#define TRPU_HOST_SEP_MBS                           0x3028
#define TRPU_HOST_U3SEP_MBS_BITS(p)                 ((u32)(((p) & 0x7F)) << 8)
#define TRPU_HOST_U3SEP_MBS_MASK                    (0x7F << 8)
#define TRPU_HOST_U3SEP_MBS_VAL                     0x0
#define TRPU_HOST_U2SEP_MBS_BITS(p)                 ((p) & 0x7F)
#define TRPU_HOST_U2SEP_MBS_MASK                    (0x7F)
#define TRPU_HOST_U2SEP_MBS_VAL                     0x3F

struct usb_uhub_subsys_csr {
    u32 offset;
    u32 srst;
    u32 mask;
    u32 value;
};

bool is_boot_core_secure(void)
{
    void *boot_core_node = NULL;
    u32 np_val = 0;
    s32 ret;

    /*
     * Hiboot will add "boot_core" and "boot_core_secure" device node to DTS.
     * here cann't get "boot_core" node if BMC system isn't guided by firmware
     * rather than A55 core.
     */
    boot_core_node = of_find_node_by_name(NULL, "boot_core");
    if (boot_core_node == NULL) {
        LOG(LOG_ERROR, "Get boot_core node failed!");
        return false;
    }

    ret = of_property_read_u32(boot_core_node, "boot_core_secure", &np_val);
    if (ret) {
        LOG(LOG_ERROR, "Read boot core failed, ret(%d)!", ret);
        of_node_put(boot_core_node);
        return false;
    }
    of_node_put(boot_core_node);

    return np_val ? true : false;
}

/*
 * Check if need to initialize the hardware acceleration logic of USB
 * device/host controller.
 * Driver needs to initialize it if there isn't firmware to set it in some case.
 */
static bool is_need_init_hal(struct usb_dev_info * const udev)
{
    /* case 1: Platform works on industrial-control scene. */
    if (udev->flags & USB_DFX_FLAGS_SRST_EN) {
        return true;
    }

    /* case 2: Guiding system from A55 core rather than Hboot. */
    return !is_boot_core_secure();
}

/*
 * The performance mode has passive impact only on host controller.
 * Because firmware would set this performance mode. This function doesn't
 * need to call on non-industrial-control mode.
 */
void usb_set_perf(struct usb_dev_info *udev)
{
    void __iomem *usbc;
    u32 val;

    usbc = udev->dfx.regs;
    if (usbc) {
        /* set high performance mode */
        val = readl(usbc + USBC_TRUP_CTRL_MODE);
        val |= USBC_HOST_U3_PERT_MODE | USBC_HOST_U2_PERT_MODE;
        writel(val, usbc + USBC_TRUP_CTRL_MODE);
    }
}

/*
* This funciton is used to set trpu sep_mbs
* The meaning of sep_mbs num is the burst size in single EP mode.
*/
static void usb_set_host_trpu_sep_mbs(struct usb_dev_info *udev, u32 sep_mbs)
{
    void __iomem *usbc;
    u32 val;

    usbc = udev->dfx.regs;
    if (!usbc) {
        LOG(LOG_ERROR, "udev<%s> not init!", udev->name);
        return;
    }

    val = readl(usbc + TRPU_HOST_SEP_MBS);
    val &= ~(TRPU_HOST_U3SEP_MBS_MASK | TRPU_HOST_U2SEP_MBS_MASK);
    val |= sep_mbs;
    writel(val, usbc + TRPU_HOST_SEP_MBS);
}

/*
* This function is used to set HS trpu hsprb trbnum and hsnprd trbnum
* TRPU_HOST_HSPRD_TRBNUM represents the number of TRB buffers for periodic endpoints.
* TRPU_HOST_HSNPRD_TRBNUM represents the number of TRB buffers for non-periodic endpoints.
*/
static void usb_set_host_hs_trpu_trbnum(struct usb_dev_info *udev, u32 hs_trpu_num)
{
    void __iomem *usbc;
    u32 val;

    usbc = udev->dfx.regs;
    if (!usbc) {
        LOG(LOG_ERROR, "udev<%s> not init!", udev->name);
        return;
    }

    val = readl(usbc + TRPU_HOST_HSBI_TRBNUM);
    val &= ~(TRPU_HOST_HSPRD_TRBNUM_MASK | TRPU_HOST_HSNPRD_TRBNUM_MASK);
    val |= hs_trpu_num;
    writel(val, usbc + TRPU_HOST_HSBI_TRBNUM);
}

int usb_set_drd_mode(struct device * const dev, unsigned int usb_mode)
{
    struct platform_device *pdev;
    struct usb_dev_info *udev;
    void __iomem *usbc;
    u32 value;
    int ret;

    if (usb_mode != USB_MODE_HOST && usb_mode != USB_MODE_DEVICE) {
        return -EINVAL;
    }

    if (!dev) {
        return -ENODEV;
    }

    pdev = container_of(dev, struct platform_device, dev);
    udev = platform_get_drvdata(pdev);
    if (udev->usb_subsys != USB_SUBSYS_HP) {
        return 0;
    }

    udev->usb_mode = usb_mode;

    if (udev->hal_ops && udev->hal_ops->update) {
        ret = udev->hal_ops->update(&udev->hal);
    }

    /* 限制：u3port被禁用时，u3phy也要禁用 */
    usbc = udev->dfx.regs;
    if (!udev->regs || !usbc) {
        return -EINVAL;
    }
    value = readl(udev->regs + HP_USBC3_CTRL);
    if (value & HP_USBC3_U3_DISABLE) {
        value = readl(usbc + UBSC_PHY_SEL_MODE);
        value &= ~USBC_PHY_MODE_MASK;
        value |= USBC_PHY_MODE(PHY_MODE_U2);
        writel(value, usbc + UBSC_PHY_SEL_MODE);
        LOG(LOG_PRINT, "udev<%s> u2 phy only!", udev->name);
    }

    /*
     * HP controller need re-enable after switch mode, or interrupt enable
     * status will be cleared.
     */
    usb_dfx_en_cfg(&udev->dfx, true);

    return ret;
}
EXPORT_SYMBOL(usb_set_drd_mode);

static struct usb_dev_info *hal_to_udev(struct usb_hal *hal)
{
    return container_of(hal, struct usb_dev_info, hal);
}

static const struct usb_uhub_subsys_csr uhub_subsys_dev_csr[] = {
    [0] = {
        .offset = UHUB_USBC20_CTRL,
        .srst   = UHUB_USBC20_SYS_SRST_REQ | UHUB_USBC20_UTMI_SRST_REQ,
        .mask   = UHUB_USBC20DRD_VBUSVALID | UHUB_USBC20DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC20DRD_VBUSVALID | UHUB_USBC20DRD_UTMI8BIT_EN,
    },
    [1] = {
        .offset = UHUB_USBC21_CTRL,
        .srst   = UHUB_USBC21_SYS_SRST_REQ | UHUB_USBC21_UTMI_SRST_REQ,
        .mask   = UHUB_USBC21DRD_VBUSVALID | UHUB_USBC21DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC21DRD_VBUSVALID | UHUB_USBC21DRD_UTMI8BIT_EN,
    },
    [2] = {
        .offset = UHUB_USBC22_CTRL,
        .srst   = UHUB_USBC22_SYS_SRST_REQ | UHUB_USBC22_UTMI_SRST_REQ,
        .mask   = UHUB_USBC22DRD_VBUSVALID | UHUB_USBC22DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC22DRD_VBUSVALID | UHUB_USBC22DRD_UTMI8BIT_EN,
    },
    [3] = {
        .offset = UHUB_USBC23_CTRL,
        .srst   = UHUB_USBC23_SYS_SRST_REQ | UHUB_USBC23_UTMI_SRST_REQ,
        .mask   = UHUB_USBC23DRD_VBUSVALID | UHUB_USBC23DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC23DRD_VBUSVALID | UHUB_USBC23DRD_UTMI8BIT_EN,
    },
};

static int usb2_uhub_dev_set_regs(struct usb_dev_info * const udev)
{
    u32 val;
    u32 id = (u32)udev->dev_id;
    const struct usb_uhub_subsys_csr *uhub;

    if (id >= ARRAY_SIZE(uhub_subsys_dev_csr)) {
        LOG(LOG_ERROR, "udev<%s> invalid dev_id <%d>", udev->name, udev->dev_id);
        return -ENODEV;
    }

    if (is_need_init_hal(udev)) {
        uhub = &uhub_subsys_dev_csr[id];
        val = readl(udev->regs + uhub->offset);
        val &= ~uhub->mask;
        val |= uhub->value;
        writel(val, udev->regs + uhub->offset);

        writel(uhub->srst, udev->regs + UHUB_SRST_REQ);
        udelay(20); /* delay 20us */
        writel(uhub->srst, udev->regs + UHUB_SRST_DIS);
        LOG(LOG_PRINT, "<%s> srst 0x%x", udev->name, uhub->srst);
    }
    return 0;
}

static const struct usb_uhub_subsys_csr uhub_subsys_hst_csr[] = {
    [0] = {
        .offset = UHUB_USBC20_CTRL,
        .srst   = UHUB_USBC20_SYS_SRST_REQ | UHUB_USBC20_UTMI_SRST_REQ,
        .mask   = UHUB_USBC20HST_VBUSVALID | UHUB_USBC20HST_MSI_EN | UHUB_USBC20DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC20HST_MSI_EN | UHUB_USBC20DRD_UTMI8BIT_EN,
    },
    [1] = {
        .offset = UHUB_USBC21_CTRL,
        .srst   = UHUB_USBC21_SYS_SRST_REQ | UHUB_USBC21_UTMI_SRST_REQ,
        .mask   = UHUB_USBC21HST_VBUSVALID | UHUB_USBC21HST_MSI_EN | UHUB_USBC21DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC21HST_MSI_EN | UHUB_USBC21DRD_UTMI8BIT_EN,
    },
    [2] = {
        .offset = UHUB_USBC22_CTRL,
        .srst   = UHUB_USBC22_SYS_SRST_REQ | UHUB_USBC22_UTMI_SRST_REQ,
        .mask   = UHUB_USBC22HST_VBUSVALID | UHUB_USBC22HST_MSI_EN | UHUB_USBC22DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC22HST_MSI_EN | UHUB_USBC22DRD_UTMI8BIT_EN,
    },
    [3] = {
        .offset = UHUB_USBC23_CTRL,
        .srst   = UHUB_USBC23_SYS_SRST_REQ | UHUB_USBC23_UTMI_SRST_REQ,
        .mask   = UHUB_USBC23HST_VBUSVALID | UHUB_USBC23HST_MSI_EN | UHUB_USBC23DRD_UTMI8BIT_EN,
        .value  = UHUB_USBC23HST_MSI_EN | UHUB_USBC23DRD_UTMI8BIT_EN,
    },
};

static int usb2_uhub_host_set_regs(struct usb_dev_info * const udev)
{
    u32 val;
    u32 id = (u32)udev->dev_id;
    const struct usb_uhub_subsys_csr *uhub;

    if (id >= ARRAY_SIZE(uhub_subsys_hst_csr)) {
        LOG(LOG_ERROR, "udev<%s> invalid dev_id <%d>", udev->name, udev->dev_id);
        return -ENODEV;
    }

    if (is_need_init_hal(udev)) {
        uhub = &uhub_subsys_hst_csr[id];
        val = readl(udev->regs + uhub->offset);
        val &= ~uhub->mask;
        val |= uhub->value;
        writel(val, udev->regs + uhub->offset);

        writel(uhub->srst, udev->regs + UHUB_SRST_REQ);
        udelay(20); /* delay 20us */
        writel(uhub->srst, udev->regs + UHUB_SRST_DIS);
        LOG(LOG_PRINT, "<%s> srst 0x%x", udev->name, uhub->srst);

        val = readl(udev->regs + UHUB_FIX_RST);
        val &= (~UHUB_FIX_RST_EN);
        writel(val, udev->regs + UHUB_FIX_RST);
        usb_set_perf(udev);
        usb_set_host_hs_trpu_trbnum(udev, TRPU_HOST_HSPRD_TRBNUM(TRPU_HOST_HSPRD_TRBNUM_VAL) |
                                          TRPU_HOST_HSNPRD_TRBNUM(TRPU_HOST_HSNPRD_TRBNUM_VAL));
        usb_set_host_trpu_sep_mbs(udev, TRPU_HOST_U2SEP_MBS_BITS(TRPU_HOST_U2SEP_MBS_VAL) |
                                        TRPU_HOST_U3SEP_MBS_BITS(TRPU_HOST_U3SEP_MBS_VAL));
    }

    return 0;
}

static int usb2_hp_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    /* SYSCTL APB与POR复位 */
    writel(SRST_REQ_HP_USB20_PHY_APB | SRST_REQ_HP_USB20_PHY_POR |
        SRST_REQ_HP_USB20_PHY_COM, udev->misc + SYSCTRL_SRST_REQ0);
    udelay(20); /* delay 20us */

    /* SYSCTL APB解复位 */
    val = SRST_REQ_HP_USB20_PHY_APB;
    writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
    udelay(20); /* delay 20us */

    /* 配置ref_clk参考时钟频率 */
    val = readl(udev->phy + PHY_CRG0);
    val &= ~PHY_REFCLK_FREQ_SEL_MASK;
    val |= PHY_REFCLK_FREQ_SEL(RG_REFCLK_FREQ_20_MHZ);
    writel(val, udev->phy + PHY_CRG0);
    udelay(20); /* delay 20us */

    /* POR Reset与SYS_COM Reset解复位 */
    val = SRST_REQ_HP_USB20_PHY_POR | SRST_REQ_HP_USB20_PHY_COM;
    writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
    udelay(1000); /* delay 1000us */

    /* 配置eop宽度 */
    val = readl(udev->phy + ANA_CFG3);
    val |= EOP;
    writel(val, udev->phy + ANA_CFG3);
    udelay(20); /* delay 20us */

    val = readl(udev->phy + ANA_CFG1);
    val &= ~ANA_CFG1_MSK;
    val |= REG_PLL_ICP_CTRL_15UA;
    writel(val, udev->phy + ANA_CFG1);
    udelay(20); /* delay 20us */
    LOG(LOG_PRINT, "<%s> u2 phy init ok!", udev->name);

    return 0;
}

static int usb2_hp_host_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    usb2_hp_set_regs(udev);

    /*
     * ASIC: vbus=0, utmi接口模式，8bit
     * FPGA: vbus=0, ulpi接口模式，8bit
     */
    val = readl(udev->regs + HP_USBC2_CTRL);
    val &= ~HP_USBC2_VBUSVALID;
    val |= HP_USBC2_UTMI8BIT_EN;
    val &= ~HP_USBC2_UTMI_ULPI_SEL;
    writel(val, udev->regs + HP_USBC2_CTRL);
    writel(HP_USBC_SYS_U2_SRST, udev->regs + HP_SRST_REQ2);
    udelay(20); /* delay 20us */
    writel(HP_USBC_SYS_U2_SRST, udev->regs + HP_SRST_DIS2);
    usb_set_perf(udev);
    return 0;
}

static int usb2_hp_dev_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    usb2_hp_set_regs(udev);

    /*
     * ASIC: vbus=1, utmi接口模式，8bit
     * FPGA: vbus=1, ulpi接口模式，8bit
     */
    val = readl(udev->regs + HP_USBC2_CTRL);
    val |= HP_USBC2_VBUSVALID | HP_USBC2_UTMI8BIT_EN;
    val &= ~HP_USBC2_UTMI_ULPI_SEL;
    writel(val, udev->regs + HP_USBC2_CTRL);
    writel(HP_USBC_SYS_U2_SRST, udev->regs + HP_SRST_REQ2);
    udelay(20); /* delay 20us */
    writel(HP_USBC_SYS_U2_SRST, udev->regs + HP_SRST_DIS2);
    return 0;
}

static int usb_pcs_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;
    /* PCS hold reset */
    val = readl(udev->pcs + PCS_USB_CSR12);
    val |= PCS_ADAP_PCS_HOLD_RESET;
    writel(val, udev->pcs + PCS_USB_CSR12);

    /* adap_rate + adap_pclkrate: GEN1 5G */
    val = readl(udev->pcs + PCS_USB_CSR3);
    val &= ~(PCS_ADAP_RATE_MASK | PCS_ADAP_PCLKRATE_MASK);
    val |= PCS_ADAP_RATE(PCS_ADAP_RATE_GEN1) | PCS_ADAP_PCLKRATE(PCS_ADAP_PCLKRATE_GEN1);
    writel(val, udev->pcs + PCS_USB_CSR3);

    /* adap_rate_reset_value + adap_curr_rate: GEN1 5G */
    val = readl(udev->pcs + PCS_USB_CSR12);
    val &= ~(PCS_ADAP_RATE_RESET_MASK | PCS_ADAP_CURR_RATE_MASK);
    val |= PCS_ADAP_RATE_RESET_VALUE(PCS_ADAP_RATE_RESET_VALUE_GEN1);
    val |= PCS_ADAP_CURR_RATE(PCS_ADAP_CURR_RATE_GEN1);
    writel(val, udev->pcs + PCS_USB_CSR12);

    /* init Txdeemph */
    writel(PCS_TX_FFE_0DB_DEFAULT, udev->pcs + PCS_USB_CSR32);
    writel(PCS_TX_FFE_3P5DB_DEFAULT, udev->pcs + PCS_USB_CSR33);
    writel(PCS_TX_FFE_6DB_DEFAULT, udev->pcs + PCS_USB_CSR34);

    /* config CRG */
    val = readl(udev->pcs + PCS_USB_CSR1);
    val |= USB_CLK_EN | PCS_RX_CLK_EN | PCS_TX_CLK_EN;
    writel(val, udev->pcs + PCS_USB_CSR1);

    /* pcs hold d_reset */
    val = readl(udev->pcs + PCS_USB_CSR12);
    val &= ~PCS_ADAP_PCS_HOLD_RESET;
    writel(val, udev->pcs + PCS_USB_CSR12);

    /* delay 2 us */
    udelay(2);

    /* pin_en config */
    writel(PCS_USB_CSR5_INIT_VAL, udev->pcs + PCS_USB_CSR5);

    /* 错误中断DFX不使能时，关闭PCS异常中断上报 */
    if (!(udev->flags & USB_DFX_FLAGS_ERR_INT)) {
        writel(PCS_USB_ERR_INT_MASK_VAL, udev->pcs + PCS_USB_CSR30);
    }

    LOG(LOG_PRINT, "<%s> pcs init ok!", udev->name);
    return 0;
}

static int usb3_hp_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    /* SYSCTL APB与POR复位 */
    writel(SRST_REQ_HP_USB31_PHY_APB | SRST_REQ_HP_USB31_PHY_POR |
        SRST_REQ_HP_USB31_PHY_COM, udev->misc + SYSCTRL_SRST_REQ0);
    udelay(20); /* delay 20us */

    /* SYSCTL APB解复位 */
    val = SRST_REQ_HP_USB31_PHY_APB;
    writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
    udelay(20); /* delay 20us */

    /* 配置ref_clk参考时钟频率 */
    val = readl(udev->phy + PHY_CRG0);
    val &= ~PHY_REFCLK_FREQ_SEL_MASK;
    val |= PHY_REFCLK_FREQ_SEL(RG_REFCLK_FREQ_20_MHZ);
    writel(val, udev->phy + PHY_CRG0);
    udelay(20); /* delay 20us */

    /* POR Reset与SYS_COM Reset解复位 */
    val = SRST_REQ_HP_USB31_PHY_POR | SRST_REQ_HP_USB31_PHY_COM;
    writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
    udelay(1000); /* delay 1000us */

    /* 配置eop宽度 */
    val = readl(udev->phy + ANA_CFG3);
    val |= EOP;
    writel(val, udev->phy + ANA_CFG3);
    udelay(20); /* delay 20us */

    val = readl(udev->phy + ANA_CFG1);
    val &= ~ANA_CFG1_MSK;
    val |= REG_PLL_ICP_CTRL_15UA;
    writel(val, udev->phy + ANA_CFG1);
    udelay(20); /* delay 20us */
    LOG(LOG_PRINT, "<%s> u2 phy init ok!", udev->name);

    /*
     * Do not enable PCS clk when U3 disabled in case of impacting on other
     * modules, like GE. In the U3 enable case, the PCS clock is also enabled
     * to minimize cross-module dependencies, especially for A55 booting.
     */
    if (!usb_host_usbc_u3_disabled(udev)) {
        /* 使能USBC控制器txclk与rxclk时钟门控 */
        val = readl(udev->misc + SYSCTRL_SERDES_CLKEN_CTRL1);
        val |= ICG_EN_HP_USBPCS_RXCLK | ICG_EN_HP_USBPCS_MCLKA;
        writel(val, udev->misc + SYSCTRL_SERDES_CLKEN_CTRL1);
    }

    /* 如果已经被配置了，则不进行复位 */
    val = readl(udev->regs + HP_SRST_ST2);
    if (val & HP_USBPCS_APB_SRST) {
        LOG(LOG_ERROR, "apb not d_reset, 0x%x", val);
        writel(HP_USBPCS_APB_SRST, udev->regs + HP_SRST_DIS2);
    }
    if (val & HP_USBPCS_SRST) {
        LOG(LOG_ERROR, "pcs not d_reset, 0x%x", val);
        writel(HP_USBPCS_SRST, udev->regs + HP_SRST_DIS2);
    }
    if (!(readl(udev->regs + HP_USBC3_CTRL) & HP_USBC3_U3_DISABLE)) {
        usb_pcs_set_regs(udev);
    }
    return 0;
}

static int usb3_hp_host_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    usb3_hp_set_regs(udev);

    /*
     * ASIC: vbus=0, utmi接口模式, 8bit
     * FPGA: vbus=0, ulpi接口模式, 8bit
     */
    val = readl(udev->regs + HP_USBC3_CTRL);
    val &= ~HP_USBC3_VBUSVALID;
    val |= HP_USBC3_UTMI8BIT_EN;
    val &= ~HP_USBC3_UTMI_ULPI_SEL;
    writel(val, udev->regs + HP_USBC3_CTRL);
    writel(HP_USBC_SYS_U3_SRST, udev->regs + HP_SRST_REQ2);
    udelay(20); /* delay 20us */
    writel(HP_USBC_SYS_U3_SRST, udev->regs + HP_SRST_DIS2);
    usb_set_perf(udev);
    return 0;
}

static int usb3_hp_dev_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    usb3_hp_set_regs(udev);

    /*
     * ASIC: vbus=1, utmi接口模式, 8bit
     * FPGA: vbus=1, ulpi接口模式, 8bit
     */
    val = readl(udev->regs + HP_USBC3_CTRL);
    val |= HP_USBC3_VBUSVALID | HP_USBC3_UTMI8BIT_EN;
    val &= ~HP_USBC3_UTMI_ULPI_SEL;
    writel(val, udev->regs + HP_USBC3_CTRL);
    writel(HP_USBC_SYS_U3_SRST, udev->regs + HP_SRST_REQ2);
    udelay(20); /* delay 20us */
    writel(HP_USBC_SYS_U3_SRST, udev->regs + HP_SRST_DIS2);
    return 0;
}

static int usb2_hp_otg_set_regs(struct usb_dev_info * const udev)
{
    return 0;
}

static int usb3_hp_otg_set_regs(struct usb_dev_info * const udev)
{
    return 0;
}

static int usb2_host_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    if (is_need_init_hal(udev)) {
        /* SYSCTL APB与POR复位 */
        writel(SRST_REQ_HT_USB20_PHY_APB | SRST_REQ_HT_USB20_PHY_POR |
            SRST_REQ_HT_USB20_PHY_COM, udev->misc + SYSCTRL_SRST_REQ0);
        udelay(20); /* delay 20us */

        /* SYSCTL APB解复位 */
        val = SRST_REQ_HT_USB20_PHY_APB;
        writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
        udelay(20); /* delay 20us */

        /* 配置ref_clk参考时钟频率 */
        val = readl(udev->phy + PHY_CRG0);
        val &= ~PHY_REFCLK_FREQ_SEL_MASK;
        val |= PHY_REFCLK_FREQ_SEL(RG_REFCLK_FREQ_20_MHZ);
        writel(val, udev->phy + PHY_CRG0);
        udelay(20); /* delay 20us */

        /* POR Reset与SYS_COM Reset解复位 */
        val = SRST_REQ_HT_USB20_PHY_POR | SRST_REQ_HT_USB20_PHY_COM;
        writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
        udelay(1000); /* delay 1000us */

        /* 配置eop宽度 */
        val = readl(udev->phy + ANA_CFG3);
        val |= EOP;
        writel(val, udev->phy + ANA_CFG3);
        udelay(20); /* delay 20us */

        val = readl(udev->phy + ANA_CFG1);
        val &= ~ANA_CFG1_MSK;
        val |= REG_PLL_ICP_CTRL_15UA;
        writel(val, udev->phy + ANA_CFG1);
        udelay(20); /* delay 20us */

        /* USB SYS解复位 */
        /*
        * ASIC: vbus=0, utmi接口模式, 8bit, msi_en=1
        * FPGA: vbus=0, ulpi接口模式, 8bit, msi_en=1
        */
        val = readl(udev->regs + HOST_USBC2_CTRL);
        val &= ~HOST_USBC2_VBUSVALID;
        val |= HOST_USBC2_UTMI8BIT_EN;
        val = udev->flags & USB_DFX_FLAGS_MPU_EN ? val & ~HOST_USBC2_MSI_EN : val | HOST_USBC2_MSI_EN;
        val &= ~HOST_USBC2_UTMI_ULPI_SEL;
        writel(val, udev->regs + HOST_USBC2_CTRL);
        writel(HOST_USBC_SYS_U2_SRST, udev->regs + HOST_SRST_REQ0);
        udelay(20); /* delay 20us */
        writel(HOST_USBC_SYS_U2_SRST, udev->regs + HOST_SRST_DIS0);
        LOG(LOG_PRINT, "<%s> sys d_reset ok!", udev->name);
        usb_set_perf(udev);
    }

    return 0;
}

static int usb3_host_set_regs(struct usb_dev_info * const udev)
{
    unsigned int val;

    if (!is_need_init_hal(udev)) {
        return 0;
    }

    /* init u2 phy */
    /* SYSCTL APB与POR复位 */
    writel(SRST_REQ_HT_USB31_PHY_APB | SRST_REQ_HT_USB31_PHY_POR |
        SRST_REQ_HT_USB31_PHY_COM, udev->misc + SYSCTRL_SRST_REQ0);
    udelay(20); /* delay 20us */

    /* SYSCTL APB解复位 */
    val = SRST_REQ_HT_USB31_PHY_APB;
    writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
    udelay(20); /* delay 20us */

    /* 配置ref_clk参考时钟频率 */
    val = readl(udev->phy + PHY_CRG0);
    val &= ~PHY_REFCLK_FREQ_SEL_MASK;
    val |= PHY_REFCLK_FREQ_SEL(RG_REFCLK_FREQ_20_MHZ);
    writel(val, udev->phy + PHY_CRG0);
    udelay(20); /* delay 20us */

    /* POR Reset与SYS_COM Reset解复位 */
    val = SRST_REQ_HT_USB31_PHY_POR | SRST_REQ_HT_USB31_PHY_COM;
    writel(val, udev->misc + SYSCTRL_RESET_DREQ0);
    udelay(1000); /* delay 1000us */

    /* 配置eop宽度 */
    val = readl(udev->phy + ANA_CFG3);
    val |= EOP;
    writel(val, udev->phy + ANA_CFG3);
    udelay(20); /* delay 20us */

    val = readl(udev->phy + ANA_CFG1);
    val &= ~ANA_CFG1_MSK;
    val |= REG_PLL_ICP_CTRL_15UA;
    writel(val, udev->phy + ANA_CFG1);
    udelay(20); /* delay 20us */
    LOG(LOG_PRINT, "<%s> u2 phy init ok!", udev->name);

    /*
     * Do not enable PCS clk when U3 disabled in case of impacting on other
     * modules, like GE. In the U3 enable case, the PCS clock is also enabled
     * to minimize cross-module dependencies, especially for A55 booting.
     */
    if (!usb_host_usbc_u3_disabled(udev)) {
        /* 使能USBC控制器txclk与rxclk时钟门控 */
        val = readl(udev->misc + SYSCTRL_SERDES_CLKEN_CTRL1);
        val |= ICG_EN_HOST_USBPCS_RXCLK | ICG_EN_HOST_USBPCS_MCLKA;
        writel(val, udev->misc + SYSCTRL_SERDES_CLKEN_CTRL1);
    }

    /* 如果已经已经被配置，则不进行复位 */
    val = readl(udev->regs + HOST_SRST_ST0);
    if (val & HOST_USBPCS_APB_SRST) {
        LOG(LOG_ERROR, "apb not d_reset, 0x%x", val);
        writel(HOST_USBPCS_APB_SRST, udev->regs + HOST_SRST_DIS0);
    }
    if (val & HOST_USBPCS_SRST) {
        LOG(LOG_ERROR, "pcs not d_reset, 0x%x", val);
        writel(HOST_USBPCS_SRST, udev->regs + HOST_SRST_DIS0);
    }
    /* 配置pcs内部寄存器 */
    if (udev->pcs) {
        usb_pcs_set_regs(udev);
    }

    /*
     * ASIC: vbus=0, utmi接口模式, 8bit, msi_en=1
     * FPGA: vbus=0, ulpi接口模式, 8bit, msi_en=1
     */

    val = readl(udev->regs + HOST_USBC3_CTRL);
    val &= ~HOST_USBC3_VBUSVALID;
    val |= HOST_USBC3_UTMI8BIT_EN;
    val = udev->flags & USB_DFX_FLAGS_MPU_EN ? val & ~HOST_USBC3_MSI_EN : val | HOST_USBC3_MSI_EN;
    val &= ~HOST_USBC3_UTMI_ULPI_SEL;
    writel(val, udev->regs + HOST_USBC3_CTRL);

    /* 控制器解复位 */
    writel(HOST_USBC_SYS_U3_SRST, udev->regs + HOST_SRST_REQ0);
    udelay(20); /* delay 20us */
    writel(HOST_USBC_SYS_U3_SRST, udev->regs + HOST_SRST_DIS0);
    LOG(LOG_PRINT, "<%s> sys d_reset ok!", udev->name);

    usb_set_perf(udev);

    return 0;
}

struct usb_mode_operations {
    int (*set_regs)(struct usb_dev_info * const udev);
};

struct usb_type_operations {
    const struct usb_mode_operations *mode;
    unsigned int mode_size;
};

struct usb_subsys_operations {
    const struct usb_type_operations *type;
    unsigned int type_size;
};

static const struct usb_mode_operations hp_usb2_modes[] = {
    [USB_MODE_OTG]    = {usb2_hp_otg_set_regs},
    [USB_MODE_DEVICE] = {usb2_hp_dev_set_regs},
    [USB_MODE_HOST]   = {usb2_hp_host_set_regs},
};

static const struct usb_mode_operations hp_usb3_modes[] = {
    [USB_MODE_OTG]    = {usb3_hp_otg_set_regs},
    [USB_MODE_DEVICE] = {usb3_hp_dev_set_regs},
    [USB_MODE_HOST]   = {usb3_hp_host_set_regs},
};

static const struct usb_mode_operations host_usb2_modes[] = {
    [USB_MODE_HOST] = {usb2_host_set_regs},
};

static const struct usb_mode_operations host_usb3_modes[] = {
    [USB_MODE_HOST] = {usb3_host_set_regs},
};

static const struct usb_mode_operations uhub_usb2_modes[] = {
    [USB_MODE_DEVICE] = {usb2_uhub_dev_set_regs},
    [USB_MODE_HOST]   = {usb2_uhub_host_set_regs},
};

static const struct usb_type_operations hp_usb_types[] = {
    [USB_TYPE_U2] = {hp_usb2_modes, ARRAY_SIZE(hp_usb2_modes)},
    [USB_TYPE_U3] = {hp_usb3_modes, ARRAY_SIZE(hp_usb3_modes)},
};

static const struct usb_type_operations host_usb_types[] = {
    [USB_TYPE_U2] = {host_usb2_modes, ARRAY_SIZE(host_usb2_modes)},
    [USB_TYPE_U3] = {host_usb3_modes, ARRAY_SIZE(host_usb3_modes)},
};

static const struct usb_type_operations uhub_usb_types[] = {
    [USB_TYPE_U2] = {uhub_usb2_modes, ARRAY_SIZE(uhub_usb2_modes)},
};

static const struct usb_subsys_operations usb_subsys_opts[] = {
    [USB_SUBSYS_HP]   = {hp_usb_types,   ARRAY_SIZE(hp_usb_types)},
    [USB_SUBSYS_UHUB] = {uhub_usb_types, ARRAY_SIZE(uhub_usb_types)},
    [USB_SUBSYS_HOST] = {host_usb_types, ARRAY_SIZE(host_usb_types)},
};

static int usb_set_regs(struct usb_dev_info *udev)
{
    const struct usb_subsys_operations *subsys_opts;
    const struct usb_type_operations *type_opts;
    const struct usb_mode_operations *mode_opts;
    int ret;

    if (udev->usb_subsys >= ARRAY_SIZE(usb_subsys_opts)) {
        goto err;
    }

    subsys_opts = &usb_subsys_opts[udev->usb_subsys];
    if (!subsys_opts) {
        goto err;
    }

    if (udev->usb_type >= subsys_opts->type_size) {
        goto err;
    }

    type_opts = &subsys_opts->type[udev->usb_type];
    if (!type_opts) {
        goto err;
    }

    if (udev->usb_mode >= type_opts->mode_size) {
        goto err;
    }

    mode_opts = &type_opts->mode[udev->usb_mode];
    if (!mode_opts) {
        goto err;
    }

    ret = mode_opts->set_regs(udev);
    if (ret) {
        goto err;
    }

    return 0;
err:
    return -1;
}

static int hal_update(struct usb_hal *hal)
{
    struct usb_dev_info *udev = hal_to_udev(hal);

    if (hal->state == USB_HAL_UNINITIALIZED) {
        return -1;
    }

    return usb_set_regs(udev);
}

static int hal_setup(struct usb_hal *hal)
{
    struct usb_dev_info *udev = hal_to_udev(hal);
    int ret;

    ret = usb_set_regs(udev);
    if (ret < 0) {
        LOG(LOG_ERROR, "Failed to usb_set_regs with ret = %d.", ret);
        return -1;
    }

    hal->state = USB_HAL_INITIALIZED;
    return 0;
}

static void hal_cleanup(struct usb_hal *hal)
{
    if (hal->state == USB_HAL_UNINITIALIZED) {
        return;
    }

    hal->state = USB_HAL_UNINITIALIZED;
    return;
}

const struct usb_hal_ops usb_hal_generic_ops = {
    .setup = hal_setup,
    .cleanup = hal_cleanup,
    .update = hal_update,
};
EXPORT_SYMBOL_GPL(usb_hal_generic_ops);
