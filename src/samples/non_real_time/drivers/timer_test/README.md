# timer_test 编译指南

1. 将timer_test目录拷贝至`src/non_real_time/drivers`目录下。
2. 修改`build/build_sdk/build.sh`文件中的`MODULE_ORDER_LIST`变量，添加`timer_test`编译选项
3. 整编系统或单编驱动
4. 编译出的`timer_test_drv.ko`可在`build/build_sdk/ko`中找到

**测试方法详见测试用例**