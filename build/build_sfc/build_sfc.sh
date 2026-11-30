#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

PROJECT_PATH=$(pwd)/../..
BUILD_HI309X_DIR=${PROJECT_PATH}/build/build_hi309x
BUILD_UNIPROTON_DIR=${PROJECT_PATH}/build/build_uniproton
KERNEL_BUILD=${PROJECT_PATH}/build/output/kernel_build
TOOLCHAIN_DIR=${HOME}/hi309x_tool/toolchain
OPENSOURCE_DIR=${PROJECT_PATH}/open_source
DOCKER_FILEDIR=${PROJECT_PATH}/custom/open_euler
source ${TOOLCHAIN_DIR}/environment-setup-aarch64-openeuler-linux

VALID_CHIP_PLATFORMS=("3095")
VALID_SYSTEMS=("oe" "oe_uniproton" "oe_ubmc")

if read -t 15 -p $'please select your System and Chip_platform:
System: oe | oe_uniproton | oe_ubmc
    oe: openEuler System
    oe_uniproton: openEuler+Uniproton(3+1)System
    oe_ubmc: openEuler+Ubmc System
Chip_platform: 3095
Option: [debug]
Suppose: oe 3095\x0a:' SYS_TYPE CHIP_PLATFORM DEBUG_INPUT
then
    # Check if the debug option has been entered.
    if [[ "$DEBUG_INPUT" == "debug" ]]; then
        DEBUG=yes
		echo "Debug is enabled."
    else
        DEBUG=no
    fi

    if [[ " ${VALID_SYSTEMS[@]} " =~ " $SYS_TYPE " ]] && \
       [[ " ${VALID_CHIP_PLATFORMS[@]} " =~ " $CHIP_PLATFORM " ]]; then
        echo "Valid selection: System=$SYS_TYPE, Chip-platform=$CHIP_PLATFORM"
        echo "Build begin"
    else
        echo "Invalid selection. Please select right System and Chip_platform, such as: oe 3095"
    	echo "NOTICE: This version only supports the Hi3095 chip platform!"
        exit 1
    fi
else
    echo $'\x0asorry, too slow'
    exit 0
fi
export CHIP_PLATFORM
export SYS_TYPE

if [[ "$CHIP_PLATFORM" == "3093" && "$1" == "fastboot" ]]; then
    echo "Error: Only Hi3095 supports fast boot!"
    exit 1
fi

prepare_check()
{
	echo "prepare_check begin"
	# 1 check cpio is exist?
	if [ ! -d "$DOCKER_FILEDIR" ]; then
		echo "$DOCKER_FILEDIR isn't exist"
		exit 1
	fi
	if [ ! -e "$DOCKER_FILEDIR"/openeuler-image-*.rootfs.cpio.gz ]; then
		echo "$DOCKER_FILEDIR/openeuler-image-*.rootfs.cpio.gz isn't exist"
		exit 1
	fi

	# 2 check defconfig-kernel is exist?
	if [ ! -e "$DOCKER_FILEDIR"/defconfig-kernel ]; then
		echo "$DOCKER_FILEDIR/defconfig-kernel isn't exist"
		exit 1
	fi

	# 3 check zImage is exist?
	if [ ! -e "$DOCKER_FILEDIR"/zImage* ]; then
		echo "$DOCKER_FILEDIR/zImage-5.10.0 isn't exist"
		exit 1
	fi
	cp $DOCKER_FILEDIR/openeuler-image-*.rootfs.cpio.gz $DOCKER_FILEDIR/initrd_boot.cpio.gz
	if [ ! -e "$DOCKER_FILEDIR"/zImage-5.10.0 ]; then
		mv $DOCKER_FILEDIR/zImage* $DOCKER_FILEDIR/zImage-5.10.0
	fi
	echo "prepare_check end"
}

download_linux()
{
	echo "downloap_linux begin"
	# 1 check $OPENSOURCE_DIR/linux5.10 is exist
	if [ -d "$OPENSOURCE_DIR"/linux5.10 ]; then
		echo "$OPENSOURCE_DIR/linux5.10 is exist"
		return 0
	fi

	# 2 check -toolchain-22.03.sh is exist?
	pushd "${OPENSOURCE_DIR}"
	if [ ! -e "$OPENSOURCE_DIR"/5.10.0-250.0.0.zip ]; then
		wget --no-check-certificate https://gitee.com/openeuler/kernel/repository/archive/5.10.0-250.0.0.zip
	fi

	if [ ! -d "$OPENSOURCE_DIR"/5.10.0-250.0.0.zip ]; then
		unzip 5.10.0-250.0.0.zip
	fi
	mv kernel-5.10.0-250.0.0/ linux5.10
	popd

	echo "downloap_linux end"
}

make_linux()
{
	echo "make_linux begin"

	if [ ! -d "${KERNEL_BUILD}" ]; then
		mkdir -p $KERNEL_BUILD
	fi

	if [ ! -e "$KERNEL_BUILD/arch/arm64/boot/Image" ]; then
		echo "First build linux!"
		[ -e $OPENSOURCE_DIR/linux5.10/include/trace/trace.h ] && rm $OPENSOURCE_DIR/linux5.10/include/trace/trace.h
		[ -n "$KERNEL_BUILD" ] && rm -rf $KERNEL_BUILD
		pushd ${PROJECT_PATH}/src/patches/openEuler/
		if [ ! -e "0001-arm64-add-zImage-support-for-arm64.patch" ]; then
			wget --no-check-certificate https://gitee.com/yongmao_luo/yocto-meta-openeuler/raw/master/meta-openeuler/recipes-kernel/linux/files/patches/arm64/0001-arm64-add-zImage-support-for-arm64.patch
		fi
		popd
		pushd "${OPENSOURCE_DIR}/linux5.10"
		cp $DOCKER_FILEDIR/defconfig-kernel $OPENSOURCE_DIR/linux5.10/arch/arm64/configs/defconfig
		set +e
		patch -p1 -N < ../../src/patches/openEuler/0001-arm64-add-zImage-support-for-arm64.patch
		patch -p1 -N < ../../src/patches/openEuler/kernel-22.03-lts-sp3-mmc.patch
		patch -p1 -N < ../../src/patches/openEuler/kernel-support-pfp.patch
		patch -p1 -N < ../../src/patches/openEuler/kernel-support-ipc.patch
		set -e
		make ARCH=arm64 CROSS_COMPILE=aarch64-openeuler-linux- defconfig O=$KERNEL_BUILD
		make ARCH=arm64 CROSS_COMPILE=aarch64-openeuler-linux- LOCALVERSION="-openeuler" O=$KERNEL_BUILD -j32
		popd
	else
		if [ "$DEBUG" == "yes" ]; then
			pushd "${OPENSOURCE_DIR}/linux5.10"
			CUSTOM_DEFCONFIG=$DOCKER_FILEDIR/defconfig-kernel
			OLD_DEFCONFIG=$OPENSOURCE_DIR/linux5.10/arch/arm64/configs/defconfig

			if [ "$(md5sum $OLD_DEFCONFIG | awk '{print $1}')" != "$(md5sum $CUSTOM_DEFCONFIG | awk '{print $1}')" ]; then
				echo "custom/open_euler/defconfig-kernel has been modified!"
				cp $DOCKER_FILEDIR/defconfig-kernel $OPENSOURCE_DIR/linux5.10/arch/arm64/configs/defconfig
				[ -e $OPENSOURCE_DIR/linux5.10/include/trace/trace.h ] && rm $OPENSOURCE_DIR/linux5.10/include/trace/trace.h
				[ -n "$KERNEL_BUILD" ] && rm -rf $KERNEL_BUILD
				make ARCH=arm64 CROSS_COMPILE=aarch64-openeuler-linux- defconfig O=$KERNEL_BUILD
			fi
			make ARCH=arm64 CROSS_COMPILE=aarch64-openeuler-linux- LOCALVERSION="-openeuler" O=$KERNEL_BUILD -j32
			popd
		fi
	fi

	if [ "$DEBUG" == "yes" ]; then
		cp $KERNEL_BUILD/arch/arm64/boot/zImage $DOCKER_FILEDIR/zImage-debug
		export ZIMAGE_FILE=zImage-debug
	else
		export ZIMAGE_FILE=zImage-5.10.0
	fi
	echo "make_linux end"
}

make_uniproton()
{
	pushd "$BUILD_UNIPROTON_DIR"
	./build_uniproton.sh "hi3095a"
	popd
}

pushd "$PROJECT_PATH"
sudo chmod u+x -R build
popd
pushd "$BUILD_HI309X_DIR"
source install_toolchain.sh
popd

prepare_check
download_linux
make_linux

if [ ! -d "sfc_output" ] ; then
    echo "mkdir sfc_output"
    mkdir sfc_output
fi
cd $PROJECT_PATH/build
source $PROJECT_PATH/build/build_prepare.sh
source $PROJECT_PATH/build/build_exports
cd $PROJECT_PATH/build/build_sfc
#编译uboot
echo "start build uboot"
./build_uboot.sh $1
#编译atf
echo "start build atf"
./build_atf.sh

#编译sdk，需要预先完成内核编译
echo "start build sdk"
if [ "$DEBUG" == "yes" ]; then
	./build_sdk_sfc.sh debug
else
	./build_sdk_sfc.sh
fi
#编译dtb
echo "start build dtb"
./build_dtb.sh
#编译tools
echo "start build tools"
./build_tools.sh

pushd "$BUILD_HI309X_DIR"
./build_securec_lib.sh
popd

if [ "$SYS_TYPE" == "oe_uniproton" ]; then
make_uniproton
fi

#编译内存文件系统
echo "start build initrd"
./build_initrd.sh
if [ "$1" == "fastboot" ]; then
	./build_initrd_fastboot.sh
fi

#构建烧片包
echo "start build packet"
./build_sfc_packet.sh $1
