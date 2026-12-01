#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved
#packet hi309x

set -e

WORKING_DIR=$(pwd)
HI309X_TOOL_DIR=${HOME}/hi309x_tool
UBOOT_2020_DIR=${HI309X_TOOL_DIR}/u-boot-2020.01
TOOLCHAIN_DIR=${HI309X_TOOL_DIR}/toolchain
UBOOT_2020_DIR_ZIP=${HI309X_TOOL_DIR}/v2020.01.zip
DOCKER_FILEDIR=${WORKING_DIR}/custom/open_euler

DTB_BUILD_DIR=${WORKING_DIR}/build/build_rtos
DTB_FILE_NAME=${WORKING_DIR}/build/build_rtos/hi1711_asic.dtb
BUILD_HI309X_DIR=${WORKING_DIR}/build/build_hi309x
OPENSOURCE_DIR=${WORKING_DIR}/open_source
BUILD_HI309X_OUTPUT=${WORKING_DIR}/build/build_hi309x/output
BUILD_BAREMETAL_DIR=${WORKING_DIR}/build/build_baremetal
BUILD_UNIPROTON_DIR=${WORKING_DIR}/build/build_uniproton
BUILD_LIBCK_DIR=${WORKING_DIR}/build/build_libck
BUILD_DTS_CONVERT_DIR=${WORKING_DIR}/build/build_dts
BUILD_UBOOT_DIR=${WORKING_DIR}/build/build_uboot
SECUREC_M3_DIR=${WORKING_DIR}/platform/securec_m3
SECUREC_SRC_INCLUDE=${WORKING_DIR}/platform/securec/include
SECUREC_SRC_LIB=${WORKING_DIR}/platform/securec/lib
BUILD_OUTPUT_DIR=${WORKING_DIR}/build/output

KERNEL_BUILD=$BUILD_OUTPUT_DIR/kernel_build
OEE_SDK_BOOT_ORIGINAL=${BUILD_OUTPUT_DIR}/oee_sdk/boot/original
OEE_SDK_DIR=${BUILD_OUTPUT_DIR}/oee_sdk
OEE_COMPILER_DIR=${BUILD_OUTPUT_DIR}/oee_compiler

TOOLCHAIN_SCRIPT=openeuler-glibc-x86_64-openeuler-image-aarch64-qemu-aarch64-toolchain-24.03-LTS.sh

VALID_SYSTEMS=("oe" "oe_uniproton" "oe_ubmc" "oe_openubmc")
VALID_CHIP_PLATFORMS=("3095")

if read -t 15 -p $'please select your System and Chip_platform:
System: oe | oe_uniproton | oe_ubmc | oe_openubmc
    oe: openEuler System
    oe_uniproton: openEuler+Uniproton(3+1)System
    oe_ubmc: openEuler+Ubmc System
    oe_openubmc: openEuler+Ubmc for openUBMC Community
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

if [[ "$CHIP_PLATFORM" == "3095" && ( "$SYS_TYPE" == "bm" || "$SYS_TYPE" == "oe_bm" ) ]]; then
    echo "Error: Only Hi3093 supports $SYS_TYPE!"
    exit 1
fi

export CHIP_PLATFORM

rm -f ${WORKING_DIR}/build/build_fs/*.rej
rm -f ${WORKING_DIR}/build/build_fs/*.orig
if [ "$CHIP_PLATFORM" == "3093" ]; then
    export HI3093_CHIP=y
else
    export HI3095_CHIP=y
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

prepare_dir()
{
	echo "prepare_dir begin"
	if [ ! -d "$HI309X_TOOL_DIR" ]; then
		mkdir -p $HI309X_TOOL_DIR
	else
		echo "$HI309X_TOOL_DIR is exist"
	fi

	if [ ! -d "$TOOLCHAIN_DIR" ]; then
		mkdir -p $TOOLCHAIN_DIR
	else
		echo "$TOOLCHAIN_DIR is exist"
	fi
	echo "prepare_dir end"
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
		pushd ${WORKING_DIR}/src/patches/openEuler/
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
				cp $CUSTOM_DEFCONFIG $OLD_DEFCONFIG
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
		ZIMAGE_FILE=zImage-debug
	else
		ZIMAGE_FILE=zImage-5.10.0
	fi
	echo "make_linux end"
}

make_sdk()
{
	echo "make_sdk begin"
	if [ ! -e "$BUILD_OUTPUT_DIR/hi${CHIP_PLATFORM}sdk.tar.gz" ] || [ "$DEBUG" == "yes" ]; then
		rm -f $BUILD_OUTPUT_DIR/hi${CHIP_PLATFORM}sdk.tar.gz
		pushd "${WORKING_DIR}/build/build_sdk"
		if [ "$DEBUG" == "yes" ]; then
			./build_sdk.sh ${CHIP_PLATFORM} ${SYS_TYPE} debug
		else
			./build_sdk.sh ${CHIP_PLATFORM} ${SYS_TYPE}
		fi
		popd
	fi
	echo "make_sdk end"
}

make_uimage()
{
	echo "make_uimage begin"
	pushd "${DOCKER_FILEDIR}"
	./mkimage -A arm -O linux -T kernel -C none -a 0x98480000 -e 0x98480040 -n linux-5.10.0 -d $ZIMAGE_FILE uImage
	popd

	if [ ! -e "$DOCKER_FILEDIR"/uImage ]; then
		echo "make_uimage failed"
		exit 1
	fi

	if [ ! -d "${BUILD_OUTPUT_DIR}" ]; then
		echo "plase check sdk build is success?"
		exit 1
	fi

	mv ${DOCKER_FILEDIR}/uImage ${BUILD_OUTPUT_DIR}
	mv ${DOCKER_FILEDIR}/initrd_boot.cpio.gz ${BUILD_OUTPUT_DIR}
	echo "make_uimage end"
}

make_dtb()
{
	if [ -e "$DTB_FILE_NAME" ]; then
		rm $DTB_FILE_NAME
	fi

	pushd "$DTB_BUILD_DIR"
	if [ "$SYS_TYPE" == "oe_bm" ] ; then
		echo $'make "2with2" dtb begin'
		dtc -I dts -O dtb -o $DTB_FILE_NAME hi3093_mcs_2with2.dts
		echo $'make "2with2" dtb end'
	elif [ "$SYS_TYPE" == "oe_libck" -o $SYS_TYPE == "oe_uniproton" ]; then
		echo $'make "3with1" dtb begin'
		dtc -I dts -O dtb -o $DTB_FILE_NAME hi${CHIP_PLATFORM}_mcs_3with1.dts
		echo $'make "3with1" dtb end'
	elif [ "$SYS_TYPE" == "oe_ubmc" -o "$SYS_TYPE" == "oe_openubmc" ] ; then
		echo $'make "hi3095_ubmc" dtb begin'
		dtc -I dts -O dtb -o $DTB_FILE_NAME hi3095_ubmc.dts
		echo $'make "hi3095_ubmc" dtb end'
	else
		echo "make openEuler or Baremetal dtb begin"
		dtc -I dts -O dtb -o $DTB_FILE_NAME hi${CHIP_PLATFORM}.dts
		echo "make openEuler or Baremetal dtb end"
	fi
	popd
}

make_barematel_2with2()
{
	if [ -e "${WORKING_DIR}"/platform/securec/src/Makefile ]; then
		pushd "${WORKING_DIR}/platform/securec/src"
		make clean
		popd
	fi

	pushd "$BUILD_BAREMETAL_DIR"
	./build_application.sh oe_bm
	popd
}

make_uniproton_3with1()
{
	pushd "$BUILD_UNIPROTON_DIR"
	if [ "$CHIP_PLATFORM" == "3095" ]; then
		./build_uniproton.sh "hi3095a"
	else
		./build_uniproton.sh
	fi
	popd
}

make_libck_3with1()
{
	pushd "$BUILD_LIBCK_DIR"
	./build_application.sh
	popd
}

make_packet()
{
	if [ -d "${BUILD_HI309X_OUTPUT}" ]; then
		rm -rf $BUILD_HI309X_OUTPUT
	fi

	mkdir -p $BUILD_HI309X_OUTPUT
	cp $WORKING_DIR/build/build_fs/output/* $BUILD_HI309X_OUTPUT
}

make_oee_sdk()
{
	echo "make_oee_sdk begin"

	mkdir -p ${OEE_SDK_BOOT_ORIGINAL}
	mkdir -p ${OEE_COMPILER_DIR}/securec/include
	mkdir -p ${OEE_COMPILER_DIR}/securec/lib

    if [ -f "${SECUREC_M3_DIR}/external_fw2_debug.tar.gz" ]; then
        cp ${SECUREC_M3_DIR}/external_fw2_debug.tar.gz ${OEE_SDK_BOOT_ORIGINAL}/
    fi

    if [ -f "${SECUREC_M3_DIR}/external_fw2.tar.gz" ]; then
        cp ${SECUREC_M3_DIR}/external_fw2.tar.gz ${OEE_SDK_BOOT_ORIGINAL}/
    fi

    if [ -f "${SECUREC_M3_DIR}/external_hiboot_debug.tar.gz" ]; then
        cp ${SECUREC_M3_DIR}/external_hiboot_debug.tar.gz ${OEE_SDK_BOOT_ORIGINAL}/
    fi

    if [ -f "${SECUREC_M3_DIR}/external_hiboot.tar.gz" ]; then
        cp ${SECUREC_M3_DIR}/external_hiboot.tar.gz ${OEE_SDK_BOOT_ORIGINAL}/
    fi

    if [ -f "${BUILD_OUTPUT_DIR}/u-boot.bin" ]; then
        cp ${BUILD_OUTPUT_DIR}/u-boot.bin ${OEE_SDK_BOOT_ORIGINAL}/
    fi

	pushd ${BUILD_HI309X_OUTPUT}
	mkdir -p rtos_with_driver/rootfs
	sudo mount Hi3095_ext4fs.img rtos_with_driver/rootfs
	sudo tar -czf ${OEE_SDK_DIR}/oee_rootfs.tar.gz rtos_with_driver
	sudo umount rtos_with_driver/rootfs
	popd

	pushd ${OEE_SDK_DIR}
	cat ${WORKING_DIR}/tempsymvers/sdk/Module.symvers \
	    ${BUILD_OUTPUT_DIR}/kernel_build/Module.symvers \
	    ${WORKING_DIR}/tempsymvers/securec/Module.symvers | sort -u > Module.symvers
	popd

	if [ -f "${TOOLCHAIN_DIR}/${TOOLCHAIN_SCRIPT}" ]; then
		cp ${TOOLCHAIN_DIR}/${TOOLCHAIN_SCRIPT} ${OEE_COMPILER_DIR}/
	fi
	cp -r ${SECUREC_SRC_INCLUDE}/* ${OEE_COMPILER_DIR}/securec/include/
	cp -r ${SECUREC_SRC_LIB}/* ${OEE_COMPILER_DIR}/securec/lib/
	cp ${OEE_SDK_DIR}/Module.symvers ${OEE_COMPILER_DIR}/

	echo "make_oee_sdk end"
}

make_dts_tree()
{
	if [ ! -d "${BUILD_DTS_CONVERT_DIR}" ]; then
		echo "dts isn't exist"
		exit 1
	fi

	cd ${BUILD_DTS_CONVERT_DIR}

	./convert_dts.sh ${SYS_TYPE}
}

#make Baremetal System
if [ "$SYS_TYPE" == "bm" ]; then
	pushd $WORKING_DIR/build
	set +e
	source build_prepare.sh
	set -e
	popd

	echo "make Baremetal System begin"
    pushd "$BUILD_HI309X_DIR"
    source install_toolchain.sh
    popd

    pushd "$BUILD_HI309X_DIR"
    ./make_uboot.sh bm
    popd

    pushd "$BUILD_BAREMETAL_DIR"
    ./build_application.sh bm
    popd
    echo "make Baremetal System ^-^"
    exit 0
fi

#main process
prepare_check
prepare_dir

pushd "$BUILD_HI309X_DIR"
source install_toolchain.sh
popd

download_linux

##build_prepare
sudo chmod u+x -R build
pushd "${WORKING_DIR}/build"
source build_prepare.sh
source build_exports
popd

make_linux
make_sdk
# build_uboot
pushd "$BUILD_UBOOT_DIR"
./build_uboot.sh $SYS_TYPE
popd

pushd "$BUILD_HI309X_DIR"
./build_securec_lib.sh
popd

make_uimage
make_dtb
make_dts_tree
if [ "$SYS_TYPE" == "oe_bm" ]; then
	make_barematel_2with2
fi

if [ "$SYS_TYPE" == "oe_uniproton" ]; then
	make_uniproton_3with1
fi

if [ "$SYS_TYPE" == "oe_libck" ]; then
	make_libck_3with1
fi

echo "entry >>>> ${WORKING_DIR}/build/build_fs"
pushd "${WORKING_DIR}/build/build_fs"
./build_hi309x_ext4.sh $SYS_TYPE
popd
echo "exit <<<< ${WORKING_DIR}/build/build_fs"

make_packet

make_oee_sdk

echo "OpenEuler build success ^-^"
exit 0
