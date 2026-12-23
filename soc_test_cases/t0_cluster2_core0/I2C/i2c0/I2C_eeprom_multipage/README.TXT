/*!
    \file  README.TXT
    \brief description of the {per_inst} multi-page write and continuous read to/from EEPROM(24LC32A) demo
    \version 2021-3-18, v1.0.1
*/

Function description:
    This demo shows the {per_inst} performing multi-page writes and continuous reads on an EEPROM(24LC32A, 4 Kbyte, 32-byte page) in cpu mode.
{per_inst} writes a buffer of arbitrary length to the EEPROM page by page (eeprom_buffer_write), waits for the EEPROM standby state, and then reads the data back in one continuous transfer (eeprom_buffer_read) from the same address range and compares it.
The following address ranges are verified to cover unaligned starts, page crossings, the internal block boundary (0x03FF -> 0x0400) and the last page of the device:
    - 0x0000, 128 bytes (4 full pages)
    - 0x0013, 100 bytes (start inside a page)
    - 0x03F1, 255 bytes (cross the 0x03FF -> 0x0400 block boundary)
    - 0x0FC0, 64 bytes  (the highest bytes of the 4 Kbyte device)

Test result:
    If every written byte matches the byte read back from the EEPROM, print "24LC32A multi-page test passed", otherwise print "24LC32A multi-page test failed".

IO Connection information:
    Connect I2C0 SCL    to EEPROM SCL .
    Connect I2C0 SDA    to EEPROM SDA .
    Connect GND         to EEPROM GND .
    Connect VCC         to EEPROM VCC .
