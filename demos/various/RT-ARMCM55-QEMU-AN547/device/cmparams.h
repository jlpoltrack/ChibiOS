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

/* Cortex-M55 parameters for QEMU's mps3-an547. 3 priority bits: a value
   valid on any implementation with at least 3 bits.*/

#ifndef CMPARAMS_H
#define CMPARAMS_H

#define CORTEX_MODEL            55
#define CORTEX_HAS_FPU          1
#define CORTEX_PRIORITY_BITS    3U
#define CORTEX_NUM_VECTORS      96
#define CORTEX_MPU_REGIONS      16
#define CORTEX_MPU_S_REGIONS    16

#if !defined(_FROM_ASM_)
#include "an547.h"

#if CORTEX_MODEL != __CORTEX_M
#error "CMSIS __CORTEX_M mismatch"
#endif

#if CORTEX_HAS_FPU != __FPU_PRESENT
#error "CMSIS __FPU_PRESENT mismatch"
#endif

#if CORTEX_PRIORITY_BITS != __NVIC_PRIO_BITS
#error "CMSIS __NVIC_PRIO_BITS mismatch"
#endif
#endif /* !defined(_FROM_ASM_) */

#endif /* CMPARAMS_H */
