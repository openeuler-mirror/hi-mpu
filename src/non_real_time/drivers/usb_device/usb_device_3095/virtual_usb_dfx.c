// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: virtual usb driver.
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2025-2026. All rights reserved.
 */

#include "virtual_usb.h"
#include "virtual_usb_fun.h"
#include "virtual_usb_comdev.h"
#include "virtual_usb_dfx.h"

static void usb_dev_dfx_function_dump(USB_FUNCTION_S * const f, unsigned int id)
{
    const char *fname;

    fname = usb_dev_function_name(f->function);
    usb_counter_msg4("function-%u-0x%x %s\n", id, f->function, fname);

    usb_fs_dump(f, f_write);
    usb_fs_dump(f, f_read);
    usb_fs_dump(f, f_sub_write);
    usb_fs_dump(f, f_sub_read);
    usb_fs_dump(f, f_sub_write_complete);
    usb_fs_dump(f, f_sub_read_complete);
    usb_fs_dump(f, f_connect_cmd);
    usb_fs_dump(f, write_error);
    usb_fs_dump(f, write_gagete_error);
    usb_fs_dump(f, write_wait_timeout);
    usb_fs_dump(f, write_non_block_again);
    usb_fs_dump(f, write_function_disable);
    usb_fs_dump(f, write_gadget_detaching);
    usb_fs_dump(f, write_queue_ep_error);
    usb_fs_dump(f, write_queue_error);
    usb_fs_dump(f, read_non_block_again);
    usb_fs_dump(f, read_block);
    usb_fs_dump(f, read_block_queue_error);
    usb_fs_dump(f, read_block_wait_error);
    usb_fs_dump(f, read_block_status_error);
    usb_fs_dump(f, read_block_copyto_error);
    usb_fs_dump(f, read_block_sub);
    usb_fs_dump(f, read_error);
    usb_fs_dump(f, read_gagete_error);
    usb_fs_dump(f, read_queue_ep_error);
    usb_fs_dump(f, read_queue_error);
    usb_fs_dump(f, read_wait_timeout);
    usb_fs_dump(f, read_function_disable);
    usb_fs_dump(f, read_gadget_detaching);
    usb_fs_dump(f, write_block);
    usb_fs_dump(f, write_block_copyfrom_error);
    usb_fs_dump(f, write_block_queue_error);
    usb_fs_dump(f, write_block_wait_error);
    usb_fs_dump(f, write_block_sub);
    usb_fs_dump(f, write_non_block);
    usb_fs_dump(f, write_non_block_too_long);
    usb_fs_dump(f, write_non_block_wait_error);
    usb_fs_dump(f, write_non_block_wait_recovery);
    usb_fs_dump(f, write_non_block_copyfrom_error);
    usb_fs_dump(f, write_non_block_queue_error);
    usb_fs_dump(f, write_non_block_sub);
}

static void usb_dev_dfx_device_dump(USB_COMPOSITE_DEV_S * const dev)
{
    struct usb_gadget *gadget = NULL;
    unsigned int i;

    usb_counter_msg0("usb device-%u\n", dev->dev_id);

    gadget = dev->gadget;
    if (gadget) {
        usb_counter_msg4("gadget state: %d\n", (int)gadget->state);
        usb_counter_msg4("gadget speed: %s\n", usb_speed_string(gadget->speed));
    }

    usb_ds_dump(dev, dev_write);
    usb_ds_dump(dev, dev_read);
    usb_ds_dump(dev, detach_hold_timeout);
    usb_ds_dump(dev, connect_flist_error);
    usb_ds_dump(dev, connect_id2name_error);
    usb_ds_dump(dev, connect_gagete_error);
    usb_ds_dump(dev, connect_error);
    usb_ds_dump(dev, attach_driver_error);
    usb_ds_dump(dev, write_hold_timeout);
    usb_ds_dump(dev, write_invalid_funcid);
    usb_ds_dump(dev, read_hold_timeout);
    usb_ds_dump(dev, read_invalid_funcid);
    usb_ds_dump(dev, read_mouse_error);
    usb_ds_dump(dev, read_keyboard);
    usb_ds_dump(dev, setup_req_error);
    usb_ds_dump(dev, setup_req_class_type_error);
    usb_ds_dump(dev, setup_req_standard_type_error);
    usb_ds_dump(dev, setup_req_standard_descriptor_error);
    usb_ds_dump(dev, setup_req_standard_dt_error);
    usb_ds_dump(dev, setup_req_standard_dt_bos_error);
    usb_ds_dump(dev, setup_req_standard_function_error);
    usb_ds_dump(dev, setup_req_queue_error);
    usb_ds_dump(dev, setup_ctx_error);

    for (i = 0; i < USB_ARRAY_SIZE(dev->intf); i++) {
        usb_dev_dfx_function_dump(&dev->intf[i], i);
    }
}

static void usb_dev_dfx_dump(void)
{
    unsigned int i;

    usb_counter("usb device statistics information");

    usb_ts_dump(total_read);
    usb_ts_dump(total_write);
    usb_ts_dump(total_connect);
    usb_ts_dump(total_disconnect);
    usb_ts_dump(total_attach);
    usb_ts_dump(total_detach);
    usb_ts_dump(total_setup);
    usb_ts_dump(write_copyfrom_error);
    usb_ts_dump(write_copyto_error);
    usb_ts_dump(write_invalid_information);
    usb_ts_dump(read_copyfrom_error);
    usb_ts_dump(read_copyto_error);
    usb_ts_dump(read_invalid_information);
    usb_ts_dump(connect_copyfrom_error);
    usb_ts_dump(connect_invalid_information);
    usb_ts_dump(disconnect_copyfrom_error);
    usb_ts_dump(disconnect_invalid_information);
    usb_ts_dump(read_complete_no_ctx);
    usb_ts_dump(write_complete_no_ctx);
    usb_ts_dump(setup_no_ctx);

    for (i = 0; i < USB_ARRAY_SIZE(g_usb_dev); i++) {
        usb_dev_dfx_device_dump(&g_usb_dev[i]);
    }
}

void usb_dev_dfx_refresh(void *arg)
{
    usb_dev_dfx_dump();
    (void)arg; /* for code check */
}