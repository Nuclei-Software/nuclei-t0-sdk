.. _ctest_t0_cluster2_core0_xuc_xuc0_host_msc_stack_zh:

Host_MSC_stack
==============

功能描述
--------------------

该示例演示 USB 主机 MSC（U 盘）功能，基于 CherryUSB 主机协议栈、FreeRTOS 和 FatFs 实现。芯片作为 USB 主机工作，枚举插入到 XUC0 主机端口上的 U 盘。文件系统挂载成功后，示例会在 U 盘根目录下创建 cherryusb_msc_test.txt，写入 2500 字节的测试数据（"cherryusb fatfs demo..." 重复 100 次）并读回校验，然后扫描根目录并打印文件和文件夹名称，最后卸载文件系统。该示例使用 XUC0 控制器及其内部 USB 1.1 PHY，工作在全速模式（phy_type = USB_PHY_INNER, speed = USB_FS_SPEED）。

测试步骤
----------

.. code-block:: text

    1) 构建工程，构建通过后将镜像下载到目标芯片。
    2) 打开 PC 上的串口终端，配置串口参数（115200 波特率、8 位数据位、
       1 位停止位、无校验）并打开串口。
    3) 将 U 盘（FAT16/FAT32 分区）插入开发板的 XUC0 主机端口
       （中间也可以接一个 USB 集线器）。
    4) 复位芯片，或者在调试器下运行程序。
    5) 等待 USB 主机完成对 U 盘的枚举，文件系统挂载成功时串口打印
       "FATFS cherryusb mount succeeded!"。
    6) 挂载成功后，串口先打印
       "write success, write len:2500"，然后打印 "test fatfs read" 和
       "read success, read len:2500"，接着打印 "Direcotry Path: /" 以及
       根目录下的文件和文件夹名称。
    7) 将 U 盘插入 PC，可以在根目录下找到 cherryusb_msc_test.txt，其内容为
       "cherryusb fatfs demo..." 重复 100 次。
    8) 测试完成后文件系统会自动卸载，拔出 U 盘后重新插入即可再次运行测试。
    9) 如果 U 盘分区不是 FAT16/FAT32，串口会打印
       "FATFS cherryusb mount fail"，请在 PC 上将 U 盘格式化为 FAT16/FAT32 后
       重试（代码中的自动格式化流程已被注释掉）。

测试结果
-----------

串口打印 "FATFS cherryusb mount succeeded!"、2500 字节的写入和读取长度、根目录路径 "/" 以及根目录下的文件名 cherryusb_msc_test.txt，随后卸载文件系统。在 U 盘上创建的测试文件可以在 PC 上打开，其内容与写入的测试数据一致。

IO 连接信息
-------------------------

.. code-block:: text

    XUC0 主机端口（内部 USB1.1 PHY，全速）  <->  带 FAT16/FAT32 分区的 U 盘
    （中间也可以接一个 USB 集线器）
    UART（115200 波特率、8 位数据位、1 位停止位、无校验）  <->  PC 串口终端
