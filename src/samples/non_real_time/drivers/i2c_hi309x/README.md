# 用户态使用i2c指导

## 1. 整包编译
    整编系统，并升级单板

## 2. 编译sample
    在 src/samples/non_real_time/drivers/i2c_hi309x/ 目录下执行 make，会生成可执行文件 sample_i2c_hi309x

## 3. 上传文件
1. 将 open_source/linux5.10/drivers/i2c/ 目录下的 i2c-core.ko 以及 i2c-dev.ko 上传到单板root目录下
2. 将 src/non_real_time/drivers/i2c_hi309x 目录下的 i2c_hi309x_drv.ko 上传到单板root目录下
3. 将 src/samples/non_real_time/drivers/i2c_hi309x/ 目录下的 sample_i2c_hi309x 上传到单板root目录下

## 4. 使能i2c环境
1. 执行命令 insmod i2c-core.ko
2. 执行命令 insmod i2c-dev.ko
3. 执行命令 insmod i2c_hi309x_drv.ko

## 5. 运行sample
1. 执行命令 chmod 777 sample_i2c_hi309x
2. 执行命令
```shell
./sample_i2c_hi309x {slave_addr} {attribute} {bus_id} {destination} {data_num}
```
- slave_addr: 从设备地址（7bit模式）
- attribute：读写模式（write/read）
- bus_id: 总线ID，i2c_0 即为1（0~15）
- destination: 目标寄存器地址（具体地址取决于目标设备）
- data_num：写入数据字节长度（支持长度取决于目标设备）
```
# 范例
./sample_i2c_hi309x 0x51 write 0 0x10 6
./sample_i2c_hi309x 0x51 read 0 0x10 6
```


