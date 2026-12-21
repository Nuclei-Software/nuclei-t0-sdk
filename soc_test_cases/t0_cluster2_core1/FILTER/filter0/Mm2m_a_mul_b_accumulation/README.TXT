/*!
    \file  README.TXT
    \brief description of processing frome linear to linear with A*B Accumulation Arithmetic
    \version 2022-08-31, V1.00.05
*/
Function description:
      This demo shows the arithmetic is A*B Accumulation function, Set the Tx0 & Tx1 channel to linear mode, 
RX channel to linear mode.
Register Configure:
    1. TX0 channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   8
        Package_Len:  1
        Distance_Len: 0
    2. TX1 channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   8
        Package_Len:  1
        Distance_Len: 0
    3. RX  channel:
        DataSize:     8bit
        Mode:         linear
        Kernel_Len:   1
        Package_Len:  1
        Distance_Len: 0
    4. Arithmetic:
        Signed:       Signed
        ByPass:       NotByPass
        Mode:         A*B Accumulation
Test result:
    if the result of software calculation is the same as that of hardware, then printf pass, or printf fail.
IO Configuration:
    None