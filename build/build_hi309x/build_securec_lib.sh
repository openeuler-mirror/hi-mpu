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

SOURCE_PATH=${ROOT_DIR}/platform/securec
OUTPUT=${CUR_DIR}/output_securec

build_securec()
{
    if [ -d ${OUTPUT} ];then
        rm -rf ${OUTPUT}
    fi

    mkdir -p ${OUTPUT}/lib

    if [ -d "${SOURCE_PATH}" ]; then
        cd ${SOURCE_PATH}/src

        if [ -f memset_s.c ]; then
            CROSS_CFLAGS=${CFLAGS}
            unset CFLAGS
            make CC=aarch64-openeuler-linux-gcc CFLAG_EXT=-fno-pic CFLAG_EXT=-lc lib
            make CC=aarch64-openeuler-linux-gcc CFLAG_EXT=-fno-pic CFLAG_EXT=-lc
            CFLAGS=${CROSS_CFLAGS}
        else
            cd ${SOURCE_PATH}/lib
        fi
        cp ${SOURCE_PATH}/lib/libsecurec* ${OUTPUT}/lib/
        cp ${SOURCE_PATH}/include ${OUTPUT}/ -r
    fi
}

if [ ! -e "${OUTPUT}/lib/libsecurec.a" ] || [ ! -e "${OUTPUT}/lib/libsecurec.so" ]; then
    build_securec
fi