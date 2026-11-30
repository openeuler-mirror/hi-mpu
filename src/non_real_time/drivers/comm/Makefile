include $(SDK_ROOT)/Makefile.cfg

obj-m := comm_drv.o
comm_drv-objs := a5x_subsys.o comm.o host_subsys.o hp_subsys.o lp_subsys.o m_reset.o sysctrl.o io_config.o bdinfo.o usr_data.o disp_subsys.o crc16.o hw_lock.o

MODULE_MAKE := $(shell pwd)

all:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} modules -j${COMPILE_PROCESS_NUM}
clean:
	make -C $(KERNEL_PATH) O=$(KERNEL_BUILD) M=${MODULE_MAKE} clean
