include $(SDK_ROOT)/Makefile.cfg

USB_OPEN_SOURCE_DIR=$(SRC_DIR)/../open_source/$(LINUX_PATH)/drivers/usb/
USB_KERNEL_SOURCE_DIR=$(SDK_ROOT)/../kernel/drivers/usb/

USB_COMMON_DIR =$(USB_OPEN_SOURCE_DIR)/common
USB_DWC3_DIR_PATH=$(USB_OPEN_SOURCE_DIR)/dwc3
USB_gadget_DIR_PATH=$(USB_OPEN_SOURCE_DIR)/gadget
CONFIGFS_OPEN_SOURCE_DIR=$(SRC_DIR)/../open_source/$(LINUX_PATH)/fs/configfs
USB_HOST_DIR =$(USB_OPEN_SOURCE_DIR)/host

DWC3_DIR=dwc3
GADGET_DIR=gadget
CONFIGFS_DIR=configfs
COMMON_DIR = common
HOST_DIR = host

ccflags-y += -I$(SRC_DIR)/include
ccflags-y += -I$(USB_OPEN_SOURCE_DIR) -I$(USB_OPEN_SOURCE_DIR)/dwc3
ccflags-y += -DSDK_VER=\"$(SDK_VERSION)\"
ccflags-y += -fstack-protector-strong -Wl,-z,relro -z,now -Wl,-z,noexecstack -Wformat=2 -Wfloat-equal
ccflags-y += -DCONFIG_USB_DWC3_DUAL_ROLE=1
ccflags-y += -DCONFIG_USB_GADGET_VBUS_DRAW=2
ccflags-y += -DCONFIG_USB_GADGET

ccflags-y += -I$(SDK_ROOT)/../include/usb -I$(SDK_ROOT)/usb/include -I$(SDK_ROOT)/usb/usb_3095/ -I$(SDK_ROOT)/usb/usb_3095/hiusbc -I$(SDK_ROOT)/usb/usb_3095/hiusbc/drd

USBC_DIR=hiusbc

CFLAGS_hiusbc_trace.o := -I$(USBC_DIR)

ccflags-y += -DUSB_HIUSBC
obj-m += hiusbc.o

hiusbc-objs := $(USBC_DIR)/hiusbc_core.o
hiusbc-objs += $(USBC_DIR)/hiusbc_debug.o
hiusbc-objs += $(USBC_DIR)/hiusbc_debugfs.o
hiusbc-objs += $(USBC_DIR)/hiusbc_drd.o
hiusbc-objs += $(USBC_DIR)/hiusbc_setup.o
hiusbc-objs += $(USBC_DIR)/hiusbc_transfer.o
hiusbc-objs += $(USBC_DIR)/hiusbc_event.o
hiusbc-objs += $(USBC_DIR)/hiusbc_gadget.o
hiusbc-objs += $(USBC_DIR)/hiusbc_host.o
hiusbc-objs += $(USBC_DIR)/drd/drd_cdev.o
hiusbc-$(CONFIG_TRACING) += $(USBC_DIR)/hiusbc_trace.o

obj-m += usb_drv_v2.o
usb_drv_v2-objs := usb_drv.o
usb_drv_v2-objs += usb_exp.o
usb_drv_v2-objs += usb_debugfs.o
usb_drv_v2-objs += usb_dfx.o
usb_drv_v2-objs += usb_hal.o

obj-m += libcomposite.o
obj-m += configfs.o
obj-m += dwc3.o
obj-m += usb-common.o

usb-common-y      += $(COMMON_DIR)/common.o
usb-common-y      += $(COMMON_DIR)/debug.o

libcomposite-y := $(GADGET_DIR)/usbstring.o
libcomposite-y += $(GADGET_DIR)/config.o
libcomposite-y += $(GADGET_DIR)/epautoconf.o
libcomposite-y += $(GADGET_DIR)/composite.o
libcomposite-y += $(GADGET_DIR)/functions.o
libcomposite-y += $(GADGET_DIR)/configfs.o
libcomposite-y += $(GADGET_DIR)/u_f.o

configfs-y := $(CONFIGFS_DIR)/inode.o
configfs-y += $(CONFIGFS_DIR)/file.o
configfs-y += $(CONFIGFS_DIR)/dir.o
configfs-y += $(CONFIGFS_DIR)/symlink.o
configfs-y += $(CONFIGFS_DIR)/mount.o
configfs-y += $(CONFIGFS_DIR)/item.o

dwc3-y := $(DWC3_DIR)/core.o
dwc3-y += $(DWC3_DIR)/trace.o
dwc3-y += $(DWC3_DIR)/host.o
dwc3-y += $(DWC3_DIR)/gadget.o
dwc3-y += $(DWC3_DIR)/ep0.o
dwc3-y += $(DWC3_DIR)/debugfs.o
dwc3-y += $(DWC3_DIR)/drd.o
dwc3-y += $(DWC3_DIR)/drd_cdev.o

MODULE_MAKE=$(shell pwd)

all:
	cp -rf $(USB_DWC3_DIR_PATH) .
	cp -rf $(USB_gadget_DIR_PATH) .
	cp -rf $(CONFIGFS_OPEN_SOURCE_DIR) .
	cp -rf $(USB_COMMON_DIR) .
	cp -rf $(USB_HOST_DIR) .
	cp -rf $(USB_KERNEL_SOURCE_DIR)/drd_cdev.* $(DWC3_DIR)/

	cp $(DWC3_DIR)/trace.h ${KERNEL_PATH}/include/trace
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
	rm -rf $(DWC3_DIR) $(GADGET_DIR) $(CONFIGFS_DIR) $(COMMON_DIR) $(HOST_DIR)
