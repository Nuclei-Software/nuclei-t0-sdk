.. _ctest_t0_core0_disp_disp0_disp_two_layer_ddr:

disp_two_layer_ddr
==================

Function description
--------------------

This test configures the DISP driver to display an image on an RGB screen in two-layer mode with the program running from DDR. ``LCD_LAYER1_INPUT_FRAME_SLT`` selects the output format of the image on layer 1, and ``LCD_LAYER2_PIXFORMAT`` selects the format of layer 2, which is used as a subtitle layer. The external screen resolution is 4.3 inch (480*272). The test can be built and run in ilm or sram mode.

Test result
-----------

The image and scrolling subtitle are displayed normally on the screen.
