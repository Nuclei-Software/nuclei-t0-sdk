
#ifndef _BOARD_T0_EVAL_H_
#define _BOARD_T0_EVAL_H_

#ifdef __cplusplus
 extern "C" {
#endif

#include "t0_sdk_soc.h"

#define COMP_COMP1_OUT_PAD_SEL      PAD1

#define COMP_COMP2_OUT_PAD_SEL      PAD2

#define COMP_COMP_OUT_0_PAD_SEL      PAD0

#define COMP_COMP_OUT_1_PAD_SEL      PAD25

#define COMP_COMP_OUT_2_PAD_SEL      PAD45

#define COMP_COMP_OUT_3_PAD_SEL      PAD66

#define COMP_COMP_OUT_4_PAD_SEL      PAD90

#define COMP_COMP_OUT_5_PAD_SEL      PAD110

#define COMP_COMP_OUT_6_PAD_SEL      PAD130

#define COMP_COMP_OUT_7_PAD_SEL      PAD150

#define COMP_COMP_OUT_8_PAD_SEL      PAD1

#define COMP_COMP_OUT_9_PAD_SEL      PAD26

#define COMP_COMP_OUT_10_PAD_SEL      PAD46

#define USART0_RX_PAD_SEL      PAD19

#define USART0_TX_PAD_SEL      PAD20

#define USART0_SCLK_PAD_SEL      PAD2

#define USART0_CTS_PAD_SEL      PAD3

#define USART0_RTS_PAD_SEL      PAD4

#define USART1_RX_PAD_SEL      PAD22

#define USART1_TX_PAD_SEL      PAD23

#define USART1_SCLK_PAD_SEL      PAD24

#define USART1_CTS_PAD_SEL      PAD25

#define USART1_RTS_PAD_SEL      PAD26

#define USART2_RX_PAD_SEL      PAD27

#define USART2_TX_PAD_SEL      PAD28

#define USART2_SCLK_PAD_SEL      PAD29

#define USART2_CTS_PAD_SEL      PAD30

#define USART2_RTS_PAD_SEL      PAD31

#define USART3_RX_PAD_SEL      PAD43

#define USART3_TX_PAD_SEL      PAD44

#define USART3_SCLK_PAD_SEL      PAD45

#define USART3_CTS_PAD_SEL      PAD46

#define USART3_RTS_PAD_SEL      PAD47

#define USART4_RX_PAD_SEL      PAD48

#define USART4_TX_PAD_SEL      PAD49

#define USART4_SCLK_PAD_SEL      PAD50

#define USART4_CTS_PAD_SEL      PAD51

#define USART4_RTS_PAD_SEL      PAD52

#define USART5_RX_PAD_SEL      PAD64

#define USART5_TX_PAD_SEL      PAD65

#define USART5_SCLK_PAD_SEL      PAD66

#define USART5_CTS_PAD_SEL      PAD67

#define USART5_RTS_PAD_SEL      PAD68

#define USART6_RX_PAD_SEL      PAD69

#define USART6_TX_PAD_SEL      PAD70

#define USART6_SCLK_PAD_SEL      PAD71

#define USART6_CTS_PAD_SEL      PAD72

#define USART6_RTS_PAD_SEL      PAD73

#define USART7_RX_PAD_SEL      PAD85

#define USART7_TX_PAD_SEL      PAD86

#define USART7_SCLK_PAD_SEL      PAD87

#define USART7_CTS_PAD_SEL      PAD88

#define USART7_RTS_PAD_SEL      PAD89

#define USART8_RX_PAD_SEL      PAD90

#define USART8_TX_PAD_SEL      PAD91

#define USART8_SCLK_PAD_SEL      PAD92

#define USART8_CTS_PAD_SEL      PAD93

#define USART8_RTS_PAD_SEL      PAD94

#define USART9_RX_PAD_SEL      PAD108

#define USART9_TX_PAD_SEL      PAD109

#define USART9_SCLK_PAD_SEL      PAD110

#define USART9_CTS_PAD_SEL      PAD111

#define USART9_RTS_PAD_SEL      PAD112

#define USART10_RX_PAD_SEL      PAD113

#define USART10_TX_PAD_SEL      PAD114

#define USART10_SCLK_PAD_SEL      PAD115

#define USART10_CTS_PAD_SEL      PAD116

#define USART10_RTS_PAD_SEL      PAD117

#define USART11_RX_PAD_SEL      PAD138

#define USART11_TX_PAD_SEL      PAD139

#define USART11_SCLK_PAD_SEL      PAD140

#define USART11_CTS_PAD_SEL      PAD141

#define USART11_RTS_PAD_SEL      PAD142

#define USART12_RX_PAD_SEL      PAD149

#define USART12_TX_PAD_SEL      PAD150

#define USART12_SCLK_PAD_SEL      PAD151

#define USART12_CTS_PAD_SEL      PAD152

#define USART12_RTS_PAD_SEL      PAD153

#define I2C0_SCL_PAD_SEL      PAD36

#define I2C0_SDA_PAD_SEL      PAD37

#define I2C0_SMBALERT_PAD_SEL      PAD24

#define I2C1_SCL_PAD_SEL      PAD44

#define I2C1_SDA_PAD_SEL      PAD45

#define I2C1_SMBALERT_PAD_SEL      PAD46

#define I2C2_SCL_PAD_SEL      PAD78

#define I2C2_SDA_PAD_SEL      PAD79

#define I2C2_SMBALERT_PAD_SEL      PAD66

#define I2C3_SCL_PAD_SEL      PAD89

#define I2C3_SDA_PAD_SEL      PAD90

#define I2C3_SMBALERT_PAD_SEL      PAD87

#define QSPI3_SCK_PAD_SEL      PAD75

#define QSPI3_CS_0_PAD_SEL      PAD76

#define QSPI3_DQ_0_PAD_SEL      PAD77

#define QSPI3_DQ_1_PAD_SEL      PAD78

#define QSPI3_DQ_2_PAD_SEL      PAD79

#define QSPI3_DQ_3_PAD_SEL      PAD70

#define QSPI4_SCK_PAD_SEL      PAD92

#define QSPI4_CS_0_PAD_SEL      PAD93

#define QSPI4_DQ_0_PAD_SEL      PAD94

#define QSPI4_DQ_1_PAD_SEL      PAD95

#define QSPI4_DQ_2_PAD_SEL      PAD96

#define QSPI4_DQ_3_PAD_SEL      PAD97

#define QSPI5_SCK_PAD_SEL      PAD110

#define QSPI5_CS_0_PAD_SEL      PAD111

#define QSPI5_DQ_0_PAD_SEL      PAD112

#define QSPI5_DQ_1_PAD_SEL      PAD113

#define QSPI5_DQ_2_PAD_SEL      PAD114

#define QSPI5_DQ_3_PAD_SEL      PAD115

#define XKAN0_XKAN_TX_PAD_SEL      PAD0

#define XKAN0_XKAN_RX_PAD_SEL      PAD1

#define XKAN1_XKAN_TX_PAD_SEL      PAD25

#define XKAN1_XKAN_RX_PAD_SEL      PAD26

#define XKAN2_XKAN_TX_PAD_SEL      PAD51

#define XKAN2_XKAN_RX_PAD_SEL      PAD52

#define SAI0_SAI0_A_FS_PAD_SEL      PAD0

#define SAI0_SAI0_A_SCK_PAD_SEL      PAD1

#define SAI0_SAI0_A_SD0_PAD_SEL      PAD2

#define SAI0_SAI0_A_SD1_PAD_SEL      PAD3

#define SAI0_SAI0_A_SD2_PAD_SEL      PAD4

#define SAI0_SAI0_A_SD3_PAD_SEL      PAD5

#define SAI0_SAI0_A_MCLK_PAD_SEL      PAD6

#define SAI0_SAI0_B_FS_PAD_SEL      PAD22

#define SAI0_SAI0_B_SCK_PAD_SEL      PAD23

#define SAI0_SAI0_B_SD0_PAD_SEL      PAD24

#define SAI0_SAI0_B_SD1_PAD_SEL      PAD25

#define SAI0_SAI0_B_SD2_PAD_SEL      PAD26

#define SAI0_SAI0_B_SD3_PAD_SEL      PAD27

#define SAI0_SAI0_B_MCLK_PAD_SEL      PAD28

#define SAI0_SAI1_A_FS_PAD_SEL      PAD42

#define SAI0_SAI1_A_SCK_PAD_SEL      PAD43

#define SAI0_SAI1_A_SD0_PAD_SEL      PAD44

#define SAI0_SAI1_A_SD1_PAD_SEL      PAD45

#define SAI0_SAI1_A_SD2_PAD_SEL      PAD46

#define SAI0_SAI1_A_SD3_PAD_SEL      PAD47

#define SAI0_SAI1_A_MCLK_PAD_SEL      PAD48

#define SAI0_SAI1_B_FS_PAD_SEL      PAD65

#define SAI0_SAI1_B_SCK_PAD_SEL      PAD66

#define SAI0_SAI1_B_SD0_PAD_SEL      PAD67

#define SAI0_SAI1_B_SD1_PAD_SEL      PAD68

#define SAI0_SAI1_B_SD2_PAD_SEL      PAD69

#define SAI0_SAI1_B_SD3_PAD_SEL      PAD70

#define SAI0_SAI1_B_MCLK_PAD_SEL      PAD71

#define SAI0_SAI2_A_FS_PAD_SEL      PAD85

#define SAI0_SAI2_A_SCK_PAD_SEL      PAD86

#define SAI0_SAI2_A_SD0_PAD_SEL      PAD87

#define SAI0_SAI2_A_SD1_PAD_SEL      PAD88

#define SAI0_SAI2_A_SD2_PAD_SEL      PAD89

#define SAI0_SAI2_A_SD3_PAD_SEL      PAD90

#define SAI0_SAI2_A_MCLK_PAD_SEL      PAD91

#define SAI0_SAI2_B_FS_PAD_SEL      PAD107

#define SAI0_SAI2_B_SCK_PAD_SEL      PAD108

#define SAI0_SAI2_B_SD0_PAD_SEL      PAD109

#define SAI0_SAI2_B_SD1_PAD_SEL      PAD110

#define SAI0_SAI2_B_SD2_PAD_SEL      PAD111

#define SAI0_SAI2_B_SD3_PAD_SEL      PAD112

#define SAI0_SAI2_B_MCLK_PAD_SEL      PAD113

#define SAI0_SAI3_A_FS_PAD_SEL      PAD127

#define SAI0_SAI3_A_SCK_PAD_SEL      PAD128

#define SAI0_SAI3_A_SD0_PAD_SEL      PAD129

#define SAI0_SAI3_A_SD1_PAD_SEL      PAD130

#define SAI0_SAI3_A_SD2_PAD_SEL      PAD131

#define SAI0_SAI3_A_SD3_PAD_SEL      PAD132

#define SAI0_SAI3_A_MCLK_PAD_SEL      PAD133

#define SAI0_SAI3_B_FS_PAD_SEL      PAD149

#define SAI0_SAI3_B_SCK_PAD_SEL      PAD150

#define SAI0_SAI3_B_SD0_PAD_SEL      PAD151

#define SAI0_SAI3_B_SD1_PAD_SEL      PAD152

#define SAI0_SAI3_B_SD2_PAD_SEL      PAD153

#define SAI0_SAI3_B_SD3_PAD_SEL      PAD154

#define SAI0_SAI3_B_MCLK_PAD_SEL      PAD155

#define ADVANCED_TIMER0_TIM_ETR_0_PAD_SEL      PAD0

#define ADVANCED_TIMER0_TIM_CH1_PAD_SEL      PAD2

#define ADVANCED_TIMER0_TIM_CH2_PAD_SEL      PAD3

#define ADVANCED_TIMER0_TIM_CH3_PAD_SEL      PAD4

#define ADVANCED_TIMER0_TIM_CH4_PAD_SEL      PAD5

#define ADVANCED_TIMER0_TIM_BKIN_0_PAD_SEL      PAD1

#define ADVANCED_TIMER0_TIM_BKIN2_0_PAD_SEL      PAD9

#define ADVANCED_TIMER0_TIM_CH1N_PAD_SEL      PAD6

#define ADVANCED_TIMER0_TIM_CH2N_PAD_SEL      PAD7

#define ADVANCED_TIMER0_TIM_CH3N_PAD_SEL      PAD8

#define ADVANCED_TIMER1_TIM_ETR_0_PAD_SEL      PAD22

#define ADVANCED_TIMER1_TIM_CH1_PAD_SEL      PAD24

#define ADVANCED_TIMER1_TIM_CH2_PAD_SEL      PAD25

#define ADVANCED_TIMER1_TIM_CH3_PAD_SEL      PAD26

#define ADVANCED_TIMER1_TIM_CH4_PAD_SEL      PAD27

#define ADVANCED_TIMER1_TIM_BKIN_0_PAD_SEL      PAD23

#define ADVANCED_TIMER1_TIM_BKIN2_0_PAD_SEL      PAD31

#define ADVANCED_TIMER1_TIM_CH1N_PAD_SEL      PAD28

#define ADVANCED_TIMER1_TIM_CH2N_PAD_SEL      PAD29

#define ADVANCED_TIMER1_TIM_CH3N_PAD_SEL      PAD30

#define ADVANCED_TIMER2_TIM_ETR_0_PAD_SEL      PAD42

#define ADVANCED_TIMER2_TIM_CH1_PAD_SEL      PAD44

#define ADVANCED_TIMER2_TIM_CH2_PAD_SEL      PAD45

#define ADVANCED_TIMER2_TIM_CH3_PAD_SEL      PAD46

#define ADVANCED_TIMER2_TIM_CH4_PAD_SEL      PAD47

#define ADVANCED_TIMER2_TIM_BKIN_0_PAD_SEL      PAD43

#define ADVANCED_TIMER2_TIM_BKIN2_0_PAD_SEL      PAD51

#define ADVANCED_TIMER2_TIM_CH1N_PAD_SEL      PAD48

#define ADVANCED_TIMER2_TIM_CH2N_PAD_SEL      PAD49

#define ADVANCED_TIMER2_TIM_CH3N_PAD_SEL      PAD50

#define ADVANCED_TIMER3_TIM_ETR_0_PAD_SEL      PAD64

#define ADVANCED_TIMER3_TIM_CH1_PAD_SEL      PAD66

#define ADVANCED_TIMER3_TIM_CH2_PAD_SEL      PAD67

#define ADVANCED_TIMER3_TIM_CH3_PAD_SEL      PAD68

#define ADVANCED_TIMER3_TIM_CH4_PAD_SEL      PAD69

#define ADVANCED_TIMER3_TIM_BKIN_0_PAD_SEL      PAD65

#define ADVANCED_TIMER3_TIM_BKIN2_0_PAD_SEL      PAD73

#define ADVANCED_TIMER3_TIM_CH1N_PAD_SEL      PAD70

#define ADVANCED_TIMER3_TIM_CH2N_PAD_SEL      PAD71

#define ADVANCED_TIMER3_TIM_CH3N_PAD_SEL      PAD72

#define ADVANCED_TIMER4_TIM_ETR_0_PAD_SEL      PAD85

#define ADVANCED_TIMER4_TIM_CH1_PAD_SEL      PAD87

#define ADVANCED_TIMER4_TIM_CH2_PAD_SEL      PAD88

#define ADVANCED_TIMER4_TIM_CH3_PAD_SEL      PAD89

#define ADVANCED_TIMER4_TIM_CH4_PAD_SEL      PAD90

#define ADVANCED_TIMER4_TIM_BKIN_0_PAD_SEL      PAD86

#define ADVANCED_TIMER4_TIM_BKIN2_0_PAD_SEL      PAD94

#define ADVANCED_TIMER4_TIM_CH1N_PAD_SEL      PAD91

#define ADVANCED_TIMER4_TIM_CH2N_PAD_SEL      PAD92

#define ADVANCED_TIMER4_TIM_CH3N_PAD_SEL      PAD93

#define ADVANCED_TIMER5_TIM_ETR_0_PAD_SEL      PAD107

#define ADVANCED_TIMER5_TIM_CH1_PAD_SEL      PAD109

#define ADVANCED_TIMER5_TIM_CH2_PAD_SEL      PAD110

#define ADVANCED_TIMER5_TIM_CH3_PAD_SEL      PAD111

#define ADVANCED_TIMER5_TIM_CH4_PAD_SEL      PAD112

#define ADVANCED_TIMER5_TIM_BKIN_0_PAD_SEL      PAD108

#define ADVANCED_TIMER5_TIM_BKIN2_0_PAD_SEL      PAD116

#define ADVANCED_TIMER5_TIM_CH1N_PAD_SEL      PAD113

#define ADVANCED_TIMER5_TIM_CH2N_PAD_SEL      PAD114

#define ADVANCED_TIMER5_TIM_CH3N_PAD_SEL      PAD115

#define ADVANCED_TIMER6_TIM_ETR_0_PAD_SEL      PAD127

#define ADVANCED_TIMER6_TIM_CH1_PAD_SEL      PAD129

#define ADVANCED_TIMER6_TIM_CH2_PAD_SEL      PAD130

#define ADVANCED_TIMER6_TIM_CH3_PAD_SEL      PAD131

#define ADVANCED_TIMER6_TIM_CH4_PAD_SEL      PAD132

#define ADVANCED_TIMER6_TIM_BKIN_0_PAD_SEL      PAD128

#define ADVANCED_TIMER6_TIM_BKIN2_0_PAD_SEL      PAD136

#define ADVANCED_TIMER6_TIM_CH1N_PAD_SEL      PAD133

#define ADVANCED_TIMER6_TIM_CH2N_PAD_SEL      PAD134

#define ADVANCED_TIMER6_TIM_CH3N_PAD_SEL      PAD135

#define ADVANCED_TIMER7_TIM_ETR_0_PAD_SEL      PAD147

#define ADVANCED_TIMER7_TIM_CH1_PAD_SEL      PAD149

#define ADVANCED_TIMER7_TIM_CH2_PAD_SEL      PAD150

#define ADVANCED_TIMER7_TIM_CH3_PAD_SEL      PAD151

#define ADVANCED_TIMER7_TIM_CH4_PAD_SEL      PAD152

#define ADVANCED_TIMER7_TIM_BKIN_0_PAD_SEL      PAD148

#define ADVANCED_TIMER7_TIM_BKIN2_0_PAD_SEL      PAD156

#define ADVANCED_TIMER7_TIM_CH1N_PAD_SEL      PAD153

#define ADVANCED_TIMER7_TIM_CH2N_PAD_SEL      PAD154

#define ADVANCED_TIMER7_TIM_CH3N_PAD_SEL      PAD155

#define ADVANCED_TIMER8_TIM_ETR_0_PAD_SEL      PAD0

#define ADVANCED_TIMER8_TIM_CH1_PAD_SEL      PAD2

#define ADVANCED_TIMER8_TIM_CH2_PAD_SEL      PAD3

#define ADVANCED_TIMER8_TIM_CH3_PAD_SEL      PAD4

#define ADVANCED_TIMER8_TIM_CH4_PAD_SEL      PAD5

#define ADVANCED_TIMER8_TIM_BKIN_0_PAD_SEL      PAD1

#define ADVANCED_TIMER8_TIM_BKIN2_0_PAD_SEL      PAD9

#define ADVANCED_TIMER8_TIM_CH1N_PAD_SEL      PAD6

#define ADVANCED_TIMER8_TIM_CH2N_PAD_SEL      PAD7

#define ADVANCED_TIMER8_TIM_CH3N_PAD_SEL      PAD8

#define ADVANCED_TIMER9_TIM_ETR_0_PAD_SEL      PAD22

#define ADVANCED_TIMER9_TIM_CH1_PAD_SEL      PAD24

#define ADVANCED_TIMER9_TIM_CH2_PAD_SEL      PAD25

#define ADVANCED_TIMER9_TIM_CH3_PAD_SEL      PAD26

#define ADVANCED_TIMER9_TIM_CH4_PAD_SEL      PAD27

#define ADVANCED_TIMER9_TIM_BKIN_0_PAD_SEL      PAD23

#define ADVANCED_TIMER9_TIM_BKIN2_0_PAD_SEL      PAD31

#define ADVANCED_TIMER9_TIM_CH1N_PAD_SEL      PAD28

#define ADVANCED_TIMER9_TIM_CH2N_PAD_SEL      PAD29

#define ADVANCED_TIMER9_TIM_CH3N_PAD_SEL      PAD30

#define ADVANCED_TIMER10_TIM_ETR_0_PAD_SEL      PAD42

#define ADVANCED_TIMER10_TIM_CH1_PAD_SEL      PAD44

#define ADVANCED_TIMER10_TIM_CH2_PAD_SEL      PAD45

#define ADVANCED_TIMER10_TIM_CH3_PAD_SEL      PAD46

#define ADVANCED_TIMER10_TIM_CH4_PAD_SEL      PAD47

#define ADVANCED_TIMER10_TIM_BKIN_0_PAD_SEL      PAD43

#define ADVANCED_TIMER10_TIM_BKIN2_0_PAD_SEL      PAD51

#define ADVANCED_TIMER10_TIM_CH1N_PAD_SEL      PAD48

#define ADVANCED_TIMER10_TIM_CH2N_PAD_SEL      PAD49

#define ADVANCED_TIMER10_TIM_CH3N_PAD_SEL      PAD50

#define ADVANCED_TIMER11_TIM_ETR_0_PAD_SEL      PAD64

#define ADVANCED_TIMER11_TIM_CH1_PAD_SEL      PAD66

#define ADVANCED_TIMER11_TIM_CH2_PAD_SEL      PAD67

#define ADVANCED_TIMER11_TIM_CH3_PAD_SEL      PAD68

#define ADVANCED_TIMER11_TIM_CH4_PAD_SEL      PAD69

#define ADVANCED_TIMER11_TIM_BKIN_0_PAD_SEL      PAD65

#define ADVANCED_TIMER11_TIM_BKIN2_0_PAD_SEL      PAD73

#define ADVANCED_TIMER11_TIM_CH1N_PAD_SEL      PAD70

#define ADVANCED_TIMER11_TIM_CH2N_PAD_SEL      PAD71

#define ADVANCED_TIMER11_TIM_CH3N_PAD_SEL      PAD72

#define ADVANCED_TIMER12_TIM_ETR_0_PAD_SEL      PAD85

#define ADVANCED_TIMER12_TIM_CH1_PAD_SEL      PAD87

#define ADVANCED_TIMER12_TIM_CH2_PAD_SEL      PAD88

#define ADVANCED_TIMER12_TIM_CH3_PAD_SEL      PAD89

#define ADVANCED_TIMER12_TIM_CH4_PAD_SEL      PAD90

#define ADVANCED_TIMER12_TIM_BKIN_0_PAD_SEL      PAD86

#define ADVANCED_TIMER12_TIM_BKIN2_0_PAD_SEL      PAD94

#define ADVANCED_TIMER12_TIM_CH1N_PAD_SEL      PAD91

#define ADVANCED_TIMER12_TIM_CH2N_PAD_SEL      PAD92

#define ADVANCED_TIMER12_TIM_CH3N_PAD_SEL      PAD93

#define ADVANCED_TIMER13_TIM_ETR_0_PAD_SEL      PAD107

#define ADVANCED_TIMER13_TIM_CH1_PAD_SEL      PAD109

#define ADVANCED_TIMER13_TIM_CH2_PAD_SEL      PAD110

#define ADVANCED_TIMER13_TIM_CH3_PAD_SEL      PAD111

#define ADVANCED_TIMER13_TIM_CH4_PAD_SEL      PAD112

#define ADVANCED_TIMER13_TIM_BKIN_0_PAD_SEL      PAD108

#define ADVANCED_TIMER13_TIM_BKIN2_0_PAD_SEL      PAD116

#define ADVANCED_TIMER13_TIM_CH1N_PAD_SEL      PAD113

#define ADVANCED_TIMER13_TIM_CH2N_PAD_SEL      PAD114

#define ADVANCED_TIMER13_TIM_CH3N_PAD_SEL      PAD115

#define ADVANCED_TIMER14_TIM_ETR_0_PAD_SEL      PAD127

#define ADVANCED_TIMER14_TIM_CH1_PAD_SEL      PAD129

#define ADVANCED_TIMER14_TIM_CH2_PAD_SEL      PAD130

#define ADVANCED_TIMER14_TIM_CH3_PAD_SEL      PAD131

#define ADVANCED_TIMER14_TIM_CH4_PAD_SEL      PAD132

#define ADVANCED_TIMER14_TIM_BKIN_0_PAD_SEL      PAD128

#define ADVANCED_TIMER14_TIM_BKIN2_0_PAD_SEL      PAD136

#define ADVANCED_TIMER14_TIM_CH1N_PAD_SEL      PAD133

#define ADVANCED_TIMER14_TIM_CH2N_PAD_SEL      PAD134

#define ADVANCED_TIMER14_TIM_CH3N_PAD_SEL      PAD135

#define ADVANCED_TIMER15_TIM_ETR_0_PAD_SEL      PAD147

#define ADVANCED_TIMER15_TIM_CH1_PAD_SEL      PAD149

#define ADVANCED_TIMER15_TIM_CH2_PAD_SEL      PAD150

#define ADVANCED_TIMER15_TIM_CH3_PAD_SEL      PAD151

#define ADVANCED_TIMER15_TIM_CH4_PAD_SEL      PAD152

#define ADVANCED_TIMER15_TIM_BKIN_0_PAD_SEL      PAD148

#define ADVANCED_TIMER15_TIM_BKIN2_0_PAD_SEL      PAD156

#define ADVANCED_TIMER15_TIM_CH1N_PAD_SEL      PAD153

#define ADVANCED_TIMER15_TIM_CH2N_PAD_SEL      PAD154

#define ADVANCED_TIMER15_TIM_CH3N_PAD_SEL      PAD155

#define LGPIO0_IO_PORT_PINS_0_PAD_SEL      PAD16

#define LGPIO0_IO_PORT_PINS_1_PAD_SEL      PAD17

#define LGPIO0_IO_PORT_PINS_2_PAD_SEL      PAD18

#define LGPIO0_IO_PORT_PINS_3_PAD_SEL      PAD21

#define LGPIO0_IO_PORT_PINS_4_PAD_SEL      PAD22

#define LGPIO0_IO_PORT_PINS_5_PAD_SEL      PAD23

#define LGPIO0_IO_PORT_PINS_6_PAD_SEL      PAD24

#define LGPIO0_IO_PORT_PINS_7_PAD_SEL      PAD25

#define LGPIO0_IO_PORT_PINS_8_PAD_SEL      PAD43

#define LGPIO0_IO_PORT_PINS_9_PAD_SEL      PAD44

#define LGPIO0_IO_PORT_PINS_10_PAD_SEL      PAD45

#define LGPIO0_IO_PORT_PINS_11_PAD_SEL      PAD46

#define LGPIO0_IO_PORT_PINS_12_PAD_SEL      PAD64

#define LGPIO0_IO_PORT_PINS_13_PAD_SEL      PAD65

#define LGPIO0_IO_PORT_PINS_14_PAD_SEL      PAD66

#define LGPIO0_IO_PORT_PINS_15_PAD_SEL      PAD67

#define LGPIO0_IO_PORT_PINS_16_PAD_SEL      PAD85

#define LGPIO0_IO_PORT_PINS_17_PAD_SEL      PAD86

#define LGPIO0_IO_PORT_PINS_18_PAD_SEL      PAD87

#define LGPIO0_IO_PORT_PINS_19_PAD_SEL      PAD88

#define LGPIO0_IO_PORT_PINS_20_PAD_SEL      PAD106

#define LGPIO0_IO_PORT_PINS_21_PAD_SEL      PAD107

#define LGPIO0_IO_PORT_PINS_22_PAD_SEL      PAD108

#define LGPIO0_IO_PORT_PINS_23_PAD_SEL      PAD109

#define LGPIO0_IO_PORT_PINS_24_PAD_SEL      PAD127

#define LGPIO0_IO_PORT_PINS_25_PAD_SEL      PAD128

#define LGPIO0_IO_PORT_PINS_26_PAD_SEL      PAD129

#define LGPIO0_IO_PORT_PINS_27_PAD_SEL      PAD130

#define LGPIO0_IO_PORT_PINS_28_PAD_SEL      PAD156

#define LGPIO0_IO_PORT_PINS_29_PAD_SEL      PAD157

#define LGPIO0_IO_PORT_PINS_30_PAD_SEL      PAD158

#define LGPIO0_IO_PORT_PINS_31_PAD_SEL      PAD159

#define I2C2ICB0_I2C2ICB_SCL_PAD_SEL      PAD41

#define I2C2ICB0_I2C2ICB_SDA_PAD_SEL      PAD42

#define I3C0_SCL_PAD_SEL      PAD127

#define I3C0_SDA_PAD_SEL      PAD128

#define I3C0_SMBALERT_PAD_SEL      PAD129

#define MDIOS0_MDIOS_PAD_SEL      PAD167

#define MDIOS0_MDC_PAD_SEL      PAD168

#define SPDIFRX0_SPDIFRX_IN1_PAD_SEL      PAD18

#define SPDIFRX0_SPDIFRX_IN2_PAD_SEL      PAD37

#define SPDIFRX0_SPDIFRX_IN3_PAD_SEL      PAD58

#define SPDIFRX0_SPDIFRX_IN4_PAD_SEL      PAD64

#define SWPMI0_SWP_TX_PAD_SEL      PAD99

#define SWPMI0_SWP_SUSPEND_PAD_SEL      PAD100

#define SWPMI0_SWP_RX_PAD_SEL      PAD101

#define CEC0_CEC_LINE_PAD_SEL      PAD0

#define DFSDM0_DFSDM_CKOUT_PAD_SEL      PAD44

#define DFSDM0_DFSDM_CH0_DATIN_PAD_SEL      PAD6

#define DFSDM0_DFSDM_CH0_CKIN_PAD_SEL      PAD7

#define DFSDM0_DFSDM_CH1_DATIN_PAD_SEL      PAD8

#define DFSDM0_DFSDM_CH1_CKIN_PAD_SEL      PAD9

#define DFSDM0_DFSDM_CH2_DATIN_PAD_SEL      PAD25

#define DFSDM0_DFSDM_CH2_CKIN_PAD_SEL      PAD26

#define DFSDM0_DFSDM_CH3_DATIN_PAD_SEL      PAD27

#define DFSDM0_DFSDM_CH3_CKIN_PAD_SEL      PAD28

#define DFSDM0_DFSDM_CH4_DATIN_PAD_SEL      PAD54

#define DFSDM0_DFSDM_CH4_CKIN_PAD_SEL      PAD55

#define DFSDM0_DFSDM_CH5_DATIN_PAD_SEL      PAD56

#define DFSDM0_DFSDM_CH5_CKIN_PAD_SEL      PAD57

#define DFSDM0_DFSDM_CH6_DATIN_PAD_SEL      PAD70

#define DFSDM0_DFSDM_CH6_CKIN_PAD_SEL      PAD71

#define DFSDM0_DFSDM_CH7_DATIN_PAD_SEL      PAD72

#define DFSDM0_DFSDM_CH7_CKIN_PAD_SEL      PAD73

#define DFSDM0_DFSDM_EXTRG0_PAD_SEL      PAD29

#define DFSDM0_DFSDM_EXTRG1_PAD_SEL      PAD58

#define CAPC0_CAPC_CH1_PAD_PAD_SEL      PAD139

#define CAPC0_CAPC_CH2_PAD_PAD_SEL      PAD140

#define CAPC0_CAPC_CH3_PAD_PAD_SEL      PAD141

#define CAPC0_CAPC_CH4_PAD_PAD_SEL      PAD160

#define CAPC0_CAPC_CH5_PAD_PAD_SEL      PAD161

#define CAPC0_CAPC_CH6_PAD_PAD_SEL      PAD162

#define CAPC0_CAPC_CH7_PAD_PAD_SEL      PAD163

#define CAPC0_CAPC_CH0_PAD_PAD_SEL      PAD138

#define DBG_TDO_PAD_SEL      PAD123

#define DBG_TMS_PAD_SEL      PAD125

#define DBG_TCK_PAD_SEL      PAD124

#define DBG_TDI_PAD_SEL      PAD122

#define PID0_SDA0_PAD_SEL      PAD56

#define PID0_SDA1_PAD_SEL      PAD57

#define PID0_SDA2_PAD_SEL      PAD58

#define PID0_SDA3_PAD_SEL      PAD59

#define PID0_SDA4_PAD_SEL      PAD60

#define PID0_SDA5_PAD_SEL      PAD61

#define PID0_SDA6_PAD_SEL      PAD62

#define PID0_SDA7_PAD_SEL      PAD63

#define PID0_PAD_EPPO_RD_READY_PAD_SEL      PAD49

#define PID0_LED_WORKING_PAD_SEL      PAD50

#define PID0_EPPI_PAD_SCK_M_PAD_SEL      PAD51

#define PID0_EPPI_VLD_PAD_SEL      PAD52

#define PID0_EPPI_PAD_CS_N_0_PAD_SEL      PAD53

#define PID0_EPPI_PAD_CS_N_1_PAD_SEL      PAD54

#define PID0_EPPI_PAD_CS_N_2_PAD_SEL      PAD55

#define QSPI_XIP0_SCK_PAD_SEL      PAD4

#define QSPI_XIP0_CS_0_PAD_SEL      PAD0

#define QSPI_XIP0_DQ_0_PAD_SEL      PAD5

#define QSPI_XIP0_DQ_1_PAD_SEL      PAD1

#define QSPI_XIP0_DQ_2_PAD_SEL      PAD2

#define QSPI_XIP0_DQ_3_PAD_SEL      PAD3

#define QSPI_XIP1_SCK_PAD_SEL      PAD47

#define QSPI_XIP1_CS_0_PAD_SEL      PAD45

#define QSPI_XIP1_DQ_0_PAD_SEL      PAD48

#define QSPI_XIP1_DQ_1_PAD_SEL      PAD46

#define QSPI_XIP1_DQ_2_PAD_SEL      PAD43

#define QSPI_XIP1_DQ_3_PAD_SEL      PAD44

#define QSPI_XIP1_DQ_4_PAD_SEL      PAD39

#define QSPI_XIP1_DQ_5_PAD_SEL      PAD40

#define QSPI_XIP1_DQ_6_PAD_SEL      PAD41

#define QSPI_XIP1_DQ_7_PAD_SEL      PAD42

#define QSPI_XIP1_DQS_PAD_SEL      PAD38

#define QSPI_XIP2_SCK_PAD_SEL      PAD150

#define QSPI_XIP2_CS_0_PAD_SEL      PAD137

#define QSPI_XIP2_DQ_0_PAD_SEL      PAD148

#define QSPI_XIP2_DQ_1_PAD_SEL      PAD136

#define QSPI_XIP2_DQ_2_PAD_SEL      PAD135

#define QSPI_XIP2_DQ_3_PAD_SEL      PAD149

#define QSPI6_SCK_PAD_SEL      PAD129

#define QSPI6_CS_0_PAD_SEL      PAD141

#define QSPI6_DQ_0_PAD_SEL      PAD134

#define QSPI6_DQ_1_PAD_SEL      PAD138

#define QSPI6_DQ_2_PAD_SEL      PAD159

#define QSPI6_DQ_3_PAD_SEL      PAD160

#define DISP0_DISP_HS_PAD_SEL      PAD65

#define DISP0_DISP_VS_PAD_SEL      PAD64

#define DISP0_DISP_DE_PAD_SEL      PAD67

#define DISP0_DISP_PIXCLK_PAD_SEL      PAD66

#define DISP0_DISP_RED0_PAD_SEL      PAD75

#define DISP0_DISP_RED1_PAD_SEL      PAD74

#define DISP0_DISP_RED2_PAD_SEL      PAD73

#define DISP0_DISP_RED3_PAD_SEL      PAD72

#define DISP0_DISP_RED4_PAD_SEL      PAD71

#define DISP0_DISP_RED5_PAD_SEL      PAD70

#define DISP0_DISP_RED6_PAD_SEL      PAD69

#define DISP0_DISP_RED7_PAD_SEL      PAD68

#define DISP0_DISP_GREEN0_PAD_SEL      PAD83

#define DISP0_DISP_GREEN1_PAD_SEL      PAD82

#define DISP0_DISP_GREEN2_PAD_SEL      PAD81

#define DISP0_DISP_GREEN3_PAD_SEL      PAD80

#define DISP0_DISP_GREEN4_PAD_SEL      PAD79

#define DISP0_DISP_GREEN5_PAD_SEL      PAD78

#define DISP0_DISP_GREEN6_PAD_SEL      PAD77

#define DISP0_DISP_GREEN7_PAD_SEL      PAD76

#define DISP0_DISP_BLUE0_PAD_SEL      PAD91

#define DISP0_DISP_BLUE1_PAD_SEL      PAD90

#define DISP0_DISP_BLUE2_PAD_SEL      PAD89

#define DISP0_DISP_BLUE3_PAD_SEL      PAD88

#define DISP0_DISP_BLUE4_PAD_SEL      PAD87

#define DISP0_DISP_BLUE5_PAD_SEL      PAD86

#define DISP0_DISP_BLUE6_PAD_SEL      PAD85

#define DISP0_DISP_BLUE7_PAD_SEL      PAD84

#define DCMI0_DCMI_VS_PAD_SEL      PAD106

#define DCMI0_DCMI_HS_PAD_SEL      PAD107

#define DCMI0_DCMI_PIX_CLK_PAD_SEL      PAD112

#define DCMI0_DCMI_PIX0_PAD_SEL      PAD125

#define DCMI0_DCMI_PIX1_PAD_SEL      PAD124

#define DCMI0_DCMI_PIX2_PAD_SEL      PAD123

#define DCMI0_DCMI_PIX3_PAD_SEL      PAD122

#define DCMI0_DCMI_PIX4_PAD_SEL      PAD121

#define DCMI0_DCMI_PIX5_PAD_SEL      PAD120

#define DCMI0_DCMI_PIX6_PAD_SEL      PAD119

#define DCMI0_DCMI_PIX7_PAD_SEL      PAD118

#define DCMI0_DCMI_PIX8_PAD_SEL      PAD114

#define DCMI0_DCMI_PIX9_PAD_SEL      PAD116

#define DCMI0_DCMI_PIX10_PAD_SEL      PAD117

#define DCMI0_DCMI_PIX11_PAD_SEL      PAD115

#define DCMI0_DCMI_PIX12_PAD_SEL      PAD113

#define DCMI0_DCMI_PIX13_PAD_SEL      PAD111

#define DCMI0_DCMI_PIX14_PAD_SEL      PAD110

#define DCMI0_DCMI_PIX15_PAD_SEL      PAD108

#define DCMI0_DCMI_CAMCLK_PAD_SEL      PAD109

#define GMC0_GMC_CTL_DIR_PAD_SEL      PAD165

#define GMC0_GMC_DQ_DIR_PAD_SEL      PAD166

#define GMC0_SDR_CLK_PAD_SEL      PAD155

#define GMC0_SDR_CKE_0_PAD_SEL      PAD154

#define GMC0_SDR_CKE_1_PAD_SEL      PAD12

#define GMC0_SDR_CS_N_0_PAD_SEL      PAD153

#define GMC0_SDR_CS_N_1_PAD_SEL      PAD13

#define GMC0_SDR_RAS_N_PAD_SEL      PAD152

#define GMC0_SDR_CAS_N_PAD_SEL      PAD151

#define GMC0_SDR_WE_N_PAD_SEL      PAD139

#define GMC0_GMC_ADDR_0_PAD_SEL      PAD44

#define GMC0_GMC_ADDR_1_PAD_SEL      PAD43

#define GMC0_GMC_ADDR_2_PAD_SEL      PAD42

#define GMC0_GMC_ADDR_3_PAD_SEL      PAD41

#define GMC0_GMC_ADDR_4_PAD_SEL      PAD40

#define GMC0_GMC_ADDR_5_PAD_SEL      PAD39

#define GMC0_GMC_ADDR_6_PAD_SEL      PAD38

#define GMC0_GMC_ADDR_7_PAD_SEL      PAD37

#define GMC0_GMC_ADDR_8_PAD_SEL      PAD36

#define GMC0_GMC_ADDR_9_PAD_SEL      PAD35

#define GMC0_GMC_ADDR_10_PAD_SEL      PAD28

#define GMC0_GMC_ADDR_11_PAD_SEL      PAD27

#define GMC0_GMC_ADDR_12_PAD_SEL      PAD22

#define GMC0_GMC_ADDR_13_PAD_SEL      PAD21

#define GMC0_GMC_ADDR_14_PAD_SEL      PAD20

#define GMC0_GMC_ADDR_15_PAD_SEL      PAD19

#define GMC0_GMC_ADDR_16_PAD_SEL      PAD34

#define GMC0_GMC_ADDR_17_PAD_SEL      PAD33

#define GMC0_GMC_ADDR_18_PAD_SEL      PAD72

#define GMC0_GMC_ADDR_19_PAD_SEL      PAD23

#define GMC0_GMC_ADDR_20_PAD_SEL      PAD24

#define GMC0_GMC_ADDR_21_PAD_SEL      PAD18

#define GMC0_GMC_ADDR_22_PAD_SEL      PAD17

#define GMC0_GMC_ADDR_23_PAD_SEL      PAD16

#define GMC0_GMC_ADDR_24_PAD_SEL      PAD66

#define GMC0_GMC_ADDR_25_PAD_SEL      PAD65

#define GMC0_GMC_DQ_0_PAD_SEL      PAD147

#define GMC0_GMC_DQ_1_PAD_SEL      PAD146

#define GMC0_GMC_DQ_2_PAD_SEL      PAD145

#define GMC0_GMC_DQ_3_PAD_SEL      PAD144

#define GMC0_GMC_DQ_4_PAD_SEL      PAD143

#define GMC0_GMC_DQ_5_PAD_SEL      PAD142

#define GMC0_GMC_DQ_6_PAD_SEL      PAD133

#define GMC0_GMC_DQ_7_PAD_SEL      PAD132

#define GMC0_GMC_DQ_8_PAD_SEL      PAD131

#define GMC0_GMC_DQ_9_PAD_SEL      PAD130

#define GMC0_GMC_DQ_10_PAD_SEL      PAD128

#define GMC0_GMC_DQ_11_PAD_SEL      PAD127

#define GMC0_GMC_DQ_12_PAD_SEL      PAD93

#define GMC0_GMC_DQ_13_PAD_SEL      PAD92

#define GMC0_GMC_DQ_14_PAD_SEL      PAD83

#define GMC0_GMC_DQ_15_PAD_SEL      PAD82

#define GMC0_GMC_DQ_16_PAD_SEL      PAD11

#define GMC0_GMC_DQ_17_PAD_SEL      PAD10

#define GMC0_GMC_DQ_18_PAD_SEL      PAD9

#define GMC0_GMC_DQ_19_PAD_SEL      PAD8

#define GMC0_GMC_DQ_20_PAD_SEL      PAD7

#define GMC0_GMC_DQ_21_PAD_SEL      PAD6

#define GMC0_GMC_DQ_22_PAD_SEL      PAD5

#define GMC0_GMC_DQ_23_PAD_SEL      PAD4

#define GMC0_GMC_DQ_24_PAD_SEL      PAD3

#define GMC0_GMC_DQ_25_PAD_SEL      PAD2

#define GMC0_GMC_DQ_26_PAD_SEL      PAD1

#define GMC0_GMC_DQ_27_PAD_SEL      PAD0

#define GMC0_GMC_DQ_28_PAD_SEL      PAD164

#define GMC0_GMC_DQ_29_PAD_SEL      PAD163

#define GMC0_GMC_DQ_30_PAD_SEL      PAD162

#define GMC0_GMC_DQ_31_PAD_SEL      PAD161

#define GMC0_O_GMC_NPC_CLK_PAD_SEL      PAD151

#define GMC0_O_GMC_NPC_NADV_PAD_SEL      PAD152

#define GMC0_O_GMC_NPC_NE_0_PAD_SEL      PAD129

#define GMC0_O_GMC_NPC_NE_1_PAD_SEL      PAD134

#define GMC0_O_GMC_NPC_NE_2_PAD_SEL      PAD159

#define GMC0_O_GMC_NPC_NE_3_PAD_SEL      PAD160

#define GMC0_O_GMC_NPC_NWE_PAD_SEL      PAD153

#define GMC0_O_GMC_NPC_NOE_PAD_SEL      PAD154

#define GMC0_O_GMC_NPC_NWAIT_PAD_SEL      PAD155

#define GMC0_O_GMC_NBL_0_PAD_SEL      PAD140

#define GMC0_O_GMC_NBL_1_PAD_SEL      PAD141

#define GMC0_O_GMC_NBL_2_PAD_SEL      PAD14

#define GMC0_O_GMC_NBL_3_PAD_SEL      PAD15

#define XEC_GEN20_XMII_TXC_PAD_SEL      PAD25

#define XEC_GEN20_GMII_RXC_PAD_SEL      PAD26

#define XEC_GEN20_GMII_RXD_BIT0_PAD_SEL      PAD30

#define XEC_GEN20_GMII_TXD_BIT0_PAD_SEL      PAD24

#define XEC_GEN20_GMII_RXD_BIT1_PAD_SEL      PAD29

#define XEC_GEN20_GMII_TXD_BIT1_PAD_SEL      PAD23

#define XEC_GEN20_GMII_RXD_BIT2_PAD_SEL      PAD12

#define XEC_GEN20_GMII_TXD_BIT2_PAD_SEL      PAD10

#define XEC_GEN20_GMII_RXD_BIT3_PAD_SEL      PAD11

#define XEC_GEN20_GMII_TXD_BIT3_PAD_SEL      PAD6

#define XEC_GEN20_GMII_CRS_PAD_SEL      PAD14

#define XEC_GEN20_GMII_COL_PAD_SEL      PAD13

#define XEC_GEN20_GMII_RXDV_PAD_SEL      PAD31

#define XEC_GEN20_GMII_RXER_PAD_SEL      PAD32

#define XEC_GEN20_GMII_TXEN_PAD_SEL      PAD18

#define XEC_GEN20_GMII_TXER_PAD_SEL      PAD15

#define XEC_GEN20_MDIO_PAD_SEL      PAD16

#define XEC_GEN20_MDC_PAD_SEL      PAD17

#define XEC_GEN20_PPS_OUT_PAD_SEL      PAD36

#define XUC0_XUC_SOF_PAD_SEL      PAD121

#define XUC0_XCLK_PAD_PAD_SEL      PAD106

#define XUC0_XRSTN_PAD_PAD_SEL      PAD120

#define XUC0_XCLK_PLL_DIV2_P_PAD_PAD_SEL      PAD123

#define XUC0_XCLK_PLL_DIV2_N_PAD_PAD_SEL      PAD122

#define XUC0_ULPI_DATA_BIT0_PAD_SEL      PAD111

#define XUC0_ULPI_DATA_BIT1_PAD_SEL      PAD112

#define XUC0_ULPI_DATA_BIT2_PAD_SEL      PAD113

#define XUC0_ULPI_DATA_BIT3_PAD_SEL      PAD114

#define XUC0_ULPI_DATA_BIT4_PAD_SEL      PAD115

#define XUC0_ULPI_DATA_BIT5_PAD_SEL      PAD116

#define XUC0_ULPI_DATA_BIT6_PAD_SEL      PAD117

#define XUC0_ULPI_DATA_BIT7_PAD_SEL      PAD118

#define XUC0_ULPI_STP_PAD_SEL      PAD107

#define XUC0_ULPI_DIR_PAD_SEL      PAD108

#define XUC0_ULPI_NXT_PAD_SEL      PAD110

#define XUC0_DRVVBUS_PAD_SEL      PAD109

#define USB_TOP0_CLK480M_DIV16_PAD_SEL      PAD90

#define USB_TOP0_XUC_SOF_PAD_SEL      PAD91

#define USB_TOP0_DRVVBUS_PAD_SEL      PAD89

#define DBG_DDR_TOP_JTAG_EN_PAD_SEL      PAD126

#define SDIO0_SDCLK_PAD_SEL      PAD9

#define SDIO0_SDCMD_PAD_SEL      PAD8

#define SDIO0_SDDATA0_PAD_SEL      PAD7

#define SDIO0_SDDATA1_PAD_SEL      PAD6

#define SDIO0_SDDATA2_PAD_SEL      PAD11

#define SDIO0_SDDATA3_PAD_SEL      PAD10

#define SDIO0_SDDATA4_PAD_SEL      PAD12

#define SDIO0_SDDATA5_PAD_SEL      PAD13

#define SDIO0_SDDATA6_PAD_SEL      PAD14

#define SDIO0_SDDATA7_PAD_SEL      PAD15

#define HS_SDIO0_SDCLK_PAD_SEL      PAD129

#define HS_SDIO0_SDCLKIN_PAD_SEL      PAD130

#define HS_SDIO0_SDCMD_DIR_PAD_SEL      PAD131

#define HS_SDIO0_SDDATA0_DIR_PAD_SEL      PAD132

#define HS_SDIO0_SDDATA123_DIR_PAD_SEL      PAD133

#define HS_SDIO0_SDCMD_PAD_SEL      PAD134

#define HS_SDIO0_SDDATA0_PAD_SEL      PAD138

#define HS_SDIO0_SDDATA1_PAD_SEL      PAD139

#define HS_SDIO0_SDDATA2_PAD_SEL      PAD140

#define HS_SDIO0_SDDATA3_PAD_SEL      PAD141

#define HS_SDIO0_SDDATA4_PAD_SEL      PAD142

#define HS_SDIO0_SDDATA5_PAD_SEL      PAD143

#define HS_SDIO0_SDDATA6_PAD_SEL      PAD144

#define HS_SDIO0_SDDATA7_PAD_SEL      PAD145

#define IOMUX_CLK_IN1_PAD_SEL      PAD102

#define IOMUX_CLK_IN2_PAD_SEL      PAD103

#define IOMUX_CLK_IN3_PAD_SEL      PAD104

#define IOMUX_CLK_IN4_PAD_SEL      PAD105

#define IOMUX_SYS_PLL_DIV_32_CLK_T_PAD_SEL      PAD100

#define IOMUX_CORE1_PLL_DIV_32_CLK_T_PAD_SEL      PAD101

#define IOMUX_XUC_PLL_DIV_32_CLK_T_PAD_SEL      PAD95

#define IOMUX_ddr_top0_PLL_CLK_DIV32_PAD_SEL      PAD97

#define IOMUX_ICB_DIV_32_CLK_T_PAD_SEL      PAD96

#define IOMUX_HSI_DIV_2_CLK_T_PAD_SEL      PAD98

#define IOMUX_LSI_DIV_2_CLK_T_PAD_SEL      PAD99

#define RTC0_RTC_TAMP_IN_0_PAD_SEL      PAD1

#define RTC0_RTC_TAMP_OUT_0_PAD_SEL      PAD2

#define RTC0_RTC_TS_PAD_SEL      PAD0

#define PMU_PMIC_ACK_PAD_SEL      PAD4

#define PMU_PMIC_PWR_ON_PAD_SEL      PAD3

void board_init_pmp(void);
void board_disp0_init_v2(void);

#ifdef __cplusplus
}
#endif


/* ===== Board IOMUX Init Declarations (auto-generated) ===== */
void board_usart8_init(void);  /* USART8 */
void board_advanced_init(void);  /* ADVANCED */
void board_usart3_init(void);  /* USART3 */
void board_advanced_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_capc0_init(void);  /* CAPC0 */
void board_advanced8_init(void);  /* ADVANCED */
void board_advanced0_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_usart12_init(void);  /* USART12 */
void board_advanced6_init(void);  /* ADVANCED */
void board_gmc0_init(void);  /* GMC0 */
void board_advanced8_init_v2(void);  /* ADVANCED */
void board_qspi6_usart7_init(void);  /* QSPI6, USART7 */
void board_xkan2_init(void);  /* XKAN2 */
void board_advanced0_init(void);  /* ADVANCED */
void board_advanced11_init(void);  /* ADVANCED */
void board_advanced5_init(void);  /* ADVANCED */
void board_advanced15_init(void);  /* ADVANCED */
void board_usart1_usart2_init(void);  /* USART1, USART2 */
void board_qspi6_usart9_init(void);  /* QSPI6, USART9 */
void board_usart11_usart12_init(void);  /* USART11, USART12 */
void board_advanced7_init(void);  /* ADVANCED */
void board_i2c1_i2c2_init(void);  /* I2C1, I2C2 */
void board_advanced3_init(void);  /* ADVANCED */
void board_advanced1_init(void);  /* ADVANCED */
void board_advanced1_init_v2(void);  /* ADVANCED */
void board_qspi6_usart5_init(void);  /* QSPI6, USART5 */
void board_advanced7_init_v2(void);  /* ADVANCED */
void board_advanced15_init_v2(void);  /* ADVANCED */
void board_advanced11_init_v2(void);  /* ADVANCED */
void board_advanced10_init(void);  /* ADVANCED */
void board_usart1_init(void);  /* USART1 */
void board_advanced2_init(void);  /* ADVANCED */
void board_advanced6_init_v2(void);  /* ADVANCED */
void board_qspi5_init(void);  /* QSPI5 */
void board_usart11_usart12_init_v2(void);  /* USART11, USART12 */
void board_advanced3_init_v2(void);  /* ADVANCED */
void board_hs_init(void);  /* HS */
void board_advanced8_init_v3(void);  /* ADVANCED */
void board_i2c0_init(void);  /* I2C0 */
void board_qspi5_qspi6_init(void);  /* QSPI5, QSPI6 */
void board_advanced4_init(void);  /* ADVANCED */
void board_sai0_init(void);  /* SAI0 */
void board_lgpio0_init(void);  /* LGPIO0 */
void board_advanced9_init(void);  /* ADVANCED */
void board_dfsdm0_qspi6_init(void);  /* DFSDM0, QSPI6 */
void board_advanced8_init_v4(void);  /* ADVANCED */
void board_advanced3_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_advanced7_init_v3(void);  /* ADVANCED */
void board_advanced3_init_v3(void);  /* ADVANCED */
void board_qspi4_init(void);  /* QSPI4 */
void board_xkan1_xkan2_init(void);  /* XKAN1, XKAN2 */
void board_advanced0_lgpio0_init_v2(void);  /* ADVANCED, LGPIO0 */
void board_advanced0_init_v2(void);  /* ADVANCED */
void board_lgpio0_init_v2(void);  /* LGPIO0 */
void board_advanced13_init(void);  /* ADVANCED */
void board_usart2_init(void);  /* USART2 */
void board_advanced14_init(void);  /* ADVANCED */
void board_i2c1_init(void);  /* I2C1 */
void board_advanced11_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_advanced6_init_v3(void);  /* ADVANCED */
void board_qspi6_init(void);  /* QSPI6 */
void board_lgpio0_init_v3(void);  /* LGPIO0 */
void board_usart5_usart6_init(void);  /* USART5, USART6 */
void board_advanced1_init_v3(void);  /* ADVANCED */
void board_advanced3_init_v4(void);  /* ADVANCED */
void board_usart3_usart4_init(void);  /* USART3, USART4 */
void board_usart10_usart9_init(void);  /* USART10, USART9 */
void board_advanced8_init_v5(void);  /* ADVANCED */
void board_advanced14_init_v2(void);  /* ADVANCED */
void board_sai0_spdifrx0_init(void);  /* SAI0, SPDIFRX0 */
void board_advanced8_init_v6(void);  /* ADVANCED */
void board_advanced10_init_v2(void);  /* ADVANCED */
void board_advanced12_init(void);  /* ADVANCED */
void board_advanced11_init_v3(void);  /* ADVANCED */
void board_i2c2_init(void);  /* I2C2 */
void board_usart1_usart2_init_v2(void);  /* USART1, USART2 */
void board_advanced13_init_v2(void);  /* ADVANCED */
void board_advanced13_init_v3(void);  /* ADVANCED */
void board_advanced7_init_v4(void);  /* ADVANCED */
void board_advanced13_init_v4(void);  /* ADVANCED */
void board_usart3_usart4_init_v2(void);  /* USART3, USART4 */
void board_advanced3_init_v5(void);  /* ADVANCED */
void board_advanced5_init_v2(void);  /* ADVANCED */
void board_sdio0_init(void);  /* SDIO0 */
void board_advanced6_init_v4(void);  /* ADVANCED */
void board_advanced12_init_v2(void);  /* ADVANCED */
void board_advanced7_init_v5(void);  /* ADVANCED */
void board_xec_init(void);  /* XEC */
void board_advanced3_init_v6(void);  /* ADVANCED */
void board_advanced5_init_v3(void);  /* ADVANCED */
void board_usart10_usart9_init_v2(void);  /* USART10, USART9 */
void board_advanced10_init_v3(void);  /* ADVANCED */
void board_i2c0_i2c2icb0_init(void);  /* I2C0, I2C2ICB0 */
void board_pid0_init(void);  /* PID0 */
void board_usart7_init(void);  /* USART7 */
void board_usart11_init(void);  /* USART11 */
void board_advanced12_init_v3(void);  /* ADVANCED */
void board_advanced0_init_v3(void);  /* ADVANCED */
void board_xuc0_init(void);  /* XUC0 */
void board_usart4_init(void);  /* USART4 */
void board_advanced0_lgpio0_init_v3(void);  /* ADVANCED, LGPIO0 */
void board_xec_init_v2(void);  /* XEC */
void board_usart5_usart6_init_v2(void);  /* USART5, USART6 */
void board_advanced1_init_v4(void);  /* ADVANCED */
void board_usart3_usart4_init_v3(void);  /* USART3, USART4 */
void board_xkan0_init(void);  /* XKAN0 */
void board_advanced9_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_usart5_usart6_init_v3(void);  /* USART5, USART6 */
void board_advanced0_init_v4(void);  /* ADVANCED */
void board_i2c2_i2c3_init(void);  /* I2C2, I2C3 */
void board_advanced10_init_v4(void);  /* ADVANCED */
void board_i2c3_init(void);  /* I2C3 */
void board_advanced11_init_v4(void);  /* ADVANCED */
void board_advanced4_init_v2(void);  /* ADVANCED */
void board_advanced13_init_v5(void);  /* ADVANCED */
void board_advanced10_init_v5(void);  /* ADVANCED */
void board_advanced5_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_sai0_init_v2(void);  /* SAI0 */
void board_qspi6_init_v2(void);  /* QSPI6 */
void board_i2c2_i2c3_init_v2(void);  /* I2C2, I2C3 */
void board_advanced7_init_v6(void);  /* ADVANCED */
void board_advanced15_init_v3(void);  /* ADVANCED */
void board_advanced4_init_v3(void);  /* ADVANCED */
void board_usart6_init(void);  /* USART6 */
void board_advanced5_init_v4(void);  /* ADVANCED */
void board_qspi3_qspi4_init(void);  /* QSPI3, QSPI4 */
void board_advanced0_init_v5(void);  /* ADVANCED */
void board_advanced12_init_v4(void);  /* ADVANCED */
void board_advanced14_init_v3(void);  /* ADVANCED */
void board_advanced11_init_v5(void);  /* ADVANCED */
void board_qspi5_qspi6_init_v2(void);  /* QSPI5, QSPI6 */
void board_advanced7_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_advanced15_init_v4(void);  /* ADVANCED */
void board_advanced1_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_advanced15_init_v5(void);  /* ADVANCED */
void board_qspi3_init(void);  /* QSPI3 */
void board_advanced0_init_v6(void);  /* ADVANCED */
void board_usart7_usart8_init(void);  /* USART7, USART8 */
void board_advanced2_init_v2(void);  /* ADVANCED */
void board_advanced14_init_v4(void);  /* ADVANCED */
void board_advanced15_init_v6(void);  /* ADVANCED */
void board_advanced7_init_v7(void);  /* ADVANCED */
void board_advanced2_init_v3(void);  /* ADVANCED */
void board_qspi4_init_v2(void);  /* QSPI4 */
void board_usart1_usart2_init_v3(void);  /* USART1, USART2 */
void board_disp0_init(void);  /* DISP0 */
void board_usart5_init(void);  /* USART5 */
void board_advanced12_init_v5(void);  /* ADVANCED */
void board_qspi6_usart11_init(void);  /* QSPI6, USART11 */
void board_advanced5_init_v5(void);  /* ADVANCED */
void board_usart3_usart4_init_v4(void);  /* USART3, USART4 */
void board_advanced9_init_v2(void);  /* ADVANCED */
void board_advanced6_init_v5(void);  /* ADVANCED */
void board_advanced11_init_v6(void);  /* ADVANCED */
void board_advanced5_init_v6(void);  /* ADVANCED */
void board_advanced9_lgpio0_init_v2(void);  /* ADVANCED, LGPIO0 */
void board_usart9_init(void);  /* USART9 */
void board_advanced0_init_v7(void);  /* ADVANCED */
void board_dcmi0_disp0_init(void);  /* DCMI0, DISP0 */
void board_qspi6_usart1_init(void);  /* QSPI6, USART1 */
void board_usart7_usart8_init_v2(void);  /* USART7, USART8 */
void board_advanced4_init_v4(void);  /* ADVANCED */
void board_advanced11_init_v7(void);  /* ADVANCED */
void board_advanced9_init_v3(void);  /* ADVANCED */
void board_advanced14_init_v5(void);  /* ADVANCED */
void board_xkan1_init(void);  /* XKAN1 */
void board_advanced3_init_v7(void);  /* ADVANCED */
void board_advanced4_init_v5(void);  /* ADVANCED */
void board_advanced9_init_v4(void);  /* ADVANCED */
void board_usart7_usart8_init_v3(void);  /* USART7, USART8 */
void board_qspi_init(void);  /* QSPI */
void board_i2c1_i2c2_init_v2(void);  /* I2C1, I2C2 */
void board_qspi3_qspi4_init_v2(void);  /* QSPI3, QSPI4 */
void board_advanced4_init_v6(void);  /* ADVANCED */
void board_advanced2_init_v4(void);  /* ADVANCED */
void board_advanced6_init_v6(void);  /* ADVANCED */
void board_advanced14_init_v6(void);  /* ADVANCED */
void board_i3c0_init(void);  /* I3C0 */
void board_usart7_usart8_init_v4(void);  /* USART7, USART8 */
void board_gmc0_init_v2(void);  /* GMC0 */
void board_advanced9_init_v5(void);  /* ADVANCED */
void board_advanced9_init_v6(void);  /* ADVANCED */
void board_advanced9_init_v7(void);  /* ADVANCED */
void board_advanced10_init_v6(void);  /* ADVANCED */
void board_advanced10_init_v7(void);  /* ADVANCED */
void board_advanced12_init_v6(void);  /* ADVANCED */
void board_advanced4_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_usart10_usart9_init_v3(void);  /* USART10, USART9 */
void board_advanced15_init_v7(void);  /* ADVANCED */
void board_advanced10_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_advanced0_lgpio0_init_v4(void);  /* ADVANCED, LGPIO0 */
void board_advanced2_init_v5(void);  /* ADVANCED */
void board_usart1_init_v2(void);  /* USART1 */
void board_lgpio0_init_v4(void);  /* LGPIO0 */
void board_advanced2_lgpio0_init(void);  /* ADVANCED, LGPIO0 */
void board_advanced5_init_v7(void);  /* ADVANCED */
void board_usart1_usart2_init_v4(void);  /* USART1, USART2 */
void board_advanced4_init_v7(void);  /* ADVANCED */
void board_usart5_usart6_init_v4(void);  /* USART5, USART6 */
void board_advanced14_init_v7(void);  /* ADVANCED */
void board_usart11_usart12_init_v3(void);  /* USART11, USART12 */
void board_advanced12_init_v7(void);  /* ADVANCED */
void board_usart11_usart12_init_v4(void);  /* USART11, USART12 */
void board_qspi_init_v2(void);  /* QSPI */
void board_advanced1_init_v5(void);  /* ADVANCED */
void board_mdios0_xec_init(void);  /* MDIOS0, XEC */
void board_qspi6_usart3_init(void);  /* QSPI6, USART3 */
void board_advanced13_init_v6(void);  /* ADVANCED */
void board_advanced2_init_v6(void);  /* ADVANCED */
void board_advanced8_init_v7(void);  /* ADVANCED */
void board_qspi_init_v3(void);  /* QSPI */
void board_advanced2_init_v7(void);  /* ADVANCED */
void board_advanced13_init_v7(void);  /* ADVANCED */
void board_advanced1_init_v6(void);  /* ADVANCED */
void board_usart10_init(void);  /* USART10 */
void board_advanced6_init_v7(void);  /* ADVANCED */
void board_advanced0_lgpio0_init_v5(void);  /* ADVANCED, LGPIO0 */
void board_usart10_usart9_init_v4(void);  /* USART10, USART9 */

#endif /* _BOARD_T0_EVAL_H_ */
