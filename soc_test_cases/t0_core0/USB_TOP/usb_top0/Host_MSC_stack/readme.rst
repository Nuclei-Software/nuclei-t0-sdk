.. _ctest_t0_core0_usb_top_usb_top0_host_msc_stack:

Host_MSC_stack
==============

Function description
--------------------

This demo shows the USB host MSC (U disk) function, based on the CherryUSB host stack, FreeRTOS and FatFs. The chip works as a USB host and enumerates a U disk plugged into the USB_TOP0 high speed host port. After the file system is mounted, the demo creates cherryusb_msc_test.txt in the root directory of the U disk, writes 2500 bytes of test data ("cherryusb fatfs demo..." repeated 100 times) and reads the data back for check, then scans the root directory and prints the file and folder names, and finally unmounts the file system.

Test steps
----------

.. code-block:: text

    1) Build the project, and download the image to the target chip after the build
       passes.
    2) Open the serial terminal on the PC, configure the port (115200 baud, 8 data
       bits, 1 stop bit, no parity) and open it.
    3) Plug a U disk (FAT16/FAT32 partition) into the USB_TOP0 host port of the board
       (a USB hub in between is also allowed).
    4) Reset the chip, or run the program under the debugger.
    5) Wait until the USB host finishes enumerating the U disk, the serial port prints
       "FATFS cherryusb mount succeeded!" when the file system is mounted.
    6) After the mount succeeds, the serial port first prints
       "write success, write len:2500", then prints "test fatfs read" and
       "read success, read len:2500", then prints "Direcotry Path: /" and the file
       and folder names in the root directory.
    7) Plug the U disk into the PC, cherryusb_msc_test.txt can be found in the root
       directory, its content is "cherryusb fatfs demo..." repeated 100 times.
    8) The file system is unmounted automatically after the test is done, unplug the
       U disk and plug it in again to run the test again.
    9) If the U disk partition is not FAT16/FAT32, the serial port prints
       "FATFS cherryusb mount fail", format the U disk to FAT16/FAT32 on the PC and
       try again (the auto format flow in the code is commented out).

Test result
-----------

The serial port prints "FATFS cherryusb mount succeeded!", the write and read length of 2500 bytes, the root directory path "/" and the file name cherryusb_msc_test.txt in the root directory, then the file system is unmounted. The test file created on the U disk can be opened on the PC and its content matches the written test data.

IO connection information
-------------------------

.. code-block:: text

    USB_TOP0 host port  <->  U disk with FAT16/FAT32 partition (a USB hub in between
    is also allowed)
    UART (115200 baud, 8 data bits, 1 stop bit, no parity)  <->  PC serial terminal
