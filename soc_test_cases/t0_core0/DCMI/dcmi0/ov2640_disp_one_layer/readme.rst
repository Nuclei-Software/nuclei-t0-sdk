.. _ctest_t0_core0_dcmi_dcmi0_ov2640_disp_one_layer:

ov2640_disp_one_layer
=====================

Function description
--------------------

* The OV2640 is configured for RGB565 output; the DCMI driver is configured for RGB565 input and RGB565 AB dual-buffer output; the DISP driver is configured for single-layer mode to display images on an RGB screen; and ``LCD_LAYER1_INPUT_FRAME_SLT`` is set to output in RGB565 format.
* DCMI captures the images captured by the OV2640 camera and writes them to the specified buffer; DISP then reads the display data from the buffer and drives the external RGB screen, which has a resolution of 4.3 inches (480×272).

Test result
-----------

The image captured by the camera is displayed normally on the screen.
