// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "virtual_usb.h"
#include "virtual_usb_fun.h"
#include "virtual_usb_comdev.h"
#include "virtual_usb_desc.h"

/* String Descriptors */
const unsigned char g_usb_dev_string_manufacturer[] = {
    0x04, /* Length */
    0x03, /* Type (3=string) */
    0x09, /* Language: English */
    0x04, /* Sub-language: Default */
};

const unsigned char g_usb_dev_string_serialnumber[USB_DEV_NUM_MAX][USB_STRING_DESC_MAXSIZE] = {
    { 0x10, 0x03, '0', 0, '1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0 },
    { 0x10, 0x03, '1', 0, '1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0 },
    { 0x10, 0x03, '2', 0, '1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0 },
    { 0x10, 0x03, '3', 0, '1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0 },
    { 0x10, 0x03, '4', 0, '1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0 },
    { 0x10, 0x03, '5', 0, '1', 0, '2', 0, '3', 0, '4', 0, '5', 0, '6', 0 },
};

/* device descriptor of cd */
const unsigned char g_usb_dev_device_desc[] = {
    /* device description table */
    0x12,                        /* Descriptor length */
    0x01,                        /* Descriptor type */
    0x00, 0x02,                  /* Specification Version (BCD) */
    0x00,                        /* Device class */
    0x00,                        /* Device sub-class */
    0x00,                        /* Device sub-sub-class */
    0x40,                        /* Maximum packet size */
    0xD1, 0x12,                  /* Vendor ID */
    0x00, 0x00,                  /* Product ID (Sample Device) */
    0x00, 0x01,                  /* Product version ID */
    USB_STRING_DESC_MANUFACTURE, /* Manufacturer string index */
    USB_STRING_DESC_PRODUCT,     /* Product string index */
    USB_STRING_DESC_SERINUMBER,  /* Serial number string index */
    0x01                         /* Number of configurations */
};

/* configuration descriptor */
const unsigned char g_usb_dev_device_config[] = {
    0x09,       /* Descriptor length */
    0x02,       /* Descriptor type */
    0x00, 0x00, /* Total Length (LSB) */
    0x01,       /* Number of interfaces */
    0x01,       /* Configuration number */
    0x00,       /* Configuration string */
    0xe0,       /* Attributes (bit7 - must be 1, bit6 - selfpwr, bit5 - can wakeup) */
    0x00        /* Power requirement (div 2 ma) */
};

/* one interface in each configuration */
const unsigned char g_usb_dev_keyboard_int_descr[] = {
    0x09, /* length of descriptor (9 bytes) */
    0x04, /* descriptor type (INTERFACE) */
    0x00, /* interface number (0) */
    0x00, /* alternate setting (0) */
    0x01, /* number of endpoints (1) */
    0x03, /* interface class (3..defined by USB spec) */
    0x01, /* interface sub-class (1..defined by USB spec) */
    0x01, /* interface protocol (1 keyboard..defined by USB spec) */
    0x00  /* interface string index (not supported) */
};

const unsigned char g_usb_dev_mouse_int_descr[] = {
    0x09, /* length of descriptor (9 bytes) */
    0x04, /* descriptor type (INTERFACE) */
    0x01, /* interface number (0) */
    0x00, /* alternate setting (0) */
    0x01, /* number of endpoints (1) */
    0x03, /* interface class (3..defined by USB spec) */
    0x01, /* interface sub-class (1..defined by USB spec) */
    0x02, /* interface protocol (2 mouse..defined by USB spec) */
    0x00  /* interface string index (not supported) */
};

const unsigned char g_usb_dev_cd_int_descr[] = {
    /* Interface Descriptor */
    0x09, /* Descriptor length */
    0x04, /* Descriptor type */
    0x00, /* Zero-based index of this interface */
    0x00, /* Alternate setting */
    0x02, /* Number of end points */
    0x08, /* Interface class */
    0x02, /* Interface sub class */
    0x50, /* Interface sub sub class */
    0x00  /* Interface descriptor string index */
};

const unsigned char g_usb_dev_fp_int_descr[] = {
    /* Interface Descriptor */
    0x09, /* Descriptor length */
    0x04, /* Descriptor type */
    0x01, /* Zero-based index of this interface */
    0x00, /* Alternate setting */
    0x02, /* Number of end points */
    0x08, /* Interface class */
    0x05, /* Interface sub class */
    0x50, /* Interface sub sub class */
    0x00  /* Interface descriptor string index */
};

const unsigned char g_usb_dev_sto_int_descr[] = {
    /* Interface Descriptor */
    0x09, /* Descriptor length */
    0x04, /* Descriptor type */
    0x02, /* Zero-based index of this interface */
    0x00, /* Alternate setting */
    0x02, /* Number of end points */
    0x08, /* Interface class */
    0x06, /* Interface sub class */
    0x50, /* Interface sub sub class */
    0x00  /* Interface descriptor string index */
};

const unsigned char g_usb_dev_lcd_int_descr[] = {
    /* Interface Descriptor */
    0x09, /* Descriptor length */
    0x04, /* Descriptor type */
    0x00, /* Zero-based index of this interface */
    0x00, /* Alternate setting */
    0x02, /* Number of end points */
    0x02, /* Interface class */
    0x00, /* Interface sub class */
    0x00, /* Interface sub sub class */
    0x00  /* Interface descriptor string index */
};

/*
Report Descriptor for Keyboard
 */
const unsigned char g_usb_dev_hid_report_desc_table_keyboard[] = {
    0x05, 0x01,  // usage page (generic desktop)
    0x09, 0x06,  // usage (keyboard)
    0xA1, 0x01,  // collection (application)
    0x05, 0x07,  // usage page (key codes)
    0x19, 0xE0,  // usage minimum (224)
    0x29, 0xE7,  // usage maximum (231)
    0x15, 0x00,  // logical minimum (0)
    0x25, 0x01,  // logical maximum (1)
    0x75, 0x01,  // report size (1)
    0x95, 0x08,  // report count (8 bytes)
    0x81, 0x02,  // input (data, variable, absolute), modifier byte
    0x95, 0x01,  // report count (1 bytes)
    0x75, 0x08,  // report size (8)
    0x81, 0x01,  // input (constant), reserved byte
    0x95, 0x05,  // report count (5 bytes)
    0x75, 0x01,  // report size (1)
    0x05, 0x08,  // usage page (page# for leds)
    0x19, 0x01,  // usage minimum (1)
    0x29, 0x05,  // usage maximum (5)
    0x91, 0x02,  // output (data, variable, absolute), led report
    0x95, 0x01,  // report count (1)
    0x75, 0x03,  // report size (3)
    0x91, 0x01,  // output (constant), led report padding
    0x95, 0x06,  // report count (6)
    0x75, 0x08,  // report size (8)
    0x15, 0x00,  // logical minimum (0)
    0x25, 0xdd,  // logical maximum (221)
    0x05, 0x07,  // usage page (key codes)
    0x19, 0x00,  // usage minimum (1)
    0x29, 0xdd,  // usage maximum (221)
    0x81, 0x00,  // input (data, array), key array 6bytes
    0xC0         // end collection
};

const unsigned char g_usb_dev_abs_hid_report_desc_table_keyboard[] = {
    0x05, 0x01,        // usage page (generic desktop)
    0x09, 0x06,        // usage (keyboard)
    0xA1, 0x01,        // collection (application)
    0x05, 0x07,        // usage page (key codes)
    0x19, 0xE0,        // usage minimum (224)
    0x29, 0xE7,        // usage maximum (231)
    0x15, 0x00,        // logical minimum (0)
    0x25, 0x01,        // logical maximum (1)
    0x75, 0x01,        // report size (1)
    0x95, 0x08,        // report count (8 bytes)
    0x81, 0x02,        // input (data, variable, absolute), modifier byte
    0x95, 0x01,        // report count (1 bytes)
    0x75, 0x08,        // report size (8)
    0x81, 0x01,        // input (constant), reserved byte
    0x95, 0x05,        // report count (5 bytes)
    0x75, 0x01,        // report size (1)
    0x05, 0x08,        // usage page (page# for leds)
    0x19, 0x01,        // usage minimum (1)
    0x29, 0x05,        // usage maximum (5)
    0x91, 0x02,        // output (data, variable, absolute), led report
    0x95, 0x01,        // report count (1)
    0x75, 0x03,        // report size (3)
    0x91, 0x01,        // output (constant), led report padding
    0x95, 0x06,        // report count (6)
    0x75, 0x08,        // report size (8)
    0x15, 0x00,        // logical minimum
    0x26, 0xdd, 0x00,  // logical maximum
    0x05, 0x07,        // usage page (key codes)
    0x19, 0x00,        // usage minmum
    0x2a, 0xdd, 0x00,  // usage maximum
    0x81, 0x00,        // input (data, array), key array 6bytes
    0xC0               // end collection
};

const unsigned char g_usb_dev_hid_report_desc_table_mouse[] = {
    0x05, 0x01,  // usage page (generic desktop)
    0x09, 0x02,  // usage (mouse)
    0xA1, 0x01,  // collection (application)
    0x05, 0x09,  // usage page (buttons)
    0x19, 0x01,  // usage minimum (1)
    0x29, 0x03,  // usage maximum (3)
    0x15, 0x00,  // logical minimum (0)
    0x25, 0x01,  // logical maximum (1)
    0x95, 0x03,  // report count (3 bytes)
    0x75, 0x01,  // report size (1)
    0x81, 0x02,  // input (3 button bits)
    0x95, 0x01,  // report count (1)
    0x75, 0x05,  // report size (5)
    0x81, 0x03,  // input (constant 5 bit padding)
    0x05, 0x01,  // usage page (generic desktop)
    0x09, 0x01,  // pointer
    0xA1, 0x00,  // linked
    0x09, 0x30,  // X
    0x09, 0x31,  // Y
    0x15, 0x81,  // logical minimum (-127)
    0x25, 0x7F,  // logical maximum (127)
    0x75, 0x08,  // report size (8)
    0x95, 0x02,  // report count (2)
    0x81, 0x06,  // input (2 position bytes X & Y)
    0xC0,        // end collection
    0x09, 0x38,  // wheel
    0x95, 0x01,  // wheel size = 1 byte
    0x81, 0x06,  // variable data bit field with relative position
    0x09, 0x3c,  // motion wakeup
    0x15, 0x00,  // 0 no movement
    0x25, 0x01,  // 1 movement
    0x75, 0x01,  // 1st bit represents movement
    0x95, 0x01,  // 1 report
    0xb1, 0x22,  // variable Data Bit Field with  absolute positioning and no preferred state
    0x95, 0x07,  // 7 reports for reversing, upper 7 bits of byte 3
    0xb1, 0x01,  // Constant Array Bit Field with absolute positioning
    0xC0         // end collection, end collection
};

const unsigned char g_usb_dev_abs_hid_report_desc_table_mouse[] = {
    0x05, 0x01,       // usage page(generic desktop)
    0x09, 0x02,       // usage (mouse)
    0xa1, 0x01,       // collection (application)
    0x09, 0x01,       // pointer
    0xa1, 0x00,       // linked
    0x05, 0x09,       // usage page (buttons)
    0x19, 0x01,       // usage minimum
    0x29, 0x03,       // usage maximum
    0x15, 0x00,       // logic minimum
    0x25, 0x01,       // logic maximum
    0x95, 0x03,       // report count (3 bytes)
    0x75, 0x01,       // report size
    0x81, 0x02,       // input (3 buttons bits)
    0x95, 0x01,       // report count
    0x75, 0x05,       // report size
    0x81, 0x01,       // input
    0x05, 0x01,       // usage page (generic desktop)
    0x09, 0x30,       // x
    0x09, 0x31,       // y
    0x15, 0x00,       // logic minmum
    0x26, 0xb8, 0xb,  // logic maximum
    0x35, 0x00,       // physical minum
    0x46, 0xb8, 0xb,  // physical maximum
    0x55, 0x0e,       // unit exponent
    0x65, 0x11,       // unit
    0x75, 0x10,       // report size
    0x95, 0x02,       // report count
    0x81, 0x02,       // input
    0xc0, 0xc0        // end collection,end collection
};

const unsigned char g_usb_dev_keyboard_hid_descr[] = {
    0x09,       /* descriptor size (9 bytes) */
    0x21,       /* descriptor type (HID) */
    0x10, 0x01, /* class specification (1.10) */
    0x00,       /* hardware target country */
    0x01,       /* number of hid class descriptors to follow (1) */
    0x22,       /* report descriptor type (2) */
    sizeof(g_usb_dev_hid_report_desc_table_keyboard),
    0x00
};

const unsigned char g_usb_dev_abs_keyboard_hid_descr[] = {
    0x09,       /* descriptor size (9 bytes) */
    0x21,       /* descriptor type (HID) */
    0x10, 0x01, /* class specification (1.10) */
    0x00,       /* hardware target country */
    0x01,       /* number of hid class descriptors to follow (1) */
    0x22,       /* report descriptor type (2) */
    sizeof(g_usb_dev_abs_hid_report_desc_table_keyboard),
    0x00
};

const unsigned char g_usb_dev_mouse_hid_descr[] = {
    0x09,       /* descriptor size (9 bytes) */
    0x21,       /* descriptor type (HID) */
    0x10, 0x01, /* class specification (1.10) */
    0x00,       /* hardware target country */
    0x01,       /* number of hid class descriptors to follow (1) */
    0x22,       /* report descriptor type (2) */
    sizeof(g_usb_dev_hid_report_desc_table_mouse),
    0x00
};

const unsigned char g_usb_dev_abs_mouse_hid_descr[] = {
    0x09,       /* descriptor size (9 bytes) */
    0x21,       /* descriptor type (HID) */
    0x10, 0x01, /* class specification (1.10) */
    0x00,       /* hardware target country */
    0x01,       /* number of hid class descriptors to follow (1) */
    0x22,       /* report descriptor type (2) */
    sizeof(g_usb_dev_abs_hid_report_desc_table_mouse),
    0x00
};

const unsigned char g_usb_dev_keyboard_ep_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x80,       /* endpoint address (IN) */
    0x03,       /* endpoint attributes (INT) */
    0x08, 0x00, /* max packet size (8) */
    0x05,       /* interval (5) */
};

const unsigned char g_usb_dev_mouse_ep_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x80,       /* endpoint address (IN) */
    0x03,       /* endpoint attributes (INT) */
    0x08, 0x00, /* max packet size (8) */
    0x05,       /* interval (5) */
};

const unsigned char g_usb_dev_cd_ep_in_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x80,       /* endpoint address (IN) */
    0x02,       /* endpoint attributes (BULK) */
    0x00, 0x02, /* max packet size (512) */
    0x00,       /* interval (0) */
};

const unsigned char g_usb_dev_cd_ep_out_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x00,       /* endpoint address (OUT) */
    0x02,       /* endpoint attributes (BULK) */
    0x00, 0x02, /* max packet size (512) */
    0x00,       /* interval (0) */
};

const unsigned char g_usb_dev_fp_ep_out_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x00,       /* endpoint address (OUT) */
    0x02,       /* endpoint attributes (BULK) */
    0x00, 0x02, /* max packet size (512) */
    0x00,       /* interval (0) */
};

const unsigned char g_usb_dev_fp_ep_in_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x80,       /* endpoint address (IN) */
    0x02,       /* endpoint attributes (BULK) */
    0x00, 0x02, /* max packet size (512) */
    0x00,       /* interval (0) */
};

const unsigned char g_usb_dev_sto_ep_in_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x80,       /* endpoint address (IN) */
    0x02,       /* endpoint attributes (BULK) */
    0x00, 0x02, /* max packet size (512) */
    0x00,       /* interval (0) */
};

const unsigned char g_usb_dev_sto_ep_out_descr[] = {
    0x07,       /* descriptor size (7 bytes) */
    0x05,       /* descriptor type (EP) */
    0x00,       /* endpoint address (OUT) */
    0x02,       /* endpoint attributes (BULK) */
    0x00, 0x02, /* max packet size (512) */
    0x00,       /* interval (0) */
};

const struct usb_ss_ep_comp_descriptor g_usb_dev_ss_ep_comp_desc = {
    .bLength = USB_DT_SS_EP_COMP_SIZE,
    .bDescriptorType = USB_DT_SS_ENDPOINT_COMP,
    .bMaxBurst = 0,
    .bmAttributes = 0,
    .wBytesPerInterval = 0,
};

struct usb_qualifier_descriptor g_usb_dev_qualifier = {
    .bLength = sizeof(g_usb_dev_qualifier),
    .bDescriptorType = USB_DT_DEVICE_QUALIFIER,
    .bcdUSB = __constant_cpu_to_le16(0x0200),
    .bDeviceClass = 0x00,
    .bDeviceSubClass = 0x00,
    .bDeviceProtocol = 0x50,
    .bMaxPacketSize0 = 0x40,
    .bNumConfigurations = 1,
};

int usb_dev_function_copy_ss_descriptors__(USB_FUNCTION_S * const f)
{
    USB_COMPOSITE_DEV_S *dev = f->parent;
    int ret = 0;

    if (dev->driver.max_speed < USB_SPEED_SUPER) {
        return 0;
    }

    switch (f->function & USB_FUNC_ID_MASK) {
        case USB_FUNC_KEYBOARD:
        case USB_FUNC_MOUSE:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_SS_EPIN], &g_usb_dev_ss_ep_comp_desc);
            break;
        case USB_FUNC_CDROM:
        case USB_FUNC_FLOPPY:
        case USB_FUNC_STORAGE:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_SS_EPIN], &g_usb_dev_ss_ep_comp_desc);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_SS_EPOUT], &g_usb_dev_ss_ep_comp_desc);
            break;
        default:
            return -EFAULT;
    }

    return ((ret != 0) ? -EFAULT : 0);
}

inline const char *usb_dev_function_keboard_hid(USB_FUNCTION_S *f)
{
    return usb_dev_function_abs(f) ? g_usb_dev_abs_keyboard_hid_descr : g_usb_dev_keyboard_hid_descr;
}

inline const char *usb_dev_function_mouse_hid(USB_FUNCTION_S *f)
{
    return usb_dev_function_abs(f) ? g_usb_dev_abs_mouse_hid_descr : g_usb_dev_mouse_hid_descr;
}

int usb_dev_function_copy_descriptors__(USB_FUNCTION_S *f)
{
    int ret = 0;

    switch (f->function & USB_FUNC_ID_MASK) {
        case USB_FUNC_KEYBOARD:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_INTERFACE], g_usb_dev_keyboard_int_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPIN], g_usb_dev_keyboard_ep_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_HID], usb_dev_function_keboard_hid(f));
            break;
        case USB_FUNC_MOUSE:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_INTERFACE], g_usb_dev_mouse_int_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPIN], g_usb_dev_mouse_ep_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_HID], usb_dev_function_mouse_hid(f));
            break;
        case USB_FUNC_CDROM:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_INTERFACE], g_usb_dev_cd_int_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPIN], g_usb_dev_cd_ep_in_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPOUT], g_usb_dev_cd_ep_out_descr);
            break;
        case USB_FUNC_FLOPPY:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_INTERFACE], g_usb_dev_fp_int_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPIN], g_usb_dev_fp_ep_in_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPOUT], g_usb_dev_fp_ep_out_descr);
            break;
        case USB_FUNC_STORAGE:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_INTERFACE], g_usb_dev_sto_int_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPIN], g_usb_dev_sto_ep_in_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPOUT], g_usb_dev_sto_ep_out_descr);
            break;
        case USB_FUNC_LCD:
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_INTERFACE], g_usb_dev_lcd_int_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPIN], g_usb_dev_sto_ep_in_descr);
            ret += usb_dev_copy_descriptor(&f->descriptors[USB_DESC_EPOUT], g_usb_dev_sto_ep_out_descr);
            break;
        default:
            return -EFAULT;
    }

    return (ret ? -EFAULT : usb_dev_function_copy_ss_descriptors__(f));
}

int usb_dev_get_hid_report_descriptor(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    struct usb_request *req = dev->req;
    const void *desc = NULL;
    unsigned short desc_len;
    USB_FUNCTION_S *f = NULL;
    int value = -EOPNOTSUPP;
    int ret;

    f = usb_dev_ctrlrequest2function(dev, ctrl);
    if (!f) {
        usb_ds_increase(dev, setup_req_standard_function_error);
        usb_demerg(dev, "function error\n");
        return -EOPNOTSUPP;
    }

    if (usb_dev_function_keyboard(f)) {
        if (usb_dev_function_abs(f)) {
            desc = g_usb_dev_abs_hid_report_desc_table_keyboard;
            desc_len = sizeof(g_usb_dev_abs_hid_report_desc_table_keyboard);
        } else {
            desc = g_usb_dev_hid_report_desc_table_keyboard;
            desc_len = sizeof(g_usb_dev_hid_report_desc_table_keyboard);
        }
    } else if (usb_dev_function_mouse(f)) {
        if (usb_dev_function_abs(f)) {
            desc = g_usb_dev_abs_hid_report_desc_table_mouse;
            desc_len = sizeof(g_usb_dev_abs_hid_report_desc_table_mouse);
        } else {
            desc = g_usb_dev_hid_report_desc_table_mouse;
            desc_len = sizeof(g_usb_dev_hid_report_desc_table_mouse);
        }
    } else {
        usb_demerg(dev, "acquire report desc error.");
        return -EOPNOTSUPP;
    }

    value = (int)min_t(unsigned short, le16_to_cpu(ctrl->wLength), desc_len);
    ret = memcpy_s(req->buf, USB_EP0_BUFSIZE, desc, value);
    if (ret) {
        value = -EFAULT;
    }
    return value;
}

int usb_dev_get_dt_string(USB_COMPOSITE_DEV_S *dev, const struct usb_ctrlrequest *ctrl)
{
    struct usb_request *req = dev->req;
    const struct usb_descriptor_header *header = NULL;
    const void *desc = NULL;
    unsigned short desc_len;
    int value = -EOPNOTSUPP;
    int ret;

    /* wIndex == language code
    * thisdriver only handles one language, you can
    * add string tables for other languages, using
    * any UTF-8 characters */
    switch (le16_to_cpu(ctrl->wValue) & 0xff) {
        case USB_STRING_DESC_MANUFACTURE:
            desc = g_usb_dev_string_manufacturer;
            break;
        case USB_STRING_DESC_PRODUCT:
            desc = dev->dt_product;
            break;
        case USB_STRING_DESC_SERINUMBER:
            desc = g_usb_dev_string_serialnumber[dev->dev_id];
            break;
        default:
            usb_ds_increase(dev, setup_req_standard_dt_error);
            usb_demerg(dev, "acquire DT string error. wVaule 0x%x", le16_to_cpu(ctrl->wValue));
            return -EOPNOTSUPP;
    }

    header = desc;
    desc_len = header->bLength;
    value = (int)min_t(unsigned short, le16_to_cpu(ctrl->wLength), desc_len);
    ret = memcpy_s(req->buf, USB_EP0_BUFSIZE, desc, value);
    if (ret) {
        value = -EFAULT;
    }
    return value;
}

int usb_dev_copy_descs(USB_COMPOSITE_DEV_S *dev)
{
    struct usb_descriptor_header *header = NULL;
    struct usb_qualifier_descriptor *qualifier = NULL;
    unsigned short desc_len = 0;
    unsigned short speed = usb_dev_speed_value(dev);
    unsigned char i;
    int ret;

    for (i = 0; i < dev->fcnt; i++) {
        ret = usb_dev_function_copy_descs(&dev->intf[i], i);
        if (ret) {
            return ret;
        }
        desc_len += dev->intf[i].desc_size;
    }

    ret = usb_dev_gen_dt_product(dev);
    if (ret) {
        usb_demerg(dev, "generate DT product failed, ret = %d.\n", ret);
        return ret;
    }

    qualifier = &g_usb_dev_qualifier;
    ret = memcpy_s(&dev->qualifier, sizeof(dev->qualifier), qualifier, qualifier->bLength);
    if (ret) {
        return -EFAULT;
    }
    dev->qualifier.bcdUSB = cpu_to_le16(speed);

    header = (struct usb_descriptor_header *)g_usb_dev_device_desc;
    ret = memcpy_s(&dev->ddesc, sizeof(dev->ddesc), g_usb_dev_device_desc, header->bLength);
    if (ret) {
        return -EFAULT;
    }

    usb_dev_set_vender_id(dev);
    /* lcd driver request id product to be 1, other device drivers not used */
    dev->ddesc.idProduct = cpu_to_le16(1);
    dev->ddesc.bcdUSB = cpu_to_le16(speed);

    header = (struct usb_descriptor_header *)g_usb_dev_device_config;
    ret = memcpy_s(&dev->cdesc, sizeof(dev->cdesc), g_usb_dev_device_config, header->bLength);
    if (ret) {
        return -EFAULT;
    }
    dev->cdesc.wTotalLength = dev->cdesc.bLength + desc_len;
    dev->cdesc.bNumInterfaces = dev->fcnt;
    return 0;
}

