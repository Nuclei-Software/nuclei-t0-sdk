/*!
    \file  README.TXT
    \brief description of the IWDG ctest
    \version 2021-3-18, V1.0.0
*/
Function description:
    This demo shows how to reload the IWDG counter at regulate period.
    Configure wiwdgkr register to write 0x5555 to enable iwdg_ PR and iwdg_ Access authority 
    of RLR register, configure iwdgpr for pre frequency division, configure the loaded value 
    of RLR register, write 0xaaaa to load Kr register, and then write 0xcccc to start.

Test result:
    Feed the dog 5 times in a row,if success printf pass,if not system reset.
