#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

CUR_DIR=$(pwd)
ROOT_DIR=${CUR_DIR}/../../
SHUTDOWN_COMPONENT_DIR=${ROOT_DIR}/src/non_real_time/components/shutdown
 
set -e
 
# build
pushd ${ROOT_DIR}/build
source build_exports
source build_prepare.sh
popd
 
if [ -d "output/shutdown" ]; then
    rm -rf output/shutdown
fi
 
pushd ${SHUTDOWN_COMPONENT_DIR}
make
cp output ${CUR_DIR}/output/shutdown -r
make distclean
popd
