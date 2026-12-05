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

/**
 * @file    STM32N6xx/cmparams.h
 * @brief   ARM Cortex-M55 parameters for the STM32N6xx.
 *
 * @defgroup ARMCMx_STM32N6xx STM32N6xx Specific Parameters
 * @ingroup ARMCMx_SPECIFIC
 * @details This file contains the Cortex-M55 specific parameters for the
 *          STM32N6xx platform.
 * @{
 */

#ifndef CMPARAMS_H
#define CMPARAMS_H

/**
 * @brief   Cortex core model.
 */
#define CORTEX_MODEL            55

/**
 * @brief   Floating Point unit presence.
 */
#define CORTEX_HAS_FPU          1

/**
 * @brief   Number of bits in priority masks.
 */
#define CORTEX_PRIORITY_BITS    4U

/* If the device type is not externally defined, for example from the Makefile,
   then a file named board.h is included. This file must contain a device
   definition compatible with the vendor include file.*/
#if !defined(STM32N645xx) && !defined(STM32N647xx) &&                       \
    !defined(STM32N655xx) && !defined(STM32N657xx)
#include "board.h"
#endif

/**
 * @brief   Number of interrupt vectors.
 * @note    This number does not include the 16 system vectors and must be
 *          rounded to a multiple of 8.
 * @note    The last vector in stm32n657xx.h is LTDC_UP_ERR_IRQn (194).
 */
#define CORTEX_NUM_VECTORS      200

/**
 * @brief   Number of MPU regions.
 * @note    TODO(N6): 16 comes from the port plan notes, RM0486 and PM0273
 *          do not state it: confirm with MPU_TYPE.DREGION on hardware.
 */
#define CORTEX_MPU_REGIONS      16

/**
 * @brief   Number of secure MPU regions.
 */
#define CORTEX_MPU_S_REGIONS    16

/* The following code is not processed when the file is included from an
   asm module.*/
#if !defined(_FROM_ASM_)

/* The platform runs entirely in secure state (SAU empty, RM0486 3.5.1):
   this selects the secure peripheral aliases also without -mcmse.*/
#if !defined(CPU_IN_SECURE_STATE)
#define CPU_IN_SECURE_STATE
#endif

/* Including the device CMSIS header. Note, we are not using the definitions
   from this header because we need this file to be usable also from
   assembler source files. We verify that the info matches instead.*/
#include "stm32n6xx.h"

/*lint -save -e9029 [10.4] Signedness comes from external files, it is
  unpredictable but gives no problems.*/
#if CORTEX_MODEL != __CORTEX_M
#error "CMSIS __CORTEX_M mismatch"
#endif

#if CORTEX_HAS_FPU != __FPU_PRESENT
#error "CMSIS __FPU_PRESENT mismatch"
#endif

#if CORTEX_PRIORITY_BITS != __NVIC_PRIO_BITS
#error "CMSIS __NVIC_PRIO_BITS mismatch"
#endif
/*lint -restore*/

#endif /* !defined(_FROM_ASM_) */

#endif /* CMPARAMS_H */

/** @} */
