// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "virtual_usb.h"
#include "virtual_usb_dev.h"
#include "virtual_usb_desc.h"
#include "virtual_usb_comdev.h"
#include "virtual_usb_trace.h"
#include "virtual_usb_fun.h"

const char *usb_dev_function_name(unsigned int function)
{
    unsigned int fmask = (function & USB_FUNC_ID_MASK);
    static const char *device_name[] = {
        "Keyboard",
        "Mouse",
        "DVD-ROM",
        "FLOPPY",
        "USB STORAGE",
        "LCD DEVICE"
    };

    if (!fmask || (__ffs(fmask) != __fls(fmask))) {
        return "unknown";
    }

    if (__ffs(fmask) >= USB_ARRAY_SIZE(device_name)) {
        return "unknown";
    } else {
        return device_name[__ffs(fmask)];
    }
}

USB_FUNCTION_S *usb_dev_function(USB_COMPOSITE_DEV_S * const dev, unsigned int function)
{
    USB_FUNCTION_S *f = NULL;
    unsigned int fmask = (function & USB_FUNC_ID_MASK);
    unsigned int i;

    if (!fmask || (__ffs(fmask) != __fls(fmask))) {
        return NULL;
    }

    for (i = 0; i < dev->fcnt; i++) {
        f = &dev->intf[i];
        if ((f->function & USB_FUNC_ID_MASK) == fmask) {
            return f;
        }
    }

    return NULL;
}

int usb_dev_function_abs(const USB_FUNCTION_S *f)
{
    return ((f->function & USB_FUNC_MODE_MASK) == USB_FUNC_MOUSE_ABS_MODE);
}

int usb_dev_function_keyboard(const USB_FUNCTION_S *f)
{
    return ((f->function & USB_FUNC_ID_MASK) == USB_FUNC_KEYBOARD);
}

int usb_dev_function_mouse(const USB_FUNCTION_S *f)
{
    return ((f->function & USB_FUNC_ID_MASK) == USB_FUNC_MOUSE);
}

void usb_dev_function_free_buffers(USB_FUNCTION_S * const f)
{
    if (f->ibuf) {
        kfree(f->ibuf);
        f->ibuf = NULL;
    }

    if (f->obuf) {
        kfree(f->obuf);
        f->obuf = NULL;
    }
}

static int usb_dev_function_alloc_buffer(USB_FUNCTION_S * const f)
{
    f->max_rwlen = USB_RW_BUFSIZE;
    f->ibuf = kzalloc(f->max_rwlen + USB_RW_GAPSIZE, GFP_KERNEL);
    f->obuf = kzalloc(f->max_rwlen + USB_RW_GAPSIZE, GFP_KERNEL);

    /* 申请失败后再外层统一释放已申请的内存 */
    return (!f->ibuf || !f->obuf) ? -ENOMEM : 0;
}

int usb_dev_function_init(USB_COMPOSITE_DEV_S *dev, USB_FUNCTION_S *f)
{
    f->function = 0;
    f->disable = 1;
    f->parent = dev;
    f->wr_pending = 0;
    f->rd_pending = 0;
    f->state_report = 0;
    f->desc_size = 0;
    spin_lock_init(&f->lock);
    init_waitqueue_head(&f->wait_read);
    init_waitqueue_head(&f->wait_write);
    init_mutex(&f->sem_read);
    init_mutex(&f->sem_write);

    return usb_dev_function_alloc_buffer(f);
}

static void usb_dev_function_free_descs__(USB_FUNCTION_S *f)
{
    unsigned int i;

    for (i = 0; i < USB_ARRAY_SIZE(f->descriptors); i++) {
        if (f->descriptors[i]) {
            kfree(f->descriptors[i]);
            f->descriptors[i] = NULL;
        }
    }

    f->desc_size = 0;
}

void usb_dev_function_free_descs(USB_FUNCTION_S *f)
{
    unsigned long flags;

    spin_lock_irqsave(&f->lock, flags);
    usb_dev_function_free_descs__(f);
    spin_unlock_irqrestore(&f->lock, flags);
}

int usb_dev_copy_descriptor(void **dst, const void *src)
{
    const struct usb_descriptor_header *src_desc = src;
    void *tmp = NULL;

    tmp = kmalloc(src_desc->bLength, GFP_ATOMIC);
    if (!tmp) {
        return -ENOMEM;
    }
    (void)memset_s(tmp, src_desc->bLength, 0, src_desc->bLength);

    *dst = tmp;

    return memcpy_s(*dst, src_desc->bLength, src_desc, src_desc->bLength);
}

static int usb_dev_function_copy_descriptors(USB_FUNCTION_S *f, unsigned char intfn)
{
    struct usb_descriptor_header *desc_header = NULL;
    struct usb_interface_descriptor *intf_desc = NULL;
    struct hid_descriptor *hid_desc = NULL;
    unsigned short speed;
    unsigned int i;
    int ret;

    usb_dev_function_free_descs__(f);

    ret = usb_dev_function_copy_descriptors__(f);
    if (ret < 0) {
        return ret;
    }

    for (i = 0; i < USB_ARRAY_SIZE(f->descriptors); i++) {
        desc_header = f->descriptors[i];
        if (desc_header) {
            f->desc_size += desc_header->bLength;
        }
    }

    intf_desc = f->descriptors[USB_DESC_INTERFACE];
    if (intf_desc) {
        intf_desc->bInterfaceNumber = intfn;
    }

    hid_desc = f->descriptors[USB_DESC_HID];
    if (hid_desc) {
        speed = usb_dev_speed_value(f->parent);
        hid_desc->bcdHID = cpu_to_le16(speed);
    }

    return 0;
}

int usb_dev_function_copy_descs(USB_FUNCTION_S *f, unsigned char intfn)
{
    unsigned long flags;
    int ret;

    spin_lock_irqsave(&f->lock, flags);
    ret = usb_dev_function_copy_descriptors(f, intfn);
    spin_unlock_irqrestore(&f->lock, flags);

    return ret;
}

static int usb_dev_write_cond(USB_FUNCTION_S * const f)
{
    unsigned long flags;
    int ret = 0;

    spin_lock_irqsave(&f->lock, flags);
    if (f->epi && f->ireq && f->ireq->status != -EINPROGRESS) {
        ret = 1;
    }
    spin_unlock_irqrestore(&f->lock, flags);

    return ret;
}

static int usb_dev_write_done(USB_FUNCTION_S * const f)
{
    return !f->wr_pending;
}

static void usb_dev_write_wait(USB_FUNCTION_S * const f)
{
    wait_event_interruptible_timeout(f->wait_write, !f->wr_pending, 1);
}

static void usb_dev_read_complete(struct usb_ep * const ep, struct usb_request *req)
{
    USB_COMPOSITE_DEV_S *dev;
    USB_FUNCTION_S *f;

    if (!ep || !req || !req->context) {
        usb_ts_increase(read_complete_no_ctx);
        return;
    }

    f = req->context;
    dev = f->parent;

    f->oreq_status = req->status;
    req->status = 0;
    f->rd_pending = 0;
    usb_fs_increase(f, f_sub_read_complete);
    wake_up_interruptible(&f->wait_read);
    trace_usb_dev_read_complete(dev, f, req);
}

static void usb_dev_write_complete(struct usb_ep * const ep, struct usb_request *req)
{
    USB_COMPOSITE_DEV_S *dev;
    USB_FUNCTION_S *f;

    if (!ep || !req || !req->context) {
        usb_ts_increase(write_complete_no_ctx);
        return;
    }

    f = req->context;
    dev = f->parent;

    f->ireq_status = req->status;
    req->status = 0;
    f->wr_pending = 0;
    usb_fs_increase(f, f_sub_write_complete);
    wake_up_interruptible(&f->wait_write);
    trace_usb_dev_write_complete(dev, f, req);
}

static int usb_dev_write_queue(USB_FUNCTION_S *f)
{
    struct usb_request *req = NULL;
    unsigned long flags;
    int ret = -EFAULT;

    usb_fs_increase(f, f_sub_write);

    spin_lock_irqsave(&f->lock, flags);
    if (f->ireq && f->epi && !f->disable) {
        req = f->ireq;
        req->buf = f->ibuf;
        req->length = f->ilen;
        req->context = f;
        req->status = 0;
        req->zero = 0;
        req->complete = usb_dev_write_complete;
        f->wr_pending = 1;
        f->ireq_status = 1;
        ret = usb_ep_queue(f->epi, req, GFP_ATOMIC);
        if (ret) {
            usb_fs_increase(f, write_queue_ep_error);
            usb_ferr(f, "queue error. ret %d", ret);
        }
    }
    spin_unlock_irqrestore(&f->lock, flags);

    if (ret) {
        usb_fs_increase(f, write_queue_error);
    }

    return ret;
}

static void usb_dev_write_dequeue(USB_FUNCTION_S * const f)
{
    unsigned long flags;

    spin_lock_irqsave(&f->lock, flags);
    if (f->epi && f->ireq && f->ireq->status == -EINPROGRESS) {
        usb_ep_dequeue(f->epi, f->ireq);
        f->ireq->status = 0;
    }
    spin_unlock_irqrestore(&f->lock, flags);
}

static int usb_dev_write_wait_error_handle(USB_FUNCTION_S *f)
{
    const unsigned long wait_mask = 0xFFUL;

    /*
     * 如果last_complete与jiffies的高24位相同，
     * 则认为未发生超时，不做超时处理，直接返回.
     * 这样处理可以避免时间翻转带来的影响
     */
    if ((f->last_complete & ~wait_mask) == (jiffies & ~wait_mask)) {
        return -EAGAIN;
    }

    usb_fdbg(f, "wait error handle.");
    usb_dev_write_dequeue(f);
    f->last_complete = jiffies;
    usb_fs_increase(f, write_non_block_wait_recovery);
    return 0;
}

static int usb_dev_read_done(USB_FUNCTION_S * const f)
{
    return !f->rd_pending;
}

static void usb_dev_read_wait(USB_FUNCTION_S * const f)
{
    wait_event_interruptible_timeout(f->wait_read, !f->rd_pending, 1);
}

static int usb_dev_read_queue(USB_FUNCTION_S *f)
{
    struct usb_request *req = NULL;
    unsigned long flags;
    int ret = -EFAULT;

    usb_fs_increase(f, f_sub_read);

    spin_lock_irqsave(&f->lock, flags);
    if (f->oreq && f->epo && !f->disable) {
        req = f->oreq;
        req->buf = f->obuf;
        req->length = f->olen;
        req->context = f;
        req->status = 0;
        req->complete = usb_dev_read_complete;
        f->rd_pending = 1;
        f->oreq_status = 1;
        ret = usb_ep_queue(f->epo, req, GFP_ATOMIC);
        if (ret) {
            usb_fs_increase(f, read_queue_ep_error);
            usb_ferr(f, "queue error. ret %d", ret);
        }
    }
    spin_unlock_irqrestore(&f->lock, flags);

    if (ret) {
        usb_fs_increase(f, read_queue_error);
    }

    return ret;
}

static void usb_dev_read_dequeue(USB_FUNCTION_S * const f)
{
    unsigned long flags;

    spin_lock_irqsave(&f->lock, flags);
    if (f->epo && f->oreq && f->oreq->status == -EINPROGRESS) {
        usb_ep_dequeue(f->epo, f->oreq);
        f->oreq->status = 0;
    }
    spin_unlock_irqrestore(&f->lock, flags);
}

static int usb_dev_wait(USB_FUNCTION_S *f, unsigned long timeout, int iswrite,
                        const struct usb_wait_func *func, int *result)
{
    unsigned long before = jiffies;
    unsigned long tout = msecs_to_jiffies(timeout);
    USB_COMPOSITE_DEV_S *dev = f->parent;
#define usb_dev_wait_fs_increase(f, iswrite, field) \
        do { \
            if (iswrite) { \
                usb_fs_increase(f, write_##field); \
            } else { \
                usb_fs_increase(f, read_##field); \
            } \
        } while (0)

    while (func->cond && !func->cond(f)) {
        if (iswrite && (f->function & USB_FUNC_NONBLOCK)) {
            usb_dev_wait_fs_increase(f, iswrite, non_block_again);
            *result = HWUSB_EAGAIN;
            return -EAGAIN;
        } else if (f->disable) {
            usb_dev_wait_fs_increase(f, iswrite, function_disable);
            usb_fwarn(f, "function disable");
            *result = HWUSB_DEVRESET;
            return -ENOTCONN;
        } else if (dev->detaching) {
            usb_dev_wait_fs_increase(f, iswrite, gadget_detaching);
            usb_fwarn(f, "gadget detaching");
            *result = HWUSB_DEVRESET;
            return -ENOTCONN;
        } else if (func->wait) {
            func->wait(f);
        }
        if (time_after(jiffies, before + tout)) {
            *result = HWUSB_ETIMEOUT;
            usb_dev_wait_fs_increase(f, iswrite, wait_timeout);
            usb_fwarn(f, "%s timeout", iswrite ? "write" : "read");
            return -ETIMEDOUT;
        }
    }

    *result = 0;
    f->last_complete = jiffies;
    return 0;
}

void usb_dev_disable_function(USB_FUNCTION_S *f)
{
    unsigned long flags;

    spin_lock_irqsave(&f->lock, flags);
    if (!f->disable) {
        usb_finfo(f, "disabled \n");
    }
    f->disable = 1;
    spin_unlock_irqrestore(&f->lock, flags);
}

static int usb_func_alloc_ep_req(USB_FUNCTION_S *f, u32 dir)
{
    if (dir == VIRTUAL_USB_IN_DIR) {
        if (!f->ireq) {
            f->ireq = usb_ep_alloc_request(f->epi, GFP_ATOMIC);
            if (!f->ireq) {
                usb_finfo_ratelimited(f, "alloc req for ep IN failed.\n");
                return -ENOMEM;
                }
        }
    } else {
        if (!f->oreq) {
            f->oreq = usb_ep_alloc_request(f->epo, GFP_ATOMIC);
            if (!f->oreq) {
                usb_finfo_ratelimited(f, "alloc req for ep OUT failed.\n");
                return -ENOMEM;
            }
        }
    }

    return 0;
}

static void usb_func_free_ep_req(USB_FUNCTION_S *f, u32 dir)
{
    if (dir == VIRTUAL_USB_IN_DIR) {
        if (f->epi && f->ireq) {
            usb_ep_dequeue(f->epi, f->ireq);
            usb_ep_free_request(f->epi, f->ireq);
            f->ireq = NULL;
        }
    } else {
        if (f->epo && f->oreq) {
            usb_ep_dequeue(f->epo, f->oreq);
            usb_ep_free_request(f->epo, f->oreq);
            f->oreq = NULL;
        }
    }
}

static int usb_dev_enable_epin(USB_FUNCTION_S *f)
{
    struct usb_endpoint_descriptor *ep_desc = NULL;
    int ret;

    /* Some device may be not EPIN, so return 0. */
    ep_desc = f->descriptors[USB_DESC_EPIN];
    if (!ep_desc || !f->epi) {
        return 0;
    }

    usb_func_free_ep_req(f, VIRTUAL_USB_IN_DIR);
    ret = usb_ep_disable(f->epi);
    if (ret) {
        usb_ferr(f, "disable epin failed.\n");
        return ret;
    }

    f->epi->desc = ep_desc;
    ret = usb_ep_enable(f->epi);
    if (ret) {
        usb_ferr(f, "enable epin error.");
        return ret;
    }
    return usb_func_alloc_ep_req(f, VIRTUAL_USB_IN_DIR);
}

static int usb_dev_enable_epout(USB_FUNCTION_S *f)
{
    struct usb_endpoint_descriptor *ep_desc = NULL;
    int ret;

    /* Keyboard and mouse hasn't EPOUT, so return 0. */
    ep_desc = f->descriptors[USB_DESC_EPOUT];
    if (!ep_desc || !f->epo) {
        return 0;
    }

    usb_func_free_ep_req(f, VIRTUAL_USB_OUT_DIR);
    ret = usb_ep_disable(f->epo);
    if (ret) {
        usb_ferr(f, "disable epout failed.\n");
        return ret;
    }

    f->epo->desc = ep_desc;
    ret = usb_ep_enable(f->epo);
    if (ret) {
        usb_ferr(f, "enable epout error.");
        return ret;
    }
    return usb_func_alloc_ep_req(f, VIRTUAL_USB_OUT_DIR);
}

static int usb_dev_enable_function__(USB_FUNCTION_S *f)
{
    int ret;

    if (f->disable) {
        usb_finfo(f, "configured \n");
    }

    f->disable = 0;
    ret = usb_dev_enable_epin(f);
    if (ret) {
        return ret;
    }

    return usb_dev_enable_epout(f);
}

int usb_dev_enable_function(USB_FUNCTION_S *f)
{
    unsigned long flags;
    int ret;

    spin_lock_irqsave(&f->lock, flags);
    ret = usb_dev_enable_function__(f);
    spin_unlock_irqrestore(&f->lock, flags);

    return ret;
}

void usb_dev_free_ep_request(USB_FUNCTION_S * const f)
{
    if (f->epi && f->ireq) {
        usb_ep_dequeue(f->epi, f->ireq);
        usb_ep_free_request(f->epi, f->ireq);
    }

    f->epi = NULL;
    f->ireq = NULL;

    if (f->epo && f->oreq) {
        usb_ep_dequeue(f->epo, f->oreq);
        usb_ep_free_request(f->epo, f->oreq);
    }

    f->epo = NULL;
    f->oreq = NULL;
}

static void usb_dev_set_wait_func(int (* const cond)(USB_FUNCTION_S * const),
                                  void (* const wait)(USB_FUNCTION_S * const), struct usb_wait_func *func)
{
    func->cond = cond;
    func->wait = wait;
}

int usb_dev_read_handle(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *ri)
{
    unsigned int len = ri->len;
    unsigned int rlen = 0;
    unsigned int user_len;
    int ret;
    struct usb_wait_func func;

    usb_fs_increase(f, read_block);

    while (len > 0) {
        f->olen = min_t(unsigned int, len, f->max_rwlen);
        user_len = f->olen;

        trace_usb_dev_read_handle(f, ri, f->olen);
        ret = usb_dev_read_queue(f);
        if (ret) {
            usb_fs_increase(f, read_block_queue_error);
            ri->result = HWUSB_DEVRESET;
            usb_fwarn(f, "read enque error, device function %s", f->disable ? "disable" : "enable");
            return ret;
        }

        usb_dev_set_wait_func(usb_dev_read_done, usb_dev_read_wait, &func);
        ret = usb_dev_wait(f, ri->timeout, 0, &func, &ri->result);
        if (ret) {
            usb_dev_read_dequeue(f);
            usb_fs_increase(f, read_block_wait_error);
            return ret;
        }

        if (f->oreq_status) {
            usb_fs_increase(f, read_block_status_error);
            ri->result = HWUSB_EFAULT;
            return -EFAULT;
        }

        if (copy_to_user(ri->buf + rlen, f->obuf, user_len)) {
            usb_fs_increase(f, read_block_copyto_error);
            usb_ferr(f, "read copyto error");
            ri->result = HWUSB_EFAULT;
            return -EFAULT;
        } else {
            rlen += user_len;
            len -= user_len;
            usb_fs_increase(f, read_block_sub);
        }
    }

    ri->result = (int)ri->len;
    return 0;
}

static int usb_dev_write_handle_nonblock(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *wi)
{
    int ret;
    struct usb_wait_func func;

    usb_fs_increase(f, write_non_block);

    if (wi->len > f->max_rwlen) {
        usb_fs_increase(f, write_non_block_too_long);
        wi->result = HWUSB_EINVAL;
        usb_ferr(f, "non-block msg too long");
        return -EMSGSIZE;
    }

    usb_dev_set_wait_func(usb_dev_write_cond, NULL, &func);
    ret = usb_dev_wait(f, wi->timeout, 1, &func, &wi->result);
    if (ret) {
        usb_fs_increase(f, write_non_block_wait_error);
        ret = usb_dev_write_wait_error_handle(f);
        if (ret) {
            return ret;
        }
    }

    f->ilen = wi->len;
    if (f->ilen && copy_from_user(f->ibuf, wi->buf, f->ilen)) {
        usb_fs_increase(f, write_non_block_copyfrom_error);
        wi->result = HWUSB_EFAULT;
        usb_ferr(f, "write copyfrom error");
        return -EFAULT;
    }

    trace_usb_dev_write_handle(f, wi, f->ilen);
    ret = usb_dev_write_queue(f);
    if (ret < 0) {
        usb_fs_increase(f, write_non_block_queue_error);
        wi->result = HWUSB_DEVRESET;
        usb_fwarn(f, "write enque error, device function %s", f->disable ? "disable" : "enable");
        return -ECONNRESET;
    } else {
        usb_fs_increase(f, write_non_block_sub);
        wi->result = (int)wi->len;
        return 0;
    }
}

static int usb_dev_write_handle_mayblock(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *wi)
{
    unsigned long len = wi->len;
    unsigned long wlen = 0;
    int ret;
    struct usb_wait_func func;

    usb_fs_increase(f, write_block);

    do {
        f->ilen = min_t(unsigned int, len, f->max_rwlen);
        if (f->ilen && copy_from_user(f->ibuf, wi->buf + wlen, f->ilen)) {
            usb_fs_increase(f, write_block_copyfrom_error);
            wi->result = HWUSB_EFAULT;
            usb_ferr(f, "write copyfrom error");
            return -EFAULT;
        }

        trace_usb_dev_write_handle(f, wi, f->ilen);
        ret = usb_dev_write_queue(f);
        if (ret < 0) {
            usb_fs_increase(f, write_block_queue_error);
            wi->result = HWUSB_DEVRESET;
            usb_ferr(f, "write enque error, device function %s", f->disable ? "disable" : "enable");
            return -ECONNRESET;
        }

        usb_dev_set_wait_func(usb_dev_write_done, usb_dev_write_wait, &func);
        ret = usb_dev_wait(f, wi->timeout, 1, &func, &wi->result);
        if (ret) {
            usb_fs_increase(f, write_block_wait_error);
            usb_dev_write_dequeue(f);
            return ret;
        } else {
            wlen += f->ilen;
            len -= f->ilen;
            usb_fs_increase(f, write_block_sub);
        }
    } while (len > 0);

    wi->result = (int)wi->len;
    return 0;
}

int usb_dev_write_handle(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *wi)
{
    if (f->function & USB_FUNC_NONBLOCK) {
        return usb_dev_write_handle_nonblock(f, wi);
    } else {
        return usb_dev_write_handle_mayblock(f, wi);
    }
}
