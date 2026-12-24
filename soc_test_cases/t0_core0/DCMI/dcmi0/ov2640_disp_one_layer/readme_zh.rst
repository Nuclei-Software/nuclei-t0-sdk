.. _ctest_t0_core0_dcmi_dcmi0_ov2640_disp_one_layer_zh:

ov2640_disp_one_layer
=====================

功能描述
--------------------

* OV2640 配置为 RGB565 输出，DCMI 驱动配置为 RGB565 输入和 RGB565 AB 双 buffer 输出，DISP 驱动配置为单层模式在 RGB 屏上显示图片，``LCD_LAYER1_INPUT_FRAME_SLT`` 选择输出格式为RGB565。
* DCMI 捕获 OV2640 摄像头捕捉的图像写入到指定buffer，DISP再从buffer中读取显示数据，驱动外部的RGB屏显示，外接屏幕分辨率为 4.3 inch（480*272）。

测试结果
-----------

屏幕上正常显示摄像头采集的图像。
