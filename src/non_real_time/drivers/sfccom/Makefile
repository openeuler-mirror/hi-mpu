include $(SDK_ROOT)/Makefile.cfg

MODULE_MAKE := $(shell pwd)

.PHONY: all sfc0 sfc1 clean

all:
	make -C ${MODULE_MAKE}/sfc0
	@cp ${MODULE_MAKE}/sfc0/Module.symvers ${MODULE_MAKE}
	make -C ${MODULE_MAKE}/sfc1
	@cat ${MODULE_MAKE}/sfc1/Module.symvers >> ${MODULE_MAKE}/Module.symvers

clean:
	make -C ${MODULE_MAKE}/sfc0 clean
	make -C ${MODULE_MAKE}/sfc1 clean
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
