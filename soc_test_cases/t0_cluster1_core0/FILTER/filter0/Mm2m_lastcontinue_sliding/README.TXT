/*!
    \file  README.TXT
    \brief description of the last continue transfer
    \version 2022-08-31, V1.00.05
*/
Function description:
      This demo shows to last continue transfer, the arithmetic is A + B function, Set the Tx0 & Tx1 channel to sliding mode, 
RX channel to linear mode.
Register Configure:
    1. TX0 channel:
        DataSize:     8bit
        Mode:         sliding
        Kernel_Len:   3
        Package_Len:  5
        Distance_Len: 0
    2. TX1 channel:
        DataSize:     8bit
        Mode:         sliding
        Kernel_Len:   3
        Package_Len:  5
        Distance_Len: 0
    3. RX  channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   9
        Package_Len:  1
        Distance_Len: 0
    4. Arithmetic:
        Signed:       Signed
        ByPass:       NotByPass
        Mode:         A+B
Test result:
    if the result of software calculation is the same as that of hardware before and after last transfer, then printf pass, or printf fail.
IO Configuration:
    None