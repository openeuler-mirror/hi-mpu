#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

CUR_DIR=$(pwd)
ROOT_DIR=${CUR_DIR}/../../
PFP_COMPONENT_DIR=${ROOT_DIR}/src/non_real_time/components/mcs_service
 
set -e
 
# build
pushd ${ROOT_DIR}/build
source build_exports
source build_prepare.sh
popd
 
if [ -d "output/mcs_service" ]; then
    rm -rf output/mcs_service
fi
 
mkdir -p output/mcs_service
 
 
 
pushd ${PFP_COMPONENT_DIR}
if [ "${BOARD_TYPE}" == "hi3095v" ]; then
    make
else
    make BOARD_COMPILE_TYPE=HI3095A
fi
cp output/* ${CUR_DIR}/output/mcs_service -r
make distclean
popd
