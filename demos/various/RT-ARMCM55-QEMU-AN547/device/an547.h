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

/* Minimal CMSIS device header for QEMU's mps3-an547 (Cortex-M55), core
   exceptions only: enough for the kernel port tests.*/

#ifndef AN547_H
#define AN547_H

typedef enum IRQn {
  NonMaskableInt_IRQn       = -14,
  HardFault_IRQn            = -13,
  MemoryManagement_IRQn     = -12,
  BusFault_IRQn             = -11,
  UsageFault_IRQn           = -10,
  SecureFault_IRQn          = -9,
  SVCall_IRQn               = -5,
  DebugMonitor_IRQn         = -4,
  PendSV_IRQn               = -2,
  SysTick_IRQn              = -1
} IRQn_Type;

#define __CM55_REV                0x0001U
#define __FPU_PRESENT             1U
#define __FPU_DP                  1U
#define __MPU_PRESENT             1U
#define __ICACHE_PRESENT          1U
#define __DCACHE_PRESENT          1U
#define __PMU_PRESENT             0U
#define __SAUREGION_PRESENT       1U
#define __DSP_PRESENT             1U
#define __VTOR_PRESENT            1U
#define __NVIC_PRIO_BITS          3U
#define __Vendor_SysTickConfig    0U

#include "core_cm55.h"

#endif /* AN547_H */
