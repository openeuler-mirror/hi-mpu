ifneq ($(findstring SDK_ENABLE_HILINK_INIT, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/init/hilink_init_cfg_h25.o
    SDS_SDK_OBJLIST += kernel/hilink/h25/power/hilink_set_ds_powerdown_h25.o
endif

ifneq ($(findstring SDK_ENABLE_PRBS, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/prbs/hilink_prbs_cfg_h25.o
endif

ifneq ($(findstring SDK_ENABLE_LOOPBACK, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/loopback/hilink_loopback_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_DUMP_REG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/dump/hilink_dump_reg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_FW_VERSION, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/fw_version/hilink_fw_version_h25.o

endif

ifneq ($(findstring SDK_ENABLE_ADAPT_NORMAL, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/adapt/hilink_adapt_normal_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/txcfg/hilink_tx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/txcfg/hilink_tx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_TX_SWING, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/txcfg/hilink_tx_swing_h25.o

endif

ifneq ($(findstring SDK_ENABLE_GET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/rxcfg/hilink_rx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_RX_CFG, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/rxcfg/hilink_rx_cfg_h25.o

endif

ifneq ($(findstring SDK_ENABLE_SET_DS_POWER_DOWN, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/power/hilink_set_ds_powerdown_h25.o

endif

ifneq ($(findstring SDK_ENABLE_LANE_RESET, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/reset/hilink_lane_reset_h25.o

endif

ifneq ($(findstring SDK_ENABLE_DATA_RATE_SWITCH, $(ccflags-y)), )
    SDS_SDK_OBJLIST += kernel/hilink/h25/rate_switch/hilink_data_rate_switch_h25.o

endif