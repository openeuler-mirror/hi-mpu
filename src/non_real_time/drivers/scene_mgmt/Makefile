MODULE_MAKE := $(shell pwd)

ifneq ($(filter y,$(UBMC_FLAGS) $(GENERAL_FLAGS)),)
    MAKE_DIR := scene_mgmt_ubmc
else
    MAKE_DIR := scene_mgmt_3095
endif


all:
	make -C ${MODULE_MAKE}/${MAKE_DIR}
	cp ${MODULE_MAKE}/${MAKE_DIR}/Module.symvers ${MODULE_MAKE}

clean:
	make -C ${MODULE_MAKE}/${MAKE_DIR} clean