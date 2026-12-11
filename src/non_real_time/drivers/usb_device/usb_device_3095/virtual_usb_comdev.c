// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: eth_rx interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "virtual_usb.h"
#include "virtual_usb_dev.h"
#include "virtual_usb_fun.h"
#include "virtual_usb_desc.h"
#include "virtual_usb_comdev.h"

static void usb_dev_data_dump(const unsigned char *data, unsigned int data_len,
                              unsigned int usb_id,
                              const char *description)
{
#define LOG_BUF_LEN     128
#define LOG_LINE_LEN    8
    unsigned int i, j, num;
    unsigned int len = data_len;
    unsigned char buf[LOG_BUF_LEN] = { 0 };
    int ret;

    if (!len) {
        printk(KERN_INFO "usb device-%u: %s[%u]: NA", usb_id, description, len);
        return;
    }

    if (len > LOG_BUF_LEN) {
        len = LOG_BUF_LEN;
    }
    ret = memcpy_s(buf, LOG_BUF_LEN, data, len);
    if (ret) {
        printk(KERN_INFO  "usb device-%u: memcpy_s failed\n", usb_id);
        return;
    }

    num = len / LOG_LINE_LEN;
    num += ((len % LOG_LINE_LEN) ? 1 : 0);
    for (i = 0; i < num; i++) {
        j = i * LOG_LINE_LEN;
        printk(KERN_INFO "usb device-%u: %s[T:%u][%u]:0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x \n",
                usb_id, description, len, i, buf[j], buf[j + 1], buf[j + 2], buf[j + 3], /* print 0/1/2/3 bytes */
                buf[j + 4], buf[j + 5], buf[j + 6], buf[j + 7]); /* print 4/5/6/7 bytes */
    }
}

unsigned short usb_dev_speed_value(const USB_COMPOSITE_DEV_S *dev)
{
    switch (dev->driver.max_speed) {
        case USB_SPEED_FULL:
            return USB_VERSION_1_1;
        case USB_SPEED_HIGH:
            return USB_VERSION_2_0;
        case USB_SPEED_SUPER:
            return USB_VERSION_3_0;
        default:
            return USB_VERSION_UNKNOWN;
    }
}

static const char *usb_dev_speed_string(const USB_COMPOSITE_DEV_S *dev)
{
    switch (dev->driver.max_speed) {
        case USB_SPEED_FULL:
            return "1.1";
        case USB_SPEED_HIGH:
            return "2.0";
        case USB_SPEED_SUPER:
            return "3.0";
        default:
            return "unknown";
    }
}

static void usb_dev_function_clear(USB_COMPOSITE_DEV_S *dev)
{
    unsigned int i;

    for (i = 0; i < USB_ARRAY_SIZE(dev->intf); i++) {
        dev->intf[i].function = 0;
    }

    dev->fcnt = 0;
}

void usb_dev_function_update(USB_COMPOSITE_DEV_S * const dev, const unsigned int *flist, unsigned int fcnt)
{
    unsigned int i;

    usb_dev_function_clear(dev);

    dev->fcnt = (unsigned char)fcnt;

    for (i = 0; i < fcnt; i++) {
        dev->intf[i].function = flist[i];
    }
}

static int usb_dev_add_dt_product(struct usb_descriptor_header *header,
                                  char **ptr, const char *s)
{
    unsigned int length = strlen(s);
    unsigned int i;

    for (i = 0; i < length; i++) {
        if ((*ptr - (char *)header) >= USB_STRING_DESC_MAXSIZE - 1) {
            printk(KERN_ERR "add %s failed.\n", s);
            return -EFAULT;
        }
        *(*ptr) = s[i];
        *(*ptr + 1) = 0;       /* 下1个字节置0  */
        *ptr += 2;             /* 位置向后移动2 */
        header->bLength += 2;  /* 描述符长度加2 */
    }

    return 0;
}

int usb_dev_gen_dt_product(USB_COMPOSITE_DEV_S *dev)
{
    struct usb_descriptor_header *header = NULL;
    unsigned int i;
    char *dptr = NULL;
    int ret;

    header = (struct usb_descriptor_header *)dev->dt_product;
    header->bLength = 0x2;          /* 0x2 描述符头初始长度 */
    header->bDescriptorType = 0x3;  /* 0x3 描述符类型 */
    dptr = (char *)dev->dt_product + header->bLength;

    for (i = 0; i < dev->fcnt; i++) {
        if (i) {
            ret = usb_dev_add_dt_product(header, &dptr, "/");
            if (ret) {
                return ret;
            }
        }

        ret = usb_dev_add_dt_product(header, &dptr, usb_dev_function_name(dev->intf[i].function));
        if (ret) {
            return ret;
        }
    }

    ret = usb_dev_add_dt_product(header, &dptr, " KVM ");
    if (ret) {
        return ret;
    }
    return usb_dev_add_dt_product(header, &dptr, usb_dev_speed_string(dev));
}

void usb_dev_set_vender_id(USB_COMPOSITE_DEV_S *dev)
{
    if (dev->intf[USB_FUNC_LCD_INDEX].function == USB_FUNC_LCD) {
        /* lcd device vendor id */
        dev->ddesc.idVendor = cpu_to_le16(0x10d2);
    } else {
        /* common device vendor id */
        dev->ddesc.idVendor = cpu_to_le16(0x12d1);
    }
}

void usb_dev_free_descs(USB_COMPOSITE_DEV_S * const dev)
{
    unsigned int i;

    for (i = 0; i < USB_ARRAY_SIZE(dev->intf); i++) {
        usb_dev_function_free_descs(&dev->intf[i]);
    }
}

static void usb_dev_disable(USB_COMPOSITE_DEV_S * const dev)
{
    USB_FUNCTION_S *f = NULL;
    unsigned int i;

    for (i = 0; i < dev->fcnt; i++) {
        f = &dev->intf[i];
        usb_dev_disable_function(f);
    }
}

static int usb_dev_enable(USB_COMPOSITE_DEV_S * const dev)
{
    USB_FUNCTION_S *f = NULL;
    unsigned int i, j;
    int ret;

    for (i = 0; i < dev->fcnt; i++) {
        f = &dev->intf[i];
        ret = usb_dev_enable_function(f);
        if (ret) {
            usb_derr(dev, "USB device enable function(%u) failed, ret=%d.\n", i, ret);
            goto out;
        }
    }

    return 0;

out:
    for (j = 0; j < i; j++) {
        f = &dev->intf[j];
        usb_dev_disable_function(f);
    }
    return ret;
}

static void usb_dev_free_ep0_req(USB_COMPOSITE_DEV_S * const dev, struct usb_ep *ep0)
{
    if (!dev->req) {
        return;
    }

    if (dev->req->buf) {
        kfree(dev->req->buf);
        dev->req->buf = NULL;
    }

    usb_ep_free_request(ep0, dev->req);
    dev->req = NULL;
}

static void usb_dev_setup_complete(struct usb_ep * const ep, struct usb_request *req)
{
    USB_COMPOSITE_DEV_S *dev = ep->driver_data;
    USB_FUNCTION_S *f = NULL;

    usb_dinfo(dev, "setup complete");

    if (req->length != 1) {
        return;
    }

    f = usb_dev_function(dev, USB_FUNC_KEYBOARD);
    if (!f || !(f->state_report & USB_STATE_REPORT_FLAG)) {
        return;
    }

    f->state_report = *(unsigned char *)req->buf;
    usb_fdbg(f, "report bitclear, <0x%x>", f->state_report);
}

USB_FUNCTION_S *usb_dev_ctrlrequest2function(USB_COMPOSITE_DEV_S * const dev, const struct usb_ctrlrequest *ctrl)
{
    unsigned int function = 0;

    switch (le16_to_cpu(ctrl->wIndex)) {
        case 0: /* index 0 used for keyboard */
            function = USB_FUNC_KEYBOARD;
            break;
        case 1: /* index 1 used for mouse */
            function = USB_FUNC_MOUSE;
            break;
        default:
            return NULL;
    }

    return usb_dev_function(dev, function);
}

static int usb_dev_class_report(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    struct usb_request *req = dev->req;
    USB_FUNCTION_S *f = NULL;
    int value = -EOPNOTSUPP;

    if (((ctrl->wValue >> USB_CONFIG_DES_SHIFT) == USB_CONFIG_DES) && (ctrl->wLength == 1)) {
        f = usb_dev_function(dev, USB_FUNC_KEYBOARD);
        if (f) {
            usb_fdbg(f, "report bitset");
            f->state_report |= BIT(15); /* 第15 Bit表示report状态 */
        }
        req->length = 1;
        value = 1;
        *(unsigned char *)req->buf = 0;
    }

    usb_dinfo(dev, "ctrol request <class report>. value %d", value);
    return value;
}

static int usb_dev_bulk_reset_request(const struct usb_ctrlrequest *ctrl)
{
    if (ctrl->bRequestType != (USB_DIR_OUT | USB_TYPE_CLASS | USB_RECIP_INTERFACE)) {
        return -EOPNOTSUPP;
    } else if (le16_to_cpu(ctrl->wValue) != 0) {
        return -EDOM;
    }

    return USB_DELAYED_STATUS;
}

static int usb_dev_bulk_get_max_lun_request(USB_COMPOSITE_DEV_S * const dev, const struct usb_ctrlrequest *ctrl)
{
    struct usb_request *req = dev->req;

    if (ctrl->bRequestType != (USB_DIR_IN | USB_TYPE_CLASS | USB_RECIP_INTERFACE)) {
        return -EOPNOTSUPP;
    } else if (le16_to_cpu(ctrl->wValue) != 0) {
        return -EDOM;
    }

    *(unsigned char *)req->buf = 0;
    return 1;
}

static int usb_dev_setup_class_req(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    struct usb_request *req = dev->req;

    switch (ctrl->bRequest) {
        case USB_CLASS_SET_IDLE:
        case USB_CLASS_SET_PROTOCOL:
            *(unsigned char *)req->buf = 0;
            return 1;
        case USB_SC_QIC:
            *(unsigned char *)req->buf = 1;
            return 1;
        case USB_CLASS_REPORT:
            return usb_dev_class_report(dev, ctrl);
        case USB_BULK_RESET_REQUEST:
            return usb_dev_bulk_reset_request(ctrl);
        case USB_BULK_GET_MAX_LUN_REQUEST:
            return usb_dev_bulk_get_max_lun_request(dev, ctrl);
        default:
            usb_ds_increase(dev, setup_req_class_type_error);
            usb_demerg(dev, "class req error. request 0x%x", ctrl->bRequest);
            return -EOPNOTSUPP;
    }
}

static void usb_dev_fixup_ep_maxpacket(const struct usb_gadget *gadget, struct usb_endpoint_descriptor *ep_desc)
{
    if (!gadget || !ep_desc || usb_endpoint_type(ep_desc) != USB_ENDPOINT_XFER_BULK) {
        return;
    }

    if (gadget->speed == USB_SPEED_HIGH) {
        ep_desc->wMaxPacketSize = cpu_to_le16(USB_HS_BULK_MAX_PKTSIZE);
    } else if (gadget->speed >= USB_SPEED_SUPER) {
        ep_desc->wMaxPacketSize = cpu_to_le16(USB_SS_BULK_MAX_PKTSIZE);
    }
}

static int usb_dev_dt_config_process(USB_COMPOSITE_DEV_S * const dev, const struct usb_ctrlrequest *ctrl)
{
    struct usb_descriptor_header *desc = NULL;
    struct usb_request *req = dev->req;
    USB_FUNCTION_S *f = NULL;
    unsigned long flags;
    unsigned int i, j;
    int value;
    int ret;

    ret = memcpy_s(req->buf, USB_EP0_BUFSIZE, &dev->cdesc, dev->cdesc.bLength);
    if (ret) {
        return -EFAULT;
    }
    value = dev->cdesc.bLength;

    for (i = 0; i < dev->fcnt; i++) {
        f = &dev->intf[i];
        spin_lock_irqsave(&f->lock, flags);
        usb_dev_fixup_ep_maxpacket(dev->gadget, f->descriptors[USB_DESC_EPIN]);
        usb_dev_fixup_ep_maxpacket(dev->gadget, f->descriptors[USB_DESC_EPOUT]);
        for (j = USB_DESC_INTERFACE; j < USB_DESC_MAX; j++) {
            desc = (typeof (desc))(f->descriptors[j]);
            if (!desc || value >= USB_EP0_BUFSIZE) {
                continue;
            }
            ret = memcpy_s(req->buf + value, USB_EP0_BUFSIZE - value, desc, desc->bLength);
            if (ret) {
                spin_unlock_irqrestore(&f->lock, flags);
                return -EFAULT;
            }
            value += desc->bLength;
        }
        spin_unlock_irqrestore(&f->lock, flags);
    }

    value = min_t(int, le16_to_cpu(ctrl->wLength), value);
    return value;
}

static int usb_dev_get_dt_bos(USB_COMPOSITE_DEV_S *dev)
{
    struct usb_request *req = dev->req;
    struct usb_ext_cap_descriptor *ext = NULL;
    struct usb_ss_cap_descriptor *cap = NULL;
    struct usb_bos_descriptor *bos = req->buf;
    int value = -EOPNOTSUPP;

    if (!gadget_is_superspeed(dev->gadget)) {
        usb_ds_increase(dev, setup_req_standard_dt_bos_error);
        usb_demerg(dev, "bos desc error.");
        return value;
    }

    bos->bLength = USB_DT_BOS_SIZE;
    bos->bDescriptorType = USB_DT_BOS;
    bos->wTotalLength = cpu_to_le16(USB_DT_BOS_SIZE);
    bos->bNumDeviceCaps = 0;

    ext = req->buf + le16_to_cpu(bos->wTotalLength);
    bos->bNumDeviceCaps++;
    le16_add_cpu(&bos->wTotalLength, USB_DT_USB_EXT_CAP_SIZE);
    ext->bLength = USB_DT_USB_EXT_CAP_SIZE;
    ext->bDescriptorType = USB_DT_DEVICE_CAPABILITY;
    ext->bDevCapabilityType = USB_CAP_TYPE_EXT;
    ext->bmAttributes = cpu_to_le32(0);

    cap = req->buf + le16_to_cpu(bos->wTotalLength);
    bos->bNumDeviceCaps++;
    le16_add_cpu(&bos->wTotalLength, USB_DT_USB_SS_CAP_SIZE);
    cap->bLength = USB_DT_USB_SS_CAP_SIZE;
    cap->bDescriptorType = USB_DT_DEVICE_CAPABILITY;
    cap->bDevCapabilityType = USB_SS_CAP_TYPE;
    cap->bmAttributes = 0; /* LTM is not supported yet */
    cap->wSpeedSupported = cpu_to_le16(USB_FULL_SPEED_OPERATION |
                                       USB_HIGH_SPEED_OPERATION |
                                       USB_5GBPS_OPERATION);
    cap->bFunctionalitySupport = 1;
    cap->bU1devExitLat = 0;
    cap->bU2DevExitLat = 0;

    return le16_to_cpu(bos->wTotalLength);
}

static int usb_dev_get_hid_descriptor(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    const struct usb_descriptor_header *desc = NULL;
    struct usb_request *req = dev->req;
    USB_FUNCTION_S *f = NULL;
    unsigned long flags;
    int value = -EOPNOTSUPP;
    int ret;

    f = usb_dev_ctrlrequest2function(dev, ctrl);
    if (!f) {
        usb_ds_increase(dev, setup_req_standard_function_error);
        usb_demerg(dev, "function error\n");
        return -EOPNOTSUPP;
    }

    spin_lock_irqsave(&f->lock, flags);
    desc = f->descriptors[USB_DESC_HID];
    if (desc) {
        value = (int)min_t(unsigned short, le16_to_cpu(ctrl->wLength), desc->bLength);
        ret = memcpy_s(req->buf, USB_EP0_BUFSIZE, desc, value);
        if (ret) {
            value = -EFAULT;
        }
    }
    spin_unlock_irqrestore(&f->lock, flags);
    return value;
}

static int usb_dev_get_descriptor(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    struct usb_request *req = dev->req;
    int value;
    int ret;

    /* get descriptor types from req_value, 8-16bit */
    switch (le16_to_cpu(ctrl->wValue) >> 8) {
        case USB_DT_DEVICE:
            value = (int)min_t(unsigned short, le16_to_cpu(ctrl->wLength), dev->ddesc.bLength);
            ret = memcpy_s(req->buf, USB_EP0_BUFSIZE, &dev->ddesc, value);
            if (ret) {
                value = -EFAULT;
            }
            return value;
        case USB_DT_DEVICE_QUALIFIER:
            value = (int)min_t(unsigned short, le16_to_cpu(ctrl->wLength), dev->qualifier.bLength);
            ret = memcpy_s(req->buf, USB_EP0_BUFSIZE, &dev->qualifier, value);
            if (ret) {
                value = -EFAULT;
            }
            return value;
        case USB_DT_CONFIG:
            return usb_dev_dt_config_process(dev, ctrl);
        case USB_HID_DESCRIPTOR_TYPE:
            return usb_dev_get_hid_descriptor(dev, ctrl);
        case USB_REPORT_DESCRIPTOR_TYPE:
            return usb_dev_get_hid_report_descriptor(dev, ctrl);
        case USB_DT_STRING:
            return usb_dev_get_dt_string(dev, ctrl);
        case USB_DT_BOS:
            return usb_dev_get_dt_bos(dev);
        default:
            usb_ds_increase(dev, setup_req_standard_descriptor_error);
            usb_demerg(dev, "acquire desc error. wVaule 0x%x", le16_to_cpu(ctrl->wValue));
            return -EOPNOTSUPP;
    }
}

static int usb_dev_reset_configuration(USB_COMPOSITE_DEV_S *dev)
{
    dev->config = 0;
    del_timer_sync(&dev->resume);
    usb_dinfo(dev, "reset configuration. gadget state <%d> \n", dev->gadget->state);
    return 0;
}

static int usb_dev_set_configuration(USB_COMPOSITE_DEV_S *dev, unsigned int value)
{
    int ret;

    usb_dinfo(dev, "setup configuration. gadget state <%d> \n", dev->gadget->state);

    dev->config = (unsigned char)value;
    ret = usb_dev_enable(dev);
    if (ret) {
        usb_derr(dev, "USB enable deivce failed.\n");
        return ret;
    }
    usb_gadget_set_state(dev->gadget, USB_STATE_CONFIGURED);
    return 0;
}

static int usb_dev_get_configuration(USB_COMPOSITE_DEV_S * const dev, unsigned short length)
{
    struct usb_request *req = dev->req;
    int value;

    *(unsigned char *)req->buf = dev->config;
    value = (int)min_t(unsigned short, length, 1);
    return value;
}

static int usb_dev_set_interface(USB_COMPOSITE_DEV_S *dev, unsigned short index, unsigned short req_value)
{
    int ret = -EOPNOTSUPP;
    unsigned char config;

    if (dev->config && !index && !req_value) {
        config = dev->config;
        usb_dev_reset_configuration(dev);
        return usb_dev_set_configuration(dev, config);
    }

    return ret;
}

static int usb_dev_get_interface(USB_COMPOSITE_DEV_S * const dev, unsigned short index, unsigned short length)
{
    struct usb_request *req = dev->req;
    int value = -EOPNOTSUPP;

    if (dev->config && !index) {
        *(unsigned char *)req->buf = 0;
        value = (int)min_t(unsigned short, length, 1);
    }

    return (dev->config && index) ? -EDOM : value;
}

static int usb_dev_setup_standard_req(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    switch (ctrl->bRequest) {
        case USB_REQ_GET_DESCRIPTOR:
            return usb_dev_get_descriptor(dev, ctrl);
        case USB_REQ_SET_CONFIGURATION:
            return usb_dev_set_configuration(dev, le16_to_cpu(ctrl->wValue));
        case USB_REQ_GET_CONFIGURATION:
            return usb_dev_get_configuration(dev, le16_to_cpu(ctrl->wLength));
        case USB_REQ_SET_INTERFACE:
            return usb_dev_set_interface(dev, le16_to_cpu(ctrl->wIndex), le16_to_cpu(ctrl->wValue));
        case USB_REQ_GET_INTERFACE:
            return usb_dev_get_interface(dev, le16_to_cpu(ctrl->wIndex), le16_to_cpu(ctrl->wLength));
        default:
            usb_ds_increase(dev, setup_req_standard_type_error);
            return -EOPNOTSUPP;
    }
}

static void usb_dev_setup_ctrlrequest_dump(const USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    usb_dev_data_dump((unsigned char *)ctrl, sizeof(*ctrl), dev->dev_id, "setup-request");
}

static void usb_dev_setup_reqres_dump(const USB_COMPOSITE_DEV_S *dev, const struct usb_request *req)
{
#ifdef USB_SETUP_RSP_LOG_ENABLE
    usb_dev_data_dump((unsigned char *)dev->req->buf, dev->req->length, dev->dev_id, "setup-response");
#endif
}

static int usb_dev_setup__(struct usb_gadget * const gadget, const struct usb_ctrlrequest *ctrl,
                           USB_COMPOSITE_DEV_S *dev)
{
    int rc;
    unsigned short wLength;

    usb_dev_setup_ctrlrequest_dump(dev, ctrl);

    wLength = le16_to_cpu(ctrl->wLength);

    /* usually this stores reply data in the pre-allocated ep0 buffer,
     * but config change events will reconfigure hardware.
     */
    if ((ctrl->bRequestType & USB_TYPE_MASK) == USB_TYPE_CLASS) {
        rc = usb_dev_setup_class_req(dev, ctrl);
    } else {
        rc = usb_dev_setup_standard_req(dev, ctrl);
    }

    if (rc < 0) {
        usb_ds_increase(dev, setup_req_error);
        usb_demerg(dev, "setup rc error. <0x%x, 0x%x, 0x%x, 0x%x, 0x%x>",
                   ctrl->bRequestType, ctrl->bRequest,
                   le16_to_cpu(ctrl->wValue),
                   le16_to_cpu(ctrl->wIndex),
                   le16_to_cpu(ctrl->wLength));
        return rc;
    }

    /* respond with data transfer before status phase */
    rc = min_t(int, rc, wLength);
    dev->req->length = (unsigned int)rc;
    dev->req->zero = ((unsigned int)rc < wLength && (((unsigned int)rc) % gadget->ep0->maxpacket) == 0);

    usb_dev_setup_reqres_dump(dev, dev->req);

    rc = usb_ep_queue(gadget->ep0, dev->req, GFP_ATOMIC);
    if (rc < 0) {
        usb_ds_increase(dev, setup_req_queue_error);
        usb_demerg(dev, "setup req queue error");
        dev->req->status = 0;
        usb_dev_setup_complete(gadget->ep0, dev->req);
    }

    /* device either stalls (value < 0) or reports success */
    return rc;
}

static int usb_dev_setup(struct usb_gadget * const gadget, const struct usb_ctrlrequest *ctrl)
{
    USB_COMPOSITE_DEV_S *dev = get_gadget_data(gadget);
    unsigned long flags;
    int ret = -EFAULT;

    usb_ts_increase(total_setup);
    if (!dev || !ctrl) {
        usb_ts_increase(setup_no_ctx);
        return -EFAULT;
    }

    usb_dinfo(dev, "gadget setup");

    spin_lock_irqsave(&dev->lock, flags);
    if (dev->gadget && dev->req) {
        ret = usb_dev_setup__(gadget, ctrl, dev);
    } else {
        usb_ds_increase(dev, setup_ctx_error);
    }
    spin_unlock_irqrestore(&dev->lock, flags);

    return ret;
}

static void usb_dev_disconnect(struct usb_gadget * const gadget)
{
    USB_COMPOSITE_DEV_S *dev = get_gadget_data(gadget);
    unsigned long flags;

    if (!dev) {
        return;
    }

    usb_dinfo(dev, "gadget disconnect \n");

    spin_lock_irqsave(&dev->lock, flags);
    usb_dev_reset_configuration(dev);
    usb_dev_disable(dev);
    spin_unlock_irqrestore(&dev->lock, flags);
}

static void usb_dev_autoresume(struct timer_list *t)
{
    USB_COMPOSITE_DEV_S *dev = from_timer(dev, t, resume);
    int status;

    usb_dinfo(dev, "autoresume");

    /* normally the host would be woken up for something
     * more significant than just a timer firing...
    */
    if (dev->gadget && (dev->gadget->speed != USB_SPEED_UNKNOWN)) {
        status = usb_gadget_wakeup(dev->gadget);
        usb_dinfo(dev, "wakeup --> %d\n", status);
    }
}

static void usb_dev_free_request(USB_COMPOSITE_DEV_S * const dev)
{
    USB_FUNCTION_S *f = NULL;
    unsigned int i;
    unsigned long flags;

    for (i = 0; i < dev->fcnt; i++) {
        f = &dev->intf[i];
        spin_lock_irqsave(&f->lock, flags);
        usb_dev_free_ep_request(f);
        spin_unlock_irqrestore(&f->lock, flags);
    }
}

static void usb_dev_autoconfig_ep(USB_FUNCTION_S *f, struct usb_gadget * const gadget)
{
    struct usb_endpoint_descriptor *ep_desc = NULL;

    ep_desc = f->descriptors[USB_DESC_EPIN];
    if (ep_desc) {
        f->epi = usb_ep_autoconfig(gadget, ep_desc);
        if (f->epi) {
            f->epi->driver_data = f->parent;
            f->ireq = usb_ep_alloc_request(f->epi, GFP_ATOMIC);
        }
    }

    ep_desc = f->descriptors[USB_DESC_EPOUT];
    if (ep_desc) {
        f->epo = usb_ep_autoconfig(gadget, ep_desc);
        if (f->epo) {
            f->epo->driver_data = f->parent;
            f->oreq = usb_ep_alloc_request(f->epo, GFP_ATOMIC);
        }
    }
}

static void usb_dev_autoconfig(USB_COMPOSITE_DEV_S * const dev, struct usb_gadget *gadget)
{
    USB_FUNCTION_S *f = NULL;
    unsigned int i;
    unsigned long flags;

    for (i = 0; i < dev->fcnt; i++) {
        f = &dev->intf[i];
        spin_lock_irqsave(&f->lock, flags);
        usb_dev_free_ep_request(f);
        usb_dev_autoconfig_ep(f, gadget);
        spin_unlock_irqrestore(&f->lock, flags);
    }
}

static void usb_dev_unbind__(USB_COMPOSITE_DEV_S *dev)
{
    usb_dev_free_request(dev);
}

static void usb_dev_unbind(struct usb_gadget * const gadget)
{
    USB_COMPOSITE_DEV_S *dev = get_gadget_data(gadget);
    unsigned long flags;

    if (!dev) {
        return;
    }

    usb_dinfo(dev, "gadget unbind \n");

    spin_lock_irqsave(&dev->lock, flags);
    if (dev->gadget) {
        del_timer_sync(&dev->resume);
        set_gadget_data(gadget, NULL);
        dev->gadget = NULL;
        usb_dev_unbind__(dev);
        /*
         * Dequeue before freeing ep0 usb request in case of UAF
         * in hiusbc_disable_ctrl_eps phase.
         *
         * These operations are protected by dev->lock, and this lock can ensure
         * ep0 usb request would not enqueue before free EP0 req.
         */
        usb_ep_dequeue(gadget->ep0, dev->req);
        usb_dev_free_ep0_req(dev, gadget->ep0);
    }
    spin_unlock_irqrestore(&dev->lock, flags);
}

static int usb_dev_bind_process(USB_COMPOSITE_DEV_S *dev, struct usb_gadget *gadget)
{
    usb_dev_disable(dev);

    usb_ep_autoconfig_reset(gadget);
    usb_dev_autoconfig(dev, gadget);

    dev->req = usb_ep_alloc_request(gadget->ep0, GFP_ATOMIC);
    if (!dev->req) {
        usb_derr(dev, "EP alloc usb request failed.\n");
        goto ERROR_EXIT;
    }
    dev->req->buf = kzalloc(USB_EP0_BUFSIZE, GFP_ATOMIC);
    if (!dev->req->buf) {
        usb_demerg(dev, "kmalloc err!");
        goto ERROR_EXIT;
    }

    dev->req->length = USB_EP0_BUFSIZE;
    dev->req->complete = usb_dev_setup_complete;
    (void)usb_gadget_set_selfpowered(gadget);
    gadget->ep0->driver_data = dev;
    timer_setup(&dev->resume, usb_dev_autoresume, 0);

    dev->gadget = gadget;
    set_gadget_data(gadget, dev);
    return 0;
ERROR_EXIT:
    usb_dev_free_ep0_req(dev, gadget->ep0);
    return -ENOMEM;
}

static int usb_dev_bind__(struct usb_gadget *gadget, USB_COMPOSITE_DEV_S *dev)
{
    int ret;

    dev->driver.max_speed = gadget->max_speed;
    usb_dinfo(dev, "Bind speed %s \n", usb_dev_speed_string(dev));

    ret = usb_dev_copy_descs(dev);
    if (ret) {
        usb_derr(dev, "copy descriptor failed, ret = %d.\n", ret);
        return ret;
    }

    return usb_dev_bind_process(dev, gadget);
}

static int usb_dev_bind(struct usb_gadget *gadget, struct usb_gadget_driver * const driver)
{
    struct device *parent = gadget->dev.parent;
    USB_COMPOSITE_DEV_S *dev = NULL;
    unsigned long flags;
    unsigned int id;
    int ret;

    if (!parent) {
        usb_composite_err("gadget parent error.");
        return -EFAULT;
    }

    ret = usb_name2id(kobject_name(&parent->kobj), &id);
    if (ret < 0) {
        usb_composite_err("name2id error.");
        return ret;
    }

    dev = &g_usb_dev[id];
    usb_dinfo(dev, "gadget bind \n");

    spin_lock_irqsave(&dev->lock, flags);
    if (!dev->gadget) {
        ret = usb_dev_bind__(gadget, dev);
    } else {
        usb_demerg(dev, "duplicate bind.");
    }
    spin_unlock_irqrestore(&dev->lock, flags);
    return ret;
}

static void usb_dev_suspend(struct usb_gadget * const gadget)
{
    USB_COMPOSITE_DEV_S *dev = get_gadget_data(gadget);

    usb_dinfo(dev, "gadget suspend \n");

    if (gadget->speed != USB_SPEED_UNKNOWN) {
        usb_gadget_set_state(gadget, USB_STATE_SUSPENDED);
    }
}

static void usb_dev_resume(struct usb_gadget * const gadget)
{
    USB_COMPOSITE_DEV_S *dev = get_gadget_data(gadget);
    unsigned long flags;

    if (!dev) {
        return;
    }

    usb_dinfo(dev, "gadget resume \n");

    spin_lock_irqsave(&dev->lock, flags);
    if (dev->gadget) {
        del_timer_sync(&dev->resume);
    }
    spin_unlock_irqrestore(&dev->lock, flags);
}

static void usb_dev_reset(struct usb_gadget * const gadget)
{
    USB_COMPOSITE_DEV_S *dev = get_gadget_data(gadget);
    unsigned long flags;

    if (!dev) {
        return;
    }

    usb_dinfo(dev, "gadget reset \n");

    spin_lock_irqsave(&dev->lock, flags);
    usb_dev_reset_configuration(dev);
    usb_dev_disable(dev);
    spin_unlock_irqrestore(&dev->lock, flags);
}

int usb_dev_hold(USB_COMPOSITE_DEV_S * const dev)
{
    unsigned long flags;
    int ret = -EBUSY;

    spin_lock_irqsave(&dev->lock, flags);
    if (!dev->detaching) {
        dev->refcnt++;
        ret = 0;
    }
    spin_unlock_irqrestore(&dev->lock, flags);

    return ret;
}

void usb_dev_put(USB_COMPOSITE_DEV_S * const dev)
{
    unsigned long flags;

    spin_lock_irqsave(&dev->lock, flags);
    if (dev->refcnt > 0) {
        dev->refcnt--;
    }
    spin_unlock_irqrestore(&dev->lock, flags);
}

static void usb_dev_detach_hold(USB_COMPOSITE_DEV_S *dev)
{
    unsigned long before = jiffies;
    unsigned long tout = 20 * HZ; /* 超时时间20s */
    unsigned long flags;

    spin_lock_irqsave(&dev->lock, flags);
    dev->detaching = 1;
    spin_unlock_irqrestore(&dev->lock, flags);

    while (dev->refcnt) {
        msleep(1);
        if (time_after(jiffies, before + tout)) {
            usb_ds_increase(dev, detach_hold_timeout);
            usb_demerg(dev, "detach timeout");
            break;
        }
    }
}

static void usb_dev_detach_put(USB_COMPOSITE_DEV_S *dev)
{
    unsigned long flags;

    spin_lock_irqsave(&dev->lock, flags);
    dev->detaching = 0;
    spin_unlock_irqrestore(&dev->lock, flags);
}

int usb_dev_attach_driver(USB_COMPOSITE_DEV_S *dev)
{
    int ret;

    usb_dinfo(dev, "attach driver \n");
    usb_ts_increase(total_attach);

    ret = usb_id2name(dev->dev_id, dev->name, sizeof(dev->name));
    if (ret) {
        usb_ds_increase(dev, connect_id2name_error);
        usb_demerg(dev, "id2name error.");
        return ret;
    }

    dev->driver.udc_name = dev->name;
    ret = usb_gadget_register_driver(&dev->driver);
    if (ret) {
        dev->driver.udc_name = NULL;
        usb_ds_increase(dev, attach_driver_error);
        usb_demerg(dev, "attach driver failed");
        return ret;
    }

    if (dev->gadget == NULL) {
        usb_ds_increase(dev, connect_gagete_error);
        usb_demerg(dev, "gadget error.");
        ret = -EFAULT;
        goto out;
    }
    ret = usb_gadget_connect(dev->gadget);
    if (ret) {
        usb_dinfo(dev, "gadget connect failed.\n");
        usb_ds_increase(dev, connect_error);
        goto out;
    }

    dev->con_sta = USB_DEVICE_CONNECT;
    return 0;

out:
    /*
     * Must unregister gadget driver if attach failed. Or something like the
     * gadget driver pending to gadget_driver_pending_list, may trigger
     * exception when callback is called later or connect again.
     * There is no functional change with this, because callback will
     * re-connect this device.
     */
    usb_gadget_unregister_driver(&dev->driver);

    return ret;
}

void usb_dev_detach_driver(USB_COMPOSITE_DEV_S *dev)
{
    if (dev->con_sta != USB_DEVICE_CONNECT) {
        return;
    }

    usb_dinfo(dev, "detach driver\n");
    usb_ts_increase(total_detach);

    usb_dev_detach_hold(dev);
    (void)usb_gadget_unregister_driver(&dev->driver);
    usb_dev_function_clear(dev);
    usb_dev_detach_put(dev);
    dev->con_sta = USB_DEVICE_DISCONNECT;
}

static void usb_dev_init_gadget_driver(USB_COMPOSITE_DEV_S * const dev)
{
    struct usb_gadget_driver *driver = &dev->driver;

    driver->driver.name = "usb device";
    driver->function = "usb device gadget";
    driver->bind = usb_dev_bind;
    driver->unbind = usb_dev_unbind;
    driver->setup = usb_dev_setup;
    driver->suspend = usb_dev_suspend;
    driver->resume = usb_dev_resume;
    driver->reset = usb_dev_reset;
    driver->disconnect = usb_dev_disconnect;
    /* init speed to superspeed. waitting for bind_process to set gadget max_speed */
    driver->max_speed = USB_SPEED_SUPER;
}

void usb_dev_cleanup(USB_COMPOSITE_DEV_S * const dev)
{
    unsigned int i;

    for (i = 0; i < USB_ARRAY_SIZE(dev->intf); i++) {
        usb_dev_function_free_buffers(&dev->intf[i]);
    }
}

int usb_dev_init(USB_COMPOSITE_DEV_S *dev)
{
    unsigned int i;
    int ret;

    dev->fcnt = 0;
    spin_lock_init(&dev->lock);
    usb_dev_init_gadget_driver(dev);
    init_mutex(&dev->sem);
    dev->detaching = 0;
    dev->refcnt = 0;

    for (i = 0; i < USB_ARRAY_SIZE(dev->intf); i++) {
        ret = usb_dev_function_init(dev, &dev->intf[i]);
        if (ret < 0) {
            usb_derr(dev, "the function-%u initialize failed, ret = %d.\n", i, ret);
            usb_dev_cleanup(dev);
            return ret;
        }
    }

    return 0;
}

int usb_dev_check_for_flist(USB_COMPOSITE_DEV_S * const dev, unsigned int *flist, unsigned int fcnt)
{
    unsigned int mask;
    unsigned int i;

    if (!dev || !flist || !fcnt ||
        fcnt > USB_ARRAY_SIZE(((USB_COMPOSITE_DEV_S *)0)->intf)) {
        return -EFAULT;
    }

    for (i = 0; i < fcnt; i++) {
        mask = (flist[i] & USB_FUNC_ID_MASK);
        if (!mask || (__ffs(mask) != __fls(mask))) {
            return -EINVAL;
        }
        usb_fs_increase(&dev->intf[i], f_connect_cmd);
    }

    return 0;
}

static int usb_dev_read_process(USB_COMPOSITE_DEV_S * const dev, USB_FUNCTION_S *f, USB_COMP_BUFFER_S *ri)
{
    struct usb_gadget *gadget = NULL;
    unsigned long flags;
    int ret = 0;

    spin_lock_irqsave(&dev->lock, flags);
    gadget = dev->gadget;
    if (!gadget || gadget->state < USB_STATE_CONFIGURED) {
        usb_fs_increase(f, read_gagete_error);
        ri->result = HWUSB_ERESTARTSYS;
        ret = -ENOTCONN;
    }
    spin_unlock_irqrestore(&dev->lock, flags);

    return ret ? ret : usb_dev_read_handle(f, ri);
}

int usb_dev_read(USB_COMPOSITE_DEV_S * const dev, USB_COMP_BUFFER_S *ri)
{
    USB_FUNCTION_S *f = NULL;
    int ret;

    if (ri->func_id >= dev->fcnt) {
        ri->result = HWUSB_EINVAL;
        usb_ds_increase(dev, read_invalid_funcid);
        return -EINVAL;
    }

    f = &dev->intf[ri->func_id];

    if (usb_dev_function_mouse(f)) {
        usb_ds_increase(dev, read_mouse_error);
        usb_ferr(f, "mouse read error.");
        ri->result = HWUSB_EINVAL;
        return -EINVAL;
    } else if (usb_dev_function_keyboard(f)) {
        usb_ds_increase(dev, read_keyboard);
        ri->result = f->state_report;
        return 0;
    }

    down(&f->sem_read);
    f->rseq++;
    usb_fs_increase(f, f_read);
    ret = usb_dev_read_process(dev, f, ri);
    if (ret) {
        usb_fs_increase(f, read_error);
    }
    up(&f->sem_read);
    return ret;
}

static int usb_dev_write_process(USB_COMPOSITE_DEV_S * const dev, USB_FUNCTION_S *f, USB_COMP_BUFFER_S *wi)
{
    struct usb_gadget *gadget = NULL;
    unsigned long flags;
    int ret = 0;

    spin_lock_irqsave(&dev->lock, flags);
    gadget = dev->gadget;
    if (!gadget || gadget->state < USB_STATE_CONFIGURED) {
        usb_fs_increase(f, write_gagete_error);
        wi->result = HWUSB_ERESTARTSYS;
        ret = -ENOTCONN;
    }
    spin_unlock_irqrestore(&dev->lock, flags);

    return ret ? ret : usb_dev_write_handle(f, wi);
}

int usb_dev_write(USB_COMPOSITE_DEV_S * const dev, USB_COMP_BUFFER_S *wi)
{
    USB_FUNCTION_S *f = NULL;
    int ret;

    if (wi->func_id >= dev->fcnt) {
        usb_ds_increase(dev, write_invalid_funcid);
        wi->result = HWUSB_EINVAL;
        return -EINVAL;
    }

    f = &dev->intf[wi->func_id];
    down(&f->sem_write);
    f->wseq++;
    usb_fs_increase(f, f_write);
    ret = usb_dev_write_process(dev, f, wi);
    if (ret) {
        usb_fs_increase(f, write_error);
    }
    up(&f->sem_write);
    return ret;
}

