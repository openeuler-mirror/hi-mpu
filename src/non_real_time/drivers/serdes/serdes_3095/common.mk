ifneq ($(findstring SDK_ENABLE_HILINK_INIT, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/init/hilink_cmd_macro_init.o \
                       kernel/api/init/hilink_macro_init.o \

endif

ifneq ($(findstring SDK_ENABLE_PRBS, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/prbs/hilink_cmd_prbs.o \
                       kernel/api/prbs/hilink_prbs.o \

endif

ifneq ($(findstring SDK_ENABLE_LOOPBACK, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/loopback/hilink_cmd_loopback.o \
                       kernel/api/loopback/hilink_loopback.o \

endif

ifneq ($(findstring SDK_ENABLE_DUMP_REG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/dump/hilink_cmd_dump.o \
                       kernel/api/dump/hilink_dump_reg.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_READ_BY_ADDR, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_read_reg_by_addr.o \
                       kernel/api/reg/hilink_readreg_by_addr.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_WRITE_BY_ADDR, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_write_reg_by_addr.o \
                       kernel/api/reg/hilink_writereg_by_addr.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_READ_BY_NAME, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_read_reg_by_name.o \
                       kernel/api/reg/hilink_readreg_by_name.o \

endif

ifneq ($(findstring SDK_ENABLE_REG_WRITE_BY_NAME, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/reg/hilink_cmd_write_reg_by_name.o \
                       kernel/api/reg/hilink_writereg_by_name.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_FW_VERSION, $(ccflags-y)), )
    SDS_SDK_OBJLIST += cmd/fw_version/hilink_cmd_fw.o \
                       kernel/api/fw_version/hilink_fw_version.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/api/txcfg/hilink_get_tx_cfg.o \
    
endif

ifneq ($(findstring SDK_ENABLE_SET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/api/txcfg/hilink_set_tx_cfg.o \
                       kernel/api/txcfg/hilink_set_tx_swing.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_SWING, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/api/txcfg/hilink_set_tx_cfg.o \
                       kernel/api/txcfg/hilink_set_tx_swing.o \

endif

ifneq ($(findstring SDK_ENABLE_GET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/api/rxcfg/hilink_get_rx_cfg.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/api/rxcfg/hilink_set_rx_cfg.o \

endif

ifneq ($(findstring SDK_ENABLE_SET_DS_POWER_DOWN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/api/power/hilink_set_ds_powerdown.o \

endif

ifneq ($(findstring SDK_ENABLE_LANE_RESET, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/api/reset/hilink_lane_reset.o \

endif