#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2025-2025. All rights reserved.

set -e

PATH=/sbin:/usr/sbin:/usr/local/sbin:/root/bin:/usr/local/bin:/usr/bin:/bin

echo 0 > /proc/sys/kernel/printk
insmod /lib/modules/hi309x/ksecurec.ko
insmod /lib/modules/hi309x/log_drv.ko
insmod /lib/modules/hi309x/comm_drv.ko
insmod /lib/modules/hi309x/io_config_drv.ko
insmod /lib/modules/hi309x/mdio_drv.ko
insmod /lib/modules/hi309x/devmem_drv.ko

mdev -s

/etc/rc5.d/S09sshd start &
insmod /lib/modules/hi309x/serdes_drv.ko
insmod /lib/modules/hi309x/scene_mgmt_drv.ko
insmod /lib/modules/hi309x/gmac_drv.ko
ifconfig eth4 192.168.0.11
