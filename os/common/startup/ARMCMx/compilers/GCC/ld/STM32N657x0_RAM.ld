/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

/*
 * STM32N657x0 memory setup, image running from internal RAM.
 *
 * The device has no internal flash. In development boot (BOOT1 high) the
 * boot ROM opens the debug port and loops, the debugger then loads this
 * image in RAM and starts it from Reset_Handler.
 *
 * All addresses are the secure aliases (0x1/0x3 prefixes, RM0486 3.5.1):
 * the CPU leaves the boot ROM in secure state and the SAU is left empty.
 *
 * - The image (vectors, code, constants, .data initializers) is linked at
 *   0x34180400 in AXISRAM2. It is where the boot ROM copies a first stage
 *   boot loader from flash (header at 0x34180000, code from 0x34180400 up
 *   to 0x341FFFFF, UM3234 3.9.2) and where ST projects load in development
 *   boot, so the same link can later be booted from flash with a header.
 * - Stacks, .data, .bss and heap are in AXISRAM1 (0x34064000, 624k, same
 *   base in any FLEXMEM configuration, RM0486 10.3.2). It is enabled at
 *   reset like AXISRAM2 (RCC_MEMENR reset value, RM0486 14.10.78) and is
 *   not used by the boot ROM.
 * - AXISRAM2 0x34100000..0x34105FFF holds boot ROM data and the boot context
 *   passed in R0 (UM3234 3.9.2), it is left out.
 * - AXISRAM1 and AXISRAM2 are erased by hardware on system reset (RM0486
 *   10.3.1): the image must be loaded again after each reset.
 * - ram1 size is for the reset TCM configuration, ram6 is off at reset and
 *   is enabled by the HAL (STM32_AXISRAMx_ENABLED).
 */
MEMORY
{
    flash0 (rx) : org = 0x34180400, len = 511k  /* AXISRAM2, FSBL window */
    flash1 (rx) : org = 0x00000000, len = 0
    flash2 (rx) : org = 0x00000000, len = 0
    flash3 (rx) : org = 0x00000000, len = 0
    flash4 (rx) : org = 0x00000000, len = 0
    flash5 (rx) : org = 0x00000000, len = 0
    flash6 (rx) : org = 0x00000000, len = 0
    flash7 (rx) : org = 0x00000000, len = 0
    ram0   (wx) : org = 0x34064000, len = 624k  /* AXISRAM1 */
    ram1   (wx) : org = 0x34000000, len = 400k  /* FLEXRAM */
    ram2   (wx) : org = 0x34106000, len = 488k  /* AXISRAM2, free part */
    ram3   (wx) : org = 0x30000000, len = 128k  /* DTCM */
    ram4   (wx) : org = 0x10000000, len = 64k   /* ITCM */
    ram5   (wx) : org = 0x38000000, len = 32k   /* AHBSRAM1+AHBSRAM2 */
    ram6   (wx) : org = 0x34200000, len = 1792k /* AXISRAM3..AXISRAM6 */
    ram7   (wx) : org = 0x3C000000, len = 8k    /* BKPSRAM */
}

/* For each data/text section two region are defined, a virtual region
   and a load region (_LMA suffix).*/

/* Flash region to be used for exception vectors.*/
REGION_ALIAS("VECTORS_FLASH", flash0);
REGION_ALIAS("VECTORS_FLASH_LMA", flash0);

/* Flash region to be used for constructors and destructors.*/
REGION_ALIAS("XTORS_FLASH", flash0);
REGION_ALIAS("XTORS_FLASH_LMA", flash0);

/* Flash region to be used for code text.*/
REGION_ALIAS("TEXT_FLASH", flash0);
REGION_ALIAS("TEXT_FLASH_LMA", flash0);

/* Flash region to be used for read only data.*/
REGION_ALIAS("RODATA_FLASH", flash0);
REGION_ALIAS("RODATA_FLASH_LMA", flash0);

/* Flash region to be used for various.*/
REGION_ALIAS("VARIOUS_FLASH", flash0);
REGION_ALIAS("VARIOUS_FLASH_LMA", flash0);

/* Flash region to be used for RAM(n) initialization data.*/
REGION_ALIAS("RAM_INIT_FLASH_LMA", flash0);

/* RAM region to be used for Main stack. This stack accommodates the processing
   of all exceptions and interrupts.*/
REGION_ALIAS("MAIN_STACK_RAM", ram0);

/* RAM region to be used for the process stack. This is the stack used by
   the main() function.*/
REGION_ALIAS("PROCESS_STACK_RAM", ram0);

/* RAM region to be used for data segment.*/
REGION_ALIAS("DATA_RAM", ram0);
REGION_ALIAS("DATA_RAM_LMA", flash0);

/* RAM region to be used for BSS segment.*/
REGION_ALIAS("BSS_RAM", ram0);

/* RAM region to be used for the default heap.*/
REGION_ALIAS("HEAP_RAM", ram0);

/* RAM region to be used for DMA3 link structures.*/
REGION_ALIAS("DMA3_RAM", ram0);

SECTIONS
{
    /* Special section for GPDMA links, it must not exceed 64kB in size.*/
    .dma3 (NOLOAD) : ALIGN(16)
    {
        __dma3_base__ = .;
        *(.dma3)
        *(.dma3.*)
        *(.bss.__dma3_*)
        . = ALIGN(4);
        __dma3_end__ = .;
    } > DMA3_RAM
}

/* Generic rules inclusion.*/
INCLUDE rules.ld
