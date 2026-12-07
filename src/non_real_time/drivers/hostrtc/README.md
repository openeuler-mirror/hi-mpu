# Hi3095 Host RTC

- Module: `hostrtc_drv.ko`
- Device: `/dev/rtcN` (DTS aliases rtc0/rtc1)
- Source: `hostrtc.c`
- Depends on: `comm_drv`, `io_config_drv`
- Build: module list `hostrtc` (oe_general)
- Load: oe_general image only, injected by `build_hi309x_ext4.sh`
