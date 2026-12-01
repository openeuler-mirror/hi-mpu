// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __VIRTUAL_USB_H__
#define __VIRTUAL_USB_H__

#include <asm/byteorder.h>
#include <asm/io.h>
#include <asm/unaligned.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/ioport.h>
#include <linux/sched.h>
#include <linux/init.h>
#include <linux/timer.h>
#include <linux/list.h>
#include <linux/interrupt.h>
#include <linux/device.h>
#include <linux/wait.h>
#include <linux/hid.h>
#include <linux/dma-mapping.h>
#include <linux/usb/ch9.h>
#include <linux/usb/gadget.h>
#include <linux/cdev.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/version.h>
#include "comm_knl_api.h"
#include "usb_drv.h"
#include "virtual_usb_dev.h"

#define USB_BULK_RESET_REQUEST       0xff
#define USB_BULK_GET_MAX_LUN_REQUEST 0xfe
#define USB_HID_DESCRIPTOR_TYPE      0x21 /* hid descriptor */
#define USB_REPORT_DESCRIPTOR_TYPE   0x22 /* report descriptor */
#define USB_PHYSICAL_DESCRIPTOR_TYPE 0x23 /* physical descriptor */
#define USB_STRING_DESC_MANUFACTURE  0
#define USB_STRING_DESC_PRODUCT      1
#define USB_STRING_DESC_SERINUMBER   2
#define USB_STRING_DESC_MAXSIZE      256
#define USB_EP0_BUFSIZE              256
#define USB_RW_BUFSIZE               (128 * 1024)
#define USB_RW_GAPSIZE               1024
#define USB_DELAYED_STATUS           (USB_EP0_BUFSIZE + 999) /* An impossibly large value */
#define USB_VERSION_1_1              0x0110
#define USB_VERSION_2_0              0x0200
#define USB_VERSION_3_0              0x0300
#define USB_VERSION_UNKNOWN          0x0000
#define USB_STATE_REPORT_FLAG        BIT(15)

#define USB_HS_BULK_MAX_PKTSIZE      512
#define USB_SS_BULK_MAX_PKTSIZE      1024

enum uhub_device_id {
    UHUB_DEVICE_ID0,
    UHUB_DEVICE_ID1,
    UHUB_DEVICE_ID2,
    UHUB_DEVICE_ID3,
    UHUB_DEVICE_ID4, // HP as device
    UHUB_DEVICE_ID5, // HP as device
};

/* USB subclass value = the protocol encapsulation */
#define USB_SC_RBC             0x01 /* Reduced Block Commands (flash) */
#define USB_SC_8020            0x02 /* SFF-8020i, MMC-2, ATAPI (CD-ROM) */
#define USB_SC_QIC             0x03 /* QIC-157 (tape) */
#define USB_SC_UFI             0x04 /* UFI (floppy) */
#define USB_SC_8070            0x05 /* SFF-8070i (removable) */
#define USB_SC_SCSI            0x06 /* Transparent SCSI */
#define USB_CLASS_REPORT       0x09
#define USB_CLASS_SET_IDLE     0x0A
#define USB_CLASS_SET_PROTOCOL 0x0B

enum {
    USB_DESC_INTERFACE,
    USB_DESC_HID,
    USB_DESC_EPIN,
    USB_DESC_SS_EPIN,
    USB_DESC_EPOUT,
    USB_DESC_SS_EPOUT,
    USB_DESC_MAX,
};

typedef struct {
    atomic64_t f_write;
    atomic64_t f_read;
    atomic64_t f_sub_write;
    atomic64_t f_sub_read;
    atomic64_t f_sub_write_complete;
    atomic64_t f_sub_read_complete;

    atomic64_t f_connect_cmd;

    atomic64_t write_block;
    atomic64_t write_block_copyfrom_error;
    atomic64_t write_block_queue_error;
    atomic64_t write_block_wait_error;
    atomic64_t write_block_sub;

    atomic64_t write_non_block;
    atomic64_t write_non_block_too_long;
    atomic64_t write_non_block_wait_error;
    atomic64_t write_non_block_wait_recovery;
    atomic64_t write_non_block_copyfrom_error;
    atomic64_t write_non_block_queue_error;
    atomic64_t write_non_block_sub;

    atomic64_t write_error;
    atomic64_t write_gagete_error;
    atomic64_t write_wait_timeout;
    atomic64_t write_non_block_again;
    atomic64_t write_function_disable;
    atomic64_t write_gadget_detaching;
    atomic64_t write_queue_ep_error;
    atomic64_t write_queue_error;

    atomic64_t read_non_block_again;

    atomic64_t read_block;
    atomic64_t read_block_queue_error;
    atomic64_t read_block_wait_error;
    atomic64_t read_block_status_error;
    atomic64_t read_block_copyto_error;
    atomic64_t read_block_sub;

    atomic64_t read_error;
    atomic64_t read_gagete_error;
    atomic64_t read_queue_ep_error;
    atomic64_t read_queue_error;
    atomic64_t read_wait_timeout;
    atomic64_t read_function_disable;
    atomic64_t read_gadget_detaching;
} USB_FUNCTION_STATIS_S;

typedef struct {
    atomic64_t dev_write;
    atomic64_t dev_read;

    atomic64_t detach_hold_timeout;
    atomic64_t connect_flist_error;
    atomic64_t connect_id2name_error;
    atomic64_t connect_gagete_error;
    atomic64_t connect_error;
    atomic64_t attach_driver_error;

    atomic64_t write_hold_timeout;
    atomic64_t write_invalid_funcid;

    atomic64_t read_hold_timeout;
    atomic64_t read_invalid_funcid;
    atomic64_t read_mouse_error;
    atomic64_t read_keyboard;

    atomic64_t setup_req_error;
    atomic64_t setup_req_class_type_error;
    atomic64_t setup_req_standard_type_error;
    atomic64_t setup_req_standard_descriptor_error;
    atomic64_t setup_req_standard_dt_error;
    atomic64_t setup_req_standard_dt_bos_error;
    atomic64_t setup_req_standard_function_error;
    atomic64_t setup_req_queue_error;
    atomic64_t setup_ctx_error;
} USB_DEV_STATIS_S;

typedef struct {
    volatile unsigned int function;
    volatile unsigned short desc_size;
    volatile unsigned short state_report;
    unsigned long last_complete;
    void *parent;
    size_t max_rwlen;
    volatile size_t ilen, olen;
    void *ibuf, *obuf;
    volatile int ireq_status, oreq_status;
    volatile int disable;
    struct usb_request *ireq, *oreq;
    struct usb_ep *epi, *epo;
    volatile int wr_pending, rd_pending;
    void *descriptors[USB_DESC_MAX];
    spinlock_t lock;
    struct semaphore sem_read, sem_write;
    wait_queue_head_t wait_read, wait_write;
    unsigned long long wseq, rseq;
    USB_FUNCTION_STATIS_S f_statis;
} USB_FUNCTION_S;

struct usb_wait_func {
    int (*cond)(USB_FUNCTION_S * const);
    void (*wait)(USB_FUNCTION_S * const);
};

typedef struct {
    spinlock_t lock;
    struct usb_gadget_driver driver;
    char name[USB_DEV_NAME_LEN];
    struct usb_gadget *gadget;
    struct usb_request *req;
    struct usb_config_descriptor cdesc;
    struct usb_device_descriptor ddesc;
    struct usb_qualifier_descriptor qualifier;
    char dt_product[USB_STRING_DESC_MAXSIZE];
    const unsigned char dev_id;
    volatile unsigned char config;
    volatile unsigned char fcnt;
    unsigned char reserved;
    struct semaphore sem;
    unsigned int refcnt;
    int detaching;
    unsigned int con_sta;
    struct timer_list resume;
    USB_FUNCTION_S intf[USB_FUNC_NUM_MAX];
    USB_DEV_STATIS_S dev_statis;
} USB_COMPOSITE_DEV_S;

typedef struct {
    int releasing;
    int counter;
    spinlock_t lock;

    atomic64_t total_read;
    atomic64_t total_write;
    atomic64_t total_connect;
    atomic64_t total_disconnect;
    atomic64_t total_attach;
    atomic64_t total_detach;
    atomic64_t total_setup;
    atomic64_t write_copyfrom_error;
    atomic64_t write_copyto_error;
    atomic64_t write_invalid_information;
    atomic64_t read_copyfrom_error;
    atomic64_t read_copyto_error;
    atomic64_t read_invalid_information;
    atomic64_t connect_copyfrom_error;
    atomic64_t connect_invalid_information;
    atomic64_t disconnect_copyfrom_error;
    atomic64_t disconnect_invalid_information;
    atomic64_t read_complete_no_ctx;
    atomic64_t write_complete_no_ctx;
    atomic64_t setup_no_ctx;
} USB_DEV_COUNTER_S;

#define USB_ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

extern bool g_read_align_enable;
extern USB_DEV_COUNTER_S g_usb_dev_counter;
extern USB_COMPOSITE_DEV_S g_usb_dev[USB_DEV_NUM_MAX];

#define usb_demerg(dev, format, args...) \
    do { \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(dev); \
        LOG(LOG_EMERG, "usb device-%u: " format, __dev->dev_id, ##args); \
    } while (0)

#define usb_composite_err(format, args...) \
    LOG(LOG_ERROR, "usb device: "format, ##args)

#define usb_derr(dev, format, args...)    \
    do { \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(dev); \
        printk(KERN_ERR "usb device-%u: " format, __dev->dev_id, ##args); \
    } while (0)
#define usb_dwarn(dev, format, args...)    \
    do { \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(dev); \
        printk(KERN_WARNING "usb device-%u: " format, __dev->dev_id, ##args); \
    } while (0)
#define usb_dinfo(dev, format, args...)   \
    do { \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(dev); \
        printk(KERN_INFO "usb device-%u: " format, __dev->dev_id, ##args); \
    } while (0)
#define usb_ddbg(dev, format, args...)   \
    do { \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(dev); \
        printk(KERN_DEBUG "usb device-%u: " format, __dev->dev_id, ##args); \
    } while (0)

#define usb_ferr(f, format, args...)      \
    do { \
        USB_FUNCTION_S *__f = (USB_FUNCTION_S *)(f);  \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(__f->parent); \
        printk(KERN_ERR "usb device-%u: %s " format, __dev->dev_id, \
               usb_dev_function_name(__f->function), ##args); \
    } while (0)
#define usb_fwarn(f, format, args...)     \
    do { \
        USB_FUNCTION_S *__f = (USB_FUNCTION_S *)(f);  \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(__f->parent); \
        printk(KERN_WARNING "usb device-%u: %s " format, __dev->dev_id, \
               usb_dev_function_name(__f->function), ##args); \
    } while (0)
#define usb_finfo(f, format, args...)     \
    do { \
        USB_FUNCTION_S *__f = (USB_FUNCTION_S *)(f);  \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(__f->parent); \
        printk(KERN_INFO "usb device-%u: %s " format, __dev->dev_id, \
               usb_dev_function_name(__f->function), ##args); \
    } while (0)
#define usb_fdbg(f, format, args...)      \
    do { \
        USB_FUNCTION_S *__f = (USB_FUNCTION_S *)(f);  \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(__f->parent); \
        printk(KERN_DEBUG "usb device-%u: %s " format, __dev->dev_id, \
               usb_dev_function_name(__f->function), ##args); \
    } while (0)
#define usb_finfo_ratelimited(f, format, args...) \
    do { \
        USB_FUNCTION_S *__f = (USB_FUNCTION_S *)(f);  \
        USB_COMPOSITE_DEV_S *__dev = (USB_COMPOSITE_DEV_S *)(__f->parent); \
        printk_ratelimited(KERN_INFO "usb device-%u: %s " format, __dev->dev_id, \
               usb_dev_function_name(__f->function), ##args); \
    } while (0)

#define usb_counter(format, args...)      KBOX_LOG(KBOX_COUNTER, format, ##args)
#define usb_counter_msg0(format, args...) KBOX_MSG(KBOX_COUNTER, format, ##args)
#define usb_counter_msg4(format, args...) KBOX_MSG(KBOX_COUNTER, "****"format, ##args)
#define usb_counter_msg8(format, args...) KBOX_MSG(KBOX_COUNTER, "********"format, ##args)

#define usb_ts_dump(field) \
    do { \
        unsigned long long __val; \
        __val = (unsigned long long)atomic64_read(&g_usb_dev_counter.field); \
        if (__val) { \
            usb_counter_msg0("%s: %llu\n", #field, __val); \
        } \
    } while (0)
#define usb_ds_dump(dev, field) \
    do { \
        unsigned long long __val; \
        __val = (unsigned long long)atomic64_read(&(dev)->dev_statis.field); \
        if (__val) { \
            usb_counter_msg4("%s: %llu\n", #field, __val); \
        } \
    } while (0)
#define usb_fs_dump(f, field) \
    do { \
        unsigned long long __val; \
        __val = (unsigned long long)atomic64_read(&(f)->f_statis.field); \
        if (__val) { \
            usb_counter_msg8("%s: %llu\n", #field, __val); \
        } \
    } while (0)

#define usb_ts_increase(field)       atomic64_inc(&g_usb_dev_counter.field)
#define usb_ds_increase(dev, field)  atomic64_inc(&(dev)->dev_statis.field)
#define usb_fs_increase(f, field)    atomic64_inc(&(f)->f_statis.field)

void virtual_usb_dev_release(USB_COMPOSITE_DEV_S *dev, unsigned int usb_id);

#endif /* __VIRTUAL_USB_H__ */
