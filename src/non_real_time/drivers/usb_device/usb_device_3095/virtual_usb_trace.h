// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: ftrace function for virtual usb device.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM virtual_usb_device

#if !defined(__VIRTUAL_USB_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define __VIRTUAL_USB_TRACE_H

#include <linux/types.h>
#include <linux/tracepoint.h>

#include "virtual_usb_usr_api.h"
#include "virtual_usb.h"
#include "virtual_usb_fun.h"

DECLARE_EVENT_CLASS(virtual_usb_req,
    TP_PROTO(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *in, u32 req_len),
    TP_ARGS(f, in, req_len),
    TP_STRUCT__entry(
        __field(u8, usb_id)
        __field(u32, function)
        __field(u32, in_len)
        __field(u32, req_len)
    ),
    TP_fast_assign(
        __entry->usb_id = in->usb_id;
        __entry->function = f->function;
        __entry->in_len = in->len;
        __entry->req_len = req_len;
    ),
    TP_printk("device-%u: %s %s in-len:%u usb request(len:%u)",
              __entry->usb_id, usb_dev_function_name(__entry->function),
              (__entry->function & USB_FUNC_NONBLOCK) ? "NONBLOCK" : "BLOCK",
              __entry->in_len, __entry->req_len)
);

DEFINE_EVENT(virtual_usb_req, usb_dev_write_handle,
    TP_PROTO(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *in, u32 req_len),
    TP_ARGS(f, in, req_len)
);

DEFINE_EVENT(virtual_usb_req, usb_dev_read_handle,
    TP_PROTO(USB_FUNCTION_S *f, USB_COMP_BUFFER_S *in, u32 req_len),
    TP_ARGS(f, in, req_len)
);

DECLARE_EVENT_CLASS(virtual_usb_req_complete,
    TP_PROTO(USB_COMPOSITE_DEV_S *dev, USB_FUNCTION_S *f, struct usb_request *req),
    TP_ARGS(dev, f, req),
    TP_STRUCT__entry(
        __field(u8, usb_id)
        __field(u32, function)
        __field(u32, length)
        __field(u32, actual)
        __field(s32, status)
    ),
    TP_fast_assign(
        __entry->usb_id = dev->dev_id;
        __entry->function = f->function;
        __entry->length = req->length;
        __entry->actual = req->actual;
        __entry->status = req->status;
    ),
    TP_printk("device-%u: %s usb request(length:%u actual:%u) status:%d",
              __entry->usb_id, usb_dev_function_name(__entry->function),
              __entry->length, __entry->actual, __entry->status)
);

DEFINE_EVENT(virtual_usb_req_complete, usb_dev_write_complete,
    TP_PROTO(USB_COMPOSITE_DEV_S *dev, USB_FUNCTION_S *f, struct usb_request *req),
    TP_ARGS(dev, f, req)
);

DEFINE_EVENT(virtual_usb_req_complete, usb_dev_read_complete,
    TP_PROTO(USB_COMPOSITE_DEV_S *dev, USB_FUNCTION_S *f, struct usb_request *req),
    TP_ARGS(dev, f, req)
);

#endif /* __VIRTUAL_USB_TRACE_H */

/* this part has to be here */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE virtual_usb_trace

#include <trace/define_trace.h>
