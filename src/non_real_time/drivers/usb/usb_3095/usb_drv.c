// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/irq.h>
#include <linux/interrupt.h>
#include <linux/platform_device.h>
#include <linux/pm_runtime.h>
#include <linux/dma-mapping.h>
#include <linux/ioport.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/bitops.h>
#include <linux/moduleparam.h>
#include "comm_knl_api.h"
#include "usb_common.h"
#include "usb_debugfs.h"
#include "usb_dfx.h"
#include "usb_hal.h"
#include "scene_mgmt_usr_api.h"
#include "comm.h"
#include "sysctrl.h"
#include "sysctrl_csr_addr_define.h"
#include "usb_drv.h"

struct usb_drv_data {
    const char *child_compatible;
};

static struct usb_dev_manager g_udev_manager = {
    .udc_nums = UDC_MAX_NUM,
    .flags = USB_DFX_FLAGS_ERR_INT,
};

static unsigned int usbc_nargs;
static char *usbc_names[32];
module_param_array_named(disable_usbc, usbc_names, charp, &usbc_nargs, 0);
MODULE_PARM_DESC(disable_usbc, "Disable usb host controller by dts name");

struct usb_dev_manager *to_udev_manager(void)
{
    return &g_udev_manager;
}

struct usb_property_strings {
    const char * const token;
    unsigned int value;
};

static struct usb_property_strings usb_mode_strings[] = {
    {"host",       USB_MODE_HOST},
    {"peripheral", USB_MODE_DEVICE},
    {"otg",        USB_MODE_OTG},
};
static struct usb_property_strings usb_subsys_strings[] = {
    {"hp",   USB_SUBSYS_HP},
    {"host", USB_SUBSYS_HOST},
    {"uhub", USB_SUBSYS_UHUB},
};
static struct usb_property_strings usb_type_strings[] = {
    {"low-speed",        USB_TYPE_U2},
    {"full-speed",       USB_TYPE_U2},
    {"high-speed",       USB_TYPE_U2},
    {"super-speed",      USB_TYPE_U3},
    {"super-speed-plus", USB_TYPE_U3},
};

static int usb_of_get_string(struct device_node * const node, const char *propname,
    struct usb_property_strings *strings, unsigned int strings_size, unsigned int *value)
{
    const char *out_string = NULL;
    unsigned int i;
    int ret;

    ret = of_property_read_string(node, propname, &out_string);
    if (ret < 0 || !out_string) {
        LOG(LOG_ERROR, "of read string err with <%s>", propname);
        return ret;
    }

    for (i = 0; i < strings_size; i++) {
        if (strings[i].token && !strcmp(out_string, strings[i].token)) {
            *value = strings[i].value;
            return 0;
        }
    }

    return -EINVAL;
}

static int usb_get_uhub_device_id(struct platform_device *pdev, int *id)
{
    int ret;
    u32 val;

    *id = USBC_INVALID_ID;
    if (!strstr(dev_name(&pdev->dev), "uhub")) {
        return 0;
    }

    ret = of_property_read_u32(pdev->dev.of_node, "device_id", &val);
    if (ret) {
        LOG(LOG_PRINT, "<%s> 'device_id' is not exist", pdev->dev.of_node->name);
        return ret;
    }
    *id = (int)val;

    return ret;
}

static int usb_of_get_property(struct platform_device *pdev, struct device_node * const child_np)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);
    struct device_node *parent_np = pdev->dev.of_node;
    int ret;

    ret = usb_get_uhub_device_id(pdev, &udev->dev_id);
    if (ret) {
        return ret;
    }

    ret = usb_of_get_string(child_np,
        "dr_mode", usb_mode_strings, ARRAY_SIZE(usb_mode_strings), &udev->usb_mode);
    if (ret < 0) {
        return ret;
    }

    ret = usb_of_get_string(child_np,
        "maximum-speed", usb_type_strings, ARRAY_SIZE(usb_type_strings), &udev->usb_type);
    if (ret < 0) {
        return ret;
    }

    ret = usb_of_get_string(parent_np,
        "controller_subsys", usb_subsys_strings, ARRAY_SIZE(usb_subsys_strings), &udev->usb_subsys);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

static int usb_of_get_usbid(struct device_node * const node, int *usb_id)
{
    struct usb_dev_manager *udm = to_udev_manager();
    unsigned int id;

    *usb_id = USBC_INVALID_ID;

    /*
     * Only device controller or HP controller has controller_id property.
     * The conrtoller id is regarded as the id of the virtual device.
     */
    if (of_property_read_u32(node, "controller_id", &id)) {
        return 0;
    }

    if (id >= udm->udc_nums) {
        LOG(LOG_ERROR, "usbid<%d> is out of range.", id);
        return -EINVAL;
    }

    if (test_bit(id, &udm->id_bitmap)) {
        LOG(LOG_ERROR, "usbid<%d> is already exist.", id);
        return -EINVAL;
    }

    set_bit(id, &udm->id_bitmap);

    *usb_id = (int)id;
    return 0;
}

static int usb_of_get_child_node(struct platform_device *pdev, struct device_node **child_np)
{
    struct device *dev = &pdev->dev;
    struct device_node *node = pdev->dev.of_node;
    struct device_node *np;
    const struct usb_drv_data *drv_data;

    drv_data = of_device_get_match_data(dev);
    if (!drv_data) {
        LOG(LOG_ERROR, "failed to find driver data");
        return -ENODEV;
    }

    while (drv_data->child_compatible) {
        np = of_get_compatible_child(node, drv_data->child_compatible);
        if (np) {
            *child_np = np;
            return 0;
        }
        drv_data++;
    }
    LOG(LOG_PRINT, "No child nodes found!");
    return -ENODEV;
}

static int usb_of_put_child_node(struct device_node *child_np)
{
    of_node_put(child_np);
    return 0;
}

static int usb_of_populate_child(struct platform_device *pdev, struct device_node *child_np)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);
    struct device *dev = &pdev->dev;
    struct device_node *node = pdev->dev.of_node;
    struct platform_device *child_pdev;
    int ret;

    /* HOST-USB非工控场景，BMC侧不创建xhci pdev设备 */
    if ((udev->usb_subsys == USB_SUBSYS_HOST) &&
        !(udev->flags & USB_DFX_FLAGS_MPU_EN)) {
        return 0;
    }

    ret = of_platform_populate(node, NULL, NULL, dev);
    if (ret) {
        LOG(LOG_ERROR, "failed to create child pdev");
        return ret;
    }

    child_pdev = of_find_device_by_node(child_np);
    if (!child_pdev) {
        ret = 0;
        goto err;
    }
    LOG(LOG_PRINT, "<%s> created", dev_name(&child_pdev->dev));
    udev->child = child_pdev;
    return 0;

err:
    of_platform_depopulate(dev);
    return ret;
}

static int usb_of_depopulate_child(struct platform_device *pdev)
{
    of_platform_depopulate(&pdev->dev);
    return 0;
}

bool usb_host_usbc_u3_disabled(struct usb_dev_info *udev)
{
    u32 val;

    if (!udev->name || !udev->regs) {
        LOG(LOG_PRINT, "doesn't initialize usb_dev_info struct completed\n");
        return true;
    }

    if (!strstr(udev->name, "host_usb3") && !strstr(udev->name, "hp_usb3")) {
        return true;
    }

    /*
     * Firmware would set U3 disabled status for host USB3 or HP USB3 based on
     * the multiplexing relationship or initialization status of the serdes.
     */
    val = readl(udev->regs + USB3_CTRL);
    return !!(val & USBC3_U3_DISABLE);
}

static void usb_of_unmap(struct platform_device * const pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);

    if (udev->regs) {
        iounmap(udev->regs);
        udev->regs = NULL;
    }

    if (udev->misc) {
        iounmap(udev->misc);
        udev->misc = NULL;
    }

    if (udev->phy) {
        iounmap(udev->phy);
        udev->phy = NULL;
    }

    if (udev->pcs) {
        iounmap(udev->pcs);
        udev->pcs = NULL;
    }

    return;
}

static int usb_of_map(struct platform_device * const pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);
    struct resource *res = NULL;

    /* usb hp/host/uhub subsys regs described in resource table index 0 */
    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "resource error");
        return -ENOMEM;
    }

    udev->regs = ioremap(res->start, resource_size(res));
    if (!udev->regs) {
        LOG(LOG_ERROR, "ioremap error");
        goto err;
    }

    /* usb hp/host sysctrl regs described in resource table index 1 */
    res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
    if (!res) {
        LOG(LOG_ERROR, "resource error");
        goto err;
    }

    udev->misc = ioremap(res->start, resource_size(res));
    if (!udev->misc) {
        LOG(LOG_ERROR, "ioremap error");
        goto err;
    }

    /* usb hp/host phy regs described in resource table index 2, except the uhub */
    res = platform_get_resource(pdev, IORESOURCE_MEM, 2);
    if (res) {
        udev->phy = ioremap(res->start, resource_size(res));
        if (!udev->phy) {
            LOG(LOG_ERROR, "ioremap error");
            goto err;
        }
    }

    /* usb3 pcsregs described in resource table index 3 */
    res = platform_get_resource(pdev, IORESOURCE_MEM, 3);
    if (res && !usb_host_usbc_u3_disabled(udev)) {
        udev->pcs = ioremap(res->start, resource_size(res));
        if (!udev->pcs) {
            LOG(LOG_ERROR, "ioremap error");
            goto err;
        }
    }

    return 0;

err:
    usb_of_unmap(pdev);
    return -ENOMEM;
}

static irqreturn_t usb2_inr_err_irq(int irq, void *arg)
{
    struct usb_dev_info *udev = arg;
    usb_dfx_err_int(&udev->dfx);
    return IRQ_HANDLED;
}

static irqreturn_t __maybe_unused usb3_pcs_err_irq(int irq, void *arg)
{
    struct usb_dev_info *udev = arg;
    usb_dfx_pcs_err_int(&udev->dfx);
    return IRQ_HANDLED;
}

static irqreturn_t usb3_inr_err_irq(int irq, void *arg)
{
    struct usb_dev_info *udev = arg;
    usb_dfx_err_int(&udev->dfx);
    return IRQ_HANDLED;
}

struct usb_irq_item {
    char name[USBC_NAME_MAX];
    int irq;
    struct list_head list;
};

struct usb_irq_settings {
    unsigned int idx;
    irqreturn_t (*handler)(int irq, void *arg);
    const char *name;
};

struct usb_irq_operations {
    const struct usb_irq_settings *irq_settings;
    unsigned int irq_settings_size;
};

static const struct usb_irq_settings usb2_irq_settings[] = {
    {0, usb2_inr_err_irq, "inr"}, /* internal error int */
};

static const struct usb_irq_settings usb3_irq_settings[] = {
    {0, usb3_pcs_err_irq, "pcs"}, /* pcs error int */
    {1, usb3_inr_err_irq, "inr"}, /* system error int */
};

static const struct usb_irq_operations usb_irq_opts[] = {
    [USB_TYPE_U2] = {usb2_irq_settings, ARRAY_SIZE(usb2_irq_settings)},
    [USB_TYPE_U3] = {usb3_irq_settings, ARRAY_SIZE(usb3_irq_settings)},
};

static int usb_request_irq(struct platform_device * const pdev,
    const struct usb_irq_settings *irq_settings, struct usb_dev_info * const udev)
{
    int ret;
    struct usb_irq_item *irq;

    irq = kzalloc(sizeof(*irq), GFP_KERNEL);
    if (!irq) {
        LOG(LOG_ERROR, "alloc memory failed!\n");
        return -ENOMEM;
    }

    irq->irq = platform_get_irq(pdev, irq_settings->idx);
    if (irq->irq < 0) {
        LOG(LOG_ERROR, "get irq error.");
        ret = 0;
        goto err;
    }

    ret = snprintf_s(irq->name, sizeof(irq->name), sizeof(irq->name) - 1,
        "%s:%s", udev->name, irq_settings->name);
    if (ret < 0) {
        LOG(LOG_ERROR, "snprintf_s err.");
        goto err;
    }

    ret = request_irq(irq->irq, irq_settings->handler, 0, irq->name, udev);
    if (ret) {
        LOG(LOG_ERROR, "request irq error.");
        goto err;
    }

    INIT_LIST_HEAD(&irq->list);
    list_add_tail(&irq->list, &udev->irq_list);
    return 0;

err:
    kfree(irq);
    return ret;
}

static void usb_free_irq(struct usb_dev_info * const udev, struct usb_irq_item *irq)
{
    if (!irq) {
        return;
    }

    list_del(&irq->list);
    free_irq(irq->irq, udev);
    kfree(irq);
    return;
}

static int usb_of_put_irq(struct platform_device * const pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);
    struct usb_irq_item *irq, *tmp;

    list_for_each_entry_safe(irq, tmp, &udev->irq_list, list)
        usb_free_irq(udev, irq);
    return 0;
}

static int usb_of_get_irq(struct platform_device * const pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);
    const struct usb_irq_operations *irq_opts;
    const struct usb_irq_settings *irq_settings;
    unsigned int i;
    int ret;

    irq_opts = &usb_irq_opts[udev->usb_type];
    for (i = 0; i < irq_opts->irq_settings_size; i++) {
        irq_settings = irq_opts->irq_settings + i;
        ret = usb_request_irq(pdev, irq_settings, udev);
        if (ret) {
            goto err;
        }
    }

    return 0;

err:
    usb_of_put_irq(pdev);
    return ret;
}

static void usb_hal_cleanup(struct platform_device * const pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);

    if (udev->hal_ops && udev->hal_ops->cleanup) {
        udev->hal_ops->cleanup(&udev->hal);
    }

    udev->hal_ops = NULL;
    return;
}

static int usb_hal_setup(struct platform_device * const pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);

    udev->hal_ops = &usb_hal_generic_ops;
    if (udev->hal_ops->setup) {
        return udev->hal_ops->setup(&udev->hal);
    }

    return -EOPNOTSUPP;
}


static int usb_of_put_udev(struct platform_device *pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);
    struct usb_dev_manager *udm = to_udev_manager();

    if (!udev || list_empty(&udev->entry)) {
        return 0;
    }

    mutex_lock(&udm->lock);
    if (udev->usb_id != USBC_INVALID_ID) {
        clear_bit(udev->usb_id, &udm->id_bitmap);
        udm->udc[udev->usb_id] = NULL;
    }
    list_del(&udev->entry);
    kfree(udev);
    mutex_unlock(&udm->lock);

    return 0;
}

static int usb_of_get_udev(struct platform_device *pdev, struct usb_dev_info **udev)
{
    int retval;
    int id = USBC_INVALID_ID;
    struct usb_dev_info *udi;
    struct device_node *node = pdev->dev.of_node;
    struct usb_dev_manager *udm = to_udev_manager();

    udi = kzalloc(sizeof(*udi), GFP_KERNEL);
    if (!udi) {
        LOG(LOG_ERROR, "kzalloc err.");
        return -ENOMEM;
    }
    INIT_LIST_HEAD(&udi->irq_list);
    INIT_LIST_HEAD(&udi->entry);

    retval = usb_of_get_usbid(node, &id);
    if (retval) {
        LOG(LOG_ERROR, "get usbid <%d> failed for <%s> node.", id, node->name);
        goto err;
    }

    udi->pdev = pdev;
    udi->usb_id = id;
    udi->name = dev_name(&pdev->dev);
    udi->flags = udm->flags;

    mutex_lock(&udm->lock);
    list_add_tail(&udi->entry, &udm->udev_list);
    if (id != USBC_INVALID_ID) {
        udm->udc[id] = udi;
    }
    mutex_unlock(&udm->lock);

    *udev = udi;

    return 0;

err:
    kfree(udi);
    return retval;
}

bool usb_controller_work_on_host_side(struct platform_device *pdev)
{
    if (!pdev) {
        return false;
    }

    /* All work on BMC side. */
    if (scene_mgmt_is_ic_scenario()) {
        return false;
    }

    return strstr(dev_name(&pdev->dev), "host_usb") ||
                        strstr(dev_name(&pdev->dev), "uhub_usb2_hst");
}

static int usb_parse_modparam(struct platform_device *pdev)
{
    unsigned int i;

    for (i = 0; i < usbc_nargs; i++) {
        if (!strcmp(dev_name(&pdev->dev), usbc_names[i])) {
            LOG(LOG_PRINT, "Permission denied: <%s>", dev_name(&pdev->dev));
            return -EACCES;
        }
    }
    return 0;
}

static void usb_update_flags(struct usb_dev_manager *udm)
{
    if (scene_mgmt_is_ic_scenario()) {
        udm->flags |= USB_DFX_FLAGS_MPU_EN | USB_DFX_FLAGS_SRST_EN;
    }
}

/*
 * On IC scene:
 *   1> Do not probe all uhub peripheral device nodes and all uhub host nodes
 *      (uhub_usb2_dev0/uhub_usb2_dev1/uhub_usb2_dev2/uhub_usb2_dev3)
 *      and (uhub_usb2_hst0/uhub_usb2_hst1/uhub_usb2_hst2/uhub_usb2_hst3)
 *      due to no demand.
 * On non-IC scene:
 *   1> Even though the uhub host doesn't work on BMC side, but keep its probe
 *      considering of the possiable useful of created debugfs.
 */
static bool is_need_probe(struct platform_device *pdev)
{
    if (scene_mgmt_is_ic_scenario()) {
        if (strstr(dev_name(&pdev->dev), "uhub")) {
            return false;
        }

        return true;
    }

    return true;
}

static int usb_drv_probe(struct platform_device *pdev)
{
    struct usb_dev_info *udev;
    int retval;

    LOG(LOG_PRINT, "<%s>", dev_name(&pdev->dev));
    if (!is_need_probe(pdev)) {
        LOG(LOG_PRINT, "node <%s> will not probe anymore", dev_name(&pdev->dev));
        return 0;
    }

    retval = usb_parse_modparam(pdev);
    if (retval < 0) {
        return retval;
    }

    retval = usb_of_get_udev(pdev, &udev);
    if (retval < 0) {
        goto err0;
    }

    platform_set_drvdata(pdev, udev);

    retval = usb_of_get_child_node(pdev, &udev->child_np);
    if (retval < 0) {
        goto err0;
    }

    retval = usb_of_get_property(pdev, udev->child_np);
    if (retval < 0) {
        goto err1;
    }

    retval = usb_of_map(pdev);
    if (retval < 0) {
        goto err1;
    }

    retval = usb_hal_setup(pdev);
    if (retval < 0) {
        goto err2;
    }

    retval = usb_of_populate_child(pdev, udev->child_np);
    if (retval < 0) {
        goto err3;
    }

    retval = usb_dfx_init(&udev->dfx);
    if (retval < 0) {
        goto err4;
    }
    retval = usb_of_get_irq(pdev);
    if (retval < 0) {
        goto err5;
    }
    usb_dfx_en_cfg(&udev->dfx, true);

    usb_debugfs_init(&udev->debugfs);
    usb_of_put_child_node(udev->child_np);

    return 0;

err5:
    usb_dfx_exit(&udev->dfx);
err4:
    usb_of_depopulate_child(pdev);
err3:
    usb_hal_cleanup(pdev);
err2:
    usb_of_unmap(pdev);
err1:
    usb_of_put_child_node(udev->child_np);
err0:
    usb_of_put_udev(pdev);
    platform_set_drvdata(pdev, NULL);
    return retval;
}

static int usb_drv_remove(struct platform_device * const pdev)
{
    struct usb_dev_info *udev = platform_get_drvdata(pdev);

    LOG(LOG_PRINT, "<%s>", dev_name(&pdev->dev));

    if (!udev) {
        return 0;
    }

    usb_debugfs_exit(&udev->debugfs);
    usb_dfx_en_cfg(&udev->dfx, false);
    usb_of_put_irq(pdev);
    usb_dfx_exit(&udev->dfx);
    usb_of_depopulate_child(pdev);
    usb_hal_cleanup(pdev);
    usb_of_unmap(pdev);
    usb_of_put_child_node(udev->child_np);
    usb_of_put_udev(pdev);
    platform_set_drvdata(pdev, NULL);
    return 0;
}

static const struct usb_drv_data g_usb_drvdata[] = {
    {
        .child_compatible = "hisilicon,hiusbc",
    },
    {
        .child_compatible = "generic-xhci",
    },
    {},
};

static const struct of_device_id g_usb_of_match[] = {
    {
        .compatible = "hisilicon,hibmc-usb",
        .data = g_usb_drvdata,
    },
    {},
};
MODULE_DEVICE_TABLE(of, g_usb_of_match);

static struct platform_driver g_usb_driver = {
    .probe = usb_drv_probe,
    .remove = usb_drv_remove,
    .driver = {
        .name = "usbdrv",
        .bus = &platform_bus_type,
        .of_match_table = g_usb_of_match,
    },
};

static void __exit usb_drv_exit(void)
{
    struct usb_dev_manager *udm = to_udev_manager();
    struct usb_dev_info *udev, *tmp;

    platform_driver_unregister(&g_usb_driver);
    usb_debugfs_remove_root();

    kfree(udm->udc);

    if (list_empty(&udm->udev_list)) {
        mutex_destroy(&udm->lock);
        return;
    }

    /* probe remove failed? */
    WARN_ON(1);

    LOG(LOG_ERROR, "force release all usb device:\n");
    mutex_lock(&udm->lock);
    list_for_each_entry_safe(udev, tmp, &udm->udev_list, entry) {
        LOG(LOG_ERROR, "udev <%s>", dev_name(&udev->pdev->dev));
        list_del(&udev->entry);
        kfree(udev);
    }

    /* Here all udev are released, udev_list must be empty! */
    if (!list_empty(&udm->udev_list)) {
        BUG_ON(1);
    }
    mutex_unlock(&udm->lock);

    mutex_destroy(&udm->lock);
}

static int __init usb_drv_init(void)
{
    struct usb_dev_manager *udm = to_udev_manager();
    struct usb_dev_info **udc;
    int ret;

    usb_update_flags(udm);

    udc = kzalloc(sizeof(struct usb_dev_info *) * udm->udc_nums, GFP_KERNEL);
    if (!udc) {
        return -ENOMEM;
    }

    udm->udc = udc;
    INIT_LIST_HEAD(&udm->udev_list);
    mutex_init(&udm->lock);

    usb_debugfs_create_root();
    ret = platform_driver_register(&g_usb_driver);
    if (ret) {
        LOG(LOG_ERROR, "driver register failed, ret=%d.\n", ret);
        goto remove_root;
    }

    return 0;

remove_root:
    usb_debugfs_remove_root();
    kfree(udc);

    return ret;
}

module_init(usb_drv_init);
module_exit(usb_drv_exit);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hisilicon hisi usb init");
