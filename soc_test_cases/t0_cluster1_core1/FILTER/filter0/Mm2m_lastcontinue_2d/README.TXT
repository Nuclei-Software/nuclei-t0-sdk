/*!
    \file  README.TXT
    \brief description of the last continue transfer
    \version 2022-08-31, V1.00.05
*/
Function description:
      This demo shows to last continue transfer, the arithmetic is A*B Accumulation, Set the Tx0 & Tx1 channel to 2D mode, 
RX channel to linear mode.
Register Configure:
    1. TX0 channel:
        DataSize:     32bit
        Mode:         2D
        Kernel_Len:   3
        Package_Len:  0x12
        Distance_Len: 4
    2. TX1 channel:
        DataSize:     32bit
        Mode:         2D
        Kernel_Len:   3
        Package_Len:  0x12
        Distance_Len: 4
    3. RX  channel:
        DataSize:     32bit
        Mode:         linear
        Kernel_Len:   4
        Package_Len:  0
        Distance_Len: 0
    4. Arithmetic:
        Signed:       NotSigned
        ByPass:       NotByPass
        Mode:         A*B Accumulation
Test result:
    if the result of software calculation is the same as that of hardware before and after last transfer, then printf pass, or printf fail.
IO Configuration:
    None