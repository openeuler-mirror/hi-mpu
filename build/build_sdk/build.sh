#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

SDK_BUILD_DIR=$(pwd)

source $SDK_BUILD_DIR/../version_${KERNEL_VERSION_MAIN}
source $SDK_BUILD_DIR/../build_exports

SDK_INSTALL_DIR=$SDK_BUILD_DIR/ko
# STRIP
STRIP_EXEC=$STRIP

export SRC_DIR=$SDK_BUILD_DIR/../../src
export SDK_ROOT=$SDK_BUILD_DIR/../../src/non_real_time/drivers
export KERNEL_BUILD=$SDK_BUILD_DIR/../output/kernel_build

#Modules won't be compiled
EXCLUDE_MODULE_LIST="Makefile.cfg"
# modules dir name,by depend order,else cause compile warning and insmod fail
MODULE_ORDER_LIST='log comm io_config timer watchdog bmcrtc mdio \
                   gpio spi i2c sfccom \
                   uart uart_connect sdio adc usb_core usb trng \
                   local_bus pcie hisi_can devmem msg'

APPEND_3093_MODULE='peci dboot gmac'
APPEND_3095_MODULE='i2s sata_phy sac_mem serdes scene_mgmt gmac \
					hibmc_drm_lvds hibmc_drm pfp firmware_loader efuse pwm'
APPEND_UBMC_MODULE='dfx pwm sol i2s i3c sata_phy sac_mem serdes scene_mgmt gmac \
					hibmc_drm_lvds hibmc_drm pfp firmware_loader efuse ddrc dboot ipmb peci hisport sgpio \
					usb_device secfwlog sys_info jlc cpld superio mctp'

APPEND_3095_GENERAL_MODULE='sol hostrtc i2s sata_phy sac_mem serdes scene_mgmt gmac \
					hibmc_drm_lvds hibmc_drm pfp firmware_loader efuse pwm ipmb'

if [ "$1" = "3095" ]; then
    export HI3093_CHIP=n
    export HI3095_CHIP=y
	if [ "$2" = "oe_ubmc" -o "$2" = "oe_openubmc" ]; then
		export UBMC_FLAGS=y
		MODULE_ORDER_LIST="$MODULE_ORDER_LIST $APPEND_UBMC_MODULE"
	elif [ "$2" = "oe_general" ]; then
		export GENERAL_FLAGS=y
		MODULE_ORDER_LIST="$MODULE_ORDER_LIST $APPEND_3095_GENERAL_MODULE"
	else
		MODULE_ORDER_LIST="$MODULE_ORDER_LIST $APPEND_3095_MODULE"
	fi
else
    export HI3093_CHIP=y
    export HI3095_CHIP=n
	MODULE_ORDER_LIST="$MODULE_ORDER_LIST $APPEND_3093_MODULE"
fi

BUILD_FLAGS=""
if [ "$3" = "debug" ]; then
    BUILD_FLAGS="DEBUG=1"
fi

function skip_exclude_module()
{
	for exclude_module in $EXCLUDE_MODULE_LIST
	do
		if [ "$1" == "$exclude_module" ]
		then
			echo skip $exclude_module compiling...
			return 1
		fi
	done

	return 0
}

#need abosolute path
SDK_MODULE_SYMVERS=${SDK_BUILD_DIR}/../../tempsymvers/sdk
if [ -d "${SDK_MODULE_SYMVERS}" ];then
	rm -rf $SDK_MODULE_SYMVERS
fi
mkdir -p $SDK_MODULE_SYMVERS
chown ${USER} $SDK_MODULE_SYMVERS
touch $SDK_MODULE_SYMVERS/Module.symvers

SECUREC_MODULE_SYMVERS=${SDK_BUILD_DIR}/../../tempsymvers/securec
KBUILD_EXTRA_SYMBOLS+="$SECUREC_MODULE_SYMVERS/Module.symvers "
KBUILD_EXTRA_SYMBOLS+="$SDK_MODULE_SYMVERS/Module.symvers"
export KBUILD_EXTRA_SYMBOLS


if [ -d "$SDK_INSTALL_DIR" ];then
	rm -f $SDK_INSTALL_DIR/*
else
	mkdir $SDK_INSTALL_DIR
fi

for module in $MODULE_ORDER_LIST
do
	if [ "$GENERAL_FLAGS" = "y" ] && [ "$module" = "uart" ]; then
		echo "skip vendor uart for oe_general (8250_dw used)"
		continue
	fi
	echo $module
	skip_exclude_module $module

	if [ $? -eq 1 ]
	then
		echo "$module : skip compiling since it's in excluding module list!"
		continue
	fi

	if [ ! -e "$SDK_ROOT"/"$module"/Makefile ]
	then
		echo "$module: no Makefile, skip this module"
		continue
	fi

	echo "Building $module ..."
	echo "${COMPILE_PROCESS_NUM}"
	echo "Build flag is ${BUILD_FLAGS}"
	cd $SDK_ROOT/$module && echo "CWD: $(pwd)" && make clean && make $BUILD_FLAGS
	exit_if_error $? $module
	cd $SDK_ROOT/$module
	PROJECT_ROOT=$(cd ${SDK_BUILD_DIR}/../.. && pwd)
	if [ "${KERNEL_VERSION_MAIN}" == "4.4" ];then
		sed "s|${PROJECT_ROOT}/||" Module.symvers > $SDK_MODULE_SYMVERS/Module.symvers
	elif [ "${KERNEL_VERSION_MAIN}" == "6.6" ];then
		sed "s|${PROJECT_ROOT}/||" Module.symvers >> $SDK_MODULE_SYMVERS/Module.symvers
	fi

	find . -name '*.ko' -exec $STRIP_EXEC -d {} \;
	find . -name '*.ko' -exec cp {} $SDK_INSTALL_DIR \;
	make clean
done
printf "\r\n\r\n\r\n################################### Finish to build driver module###################################\r\n"

#copy Module.symvers to build path
cp $SDK_MODULE_SYMVERS/Module.symvers $SDK_BUILD_DIR/

