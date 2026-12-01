#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

export KERNEL_SRC=${KERNEL_PATH}
export BOARD_TYPE=$1

ROOT_DIR=$(pwd)/../..
BUILD_PATH=$(pwd)
OPEN_SOURCE_PATH=${ROOT_DIR}/open_source
UNIPROTON_OUTPUT=${BUILD_PATH}/output/${BOARD_TYPE}

if [ "${BOARD_TYPE}" == "hi3095a" ]; then
    UNIPROTON_PATH=${OPEN_SOURCE_PATH}/uniproton
else
    UNIPROTON_PATH=${ROOT_DIR}/src/real_time/uniproton/uniproton-v1.0.1
fi

build_uniproton_environment_file()
{
    if [ ! -d "${UNIPROTON_OUTPUT}" ]; then
        mkdir -p ${UNIPROTON_OUTPUT}/bin
    fi
    
    if [ "${BOARD_TYPE}" == "hi3095a" ]; then
        pushd ${ROOT_DIR}/build/build_components/
        ./build_mcs_service.sh
        ./build_pfp.sh
        ./build_shutdown.sh
        popd
    fi

    pushd ${ROOT_DIR}/build/build_hi309x
    ./build_openamp.sh
    ./build_mcs_lib.sh
    ./build_securec_lib.sh
    popd

    if [ "${BOARD_TYPE}" == "hi3095v" ]; then
        pushd ${ROOT_DIR}/build/build_components/
        ./build_mcs_service.sh
        ./build_pfp.sh
        ./build_shutdown.sh
        popd
    fi

    if [ "${BOARD_TYPE}" == "hi3095v" ]; then
        pushd ${ROOT_DIR}/src/samples/non_real_time/uniproton_riscv
        make
        cp ${ROOT_DIR}/src/samples/non_real_time/uniproton_riscv/rpmsg_* ${UNIPROTON_OUTPUT}/bin
        make clean
        popd
    fi
}

build_uniproton_hi3095a()
{
    echo "######################### build UniProton hi3095a#########################"
    pushd ${UNIPROTON_PATH}

    cd ${UNIPROTON_PATH}/demos/hi3095/drivers/
    cp ${ROOT_DIR}/src/real_time/drivers/* ./ -rf
    cp ${ROOT_DIR}/platform/osal/* ./ -rf
    cp ${ROOT_DIR}/src/samples/real_time/uniproton/ ${UNIPROTON_PATH}/demos/hi3095/ -rf
    find ${ROOT_DIR}/src/samples/real_time/drivers/ -type f \( -name "*.h" -o -name "*.c" \) -exec cp -t ./samples/ {} +

    cd ${UNIPROTON_PATH}/demos/hi3095/build/
    chmod +x ./*

    sh ./build_app.sh hi3095

    cd ${BUILD_PATH}
    if [ -d "${UNIPROTON_OUTPUT}" ]; then
        rm -rf ${UNIPROTON_OUTPUT}/hi3095.elf
        rm -rf ${UNIPROTON_OUTPUT}/hi3095.bin
    fi

    cp ${UNIPROTON_PATH}/demos/hi3095/build/hi3095.elf ${UNIPROTON_OUTPUT}
    cp ${UNIPROTON_PATH}/demos/hi3095/build/hi3095.bin ${UNIPROTON_OUTPUT}
}

build_uniproton_hi3095v()
{
    echo "######################### build UniProton hi3095v #########################"
    pushd ${UNIPROTON_PATH}

    cd ${UNIPROTON_PATH}
    if [ ! -d "${UNIPROTON_PATH}/UniProton-v1.0.1" ]; then
        if [ ! -e "${UNIPROTON_PATH}/v1.0.1.zip" ]; then
            wget https://gitee.com/openeuler/UniProton/repository/archive/v1.0.1.zip --no-check-certificate
        fi
        unzip v1.0.1.zip

        cd ${UNIPROTON_PATH}/UniProton-v1.0.1
        cp ${UNIPROTON_PATH}/build/uniproton_config/config_riscv_hi3095/prt_buildef.h ${UNIPROTON_PATH}/demos/hi3095/config 
        cp ${UNIPROTON_PATH}/build . -r
        cp ${UNIPROTON_PATH}/cmake . -r
        cp ${UNIPROTON_PATH}/demos . -r
        cp ${UNIPROTON_PATH}/src . -r
        cp ${UNIPROTON_PATH}/config.xml .
        cp ${UNIPROTON_PATH}/build.py .
    fi

    cd ${UNIPROTON_PATH}/UniProton-v1.0.1/demos/hi3095/build

    sh ./build_app.sh ${BOARD_TYPE}

    cd ${BUILD_PATH}
    if [ -d "${UNIPROTON_OUTPUT}" ]; then
        rm -rf ${UNIPROTON_OUTPUT}/${BOARD_TYPE}.bin
    fi

    cp ${UNIPROTON_PATH}/UniProton-v1.0.1/demos/hi3095/build/$1.bin ${UNIPROTON_OUTPUT}
}

if [ "${BOARD_TYPE}" != "hi3095a" ] && [ "${BOARD_TYPE}" != "hi3095v" ]; then
    echo "Error: BOARD_TYPE only supports the hi3095a or hi3095v!"
    exit 1
fi

# build prepare
pushd ${ROOT_DIR}/build
source build_exports
source build_prepare.sh
popd

pushd ${ROOT_DIR}/build/build_dts
./convert_dts.sh oe_uniproton
popd

build_uniproton_environment_file

unset CC
unset CPP
unset CXX
unset CFLAGS
unset KCFLAGS

if [ "${BOARD_TYPE}" == "hi3095a" ]; then
    build_uniproton_hi3095a ${BOARD_TYPE}
fi

if [ "${BOARD_TYPE}" == "hi3095v" ]; then
    build_uniproton_hi3095v ${BOARD_TYPE}
fi