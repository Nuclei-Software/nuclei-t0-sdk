/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/******************************************************************************
 * @file     gcc_t0_core0_flashxip.ld
 * @brief    GNU Linker Script for Nuclei N/NX based device in flashxip Download Mode
 * @version  V1.0.0
 * @date     17. Dec 2019
 ******************************************************************************/
OUTPUT_ARCH( "riscv" )

ENTRY( _start )

MEMORY
{
  flash (rxa!w) : ORIGIN = 0xb8000000, LENGTH = 16M
  /* System cache SRAM (0x9a000000..0x9a040000, 256K) is split into three areas:
   *   sram         : fixed address area for the LCD image
   *   ram          : cacheable code/data/heap/stack
   *   noncacheable : 64K buffer area, marked non-cacheable by PMA in the application
   */
  sram (wxa!r) : ORIGIN = 0x9a000000, LENGTH = 64K
  ram (wxa!r)   : ORIGIN = 0x9a010000, LENGTH = 128K
  noncacheable (wxa!r) : ORIGIN = 0x9a030000, LENGTH = 64K
}

REGION_ALIAS("ROM", flash)
REGION_ALIAS("RAM", ram)

PHDRS
{
  text PT_LOAD FLAGS(5);
  data PT_LOAD FLAGS(6);
  ram  PT_LOAD FLAGS(6);
  noncacheable PT_LOAD FLAGS(6);
  lcd PT_LOAD FLAGS(6);
  stack PT_LOAD FLAGS(6);
}

SECTIONS
{
  /* To provide symbol __STACK_SIZE, __HEAP_SIZE and __SMP_CPU_CNT */
  /* __STACK_SIZE is the reserved stack size for each hart. */
  PROVIDE(__STACK_SIZE = 2K);
  /* __HEAP_SIZE is the minimum heap space reserved in linker layout. */
  PROVIDE(__HEAP_SIZE = 2K);
  PROVIDE(__SMP_CPU_CNT = 1);
  __TOT_STACK_SIZE = __STACK_SIZE * __SMP_CPU_CNT;

  .init           :
  {
    /* vector table locate at ROM */
    *(.text.vtable)
    KEEP (*(.nor_flash_cfg))
    *(.text.vtable_s)
    *(.text.init)
    KEEP (*(SORT_NONE(.init)))
    . = ALIGN(4);
  } >ROM AT>ROM :text

  /* Code section located at ROM */
  .text           :
  {
    *(.text.unlikely .text.unlikely.*)
    *(.text.startup .text.startup.*)
    *(.text .text.*)
    *(.gnu.linkonce.t.*)
    /* readonly data placed in ROM */
    . = ALIGN(8);
    *(.srodata.cst16)
    *(.srodata.cst8)
    *(.srodata.cst4)
    *(.srodata.cst2)
    *(.srodata .srodata.*)
    *(.rdata)
    *(.rodata .rodata.*)
    *(.gnu.linkonce.r.*)
    /* rtt */
    . = ALIGN(8);
    __rt_init_start = .;
    KEEP(*(SORT(.rti_fn*)))
    __rt_init_end = .;
    . = ALIGN(8);
    __fsymtab_start = .;
    KEEP(*(FSymTab))
    __fsymtab_end = .;
    . = ALIGN(8);
    __vsymtab_start = .;
    KEEP(*(VSymTab))
    __vsymtab_end = .;
    /* section information for utest */
    __rt_utest_tc_tab_start = .;
    KEEP(*(UtestTcTab))
    __rt_utest_tc_tab_end = .;
    . = ALIGN(8);
    /* .fini */
    . = ALIGN(8);
    KEEP (*(SORT_NONE(.fini)))
    /* .preinit_array */
    . = ALIGN(8);
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array))
    PROVIDE_HIDDEN (__preinit_array_end = .);
    /* .init_array */
    . = ALIGN(8);
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
    KEEP (*(.init_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .ctors))
    PROVIDE_HIDDEN (__init_array_end = .);
    /* .fini_array */
    . = ALIGN(8);
    PROVIDE_HIDDEN (__fini_array_start = .);
    PROVIDE_HIDDEN (__libc_fini = _fini);
    KEEP (*(SORT_BY_INIT_PRIORITY(.fini_array.*) SORT_BY_INIT_PRIORITY(.dtors.*)))
    KEEP (*(.fini_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .dtors))
    PROVIDE_HIDDEN (__fini_array_end = .);
    /* .ctors */
     . = ALIGN(8);
    PROVIDE(__ctors_start__ = .);
    KEEP (*crtbegin.o(.ctors))
    KEEP (*crtbegin?.o(.ctors))
    KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .ctors))
    KEEP (*(SORT(.ctors.*)))
    KEEP (*(.ctors))
    PROVIDE(__ctors_end__ = .);
    /* .dtors */
    . = ALIGN(8);
    KEEP (*crtbegin.o(.dtors))
    KEEP (*crtbegin?.o(.dtors))
    KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .dtors))
    KEEP (*(SORT(.dtors.*)))
    KEEP (*(.dtors))
  } >ROM AT>ROM :text

  .riscv.jvt  :
  {
    /* https://github.com/riscv-non-isa/riscv-elf-psabi-doc/pull/349 */
    PROVIDE( __jvt_base$ = ALIGN(64) );
    *(.riscv.jvt .riscv.jvt.*)
  } >ROM AT>ROM :text

  PROVIDE( _ilm_lma = LOADADDR(.text) );
  PROVIDE( _ilm = ADDR(.text) );
  PROVIDE( _eilm = . );
  PROVIDE( _text_lma = LOADADDR(.text) );
  PROVIDE( _text = ADDR(.text) );
  PROVIDE (_etext = .);
  PROVIDE (__etext = .);
  PROVIDE (etext = .);

  .data            : ALIGN(8)
  {
    KEEP(*(.data.ctest*))
    *(.data .data.*)
    *(.gnu.linkonce.d.*)
    . = ALIGN(8);
    PROVIDE( __global_pointer$ = . + 0x800 );
    *(.sdata .sdata.* .sdata*)
    *(.gnu.linkonce.s.*)
    /* Fix undefined symbol: __eh_frame_start/__eh_frame_hdr_start/__eh_frame_end/__eh_frame_hdr_end */
    PROVIDE_HIDDEN (__eh_frame_hdr_start = .);
    *(.eh_frame_hdr)
    PROVIDE_HIDDEN (__eh_frame_hdr_end = .);
    PROVIDE_HIDDEN (__eh_frame_start = .);
    *(.eh_frame)
    PROVIDE_HIDDEN (__eh_frame_end = .);
    *(.gcc_except_table .gcc_except_table.*)
    . = ALIGN(8);
    /* CHERRYUSB host class registration table */
    __usbh_class_info_start__ = .;
    KEEP(*(SORT(.usbh_class_info*)))
    __usbh_class_info_end__ = .;
    . = ALIGN(8);
  } >RAM AT>ROM :data

  .tdata           : ALIGN(8)
  {
    PROVIDE( __tls_base = . );
    *(.tdata .tdata.* .gnu.linkonce.td.*)
  } >RAM AT>ROM :data

  PROVIDE( _data_lma = LOADADDR(.data) );
  PROVIDE( _data = ADDR(.data) );
  PROVIDE( _edata = . );
  PROVIDE( edata = . );

  PROVIDE( _fbss = . );
  PROVIDE( __bss_start = . );

  .tbss (NOLOAD)   : ALIGN(8)
  {
    *(.tbss .tbss.* .gnu.linkonce.tb.*)
    *(.tcommon)
    PROVIDE( __tls_end = . );
  } >RAM AT>RAM :ram

  .tbss_space (NOLOAD) : ALIGN(8)
  {
    . = . + SIZEOF(.tbss);
  } >RAM AT>RAM :ram

  .bss (NOLOAD)   : ALIGN(8)
  {
    *(.sbss*)
    *(.gnu.linkonce.sb.*)
    *(.bss .bss.*)
    *(.gnu.linkonce.b.*)
    *(COMMON)
    . = ALIGN(4);
  } >RAM AT>RAM :ram

  PROVIDE( _end = . );
  PROVIDE( end = . );

  /* 64K non-cacheable buffer area in the system cache SRAM.
   * Buffers placed here (__attribute__((section(".noncacheable")))) are not
   * cached, so DMA/USB can access them without cache maintenance. The area is
   * marked non-cacheable by the PMA configuration in the application code.
   */
  .noncacheable (NOLOAD) : ALIGN(64)
  {
    PROVIDE( __noncacheable_start__ = . );
    *(.noncacheable .noncacheable.*)
    . = ALIGN(64);
    PROVIDE( __noncacheable_end__ = . );
  } >noncacheable :noncacheable

  /* Bounds of the whole noncacheable memory region, used by the application
   * to program the PMA window (the section symbols above only cover the
   * buffers actually placed here, not the full 64K region). */
  __noncacheable_base = ORIGIN(noncacheable);
  __noncacheable_size = LENGTH(noncacheable);

  /* Custom section to place gImage_LCD280 at fixed address 0x9a000000 */
  .lcd_image_section : AT (0x9a000000)
  {
    PROVIDE(gImage_LCD280 = .);
    *(.lcd_image)
  } >sram :lcd

  /* Nuclei C Runtime Library requirements:
   * 1. heap need to be align at 16 bytes
   * 2. __heap_start and __heap_end symbol need to be defined
   * 3. reserved at least __HEAP_SIZE space for heap
   *
   * Note:
   * - __HEAP_SIZE defines the minimum reserved heap size in linker layout
   * - the C runtime heap implementation uses the range [__heap_start, __heap_end)
   * - therefore actual heap available at runtime can be larger than __HEAP_SIZE
   *   when there is extra free RAM between .bss/.heap and the stack region
   */
  .heap (NOLOAD)   : ALIGN(16)
  {
    . = ALIGN(16);
    PROVIDE( __heap_start = . );
    /* Reserve at least __HEAP_SIZE bytes for heap from low address upward. */
    . += __HEAP_SIZE;
    . = ALIGN(16);
    PROVIDE( __heap_limit = . );
  } >RAM AT>RAM :ram

  .stack ORIGIN(RAM) + LENGTH(RAM) - __TOT_STACK_SIZE (NOLOAD) :
  {
    . = ALIGN(16);
    /* Heap can grow up to the start of the reserved stack area. */
    PROVIDE( _heap_end = . );
    PROVIDE( __heap_end = . );
    PROVIDE( __stack_start__ = . );
    PROVIDE( __StackLimit = . );
    PROVIDE( __StackBottom = . );
    /* Reserve per-hart stack slots at the top of RAM. In SMP, overflow may
     * corrupt a neighboring hart stack.
     */
    . += __TOT_STACK_SIZE;
    . = ALIGN(16);
    PROVIDE( __StackTop = . );
    PROVIDE( _sp = . );
    PROVIDE( __rt_rvstack = . );
  } >RAM AT>RAM :stack
}
