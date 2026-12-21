/*!
    \file  README.TXT
    \brief description of the frtdec operation with aes algorithm
    \version 2023-6-7, V1.0.0
*/
Function description:
    This demo shows the frtdec operation with aes algorithm, and only data accesses are decrypted mode, the ciphertext writed to region 0 by SPI using normal mode, 
then enable this region on-the-fly-decryption, finally read out data by SPI_XIP, finally verify the decryption data is correct or not.
Test result:
    if the decryption data is same as the reference, then print pass, if not print fail.
IO connection information:
    none