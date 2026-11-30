#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.
set -e

CUR_DIR=$(pwd)
ROOT_DIR=$(pwd)/../..

# build
pushd ${ROOT_DIR}/build
source build_exports
source build_prepare.sh
popd

export KERNEL_SRC=${KERNEL_PATH}
export KERNEL_BUILD=${ROOT_DIR}/build/output/kernel_build

MCS_PATH=${ROOT_DIR}/open_source/mcs
MCS_OUTPUT=${CUR_DIR}/../build_uniproton/output/common

build_mcs()
{
    echo "######################### build mcs kernel module #########################"
    cd ${MCS_PATH}/mcs_km
    make clean
    make


    echo "######################### build mcs user space (整体编译) #########################"
    cd ${MCS_PATH}
    
    if [ -d build ]; then
        rm -rf build
    fi

    find . -name "*.o" -delete
    find . -name "*.d" -delete

    # 使用顶层 CMakeLists.txt 进行整体编译
    cmake -S . -B build \
        -DTARGET_BOARD=${BOARD_TYPE} \
        -DDEMO_TARGET=openamp_demo \
        -DCMAKE_C_FLAGS="-fstack-protector-strong -s" \
        -DCMAKE_INSTALL_PREFIX=${MCS_OUTPUT} \
        -DCMAKE_BUILD_TYPE=Release
    
    cd build
    make VERBOSE=1

    echo "######################### 安装到输出目录 #########################"
    make install

    cp ${MCS_PATH}/build/library/libmcs.a ${MCS_OUTPUT}/lib/
    cp ${MCS_PATH}/mcs_km/mcs_km.ko ${MCS_OUTPUT}/

    if [ "${BOARD_TYPE}" == "hi3095a" ]; then
        cp ${MCS_OUTPUT}/bin/ ${MCS_OUTPUT}/../hi3095a/ -rf
    fi

    rm ${MCS_OUTPUT}/bin/ -rf

    find ${MCS_OUTPUT} -type f | while read file; do
        echo "  $(basename ${file})"
    done

    echo "######################### 清理构建目录 #########################"
    rm -rf ${MCS_PATH}/build
    cd ${MCS_PATH}/mcs_km
    make clean
    
    echo "######################### 构建完成 #########################"
    echo "输出目录: ${MCS_OUTPUT}"
}

build_mcs