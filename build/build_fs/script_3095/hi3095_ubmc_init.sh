#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

echo "exec hi3095_init.sh"
insmod /lib/modules/hi309x/mdio_drv.ko
insmod /lib/modules/hi309x/msg_mailbox_drv.ko
insmod /lib/modules/hi309x/gpio_ubmc_drv.ko
insmod /lib/modules/hi309x/dfx_drv.ko
insmod /lib/modules/hi309x/serdes_drv.ko
insmod /lib/modules/hi309x/scene_mgmt_drv.ko
insmod /lib/modules/hi309x/gmac_drv.ko
ifconfig eth1 192.168.0.11 up
coremsg bootok

if [ -e "hi3095_product.sh" ]; then
	echo "exec hi3095_product.sh"
	./hi3095_product.sh
fi
