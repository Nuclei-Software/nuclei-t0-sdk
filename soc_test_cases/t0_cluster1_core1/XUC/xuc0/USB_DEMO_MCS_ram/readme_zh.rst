.. _ctest_t0_cluster1_core1_xuc_xuc0_usb_demo_mcs_ram_zh:

USB_DEMO_MCS_ram
================

功能描述
--------------------

该示例演示一个 MSC（大容量存储）设备。磁盘在 RAM 中模拟（64 个块 x 512 字节，FAT12 文件系统，卷标 "NUCLEI MSC"），根目录中包含一个文件 README.TXT，其内容为 "This is CherryUSB's MassStorage Class demo."。该示例不使用真实的存储设备，因此 PC 写入的数据仅保存在 RAM 中。该示例使用 XUC0 控制器及其内部 USB 1.1 PHY，工作在全速模式（phy_type = USB_PHY_INNER, speed = USB_FS_SPEED）。

测试步骤
----------

.. code-block:: text

    1) 构建工程，构建通过后将镜像下载到目标芯片。
    2) 打开 PC 上的串口终端，配置串口参数（115200 波特率、8 位数据位、
       1 位停止位、无校验）并打开串口。
    3) 复位芯片，或者在调试器下运行程序。
    4) 等待 USB 设备枚举完成。
    5) 枚举成功后，设备即可被访问。
    6) PC 上可以识别出一个 U 盘，打开该 U 盘，其中有一个 txt 文件，
       该文件可以被打开和修改。

测试结果
-----------

PC 上显示一个可移动磁盘，根目录下的 README.TXT 文件可以被打开，其内容为 "This is CherryUSB's MassStorage Class demo."，该文件可以被修改。修改内容保存在 RAM 磁盘中，芯片复位后会丢失。

IO 连接信息
-------------------------

.. code-block:: text

    XUC0 设备端口（内部 USB1.1 PHY，全速）  <->  PC USB 主机端口
    UART（115200 波特率、8 位数据位、1 位停止位、无校验）  <->  PC 串口终端
