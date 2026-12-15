include $(SDK_ROOT)/Makefile.cfg

ccflags-y += -I$(SDK_ROOT)/usb/include
ccflags-y += -DCONFIG_USB_GADGET
KBUILD_CFLAGS += -Wno-type-limits

obj-m  := virtual_usb_device.o

ifeq ($(HI3093_CHIP), y)
virtual_usb_device-objs := usb_device_3093/virtual_usb_dev.o
endif

ifneq ($(filter y,$(UBMC_FLAGS) $(GENERAL_FLAGS)),)
ccflags-y += -I$(SDK_ROOT)/dfx/dfx_3095
ccflags-y += -I$(SDK_ROOT)/usb_device/usb_device_3095

virtual_usb_device-objs := usb_device_3095/virtual_usb.o usb_device_3095/virtual_usb_comdev.o      \
						   usb_device_3095/virtual_usb_fun.o usb_device_3095/virtual_usb_desc.o    \
						   usb_device_3095/virtual_usb_dfx.o usb_device_3095/virtual_usb_ioctl.o   \
						   usb_device_3095/virtual_usb_callback.o

CFLAGS_virtual_usb_trace.o := -I$(src)/
virtual_usb_device-$(CONFIG_TRACING) += usb_device_3095/virtual_usb_trace.o
endif

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
