TARGET = CORDIC_cordic0_cos_read_one

NUCLEI_SDK_ROOT = ../../../../..

SRCDIRS = .

INCDIRS = .

RISCV_ARCH = rv32imafdc_zba_zbb_zbc_zbs
RISCV_ABI = ilp32d

NMSIS_LIB = nmsis_dsp
NMSIS_LIB_ARCH = $(RISCV_ARCH)

LDLIBS += -lm 
LDFLAGS += -Wl,-u,_printf_float
include $(NUCLEI_SDK_ROOT)/Build/Makefile.base
