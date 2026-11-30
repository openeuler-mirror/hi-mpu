# Linux模拟IPXE方案进行自动化烧录流程

## rc.sysinit(replace)

用于补充至OEE初始化脚本rc.sysinit末尾，通过判断cmdline是否有run_flash_mode=1启动参数，来决定是否执行自动化EMMC P2分区烧录。

说明：

1. 通过执行udhcpc向 DHCP 报文中注入特定的 Option 77 (User-Class = iPXE) 标识，让IPXE服务器返回指定脚本的下载地址。
2. udhcpc指定事件脚本dhcp_curl.sh，用该脚本下载指定烧写脚本。
3. 执行烧写脚本flash_script.sh。

## dhcp_curl.sh

说明：

1. 用于解析dhcp报文返回的参数。
2. 下载dhcp报文中指定的bootfile文件。

## flash_script.sh

说明：

1. 对EMMC进行分区，如果没有p2分区或p2分区不满足指定大小，执行分区。
2. 指定镜像服务器地址，用于下载镜像文件。（如果文件过大，可以在脚本中继续进行分区，将镜像文件下载值EMMC中，避免内存不足，无法下载。）
3. 挂载mmcblkp1分区，新建boot2目录，将文件"Image"、"hi309a_m903_uart0_kernel.dtb"、"initrd_boot_emmc.cpio.gz"下载至该目录下。
4. 挂载mmcblkp2分区，将镜像文件Hi309a_ext4.img下载，并拷贝至改分区。
5. 在boot2目录下，创建一个.flash_done隐藏文件，代表完成烧录，用于重启后grub判断是否完成烧录，替换默认启动项。
6. 完成后执行sync同步，避免镜像未实际落盘。
7. 重启。