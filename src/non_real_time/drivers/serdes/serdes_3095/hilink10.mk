ifneq ($(findstring SDK_ENABLE_HILINK_INIT, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/init/hilink_init_cfg_h10.o
endif

ifneq ($(findstring SDK_ENABLE_PRBS, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/prbs/hilink_prbs_cfg_h10.o
endif

ifneq ($(findstring SDK_ENABLE_LOOPBACK, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/loopback/hilink_loopback_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_DUMP_REG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/dump/hilink_dump_reg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_FW_VERSION, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/fw_version/hilink_fw_version_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/txcfg/hilink_tx_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/txcfg/hilink_tx_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_SWING, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/txcfg/hilink_tx_swing_h10.o

endif

ifneq ($(findstring SDK_ENABLE_GET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/rxcfg/hilink_rx_cfg_h10.o

endif

ifneq ($(findstring SDK_ENABLE_SET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h10/rxcfg/hilink_rx_cfg_h10.o

endif