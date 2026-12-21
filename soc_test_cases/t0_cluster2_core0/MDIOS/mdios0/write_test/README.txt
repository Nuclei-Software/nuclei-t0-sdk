/*!
    \file  README.TXT
    \brief description of the MDIO interface read & write in clause 22 mode
    \version 2024-03-07, V1.0.0
*/

Function description:
    This example is verify the MDIO interface between MAC & PHY, MAC will be used as a MDIO master to read or write the PHY's register, 
first write PHY's register, then read out to compare the value with the original writed value.
    
Test result:
    If the data is same, then PASS, otherwise fail.
