// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: hiusbc_gadget.h -- Device Mode Header File for Hisilicon USB Controller.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#ifndef __HIUSBC_GADGET_H
#define __HIUSBC_GADGET_H

#include "hiusbc_core.h"

/* for all device commands */
#define hiusbc_cmd_type(x) (((x) & (u32)0x0f) << 0)
#define hiusbc_cmd_ep_number(x) (((x) & (u32)0x1f) << 8)

/* for Set Device Address CMD */
#define hiusbc_cmd_device_address(x) (((x) & (u32)0x7f) << 8)

/* for Enable Endpoint CMD */
#define hiusbc_cmd_max_packet_size(x) (((x) & (u32)0xffff) << 16)
#define hiusbc_cmd_max_burst_size(x) (((x) & (u32)0xff) << 8)
#define hiusbc_cmd_interval(x) (((x) & (u32)0xff) << 0)

#define hiusbc_cmd_interrupt_target(x) (((x) & (u32)0x07) << 24)
#define hiusbc_cmd_mult(x) (((x) & (u32)0x0f) << 20)
#define hiusbc_cmd_ep_type(x) (((x) & (u32)0x07) << 16)

/* for Start Transfer CMD */
#define hiusbc_cmd_dcs(x) (((x) & (u32)0x01) << 17)
#define hiusbc_cmd_init(x) (((x) & (u32)0x01) << 16)
#define hiusbc_ctrl_num(x) (((x) & (u32)0x0f) << 4)
#define hiusbc_start_mf(x) (((x) & (u32)0x3fff) << 0)

#define to_hiusbc_ep(e) container_of(e, struct hiusbc_ep, ep)
#define to_hiusbc(h) container_of(h, struct hiusbc, gadget)
#define to_hiusbc_req(r) container_of(r, struct hiusbc_req, req)

int hiusbc_get_frame_id(const struct hiusbc *hiusbc);
void hiusbc_set_ux_exit(struct hiusbc *hiusbc);
enum usb_device_speed hiusbc_get_link_speed(
    const struct hiusbc *hiusbc);
enum hiusbc_link_state hiusbc_get_link_state(
    const struct hiusbc *hiusbc, enum usb_device_speed speed);
void hiusbc_set_link_state(const struct hiusbc *hiusbc,
    enum usb_device_speed speed, enum hiusbc_link_state state);
int hiusbc_send_cmd_set_addr(struct hiusbc *hiusbc, u8 addr);
int hiusbc_send_cmd_clear_halt(struct hiusbc_ep *hep);
int hiusbc_send_cmd_start_transfer(struct hiusbc_ep *hep,
    u32 start_mf, dma_addr_t buffer_ptr, u8 dcs, u8 init, u8 ctrl_num);
int hiusbc_send_cmd_end_transfer(
    struct hiusbc_ep *hep, bool wait_event);
struct usb_request *hiusbc_gadget_ep_alloc_request(
    struct usb_ep *ep, gfp_t gfp_flags);
void hiusbc_gadget_ep_free_request(
    struct usb_ep *ep, struct usb_request *req);
int hiusbc_set_ep_stall(struct hiusbc_ep *hep, bool set);
int hiusbc_wakeup(const struct hiusbc *hiusbc);
int hiusbc_reinit_interrupt(struct hiusbc *hiusbc);
int hiusbc_enable_ctrl_eps(struct hiusbc *hiusbc);
int hiusbc_disable_ctrl_eps(struct hiusbc *hiusbc);
int hiusbc_run_stop(struct hiusbc *hiusbc, bool is_on);
int hiusbc_restart(struct hiusbc *hiusbc);
void hiusbc_stop(struct hiusbc *hiusbc);
int hiusbc_gadget_delegate_req(struct hiusbc *hiusbc,
    const struct usb_ctrlrequest *setup);
void hiusbc_gadget_disconnect(struct hiusbc *hiusbc);
void hiusbc_gadget_suspend(struct hiusbc *hiusbc);
void hiusbc_gadget_resume(struct hiusbc *hiusbc);
void hiusbc_gadget_reset(struct hiusbc *hiusbc);
void hiusbc_gadget_exit_interrupt(struct hiusbc *hiusbc);
int hiusbc_gadget_init(struct hiusbc *hiusbc);
void hiusbc_gadget_exit(struct hiusbc *hiusbc);
void hiusbc_fill_ep0_attr(struct hiusbc *hiusbc, enum usb_device_speed speed);
void hiusbc_config_lpm(struct hiusbc *hiusbc, enum usb_device_speed speed);

#endif /* __HIUSBC_GADGET_H */
