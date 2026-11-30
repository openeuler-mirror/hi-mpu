// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_trace.h -- Support ftrace for Hisilicon USB Device Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM hiusbc

#if !defined(__HIUSBC_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define __HIUSBC_TRACE_H

#include <linux/time64.h>
#include <linux/types.h>
#include <linux/tracepoint.h>

#include "hiusbc_core.h"

TRACE_EVENT(hiusbc_event,
    TP_PROTO(struct hiusbc_evt_trb *event),
    TP_ARGS(event),
    TP_STRUCT__entry(
        __field(u32, epno)
        __field(u32, cmplt_code)
        __field(u32, type)
    ),
    TP_fast_assign(
        __entry->epno = hiusbc_get_trb_epnum(event->info);
        __entry->cmplt_code = hiusbc_get_trb_cmplt_code(event->status);
        __entry->type = hiusbc_get_trb_type(event->info)
    ),
    TP_printk("Event TRB on EP%u: cmplt_code(%u) type(%u)",
              __entry->epno, __entry->cmplt_code, __entry->type)
);

DECLARE_EVENT_CLASS(hiusbc_log_ep,
    TP_PROTO(struct hiusbc_ep *hep),
    TP_ARGS(hep),
    TP_STRUCT__entry(
        __string(name, hep->name)
        __field(u32, si)
        __field(u8, epno)
        __field(u8, nrdy_received)
        __field(u8, enabled)
        __field(u8, stalled)
        __field(u8, wedged)
        __field(u8, end_xfer_pending)
        __field(u8, disable_pending)
        __field(u8, set_halt_pending)
        __field(u8, flow_control)
        __field(u8, dir)
        __field(u32, maxpacket)
        __field(u32, maxpacket_limit)
        __field(u32, max_streams)
        __field(u32, maxburst)
    ),
    TP_fast_assign(
        __assign_str(name, hep->name);
        __entry->si = hep->si;
        __entry->epno = hep->epnum;
        __entry->nrdy_received = hep->nrdy_received;
        __entry->enabled = hep->enabled;
        __entry->stalled = hep->stalled;
        __entry->wedged = hep->wedged;
        __entry->end_xfer_pending = hep->end_xfer_pending;
        __entry->disable_pending = hep->disable_pending;
        __entry->set_halt_pending = hep->set_halt_pending;
        __entry->flow_control = hep->flow_control;
        __entry->dir = hep->is_in;
        __entry->maxpacket = hep->ep.maxpacket;
        __entry->maxpacket_limit = hep->ep.maxpacket_limit;
        __entry->max_streams = hep->ep.max_streams;
        __entry->maxburst = hep->ep.maxburst;
    ),
    TP_printk("EP%u %s: mps(%d/%d) streams(%d) burst %d si(%u) status %s%s%s%s%s%s%s%s %s",
        __entry->epno, __get_str(name), __entry->maxpacket,
        __entry->maxpacket_limit, __entry->max_streams,
        __entry->maxburst, __entry->si,
        __entry->nrdy_received ? "Nrdy|" : "",
        __entry->enabled ? "E|" : "",
        __entry->stalled ? "S|" : "",
        __entry->wedged ? "W|" : "",
        __entry->end_xfer_pending ? "XP|" : "",
        __entry->disable_pending ? "DP|" : "",
        __entry->set_halt_pending ? "HP|" : "",
        __entry->flow_control ? "FC|" : "",
        __entry->dir ? "IN" : "OUT"
    )
);

DEFINE_EVENT(hiusbc_log_ep, hiusbc_gadget_ep_enable,
    TP_PROTO(struct hiusbc_ep *hep),
    TP_ARGS(hep)
);

DEFINE_EVENT(hiusbc_log_ep, hiusbc_gadget_ep_disable,
    TP_PROTO(struct hiusbc_ep *hep),
    TP_ARGS(hep)
);

TRACE_EVENT(hiusbc_ep_halt,
    TP_PROTO(struct hiusbc_ep *hep, u8 halt),
    TP_ARGS(hep, halt),
    TP_STRUCT__entry(
        __string(name, hep->name)
        __field(u8, epno)
        __field(u8, halt)
    ),
    TP_fast_assign(
        __assign_str(name, hep->name);
        __entry->epno = hep->epnum;
        __entry->halt = halt;
    ),
    TP_printk("EP%u %s: %s Halt",
        __entry->epno, __get_str(name), __entry->halt ? "Set" : "Clear"
    )
);

DECLARE_EVENT_CLASS(hiusbc_log_request,
    TP_PROTO(struct hiusbc_req *hreq),
    TP_ARGS(hreq),
    TP_STRUCT__entry(
        __string(name, hreq->hep->name)
        __field(u32, actual)
        __field(u32, length)
        __field(int, status)
        __field(u8, epno)
        __field(u8, zero)
        __field(u8, short_not_ok)
        __field(u8, no_interrupt)
    ),
    TP_fast_assign(
        __assign_str(name, hreq->hep->name);
        __entry->epno = hreq->hep->epnum;
        __entry->actual = hreq->req.actual;
        __entry->length = hreq->req.length;
        __entry->status = hreq->req.status;
        __entry->zero = hreq->req.zero;
        __entry->short_not_ok = hreq->req.short_not_ok;
        __entry->no_interrupt = hreq->req.no_interrupt;
    ),
    TP_printk("EP%u %s: length %u/%u %s%s%s ==> %d",
        __entry->epno, __get_str(name),
        __entry->actual, __entry->length,
        __entry->zero ? "Z" : "z",
        __entry->short_not_ok ? "S" : "s",
        __entry->no_interrupt ? "i" : "I",
        __entry->status
    )
);

DEFINE_EVENT(hiusbc_log_request, hiusbc_alloc_request,
    TP_PROTO(struct hiusbc_req *hreq),
    TP_ARGS(hreq)
);

DEFINE_EVENT(hiusbc_log_request, hiusbc_free_request,
    TP_PROTO(struct hiusbc_req *hreq),
    TP_ARGS(hreq)
);

DEFINE_EVENT(hiusbc_log_request, hiusbc_ep_queue,
    TP_PROTO(struct hiusbc_req *hreq),
    TP_ARGS(hreq)
);

DEFINE_EVENT(hiusbc_log_request, hiusbc_ep_dequeue,
    TP_PROTO(struct hiusbc_req *hreq),
    TP_ARGS(hreq)
);

DEFINE_EVENT(hiusbc_log_request, hiusbc_finish_req,
    TP_PROTO(struct hiusbc_req *hreq),
    TP_ARGS(hreq)
);

TRACE_EVENT(hiusbc_request_perf,
    TP_PROTO(struct hiusbc *hiusbc, struct hiusbc_req *hreq),
    TP_ARGS(hiusbc, hreq),
    TP_STRUCT__entry(
        __field(u32, epno)
        __field(u32, actual)
        __field(u32, length)
        __field(int, status)
        __field(long long, q_sec)
        __field(long, q_nsec)
        __field(long long, db_sec)
        __field(long, db_nsec)
        __field(long long, gb_sec)
        __field(long, gb_nsec)
        __field(long long, irq_sec)
        __field(long, irq_nsec)
        __field(long long, h_sec)
        __field(long, h_nsec)
    ),
    TP_fast_assign(
        __entry->epno = hreq->hep->epnum;
        __entry->actual = hreq->req.actual;
        __entry->length = hreq->req.length;
        __entry->status = hreq->req.status;
        __entry->q_sec = hreq->queue_time.tv_sec;
        __entry->q_nsec = hreq->queue_time.tv_nsec;
        __entry->db_sec = hreq->doorbell_time.tv_sec;
        __entry->db_nsec = hreq->doorbell_time.tv_nsec;
        __entry->gb_sec = hreq->giveback_time.tv_sec;
        __entry->gb_nsec = hreq->giveback_time.tv_nsec;
        __entry->irq_sec = hiusbc->irq_time.tv_sec;
        __entry->irq_nsec = hiusbc->irq_time.tv_nsec;
        __entry->h_sec = hiusbc->handle_event_time.tv_sec;
        __entry->h_nsec = hiusbc->handle_event_time.tv_nsec;
    ),
    TP_printk("EP%u Req: %u|%u => %d | Q:%lld.%09ld DB:%lld.%09ld I:%lld.%09ld H:%lld.%09ld G:%lld.%09ld",
        __entry->epno, __entry->actual, __entry->length, __entry->status,
        __entry->q_sec, __entry->q_nsec,
        __entry->db_sec, __entry->db_nsec,
        __entry->irq_sec, __entry->irq_nsec,
        __entry->h_sec, __entry->h_nsec,
        __entry->gb_sec, __entry->gb_nsec
    )
);

TRACE_EVENT(hiusbc_send_cmd,
    TP_PROTO(struct hiusbc *hiusbc, const struct hiusbc_cmd *cmd),
    TP_ARGS(hiusbc, cmd),
    TP_STRUCT__entry(
        __string(name, dev_name(hiusbc->dev))
        __field(u32, word0)
        __field(u32, word1)
        __field(u32, word2)
        __field(u32, word3)
    ),
    TP_fast_assign(
        __assign_str(name, dev_name(hiusbc->dev));
        __entry->word0 = cmd->word0;
        __entry->word1 = cmd->word1;
        __entry->word2 = cmd->word2;
        __entry->word3 = cmd->word3;
    ),
    TP_printk("%s cmd: wd0:0x%x wd1:0x%x wd2:0x%x wd3:0x%x",
        __get_str(name), __entry->word0, __entry->word1, __entry->word2, __entry->word3
    )
);

#endif /* __HIUSBC_TRACE_H */

/* this part has to be here */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE hiusbc_trace

#include <trace/define_trace.h>
