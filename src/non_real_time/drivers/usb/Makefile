include $(SDK_ROOT)/Makefile.cfg

MODULE_MAKE := $(PWD)

ifeq ($(HI3095_CHIP), y)
	USB_DIR := usb_3095
else
	USB_DIR := usb_3093
endif

all:
	make -C ${MODULE_MAKE}/${USB_DIR}
	cp ${MODULE_MAKE}/${USB_DIR}/Module.symvers ${MODULE_MAKE}

clean:
	make -C ${MODULE_MAKE}/${USB_DIR} clean