# hi-mpu

## Overview

`hi-mpu` is the open-source repository for the MPU series chips. This repository provides chip drivers, driver dependencies, and the source code required to streamline project compilation and building.

## Directory Structure

| Level 1 | Level 2 | Level 3 | Description |
|--|--|--|--|
|  build  |  |  |Build and compilation scripts |
|custom  |  |  |User-defined and custom configuration files |
| | open_euler |  | Contains the three foundational components provided by openEuler: `cpio.gz` (file system), `zImage` (kernel image), and  `defconfig-kernel` (kernel configuration file) |
| | usr |  | Directory for user-specific customizations |
|open_source  |  |  ||
| | arm-trusted-firmware-2.7 |  |Source code for ARM Trusted Firmware v2.7.|
| | libmetal |  |Source code for libmetal (used in hybrid deployment).|
| | mcs |  |Source code for MCS drivers in hybrid deployment.|
| | musl |  |Source code for the musl library. |
| | open-amp |  |Source code for the OpenAMP framework in hybrid deployment|
| | u-boot |  |Source code for U-Boot|
|platform  |  |  | Platform-specific software|
| | osal |  | Adaptation code|
| |  | uniproton |Adaptation interface code for UniProton|
| | securec |  |Secure C library|
|src  |  |  ||
| | non_real_time |  |Driver source code for the non-real-time side (openEuler)|
| |  real_time |  |Driver source code for the real-time side (UniProton)|
| |  patches |  |Patches applied to the open-source code|
| |  samples |  |Sample code and reference examples|
| |  | non_real_time |Implementation samples for the non-real-time side (openEuler)|
| |  | real_time |Driver usage samples for the real-time side (UniProton).|
| tools |  |  |Tool source code |
|  |  coremsg|  |coremsg code|
|  |  dts|  |DTS conversion code|
|  |  emmc_divide|  |Source code for the eMMC partitioning tool|
| doc |  |  |Documentation regarding compilation, building, and upgrades|

## Getting Started

1. Refer to the official openEuler documentation to build the corresponding version of `zImage` and `*.cpio.gz` inside a Docker container. Collect these alongside the `defconfig-kernel` file, and place all three files into the `mpu_solution/custom/open_euler` directory.
2. Navigate to the `mpu_solution` root directory and run the `build.sh` script to compile your target version. The currently supported target profiles are:
    - oe
    - oe_uniproton
3. Once completed, the generated files will be located in `build/build_hi3093/output`. These files include:
    - Hi3093_ext4fs.img
    - u-boot_rsa_4096.bin
    - Hi3093_ext4fs_cms.bin
4. Use the files generated in Step 3 for an upgrade.
    - Transfer the output files from Step 3 along with `l0fw_rsa_4096.bin` and `l1fw_rsa_4096.bin` to the target board's `/tmp` directory via SSH. Once copied, execute the `sh /hi3093_upgrade.sh 4096` command in the `/tmp` directory to trigger the upgrade.

## Contribution

1. Fork this repository.
2. Create a Feat_*xxx* branch.
3. Commit code.
4. Create a pull request (PR).

## Licensing

`GPL v2.0 license` for drive code in the `src/non_real_time/drivers` directory
`MulanPSL-2.0 license` for real-time-side driver code in the `src/real_time/drivers` directory
