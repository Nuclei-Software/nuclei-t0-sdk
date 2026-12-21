# Nuclei AI SDK 使用评估指南

Nuclei AI SDK 是一个软件包，它在 Nuclei-SDK 基础上集成了 tflite-micro 第三方组件，并利用 NACC 硬件加速器对 AI 推理算子进行加速，帮助用户快速、便捷地完成 tflite 模型的部署与评估。

[TOC]

## 1 Nuclei AI SDK 整体框架

Nuclei AI SDK 基于Nuclei-SDK集成了 `tflite-micro` 第三方组件以及NACC驱动，方便用户快速部署tflite模型，并且使用NACC加速器对AI推理过程进行硬件加速，整体框架如下图所示：



![](images/nuclei-ai-sdk-frame.png)



**组件简介：**

**注意：**本文档只进行尽量精简的描述，如果有兴趣可以点击链接进行进行深入了解，一般不需要关注。

Nuclei AI SDK 集成了如下组件：

* Nuclei-SDK： 是软件包是基础，环境搭建以及运行可以参考：https://github.com/Nuclei-Software/nuclei-sdk 

* TFLite-micro：作为第三方组件集成到nuclei-sdk，可以参考：https://github.com/Nuclei-Software/npk-tflm

* NMSIS NN Library：基于 CMSIS-NN 进行深度 P/V 扩展优化，可以参考：https://github.com/Nuclei-Software/NMSIS/tree/master/NMSIS/NN

* Nuclei AI Models：包含了常见的量化后的AI推理模型，可以参考：https://github.com/Nuclei-Software/nuclei-ai-models



**nuclei-aisdk差异部分：**

如下，仅列出 nuclei-aisdk 相比 nuclei-sdk 新增的部分：

~~~sh
nuclei-aisdk#
.
|-- Components
|   |-- tflm
|       |-- doc           # 《Nuclei AI SDK 使用评估指南》 与 《tflite-tools 使用详细说明》
|       |-- examples      # 提供数十个模型示例
|       |-- libnacc       # 调用nacc驱动API加速tflite 算子，采用了分层设计，libnacc提供算子接口，调用驱动层API
|       |-- tensorflow    # tflite-micro框架层
|       |-- tflite-tools  # 提供tflite的工具，可以用来进行计算模型所需内存大小、算子融合等功能
|-- NMSIS
|   |-- NN                # NN库（当一些算子NACC不支持时可使用NMSIS NN库加速）
|-- SoC
|   |-- evalsoc
|   |-- ns_core0          # 子系统
|       |-- Common        # NACC 驱动
|-- setup.bat             # 工具链安装，环境搭建等，可以参考 https://github.com/Nuclei-Software/nuclei-sdk 
|-- setup.ps1
|-- setup.sh
|-- soc_test_cases       
|   |-- ns_core0
|       |-- NACC         # Nacc 单个算子的测试用例，可用于仿真测试

~~~

**集成相关：**

集成时需要关注如下几个组件：

* `Components/tflm`  文件夹；
* `SoC` 下的`ns_nacc.c/ns_nacc.h` 驱动文件；
* `soc_test_cases/ns_core0/NACC` 单元测试用例



其中，`tflm` 作为第三方组件放置在`nuclei-aisdk/Components` 路径下，包含了如下组件：

* 文档：`tflm/doc/Nuclei_NACC_SDK_Evaluation_Guide` 也即本份《Nuclei AI SDK 使用评估指南》
* 模型示例：`tflm/examples` 提供数十个模型示例
* NACC算子库：`tflm/libnacc`调用nacc驱动API加速tflite 算子
* 框架层：`tflite-micro`框架层，来自上游[tflite-micro](https://github.com/tensorflow/tflite-micro.git)
* 工具：`tflm/tflite-tools`提供tflite的工具，细节可参考：`tflm/doc/Tflite_Tools_Detail_Guide.md`

## 2 NACC支持算子列表

NACC是芯来科技推出的Micro-NPU IP，专为RISC-V架构下的端侧智能场景设计。

细节可以参考：[芯来科技发布Micro-NPU，打造高能效RISC-V端侧AI加速引擎](https://www.nucleisys.com/newsdetail.php?id=414)，更新的硬件版本以及对应的NACC spec请联系芯来AE。

v1.0.4版本支持如下算子（默认支持int8，支持int16版本需要硬件专门配置，并且软件需要配置`NACC_SUPPORT_INT16`宏）

| 支持的算子列表 |   int8   | int16    |
| -------------- | ---- | ---- |
| conv2d | Y | Y |
| depthconv | Y | Y |
| max pool | Y | Y |
| avg pool | Y | Y |
| fullyconnect | Y | Y |
| element-add | Y | Y |
| element-mul | Y | Y |
| element-sub | Y | Y |
| logistic | N（但支持 scalar LUT） | N |
| softmax | N（但支持 scalar LUT） | N |
| reshape | Y | Y |
| leaky_relu |N（但支持 scalar LUT）| N |

v1.0.4版本还支持一些算子融合（算子融合需要硬件+软件支持），可以更进一步加速：

| 支持的算子列表                              | int8 | int16 | 代码中需要注册自定义算子 |
| --------------------------------------------- | ---- | ----- | ----- |
| pad+conv2d                                    | Y    | N     | `op_resolver.AddCustom("PAD_CONV_2D", tflite::micro::Register_PAD_CONV_2D());` |
| pad+depthconv2d                               | Y    | N     | `op_resolver.AddCustom("PAD_DEPTHWISE_CONV_2D", tflite::micro::Register_PAD_DEPTHWISE_CONV_2D());` |
| pad+max/avg pool                              | Y    | N     | `op_resolver.AddCustom("PAD_MAX_POOL_2D", tflite::micro::Register_PAD_MAX_POOL_2D())`<br />`op_resolver.AddCustom("PAD_AVERAGE_POOL_2D", tflite::micro::Register_PAD_AVERAGE_POOL_2D()` |
| transpose chain | Y | N | NA |
## 3 模型部署：以 yoloface人脸检测模型作示例

yoloface-50k 模型可实现人脸检测功能，下面以 yoloface-50k 模型为例，完整演示了模型部署流程，并基于 Nuclei NACC 获得显著的推理加速效果。

### 3.1 模型训练

模型的训练使用的上游工具，无论采用PTQ还是QAT量化，最后能量成 int8/int16 格式的tflite模型就可以部署（推荐int8 tflite模型），也可以下载网上现有的模型进行部署。

下载`yoloface-50k`模型，已经量化成`int8 tflite`格式：https://github.com/imuncle/yoloface-50k

这个模型在STM32上运行的效果见链接：https://www.bilibili.com/video/BV1FL411u72p/?vd_source=fc6f5633e40abd8df9c7c90d89951ce0

这个模型已经放到`Nuclei AI SDK`中了，人脸检测模型文件见：

~~~sh
Components/tflm/examples/yoloface-50k/pretrained_models/yoloface_int8.tflite
~~~

**注意：**

1. Nuclei AI SDK 集成了 tflite-micro 框架，只支持量化的tflite模型（ int8/int16 格式的tflite模型）

2. 建议使用`tensorflow`来训练量化模型，如果有`onnx`格式或`pytorch`格式模型，也可以使用`tflite-tools`工具进行转换（见tflite工具）。



   另外，可以参考一个 mnist 示例，包括了训练模型，模型转换及量化，以及部署到nuclei-sdk的整个流程：https://github.com/Nuclei-Software/npk-tflm/wiki/Tflm%E6%96%B0%E5%A2%9Emnist%E7%94%A8%E4%BE%8B




### 3.2 查看量化后的模型

使用https://netron.app/ 打开[yoloface_int8.tflite](https://github.com/imuncle/yoloface-50k/blob/main/tflite/yoloface_int8.tflite) （截取部分）

![image-20230724155049057](images/yoloface-50k-tflite.png)

### 3.3 评估量化后的模型

~~~sh
# 使用仓库中 tflite_prediction.py
$ cd Components/tflm/examples/yoloface-50k/script
$ python3 tflite_prediction.py
~~~

测试结果如下，打印表示检测框在图像的位置：

~~~sh
[0.95193076, 0.9757967]
[ 80 122 151 237]
[177  90 248 191]
Show in result.jpg
~~~



处理前example.jpg：

![image-20231227141248008](images/example.png)

处理后result.jpg：

![image-20231227141317000](images/example_yolo_o.png)

在人脸画框标记，可见实现了人脸检测的功能。

下一步将上述模型序列化，部署在tflm框架上。

### 3.4 部署模型

**注意：**

我们可以使用 `tflite-tools`工具来迅速帮助部署量化好的`tflite`模型，见5.2.4 节。这里我们简述手动部署的步骤：

**step1：将yoloface模型序列化**

使用linux的`xxd`工具可以将模型转化为16进制数组。

```sh
$ xxd -i yoloface_int8.tflite > yoloface_int8_model.cc
```

得到了模型的16进制数组，如下：

```c
unsigned char ___pretrained_models_yoloface_int8_tflite[] = {
  0x20, 0x00, 0x00, 0x00, 0x54, 0x46, 0x4c, 0x33, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x12, 0x00, 0x1c, 0x00, 0x18, 0x00, 0x14, 0x00, 0x10, 0x00,
  0x0c, 0x00, 0x08, 0x00, 0x00, 0x00, 0x04, 0x00, 0x12, 0x00, 0x00, 0x00,
  0x18, 0x00, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x68, 0x31, 0x00, 0x00,
  0x78, 0x31, 0x00, 0x00, 0x3c, 0xc0, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
  0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x0c, 0x00,
  0x08, 0x00, 0x04, 0x00, 0x08, 0x00, 0x00, 0x00, 0x66, 0x00, 0x00, 0x00,
  ...
}
unsigned int ___pretrained_models_yoloface_int8_tflite_len = 49472;
```

**step2：搭建tflm工程**

Nuclei NACC SDK 已经集成了npk-tflm，放置在`Components/tflm`下。

如果对这一步的细节感兴趣，可参考：npk-tflm 项目的[README.md](https://github.com/Nuclei-Software/npk-tflm/blob/main/README.md) , 其中讲述了nuclei-sdk如何集成tflm组件。

**step3：编写推理代码**

编写模型的推理代码`yoloface_test.cc`与`Makefile`，yoloface模型的推理代码见：

~~~log
Components/tflm/examples/yoloface-50k/src
~~~

可参考`Nuclei AI Models`项目的[README.md](https://github.com/Nuclei-Software/nuclei-ai-models/blob/develop/README_zh.md), 其中讲述了如何注册算子以及编写Makefile



## 4 上板测试

### 4.1 环境准备，硬件连通测试，以及上板测试

**step1：准备工具链并设置工具链路径**

提供 vscode + 命令行方式，和 Nuclei studio IDE 这两种方式建立工程。

* **vscode 命令行方式**

Windows 或者linux系统中安装nuclei 工具链，建议使用最新工具链。

https://www.nucleisys.com/download.php

**注意：**如果Windows环境安装过Nuclei studio IDE，也可以直接使用Nuclei studio 提供的工具链。

执行脚本设置工具链路径:

windows 下载window版本工具链，使用  `nuclei-aisdk/setup.bat` 设置工具链路径（需修改脚本中的工具链路径，如：`set NUCLEI_TOOL_ROOT=D:\NucleiStudio\toolchain`）

Ubuntus 下载linux版本工具链，使用 `nuclei-aisdk/setup.sh` 设置工具链路径（需修改脚本中的工具链路径）

命令行基本操作可以参考：https://github.com/Nuclei-Software/nuclei-sdk 



* **Nuclei studio IDE方式**

同时提供Nuclei studio IDE 导入方式.

导入步骤如下：

* 点击 `Nuclei Package Management` 按钮-> `import nuclei-aisdk.zip` 将SDK 包导入，然后创建工程。

* 创建工程的步骤：select File --> New --> New Nuclei RISC-V C/C++ Project，然后选择 NS_CORE0 对应的sdk包版本，创建用例时，可以用`keywords 选则 ai` 的筛选器筛选用例。

细节可以查看 IDE安装目录下《NucleiStudio_User_Guide.pdf》中的**NPK Package Management** 相关章节。

关于 Nuclei studio IDE 怎么下载elf 都可以参考 IDE安装目录下《NucleiStudio_User_Guide.pdf》，下面只以 vscode 命令行方式进行说明。



**step2：连接板子，测试板子是否连通**

连接好板子，上电。

**注意：**芯来寄出的板子，其FPGA大多已经固化mcs，上电即可进行后续测试。如果希望换bit或者重新烧写新bit，需要使用`vivado`工具烧写。

板子连线示意图：

![](images/ku060_connect_pic.png)

运行openocd 连接板子看是否连通。  

以 windows 系统为例：

执行 run_openocd_nacc 文件夹中的 run_openocd.bat 脚本，出现如下打印('Info : Listening on port ')表示板子连接openocd 成功。

连接 openocd 有几个注意事项：

**1. 注意修改run_openocd.bat中工具链的路径**

**2. 烧写完mcs 固件，FPGA板子需要重启，并且xlinx FPGA 下载器需要断开连接，否则可能因端口冲突导致openocd连不上； 下载bit固件则不需要断开xlinx FPGA 下载器**

**3. 这一步只是用来测试板子连通状况，测试OK需要关闭这个openocd端口，避免端口产生冲突**

~~~
请按任意键继续. . . Open On-Chip Debugger 0.11.0+dev-02400-g1dac85c02 (2024-06-26-07:36)
Licensed under GNU GPL v2
For bug reports, read
        http://openocd.org/doc/doxygen/bugs.html
0
DEPRECATED! use 'adapter speed' not 'adapter_khz'
DEPRECATED! use 'adapter driver' not 'interface'
DEPRECATED! use 'ftdi vid_pid' not 'ftdi_vid_pid'
DEPRECATED! use 'ftdi nscan1_mode' not 'ftdi_nscan1_mode'
DEPRECATED! use 'ftdi layout_init' not 'ftdi_layout_init'
DEPRECATED! use 'ftdi layout_signal' not 'ftdi_layout_signal'
Info : libusb_open() failed with LIBUSB_ERROR_NOT_FOUND
Info : no device found, trying D2xx driver
Info : D2xx device count: 2
Info : Connecting to "(null)" using D2xx mode...
Info : clock speed 1000 kHz
Info : JTAG tap: riscv0.cpu tap/device found: 0x10300a6d (mfg: 0x536 (Nuclei System Technology Co Ltd), part: 0x0300, ver: 0x1)
Info : [riscv0.cpu] datacount=4 progbufsize=2
Info : coreid=0, nuclei debug map reg 00: 0x0, 16: 0x0, 32: 0x0
Info : Examined RISC-V core; found 1 harts
Info :  hart 0: XLEN=32, misa=0x4014912d
[riscv0.cpu] Target successfully examined.
Info : starting gdb server for riscv0.cpu on 3333
Info : Listening on port 3333 for gdb connections
Info : Valid NUSPI on device Nuclei SoC SPI Flash at address 0x20000000 with spictrl regbase at 0x11040000
Info : Nuclei SPI controller version 0x00010207
Info : Found flash device 'win w25q256fv/jv' (ID 0x001940ef)
cleared protection for sectors 0 through 511 on flash bank 0

Info : Listening on port 6666 for tcl connections
Info : Listening on port 4444 for telnet connections
~~~

**step3：打开串口工具**

打开串口助手，选好串口号，波特率设置为`115200 bps/s`

**step4：编译并下载可执行程序**

可以本地下载（板子是连在本地电脑）与远程下载（板子是连在远程电脑）

* 本地模式：本地编译并下载elf

如果是SDK与板子都在本地电脑上，可以如下操作：

**注意：本地下载会使用gdb管道模式自动打开openocd端口，所以需要关闭步骤2中打开的openocd端口，否则端口会产生冲突**

~~~sh
$ cd Components/tflm/examples/yoloface-50k/src
# DOWNLOAD 表示下载模式，可以选择ilm/sram/flash/ddr等下载方式，具体看硬件配置
# STDCLIB=newlib_full 支持打印长整形，浮点等
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr clean 
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr upload
~~~

在串口中，有如下打印：

~~~log
Nuclei SDK Build Time: Aug 18 2026, 19:06:45
Download Mode: DDR
CPU Frequency 32000593 Hz
CPU HartID: 0
Benchmark initialized
CSV, yoloface-50k, 14587468
x_min: 80, y_min: 122, x_max: 151, y_max: 237, prediction = 0.95
x_min: 177, y_min: 89, x_max: 248, y_max: 189, prediction = 0.97
Compare Pass
~~~

表示推理总cycle数为：14401859，检测到两个人脸框。

* 远程模式：远程下载elf

如果是板子连接在远程电脑上，可以如下操作：

按照步骤2，将 `run_openocd_nacc` 文件夹拷贝到远程Windows电脑上，运行 `run_openocd.bat` 脚本打开的远程openocd端口，如果是Linux 电脑需要调整命令。

在本地电脑上编译并upload，注意GDBREMOT字段需要填写远程电脑的ip地址：

~~~sh
$ cd Components/tflm/examples/yoloface-50k/src
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr GDBREMOTE="xx.xx.xx.xx:3333" clean 
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr GDBREMOTE="xx.xx.xx.xx:3333" upload
~~~

### 4.2  使用 Nuclei NACC 加速  

**NACC支持的算子加速:**

我们提供nacc加速器功能，实现了一些的加速，见NACC算子列表，其软件实现见：

~~~sh
nuclei-aisdk/Components/tflm/libnacc
~~~

Makefile中设置了宏开关，设置 `USE_NACC_ALT= 1`, 表示使用nacc加速，否则使用CPU计算，Makefile片段如下：

~~~makefile
TARGET = yoloface-50k

NUCLEI_SDK_ROOT ?= ../../../../../

# set REBUILD_TFLM = 0 means use tflm static library, now just support n300f
# set REBUILD_TFLM = 1 means compile tflm by source which will cost a lot of time
REBUILD_TFLM ?= 1

# if USE_NACC_ALT = 1, means use NACC accelerate, else use CPU
USE_NACC_ALT ?= 1
SOC ?= ns_core0
CORE ?= n300fd
...

include $(NUCLEI_SDK_ROOT)/Components/tflm/examples/Makefile.common
~~~

**配置多核：**

如果硬件是nacc多核，可以设置`nuclei-aisdk/Components/tflm/Makefile.common`中的`BASIC_BROADCAST_NUM` 字段。例如设置`NACC_DEFINES += -DBASIC_BROADCAST_NUM=3`表示4 core NACC

另外，配置文件中还有其它特性的开关，如下：

~~~Makefile
# if USE_NACC_ALT = 1, means use NACC accelerate, else use NMSIS(CPU)
ifeq ($(USE_NACC_ALT),1)
NACC_DEFINES := -DUSE_NACC
endif

# You Can configure separately whether these features work or not
ifeq ($(USE_NACC_ALT),1)
NACC_DEFINES += -DNACC_CONV_ALT
NACC_DEFINES += -DNACC_DEPTH_CONV_ALT
NACC_DEFINES += -DNACC_MAXPOOL_ALT
NACC_DEFINES += -DNACC_AVGPOOL_ALT
NACC_DEFINES += -DNACC_ELEMENT_ADD_ALT
NACC_DEFINES += -DNACC_ELEMENT_MUL_ALT
NACC_DEFINES += -DNACC_FULLYCONNECT_ALT
NACC_DEFINES += -DNACC_ELEMENT_SUB_ALT
NACC_DEFINES += -DNACC_RESHAPE_ALT
endif

# FUSED Operator feature
ifeq ($(USE_NACC_ALT),1)
NACC_DEFINES += -DNACC_FUSED_PAD_CONV2D_SILU_ALT
endif

# BASIC_BROADCAST_NUM should be 0 1 3 7 15 31, actual num is (broadcast_num + 1)
NACC_DEFINES += -DBASIC_BROADCAST_NUM=0

# Enable NACC_SUPPORT_INT16 if it is support by Nacc
NACC_DEFINES += -DNACC_SUPPORT_INT16

# The softmax and logistic operators offer a scalar lookup method,
# which means that even if NACC does not support hardware acceleration for these operators,
# the scalar lookup method can still be used for acceleration.
SCALAR_LUT_DEFINES := -DSCALAR_SOFTMAX_LUT \
                      -DSCALAR_LOGISTIC_LUT
~~~



**上板测试NACC加速:**

Makefile中设置 `USE_NACC_ALT=1`（或者命令行传入），使用nacc加速，下载 elf 测试：

~~~sh
$ cd Components/tflm/examples/yoloface-50k/src
# DOWNLOAD 表示下载模式，可以选择ilm/sram/flash/ddr等下载方式，具体看硬件配置
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 clean 
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 upload
~~~

串口中有如下打印：

~~~log
Nuclei SDK Build Time: Aug 18 2026, 19:05:42
Download Mode: DDR
CPU Frequency 32000638 Hz
CPU HartID: 0
Benchmark initialized
CSV, yoloface-50k, 1856203
x_min: 80, y_min: 122, x_max: 151, y_max: 237, prediction = 0.95
x_min: 177, y_min: 89, x_max: 248, y_max: 189, prediction = 0.97
Compare Pass
~~~

与上述没有nacc加速对比，可见 nacc整体提升  14587468 / 1856203 = 7.85 倍

**补充说明：**yoloface模型模型大小50k，经过极致优化，导致模型中算子尺寸较少，nacc加速效果不明显，如果使用一些稍大的模型，nacc提升效果将会更好



### 4.3  制作 tfflite-micro 静态库

在编译用例时，有可能碰到如下两个问题：

* 问题1：由于tflm库较大，每次源码编译比较耗时
* 问题2：在Windows平台上可能遇到执行时因命令行参数过长而失败，触发了 `make (e=87)`的错误，其原因是：tflm库源文件太多，而Windows 的 `CreateProcess` API 对单条命令行的长度有硬性限制（通常为 32767 个字符）

**解决方法：**

可以制作tflm静态库解决这个问题，Nuclei AI SDK 在`Components/tflm/tensorflow`放置了预编译的tflm静态库，适配的march为`rv32imafc`（也即n300f，n600f，n900f 都可以用）：

* `libtensorflow-microlite_nacc_n300f.a`， 启用nacc加速的tflm库
* `libtensorflow-microlite_ref_n300f.a`， 使用cpu 运行的tflm库

如果项目的march不是`rv32imafc`，可以先采用源码编译，再制作对应的静态库方便后续使用，建议在Linux环境中制作好静态库然后拷贝到Windows环境使用。

源码编译：

~~~sh
# 制作nacc加速的tflm库, REBUILD_TFLM=1 表示源码编译，USE_NACC_ALT=1表示启用nacc加速，编译nacc版本

$ cd Components/tflm/examples/yoloface-50k/src
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr REBUILD_TFLM=1 USE_NACC_ALT=1 clean 
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr REBUILD_TFLM=1 USE_NACC_ALT=1 all -j$(nproc)

# 制作CPU运行的tflm库，REBUILD_TFLM=1 表示源码编译，USE_NACC_ALT=0表示不启用nacc加速，编译ref版本
$ cd Components/tflm/examples/yoloface-50k/src
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr REBUILD_TFLM=1 USE_NACC_ALT=0 clean 
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr REBUILD_TFLM=1 USE_NACC_ALT=0 all -j$(nproc)
~~~

制作静态库：

上一步源码编译后，在这样在`tflm/tensorflow`生成许多`.o`目标文件，将这些目标文件打包就得到了静态库，命令见`Components/tflm/tensorflow/create_lib.sh`，要注意库的名字与自己的CORE名字一致（通过Makefile.common 查看匹配规则）：

~~~sh
$ find . -name "*.o" -exec riscv64-unknown-linux-gnu-strip --strip-debug {} \; -exec riscv64-unknown-linux-gnu-ar rcs libtensorflow-microlite_xxx_xxx.a {} +
~~~



## 5 维测工具

以下讲述常用的debug方法与`tflite-tools`工具。

### 5.1 打印每个算子的耗时

有的时候我们希望知道某个算子使用 NACC 的加速比，我们可以分层统计算子的cycle数，也可以统计算子整体cycle数，这是利用`tflm`原生的`micro_profiler`机制。

以mnist为例(mnist 模型层数较少)，要添加相关profiler代码（用例中用`DEBUG_CYCLE` 宏包裹）：

修改代码：

~~~c
// Components/tflm/examples/mnist/src/mnist_test.cc

// 包含头文件
#include "tensorflow/lite/micro/micro_profiler.h"

#ifdef DEBUG_CYCLE
  tflite::MicroProfilerInterface* profiler = &mnist::profiler;
#else
  tflite::MicroProfilerInterface* profiler = nullptr;
#endif
  static tflite::MicroInterpreter static_interpreter(
      mnist::model, op_resolver, mnist::tensor_arena, mnist::kTensorArenaSize,
      nullptr, profiler);
  mnist::interpreter = &static_interpreter;

// 打印结果
#ifdef DEBUG_CYCLE
  mnist::profiler.LogTicksPerTagCsv(); // 统计算子整体cycle数
  //mnist::profiler.LogCsv();          // 分层统计算子的cycle数
#endif
~~~

修改Makefile，添加`-DDEBUG_CYCLE`

~~~makefile
COMMON_FLAGS := -O3 -DDEBUG_CYCLE
~~~

编译并上板测试。

**统计算子整体cycle数：调用`profiler.LogTicksPerTagCsv();`**

~~~log
CSV, minist-test, 424700
Predict result is 5, precision: 0.929688
Compare Pass
"Unique Tag","Total ticks across all events with that tag."
QUANTIZE, 8891
CONV_2D, 145749
DEPTHWISE_CONV_2D, 25220
MEAN, 224591
FULLY_CONNECTED, 6820
SOFTMAX, 4552
DEQUANTIZE, 5896
"total number of ticks", 421719
~~~

**分层统计算子的cycle数：调用`profiler.LogCsv();`**

~~~log
CSV, minist-test, 424781
Predict result is 5, precision: 0.929688
Compare Pass
"Event","Tag","Ticks"
0,QUANTIZE,8856
1,CONV_2D,63862
2,DEPTHWISE_CONV_2D,15678
3,CONV_2D,70164
4,DEPTHWISE_CONV_2D,9651
5,CONV_2D,11708
6,MEAN,224803
7,FULLY_CONNECTED,6883
8,SOFTMAX,4552
9,DEQUANTIZE,5727
~~~



### 5.2 使用 tflite-tools 工具

`tflite-tools`可以用来统计模型的算力，占用峰值内存，进行算子融合等功能，其常用命令手册参考`tflm/tflite-tools`文件夹下的[README](../tflite-tools/README.md)。

**注意：** `tflite-tools`工具在Ubuntu linux环境测试PASS， 因为涉及到依赖库，所以不保证Windows环境工作正常。

使用`tflite-tools`工具先要安装依赖：

~~~sh
$ cd Components/tflm/tflite-tools 
$ python3 -m venv venv
$ source venv/bin/activate
$ pip install -r requirements.txt
~~~



#### 5.2.1 统计模型算力以及峰值内存

如下统计reset50 int8模型的算力以及峰值内存

~~~shell
$ cd Components/tflm
$ python3 tflite-tools/tflite_cli.py analyze -i examples/resnet50v2/pretrained_models/resnet50_v2_224_int8.tflite
~~~

打印为：

~~~log
Current peak memory usage: 2667520 Bytes
Total MACs: 3493645312 macs, Equivalent Operations: 6987.29 MOPs
~~~

可见这个`resnet50_v2_224_int8.tflite`模型的算力为6987.29 MOPs，其峰值内存为2408448 B，这个值就是 `tensor_arena[]`的所需的最小空间大小。

~~~c
namespace resnet50 {
  const tflite::Model* model = nullptr;
  tflite::MicroInterpreter* interpreter = nullptr;
  TfLiteTensor* input = nullptr;
  // An area of memory to use for input, output, and intermediate arrays.
  constexpr int kTensorArenaSize = 2667520;
  static uint8_t tensor_arena[kTensorArenaSize];
}  // namespace
~~~

**注意：**工程中内存的占用情况如下：

* 模型权重，其大小为tflite模型的大小，不占用`tensor_arena[]`空间，假如模型权重放到`flash`中，NACC直接从`flash`中搬运
* `tensor_arena[]` 包含了输入输出tensor以及TFLM元数据，另外还有模型用到了申请 scratch 的算子

想要静态统计所需内存的最小值(即`kTensorArenaSize`)是很困难的，有如下几个方法：

1. 使用`tflite-tools/tflite_cli.py` 工具统计，有些偏差

2. 在代码设置`kTensorArenaSize`一个足够大的值，然后调用如下函数获取

   ~~~sh
     size_t needed_size = yoloface::interpreter->arena_used_bytes();
     printf("Exact Arena Needed: %d bytes\n", needed_size);
   ~~~

3. 在代码中设置`kTensorArenaSize` 一个较小的值，然后通过日志中的报错反馈来修正，例如下例，缺多少空间那么就补上，那么可以设置 `kTensorArenaSize`+ 4362620 (missing 值) 

   ~~~log
   Failed to resize buffer. Requested: 5198544, available 835924, missing: 4362620
   ~~~

#### 5.2.2 算子融合

将算子融合(需硬件支持，支持列表见第2节)，实际是减少了算子个数，这样可以减少NACC搬运数据时间。

目前支持几种融合方式见`Components/tflm/tflite-tools/tflite_fuse.py` 中的`FUSE_PATTERNS`列表，添加其它融合需要硬件支持，并且要在`tflm`框架注册自定义算子。

以yolov8n为例，进行算子融合，主要是融合`pad+conv2d`这种模式

**step1：** 执行`tflite-tools`脚本对tflite模型进行算子融合

~~~sh
$ cd Components/tflm
$ python3 tflite-tools/tflite_cli.py fuse -i examples/yolov8n/pretrained_models/yolov8n_256_quant_pc_uf_od_coco-person.tflite -o yolov8n_256_quant_pc_uf_od_coco-person_pad_conv2d.tflite -p all
~~~

生成了融合后的模型，可以用 [Netron](https://netron.app/) 进行查看:



![](images/yolov8n_fused.png)



**step2：** 模型部署，参考3.4节，需要手动部署（原因是工具不识别自定义算子）

**step3：** 注册算子时需要添加自定义算子，参考2节

相关用例见`tflm/examples/yolov8n_fused`，对于yolov8n模型，使用算子融合后，性能略有提高（yolov8n_fused 提升3%）

~~~c
#include "tensorflow/lite/micro/kernels/nmsis_nn/fused_pad_conv2d.h"

 static tflite::MicroMutableOpResolver<16>  op_resolver;
  TF_LITE_ASSERT(op_resolver.AddQuantize() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddPad() == kTfLiteOk);
  TF_LITE_ASSERT(op_resolver.AddConv2D() == kTfLiteOk);
  op_resolver.AddCustom("PAD_CONV_2D",
                   tflite::micro::Register_PAD_CONV_2D());  // 新增
  TF_LITE_ASSERT(op_resolver.AddLogistic() == kTfLiteOk);
  ...
~~~



#### 5.2.3 分层（layer-by-layer） 分析算子的精度

部署新模型，有时候精度与预期不符合，需要有工具分析每一层的精度，可以这么做：

![](images/layer_by_layer_debug.png)

还是以`mnist`为例，有如下步骤：

**step1: 宿主机生成golden数据：**

在宿主机使用python+tflite得到`mnist_ref_data.bin` 作为golden数据

~~~python
# Components/tflm/examples/mnist/script/tflite_prediction.py

# 添加 tflite_function 路径
import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                "../../../tflite-tools")) 

from tflite_function import dump_layer_by_layer_data

# 加载TFLite模型
# experimental_preserve_all_tensors=True 保留中间层张量，供逐层 dump 使用
interpreter = tf.lite.Interpreter(
    model_path=model_path,
    experimental_preserve_all_tensors=True,
)

# 在运行推理完成后dump_layer_by_layer_data，并生成mnist_ref_data.bin作为golden数据
interpreter.invoke()
dump_layer_by_layer_data(interpreter, model_path, "mnist_ref_data.bin")
~~~

**step2: mcu上生成测试数据：**

上板测试，得到测试数据`mnist_test_data.bin`，注意要调节`uint8_t tensor_arena[kTensorArenaSize];`大小，否则可能报空间不足。

~~~c
// Components/tflm/examples/mnist/src/mnist_test.cc

// 包含头文件
#ifdef DEBUG_LAYER_BY_LAYER
#include "utils.h"
#endif

#ifdef DEBUG_LAYER_BY_LAYER
  constexpr bool kPreserveAllTensors = true;
#else
  constexpr bool kPreserveAllTensors = false;
#endif
  static tflite::MicroInterpreter static_interpreter(
      mnist::model, op_resolver, mnist::tensor_arena, mnist::kTensorArenaSize,
      nullptr, nullptr, kPreserveAllTensors);
  mnist::interpreter = &static_interpreter;

  BENCH_START(minist-test);
  // Run the model on this input and make sure it succeeds.
  if (kTfLiteOk != mnist::interpreter->Invoke()) {
    MicroPrintf("Invoke failed.");
  }
  BENCH_END(minist-test);
// 推理完成后dump数据
#ifdef DEBUG_LAYER_BY_LAYER
  TF_LITE_ENSURE_STATUS(
    tflite::DumpLayerByLayerData(*mnist::interpreter, mnist::model, "mnist_test_data.bin"));
#endif
~~~

修改Makefile，添加`-DDEBUG_LAYER_BY_LAYER`

~~~makefile
COMMON_FLAGS := -O3 -DDEBUG_LAYER_BY_LAYER
~~~

**注意：**

1. 编译时要打开SEMIHOST开关（下面命令行的`SEMIHOST=1`就是用来打开SEMIHOST开关），用来链接semihost库。
2. semihost功能需要单独启动openocd端口。见 4.1 节远程模式远程下载elf， 如果使用本地电脑可以传入本机的ip或者用localhost，见下面的命令。
3. semihost生成的bin文件存放在运行openocd脚本的位置。



运行 run_openocd.bat 脚本打开的openocd端口，然后执行如下命令，以本地测试为例，注意命令中的`SEMIHOST=1`：

~~~sh
$ cd Components/tflm/examples/mnist/src
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 SEMIHOST=1 GDBREMOTE="localhost:3333" clean 
$ make SOC=ns_core0 STDCLIB=newlib_full DOWNLOAD=ddr USE_NACC_ALT=1 SEMIHOST=1 GDBREMOTE="localhost:3333" upload
~~~

**step3: 对比数据：**

对比数据需要使用tflite-tools工具

~~~sh
$ cd Components/tflm
$ python tflite-tools/tflite_cli.py debug layer-by-layer \
         --ref mnist_ref_data.bin                        \
         --test mnist_test_data.bin                      \
         --model /path/to/st_mnist_v1_28_tfs_int8.tflite
~~~

日志打印为：

~~~log
Tensor entries: test=10, ref=10

========================================================================================================================
Layer  Operator             TensorIdx  I/O      Shape                  Dtype      MaxAbsErr      MeanAbsErr     Status
------------------------------------------------------------------------------------------------------------------------
  0    QUANTIZE             14         out      [1, 28, 28, 1]         INT8       0.000000e+00   0.000000e+00   PASS
  1    CONV_2D              15         out      [1, 14, 14, 16]        INT8       0.000000e+00   0.000000e+00   PASS
  2    DEPTHWISE_CONV_2D    16         out      [1, 14, 14, 16]        INT8       0.000000e+00   0.000000e+00   PASS
  3    CONV_2D              17         out      [1, 14, 14, 32]        INT8       0.000000e+00   0.000000e+00   PASS
  4    DEPTHWISE_CONV_2D    18         out      [1, 7, 7, 32]          INT8       0.000000e+00   0.000000e+00   PASS
  5    CONV_2D              19         out      [1, 7, 7, 64]          INT8       0.000000e+00   0.000000e+00   PASS
  6    MEAN                 20         out      [1, 64]                INT8       0.000000e+00   0.000000e+00   PASS
  7    FULLY_CONNECTED      21         out      [1, 36]                INT8       0.000000e+00   0.000000e+00   PASS
  8    SOFTMAX              22         out      [1, 36]                INT8       0.000000e+00   0.000000e+00   PASS
  9    DEQUANTIZE           23         out      [1, 36]                FLOAT32    0.000000e+00   0.000000e+00   PASS
========================================================================================================================

Summary: 10/10 layers passed
Total elements compared: 18204
Overall max absolute error: 0.000000e+00
~~~

这样我们就可以评估与宿主机的`python+tflite`相比，每一层的精度损失，是否在允许范围内。也可以用来对比MCU+CPU与MCU+NACC的测试数据，这样用来评估NACC相比CPU的实现精度。

**注意：**当前默认打印的是每一层的输出，因为比较常见上一层的输出是下一层的输入，不过我们可以通过传入参数打印每一层的输入。需要如下配置：

* python侧调用`generate_ref_data`函数请传入`with_inputs=True`
* MCU侧的代码编译时Makefile需要带上`-DDEBUG_LAYER_BY_LAYER_INPUTS`



#### 5.2.4 初步部署`.tflite` 模型

3.4 节的模型部署章节，我们给出手动部署模型的步骤，当然我们可以借助工具来加快模型部署：

~~~sh
$ python tflite_cli.py codegen -i model.tflite [-o output_dir]
~~~

**生成内容如下：**

~~~sh
model/

└── src/
  ├── Makefile               # nuclei-sdk 构建文件
  ├── model_model_data.cc/.h # 模型 C 数组
  └── model_test.cc          # 推理测试（op resolver + 随机输入 + 输出处理）
~~~



* `model_test.cc` 会解析模型的输入张量（形状与类型），填充与输入尺寸一致的伪随机数；

* 解析模型的算子，内联生成 `TF_LITE_ASSERT(op_resolver.AddXxx() == kTfLiteOk);` 注册调用；

* 输出打印部分结果



#### 5.2.5 模型转换

我们提供工具，可以将`onnx`或`pytorch` 模型转换为量化后的`tflite`模型。

需要安装 python3.12 版本，详细命令参考 [Tflite-tools 使用详细说明](Tflite_Tools_Detail_Guide.md)
