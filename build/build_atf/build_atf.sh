#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

PROJECT_PATH=$(pwd)/../..

source $PROJECT_PATH/build/build_exports

if [ "$CHIP_PLATFORM" == "3095" ] || [ "$1" == "secboot" ]; then
	ATF_VER_PATH=ATF-v2.12.4
	ATF_OUT_PATH=$PROJECT_PATH/open_source/arm-trusted-firmware/$ATF_VER_PATH/build/hibmc/release
else
    echo "Error: This version only supports the Hi3095 chip platform!"
    exit 1
	ATF_VER_PATH=ATF-v2.7
	ATF_OUT_PATH=$PROJECT_PATH/open_source/arm-trusted-firmware/$ATF_VER_PATH/build/Hi1711/release
fi

ATF_SRC_PATH=$PROJECT_PATH/open_source/arm-trusted-firmware/
ATF_BUILD_PATH=$ATF_SRC_PATH/$ATF_VER_PATH
ATF_PRIV_PATH=$ATF_SRC_PATH/$ATF_VER_PATH/plat/hisilicon/hibmc/
OUTPUTDIR=$PROJECT_PATH/build/output

set -e

if [ ! -d "sfc_output" ] ; then
    echo "mkdir sfc_output"
    mkdir sfc_output
fi

function fix_makefile()
{
	pushd $ATF_BUILD_PATH
	if [ "$CHIP_PLATFORM" == "3093" ]; then
		LINE_194_CONTENT=$(cat Makefile | sed -n '194p')
		if [[ "${LINE_194_CONTENT}" != "LDFLAGS:=" ]];then
			sed -i '194i LDFLAGS:=' Makefile
		fi
	else
		LINE_200_CONTENT=$(cat Makefile | sed -n '200p')
		if [[ "${LINE_200_CONTENT}" != "LDFLAGS:=" ]];then
			sed -i '200i LDFLAGS:=' Makefile
		fi
	fi
	popd
}

function compile_atf()
{
	cd $ATF_SRC_PATH
	cp $ATF_PRIV_PATH/* $ATF_VER_PATH/ -rf
	cd $ATF_BUILD_PATH

	make clean
	make all fip \
		 VERSION_MAJOR=013			\
		 VERSION_MINOR=				\
		 VERSION_SVN=69275			\
		 DEBUG=0                   \
		 UMPTE_BOARD=0				\
		 CHIP_VERIFY_BOARD=0			\
		 FVP_TSP_RAM_LOCATION=tdram     \
		 FVP_SHARED_DATA_LOCATION=tdram \
		 PLAT=Hi1711                  \
		 ARCH=aarch64					\
		 CROSS_COMPILE=aarch64-openeuler-linux-  \
		 TFCFG_COMPILE_PRODUCT=Hi1711	\
		-j$COMPILE_PROCESS_NUM
}

function compile_3095_atf()
{
	cd $ATF_SRC_PATH
	cp $ATF_PRIV_PATH/* $ATF_VER_PATH/ -rf
	cd $ATF_BUILD_PATH
	make clean
	make all fip \
		 VERSION_SVN=69275			\
		 DEBUG=0                   \
		 UMPTE_BOARD=0				\
		 CHIP_VERIFY_BOARD=0			\
		 FVP_TSP_RAM_LOCATION=tdram     \
		 FVP_SHARED_DATA_LOCATION=tdram \
		 PLAT=hibmc                  \
		 ARCH=aarch64					\
		 CROSS_COMPILE=aarch64-openeuler-linux-  \
		 TFCFG_COMPILE_PRODUCT=Hi1711	\
		-j$COMPILE_PROCESS_NUM
}

function copy_atf()
{
        cp $ATF_OUT_PATH/bl31.bin $OUTPUTDIR
        cp $ATF_OUT_PATH/bl31/bl31.dump $OUTPUTDIR
        cp $ATF_OUT_PATH/bl31/bl31.map $OUTPUTDIR
}

function clean()
{
    cd $ATF_BUILD_PATH
    make clean
    if [ -d "$ATF_OUT_PATH" ]; then
        rm -rf $ATF_OUT_PATH
    fi
}

if [ "$CHIP_PLATFORM" == "3093" ]; then
	fix_makefile
	compile_atf
else
	cd $ATF_BUILD_PATH
	fix_makefile
	compile_3095_atf
fi
copy_atf
clean