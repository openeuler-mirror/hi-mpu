# GPIO中断测试使用文档

1. 进行整包编译或将内核与驱动模块进行编译完成。

2. 进入build目录执行以下命令，配置编译时所需要的环境。
    ```
    source build_prepare.sh
    source build_exports
    ```

3. 在 gpio_irq_test 目录下执行 make，可以编译出`gpio_irq_test.ko`

4. 上传文件

    将 `build/build_sdk/ko` 目录下的 `gpio_drv.ko` 上传到单板root目录下
    将 `src/samples/non_real_time/drivers/gpio_irq_test` 目录下的 `gpio_irq_test.ko` 上传到单板root目录下

5. 使能GPIO中断测试环境

    执行命令
    ```shell
    insmod gpio_drv.ko
    insmod gpio_irq_test.ko
    ```

6. 给予单板`GPIO79`对应针脚（Hi3093单板的 J33接口2针脚）一个高电平信号，每当有一个上升沿，会打印出中断触发的日志与计数

7. gpio_irq_test测试模块设定了GPIO79管脚为输入方向，且触发条件为电平上升沿触发中断。
如需修改管脚与触发条件，可修改15与56行代码
当前支持的中断类型有：
    ```c
    IRQ_TYPE_EDGE_RISING   // 上升沿触发中断
    IRQ_TYPE_EDGE_FALLING  // 下降沿触发中断
    IRQ_TYPE_LEVEL_HIGH    // 高电平触发中断
    IRQ_TYPE_LEVEL_LOW     // 低电平触发中断
    ```