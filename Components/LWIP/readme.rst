.. _design_components_lwip:

LwIP
====

``Components/LwIP`` 包含 lwIP **2.1.2** （正式版本号见
``src/include/lwip/init.h``），带有上游源码树（``src/api``、``src/core``、
``src/core/ipv4``、``src/core/ipv6``、``src/netif``、``src/netif/ppp``、
``src/apps/lwiperf``）、文档和测试。其 ``build.mk``：

* 定义 ``MIDDLEWARE_LWIP := $(NUCLEI_SDK_MIDDLEWARE)/LwIP``。
* 添加头文件目录：``src/include/ipv4``、``src/include/netif``、
  ``src/include/posix``、``src/include/posix/sys``、``src/include/lwip``、
  ``src/include`` 和 ``src/include/apps/lwiperf``。
* 添加源码目录：组件根目录、``src/api``、``src/core``、``src/core/ipv4``、
  ``src/core/ipv6``、``src/netif``、``src/netif/ppp`` 和
  ``src/apps/lwiperf``。

与 FatFs 类似，lwIP 需要应用提供配置和移植层：

* ``lwipopts.h`` — lwIP 选项（在应用或其移植目录中提供）。
* ``cc.h`` 及架构支持头文件，以及网络接口驱动（例如使用 XEC_GEN2 的
  ``ethernetif.c``）。
* 使用 OS API 时可选提供 ``sys_arch.h`` / ``sys_arch.c``。

``soc_test_cases/t0_core0/XEC_GEN2/xec_gen21/`` 下的参考测试用例：

* ``udp_send_lwip`` — ``MIDDLEWARE += LWIP``，``COMMON_FLAGS := -Os``；该用例
  目录包含 ``lwip.h``/``udp_demo.c``，并使用了
  ``../port/baremetal/arch`` 下的移植层，其中包含 ``cc.h``、``lwipopts.h``、
  ``sys_arch.h``、``ethernetif.c`` 和 ``sys_arch.c``。

在区分大小写的文件系统上构建时，请在 ``MIDDLEWARE`` 中使用准确的目录名
``LwIP``。
