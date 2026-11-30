使用指南
1. 目录说明
signed目录：存放签完名后的固件，具体来说
    fw2目录放置签完名后的l0、l1固件:l0fw_rsa.bin  l0fw_rsa_debug.bin  l1fw_rsa.bin  l1fw_rsa_debug.bin
    hiboot目录放置签完名后的boot固件:hiboot_rsa.bin  hiboot_rsa_debug.bin
    img目录放置签完名后的文件系统:hibmc_coresec_ext4_nvfs_cms.bin  hibmc_coresec_ext4_nvfs_cms_debug.bin
2. img目录：
    放置签名前的文件系统hibmc_coresec_ext4_nvfs.img

上述目录放置好文件后，执行hibmc_packet.sh即可得到烧片包