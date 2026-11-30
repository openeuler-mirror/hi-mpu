#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2023-2023. All rights reserved.

set -e

PROJECT_PATH=$(pwd)/../..
INITRD_PATH=$(pwd)/initrd
DOCKER_FILE_DIR=$PROJECT_PATH/custom/open_euler
OUTPUTDIR=$PROJECT_PATH/build/build_sfc/sfc_output
MV_FILE_DIR=$OUTPUTDIR/usr_file
MCS_KM_DIR=$PROJECT_PATH/build/build_hi309x

create_directories() {
    if [ ! -d "sfc_output" ]; then
        mkdir sfc_output
    fi

    if [ ! -d "$INITRD_PATH" ]; then
        mkdir initrd
    fi
}

extract_initrd() {
    sudo rm -rf initrd/*
    cp $DOCKER_FILE_DIR/*.rootfs.cpio.gz ./
    cd initrd
    zcat ../*.rootfs.cpio.gz | cpio -dim
}

update_initrd() {
    echo "update_initrd..."
    cd $INITRD_PATH/usr/bin
    sudo cp $PROJECT_PATH/build/build_sfc/sfc_output/emmc_divide .

    # 移除/sbin/lsmod，默认使用/bin/lsmod
    cd $INITRD_PATH/sbin
    rm -f lsmod*

    # 拷贝fw_printenv
    cp $OUTPUTDIR/fw_printenv ./
    sudo chmod u+x fw_printenv
    ln -sf fw_printenv fw_setenv

    #拷贝fw_env.config
    cd $INITRD_PATH/etc
    sudo cp $OUTPUTDIR/fw_env.config ./

    #拷贝ko
    cd $INITRD_PATH/lib/modules/
    if [ "$SYS_TYPE" == "oe_uniproton" ]; then
        cp $PROJECT_PATH/build/build_uniproton/output/common/mcs_km.ko ./5.10.0-openeuler/extra/mcs_km.ko
    fi
    mkdir hi309x
    cp $PROJECT_PATH/build/build_sdk/ko/* $PROJECT_PATH/build/build_sfc/sfc_output/ko/
    cp $PROJECT_PATH/build/build_sfc/sfc_output/ko/* hi309x/
    sudo chmod 777 -R hi309x
}

move_usr_files() {
    rm -rf $MV_FILE_DIR/*
    mkdir -p $MV_FILE_DIR/usr/lib64
    mkdir -p $MV_FILE_DIR/usr/bin
    mkdir -p $MV_FILE_DIR/usr/sbin
    mkdir -p $MV_FILE_DIR/usr/share

    declare -A mv_list=(
        ["lib64"]="libQt5* libpython3.10.so.1.0 python* tcl* dri libisula_libutils* libshim_v2* \
                   libisula_client* plugins* libpython3* metatypes* libprotobuf* qml* libtcl* libgrpc* \
                   libabsl* pkcs* xtables* libsqlite* libperl* libgio* libglib* libbfd* sudo* libzstd* \
                   liblvm2cmd* libgnutls* libdns* libunistring* libxml2* libcurl.so* libjpeg.so* libopcodes* \
                   libhogweed.so* libbind* libblue* libctf* libbz* libel* libevent* libjs* libsframe* libma* \
                   libmi* libsu* libtas* libpart* libpanel* libpng* libpopt* libpsx* libmnl* libmpfr* libcap* \
                   libpci* libts* libblk* libBrok* libz* libncurses.so* libncursesw.so* libsel* libsepol.so* \
                   libusb-1.0.so* libsmartcols* libnl* libdhcp* libaio* libarchiv* libasm* libex* libfreetype* \
                   libgdbm* libgobj* libi* libgthrea* libdbus* libdebug* libdrop* libfont* liblwres* \
                   libomapi* libpcap* libsem* libx* libdw* libopen_amp* libmetal.so*"

        ["bin"]="ip* is* rev* dwp fincore* ftp* idiag* idle* gdb* isulad* vim* mc* btmon* bluetoothctl* \
              screen* gawk* gdbserver* cvtsudoers* wget* hcidump* eu* mksquashfs* sudoedit sudoreplay \
              aarch64-openeuler-linux* sdptool* rctest* hcitool* ciptool* hciconfig* hciattach* \
              dbus-daemon* find.findutils* m4* curl* at* z* xz* xp* xk* unlz4* unlink* unbuffer* ul* tsort* \
              tset* toe* time* test* tclsh* tac* systool* sum* strip* sq* sp* sm* sn* skill* size* set* sepool* \
              au* b* ch* co* dbus* de* dirc* fa* fc* fu* me* mi* sepol* wa* cmp* fmt* fold* pass* real* ra* \
              regi* reni* rf* shre* shu* tee* cal* captest* cksum* pkill* ptx* flock* pinky* unlzma* \
              unshare* utmp* v* od* pathchk* python3* join* pr* addr* arpan* as* clear* crc* cro* dig* dislo* \
              mp* date* dnsd* false* fgrep* nisd* pi* pmap* ps* seq* truncate* ar* cs* ca* dc* obj* pw* ioni* \
              quo* tk* wdctl eject* expiry findmnt infocmp infotocap irqtop mdig yes* unzipsfx tic tload \
              sestatus pydoc* multixterm cryptdir c++filt make* patch* readelf *coreutils reset.ncurses \
              which.which xargs.findutils hex2hcd hardlink hostid* kibitz l2* linux* log* lz* lspci.pciutils \
              last.util-linux killall.psmisc hexdump.util-linux taskset.util-linux unzip.unzip nl* nf* ne* \
              nice* nohup* ns* lastb* np* script* diff3 gen* gsta* gzexe ucl* lsns lsof filecap gcore get* \
              hd lpunlock pkcs* *sudo*"

        ["share"]="X11* misc* gdb* zoneinfo* screen* tabset* info* lxc* man* terminfo* udhcpc* zoneinfo* pki* font* audit*"

        ["sbin"]="*sudo* wpa_supplicant* iw* add* blk* ch* co* crack* dh* de* dm* dn* group* ip* lv* k* l* m* \
                  n* p* q* se* u* v* a* c* rf* rfkill* wiprfs* edqu* readpro* rndc* zram* wipe* warn* toggle* sm-no* re* \
                  grp* gencon* get* i*"
    )

    # 遍历列表并执行移动操作
    for dir in "${!mv_list[@]}"; do
        IFS=$' ' patterns=($(echo "${mv_list[$dir]}" | tr ' ' ' '))
        for pattern in "${patterns[@]}"; do
            pattern=$(echo "$pattern" | xargs)  # 去除多余的空格
            if [ -n "$pattern" ]; then
                sudo mv -f $INITRD_PATH/usr/$dir/$pattern $MV_FILE_DIR/usr/$dir 2>/dev/null || true
            fi
        done
    done

    sudo cp -f $PROJECT_PATH/build/build_hi309x/output_securec/lib/libsecurec.so $MV_FILE_DIR/usr/lib64 2>/dev/null || true

    if [ "$SYS_TYPE" == "oe_uniproton" ]; then
        sudo rm $MV_FILE_DIR/usr/lib64/libopen_amp.so* -f
        sudo rm $MV_FILE_DIR/usr/lib64/libmetal.so* -f
        sudo cp $PROJECT_PATH/build/build_uniproton/output/hi3095a/bin/micad $MV_FILE_DIR/usr/bin
        sudo cp $PROJECT_PATH/build/build_uniproton/output/common/lib64/* $MV_FILE_DIR/usr/lib64
    fi

    rm -rf $INITRD_PATH/boot/*

    rm -f $PROJECT_PATH/build/build_sfc/sfc_output/usr.zip
    cd $MV_FILE_DIR
    sudo zip -rq $PROJECT_PATH/build/build_sfc/sfc_output/usr.zip ./*
}

modify_config_files() {
    cd $INITRD_PATH
    grep "115200 ttyAMA0" -rli ./ | xargs -r sed -i "s/115200 ttyAMA0/115200 ttyS0 xterm/g"
    grep "ttyAMA0:" -rli ./ | xargs -r sed -i "s/ttyAMA0:/ttyS0:/g"

    if [ "$SYS_TYPE" == "oe_ubmc" -o "$SYS_TYPE" == "oe_openubmc" ]; then
        cp $INITRD_PATH/../init/rc.sysinit_ubmc_$CHIP_PLATFORM $INITRD_PATH/etc/init.d/
        mv $INITRD_PATH/etc/init.d/rc.sysinit_ubmc_$CHIP_PLATFORM $INITRD_PATH/etc/init.d/rc.sysinit
    else
        cp $INITRD_PATH/../init/rc.sysinit_$CHIP_PLATFORM $INITRD_PATH/etc/init.d/
        mv $INITRD_PATH/etc/init.d/rc.sysinit_$CHIP_PLATFORM $INITRD_PATH/etc/init.d/rc.sysinit
    fi
    sed -i 's/^mmcblk\[0-9\].* 0:0 660 \*\/etc\/mdev\/mdev-mount.sh/mmcblk[0-9]p[0-9] 0:0 660 *\/etc\/mdev\/mdev-mount.sh/' ./etc/mdev.conf

    if [ "$CHIP_PLATFORM" == "3095" ]; then
        grep "hi3093" -rli ./etc/hostname | xargs -r sed -i "s/hi3093/hi3095/g"
    fi
}

generate_new_initrd() {
    cd $INITRD_PATH
    sudo find . | cpio -H newc -o | gzip -9 -c > ../zfgemb.initrd
    cd ..
    ls -l zfgemb.initrd
    mv zfgemb.initrd initrd_boot.cpio.gz
    mv initrd_boot.cpio.gz $INITRD_PATH/../sfc_output/
    echo "initrd make done"
}

create_directories
extract_initrd
update_initrd
move_usr_files
modify_config_files
generate_new_initrd