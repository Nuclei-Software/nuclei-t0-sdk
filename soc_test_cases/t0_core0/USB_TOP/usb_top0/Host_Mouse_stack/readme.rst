.. _ctest_t0_core0_usb_top_usb_top0_host_mouse_stack:

Host_Mouse_stack
================

Function description
--------------------

This demo shows the USB host HID mouse function, based on the CherryUSB host stack and FreeRTOS. The chip works as a USB host and enumerates a standard HID mouse plugged into the USB_TOP0 high speed host port. After the enumeration is done, the demo keeps reading the HID reports from the interrupt IN endpoint of the mouse, and prints the raw report bytes to the serial port in hexadecimal format.

Test steps
----------

.. code-block:: text

    1) Build the project, and download the image to the target chip after the build
       passes.
    2) Open the serial terminal on the PC, configure the port (115200 baud, 8 data
       bits, 1 stop bit, no parity) and open it.
    3) Plug a standard HID mouse into the USB_TOP0 host port of the board (a USB hub
       in between is also allowed).
    4) Reset the chip, or run the program under the debugger.
    5) Wait until the USB host finishes enumerating and configuring the mouse.
    6) After the enumeration succeeds, the serial port prints the raw HID report of
       the mouse periodically (hexadecimal bytes separated by space).
    7) Move the mouse, press a button or scroll the wheel, the printed report changes
       accordingly. The demo only forwards the raw report, the button and coordinate
       fields are not parsed.
    8) Unplug the mouse and plug it in again, the device can be enumerated again.

Test result
-----------

After the enumeration succeeds, the serial port prints one line of hexadecimal bytes for every HID report received from the mouse, the data changes with the mouse movement, button press and wheel scroll.

IO connection information
-------------------------

.. code-block:: text

    USB_TOP0 host port  <->  USB HID mouse (a USB hub in between is also allowed)
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
