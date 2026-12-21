.. _ctest_t0_core0_disp_disp0_disp_two_layer_ddr_zh:

disp_two_layer_ddr
==================

功能描述
--------------------

该测试将 DISP 驱动配置为双层模式在 RGB 屏上显示图片，程序运行在 DDR 上。``LCD_LAYER1_INPUT_FRAME_SLT`` 选择第 1 层图片的输出格式，``LCD_LAYER2_PIXFORMAT`` 选择第 2 层的格式，第 2 层作为字幕层使用。外接屏幕分辨率为 4.3 inch（480*272）。测试可使用 ilm 或 sram 模式编译运行。

测试结果
-----------

屏幕上正常显示图片及滚动字幕。
