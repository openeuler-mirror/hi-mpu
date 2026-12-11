#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

SDK_BUILD_DIR=$(pwd)
MODULE_ORDER_LIST='log comm io_config timer watchdog bmcrtc hostrtc mdio \
                   gmac gpio hw_lock spi i2c i2c_hi309x peci pwm sfccom \
                   uart_connect uart sol dboot sdio adc usb_core usb trng \
                   local_bus pcie hisi_can devmem \
                   pfp firmware_loader i2s sata_phy serdes scene_mgmt \
                   sac_mem hibmc_drm hibmc_drm_lvds \
                   efuse ddrc dfx i3c ipmb hisport sgpio secfwlog usb_device sys_info jlc cpld superio mctp'

export SDK_ROOT=$SDK_BUILD_DIR/../../src/non_real_time/drivers

for module in $MODULE_ORDER_LIST
do
    if [[ "$module" == "\\" ]]; then
        continue
    fi
    echo "Clean: $module"
    if [ -d "$SDK_ROOT"/"$module" ]; then
		cd $SDK_ROOT/$module
        find ./ -name '*.mod.c' | xargs rm -rf
        find ./ -name '*.ko' | xargs rm -rf
        find ./ -name '*.mod' | xargs rm -rf
        find ./ -name '*.o' | xargs rm -rf
        find ./ -name '*.order' | xargs rm -rf
        find ./ -name '*.symvers' | xargs rm -rf
    fi
done
