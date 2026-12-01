/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: hiusbc module user interface
 * Create: 2025-06-28
 */
#ifndef _HIUSBC_USR_API_H_
#define _HIUSBC_USR_API_H_

/* Use 'u' as magic number */
#define USB_DRD_IOC_MAGIC  'u'
#define USB_CMD_DRD_SET _IOW(USB_DRD_IOC_MAGIC, 0x1, int)
#define USB_CMD_DRD_GET _IOR(USB_DRD_IOC_MAGIC, 0x2, int)

#define USB_DRD_DEVICE  0
#define USB_DRD_HOST    1
#define USB_DRD_OTG     2

#define DRD_USB_ID_START    4

#endif
