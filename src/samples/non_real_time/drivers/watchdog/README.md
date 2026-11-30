# 用户态使用配置看门狗延迟复位指导

## 1. 整编系统，并升级单板

## 2. 编译sample
    在 src/samples/non_real_time/drivers/watchdog/ 目录下执行 make，会生成可执行文件 sample_watchdog

## 3. 上传文件
2. 将 build/build_sdk/ko 目录下的 hitimer_drv.ko、 watchdog_drv.ko 上传到单板root目录下
3. 将 src/samples/non_real_time/drivers/watchdog 目录下的 sample_watchdog 上传到单板root目录下

## 4. 使能watchdog环境
1. 执行命令 insmod hitimer_drv.ko
1. 执行命令 insmod watchdog_drv.ko

## 5. 运行sample
1. 执行命令 chmod 777 sample_watchdog
2. 执行命令
```shell
./sample_watchdog {delay_time}
```
- delay_time: 看门狗延迟复位时间，单位为ms，即为当看门狗发出复位信号后，复位生效的时间
```
# 范例：延时复位 40s
./sample_watchdog 40000
```


