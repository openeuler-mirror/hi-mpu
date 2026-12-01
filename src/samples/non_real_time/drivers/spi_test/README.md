# SPI测试使用文档

1. 编译环境下载交叉编译工具链，并添加工具的环境变量

2. 在该目录下执行编译命令 make

3. 上传文件
    将 `sample_spi` 上传到单板

4. 使能SPI测试环境

    执行命令
    ```shell
    modprobe spidev
    insmod spi_hi3095_drv.ko
    ```

5. 工具命令
    ```
    sample_spi <mode> <read|write> <bits_per_word> <data1> <data2> ...
    ```
    mode: 极性与相位[0, 3]，  0 (0|0)；1 (0|SPI_CPHA)；2 (SPI_CPOL|0)；3 (SPI_CPOL|SPI_CPHA)
    read | write: 读写模式，write为单写模式，read为先写再读模式
    bits_per_word: 数据帧长度：支持8位、16位、32位（具体依据控制器规格进行选择）
    dataX: 数据内容，依据帧长度进行编写，比如8位，单个data应为 0xaa；16位，单个data应为0xaaaa

    例如：
    ```
    sample_spi 3 read 8 0x80 0x5a
    ```
    该命令会先发送数据 0x80 0x5a，再接收两帧8位数据

6. 代码修改
    波特率：修改测试代码24行  `#define SPI_SPEED 11520`，11520为配置的波特率
    spidev设备： 修改测试代码160行`/dev/spidev0.0`，0.0代表spi0 片选0

