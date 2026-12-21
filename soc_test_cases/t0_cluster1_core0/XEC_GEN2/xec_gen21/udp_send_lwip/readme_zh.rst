.. _ctest_t0_cluster1_core0_xec_gen2_xec_gen21_udp_send_lwip_zh:

udp_send_lwip
=============

功能描述
--------------------

该示例演示如何在 XEC_GEN2 以太网 MAC 上使用位于
``../port/baremetal/arch`` 下的裸机 lwIP 移植层。XEC_GEN21 配置为
1000M 全双工 GMII 模式，PHY 通过 clause 22 方式访问。网络接口初始化
完成后，示例创建 UDP PCB，绑定本地端口 8089，发送一段演示数据，并将
收到的每个 UDP 数据报回显给发送方。单板默认 IP 地址为 192.168.200.10
（子网掩码 255.255.255.0），示例将演示数据发送到主机地址
192.168.200.5:8089。

主机配置
------------------

该示例需要一台主机 PC（上位机）进行测试。请将主机有线网卡配置为与单板同一子网的静态 IP，例如：

.. code-block:: text

    IP address : 192.168.200.5
    Netmask    : 255.255.255.0

关闭主机防火墙或放行 UDP 端口 8089，并确保网络中其他设备未使用
192.168.200.5 或 192.168.200.10。

测试步骤
----------

.. code-block:: text

    1) 编译工程，编译通过后将镜像下载到目标芯片。
    2) 使用相同的链路设置，将 XEC_GEN21 以太网口连接到主机 PC 的以太网口。
    3) 将主机 PC 的 IP 地址配置为 192.168.200.5/24，并打开 UDP 端口 8089。
    4) 在 PC 上打开串口终端，配置串口参数（115200 波特率、8 位数据位、
       1 位停止位、无校验）并打开串口。
    5) 复位芯片，或在调试器下运行程序。
    6) 等待日志打印 "phy link ok ..." 和
       "udp_demo_test:connect ok"。
    7) 使用绑定到 192.168.200.5:8089 的主机 UDP 测试工具向
       192.168.200.10:8089 发送 UDP 数据，收到的数据会被回显给主机。

测试结果
-----------

日志打印 "xec config start"、"wait phy link ..."、"phy link ok ..." 以及
"udp_demo_test:connect ok"。主机发送的 UDP 数据会以相同内容回显。

IO 连接信息
-------------------------

.. code-block:: text

    XEC_GEN21 GMII/MDIO (1000M full duplex)  <->  host PC Ethernet port
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
