/*!
    \file  README.TXT
    \brief description of processing frome Circular to 2Drow with A+B Arithmetic
    \version 2022-08-31, V1.00.05
*/
Function description:
   This demo shows the processing frome Circular to 2Drow function, set the Tx0 & Tx1 channel to Circular mode, 
RX channel to 2DCol mode, the arithmetic is A + B.
Register Configure:
    1. TX0 channel:
        DataSize:     8bit
        Mode:         Circular
        Kernel_Len:   4
        Package_Len:  3
        Distance_Len: 0
    2. TX1 channel:
        DataSize:     8bit
        Mode:         Circular
        Kernel_Len:   4
        Package_Len:  3
        Distance_Len: 0
    3. RX  channel:
        DataSize:     8bit
        Mode:         2Drow
        Kernel_Len:   4
        Package_Len:  3
        Distance_Len: 3
    4. Arithmetic:
        Signed:       Signed
        ByPass:       NotByPass
        Mode:         A+B
Test result:
    if the result of software calculation is the same as that of hardware, then printf pass, or printf fail.
IO Configuration:
    None