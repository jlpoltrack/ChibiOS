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
 * @file    STM32N6xx/stm32_registry.h
 * @brief   STM32N6xx capabilities registry.
 * @note    Only the peripherals served by the current platform layer are
 *          described: ADC, GPIO, EXTI, I2C, SDMMC, SPI, TIM1..TIM18,
 *          USART/UART, FDCAN, USB, XSPI.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef STM32_REGISTRY_H
#define STM32_REGISTRY_H

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    STM32N6xx capabilities
 * @{
 */

/*===========================================================================*/
/* Common.                                                                   */
/*===========================================================================*/

/* DBGMCU attributes.
   TODO(N6): RM0486 does not say if DBGMCU needs RCC_MISCENR DBGEN, check.*/
#define STM32_DBGMCU_TIM1_STOP()            DBGMCU->APB2FZ1 |= DBGMCU_APB2FZ1_DBG_TIM1_STOP
#define STM32_DBGMCU_TIM2_STOP()            DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM2_STOP
#define STM32_DBGMCU_TIM3_STOP()            DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM3_STOP
#define STM32_DBGMCU_TIM4_STOP()            DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM4_STOP
#define STM32_DBGMCU_TIM5_STOP()            DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM5_STOP
#define STM32_DBGMCU_TIM8_STOP()            DBGMCU->APB2FZ1 |= DBGMCU_APB2FZ1_DBG_TIM8_STOP
#define STM32_DBGMCU_TIM9_STOP()            DBGMCU->APB2FZ1 |= DBGMCU_APB2FZ1_DBG_TIM9_STOP
#define STM32_DBGMCU_TIM10_STOP()           DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM10_STOP
#define STM32_DBGMCU_TIM11_STOP()           DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM11_STOP
#define STM32_DBGMCU_TIM12_STOP()           DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM12_STOP
#define STM32_DBGMCU_TIM13_STOP()           DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM13_STOP
#define STM32_DBGMCU_TIM14_STOP()           DBGMCU->APB1LFZ1 |= DBGMCU_APB1LFZ1_DBG_TIM14_STOP
#define STM32_DBGMCU_TIM15_STOP()           DBGMCU->APB2FZ1 |= DBGMCU_APB2FZ1_DBG_TIM15_STOP
#define STM32_DBGMCU_TIM16_STOP()           DBGMCU->APB2FZ1 |= DBGMCU_APB2FZ1_DBG_TIM16_STOP
#define STM32_DBGMCU_TIM17_STOP()           DBGMCU->APB2FZ1 |= DBGMCU_APB2FZ1_DBG_TIM17_STOP

/*===========================================================================*/
/* STM32N645xx, STM32N647xx, STM32N655xx, STM32N657xx.                       */
/*===========================================================================*/

#if defined(STM32N645xx) || defined(STM32N647xx) ||                         \
    defined(STM32N655xx) || defined(STM32N657xx) || defined(__DOXYGEN__)

/* ADC attributes (RM0486 Table 238), ADC1 and ADC2 share one IRQ.*/
#define STM32_HAS_ADC1                      TRUE
#define STM32_HAS_ADC2                      TRUE
#define STM32_HAS_ADC3                      FALSE
#define STM32_HAS_ADC4                      FALSE

/* DMA attributes.
   GPDMA1 and HPDMA1 are described in a separate file added with the DMA
   driver (branch n6-dma), without it the platform has no DMA.*/
#if defined(__has_include)
#if __has_include("stm32_dma_registry.h")
#include "stm32_dma_registry.h"
#endif
#endif

/* EXTI attributes (RM0486 table 138).
   Lines 64..77 are in the third registers group, not handled by EXTIv1.*/
#define STM32_EXTI_HAS_CR                   TRUE
#define STM32_EXTI_SEPARATE_RF              TRUE
#define STM32_EXTI_NUM_LINES                63
#define STM32_EXTI_IMR1_MASK                0xFFCF0000U
#define STM32_EXTI_IMR2_MASK                0xFEB7FE7FU

/* EXTICR port codes: A..H are 0..7, N..Q are 8..11 (RM0486 25.7.22) while
   the GPIO index by address is 13..16.*/
#define STM32_EXTI_PORT_INDEX(n)            (((n) >= 13U) ? ((n) - 5U) : (n))

/* I2C attributes.*/
#define STM32_I2C_SINGLE_IRQ                FALSE
/* ES0620 ES_8: spurious BERR in controller mode.*/
#define STM32_I2C_HAS_SPURIOUS_BERR         TRUE
#define STM32_HAS_I2C1                      TRUE
#define STM32_HAS_I2C2                      TRUE
#define STM32_HAS_I2C3                      TRUE
#define STM32_HAS_I2C4                      TRUE

/* GPIO attributes.*/
#define STM32_HAS_GPIOA                     TRUE
#define STM32_HAS_GPIOB                     TRUE
#define STM32_HAS_GPIOC                     TRUE
#define STM32_HAS_GPIOD                     TRUE
#define STM32_HAS_GPIOE                     TRUE
#define STM32_HAS_GPIOF                     TRUE
#define STM32_HAS_GPIOG                     TRUE
#define STM32_HAS_GPIOH                     TRUE
#define STM32_HAS_GPIOI                     FALSE
#define STM32_HAS_GPIOJ                     FALSE
#define STM32_HAS_GPIOK                     FALSE
#define STM32_HAS_GPION                     TRUE
#define STM32_HAS_GPIOO                     TRUE
#define STM32_HAS_GPIOP                     TRUE
#define STM32_HAS_GPIOQ                     TRUE
#define STM32_GPIO_EN_MASK                  (RCC_AHB4ENR_GPIOAEN |          \
                                             RCC_AHB4ENR_GPIOBEN |          \
                                             RCC_AHB4ENR_GPIOCEN |          \
                                             RCC_AHB4ENR_GPIODEN |          \
                                             RCC_AHB4ENR_GPIOEEN |          \
                                             RCC_AHB4ENR_GPIOFEN |          \
                                             RCC_AHB4ENR_GPIOGEN |          \
                                             RCC_AHB4ENR_GPIOHEN |          \
                                             RCC_AHB4ENR_GPIONEN |          \
                                             RCC_AHB4ENR_GPIOOEN |          \
                                             RCC_AHB4ENR_GPIOPEN |          \
                                             RCC_AHB4ENR_GPIOQEN)

/* SDMMC attributes, RIF indexes from RM0486 table 22: RISUP (secure and
   privileged attributes) and RIMU (IDMA bus master attributes).*/
#define STM32_HAS_SDMMC1                    TRUE
#define STM32_SDMMC1_RISUP_INDEX            53
#define STM32_SDMMC1_RIMU_INDEX             2
#define STM32_HAS_SDMMC2                    TRUE
#define STM32_SDMMC2_RISUP_INDEX            54
#define STM32_SDMMC2_RIMU_INDEX             3

/* SDMMCv2 names its IDMA address register IDMABASE0, the N6 has the single
   IDMABASER of H5 and U3.*/
#define IDMABASE0                           IDMABASER

/* SPI attributes (RM0486 table 657).
   SPI4 and SPI5 frames are limited to 16 bits, as the "not full feature"
   instances of other families.*/
#define STM32_HAS_SPI1                      TRUE
#define STM32_SPI1_FULL_FEATURE             TRUE

#define STM32_HAS_SPI2                      TRUE
#define STM32_SPI2_FULL_FEATURE             TRUE

#define STM32_HAS_SPI3                      TRUE
#define STM32_SPI3_FULL_FEATURE             TRUE

#define STM32_HAS_SPI4                      TRUE
#define STM32_SPI4_FULL_FEATURE             FALSE

#define STM32_HAS_SPI5                      TRUE
#define STM32_SPI5_FULL_FEATURE             FALSE

#define STM32_HAS_SPI6                      TRUE
#define STM32_SPI6_FULL_FEATURE             TRUE

/* TIM attributes (RM0486 table 502 for the TIM2..TIM5 counters size, chapters
   55, 56 and 57 for the channels of the other timers).*/
#define STM32_TIM_MAX_CHANNELS              6

#define STM32_HAS_TIM1                      TRUE
#define STM32_TIM1_IS_32BITS                FALSE
#define STM32_TIM1_CHANNELS                 6

#define STM32_HAS_TIM2                      TRUE
#define STM32_TIM2_IS_32BITS                TRUE
#define STM32_TIM2_CHANNELS                 4

#define STM32_HAS_TIM3                      TRUE
#define STM32_TIM3_IS_32BITS                FALSE
#define STM32_TIM3_CHANNELS                 4

#define STM32_HAS_TIM4                      TRUE
#define STM32_TIM4_IS_32BITS                TRUE
#define STM32_TIM4_CHANNELS                 4

#define STM32_HAS_TIM5                      TRUE
#define STM32_TIM5_IS_32BITS                TRUE
#define STM32_TIM5_CHANNELS                 4

#define STM32_HAS_TIM6                      TRUE
#define STM32_TIM6_IS_32BITS                FALSE
#define STM32_TIM6_CHANNELS                 0

#define STM32_HAS_TIM7                      TRUE
#define STM32_TIM7_IS_32BITS                FALSE
#define STM32_TIM7_CHANNELS                 0

#define STM32_HAS_TIM8                      TRUE
#define STM32_TIM8_IS_32BITS                FALSE
#define STM32_TIM8_CHANNELS                 6

/* TIM9..TIM14 have no DMA requests (RM0486 table 98).*/
#define STM32_HAS_TIM9                      TRUE
#define STM32_TIM9_IS_32BITS                FALSE
#define STM32_TIM9_CHANNELS                 2

#define STM32_HAS_TIM10                     TRUE
#define STM32_TIM10_IS_32BITS               FALSE
#define STM32_TIM10_CHANNELS                1

#define STM32_HAS_TIM11                     TRUE
#define STM32_TIM11_IS_32BITS               FALSE
#define STM32_TIM11_CHANNELS                1

#define STM32_HAS_TIM12                     TRUE
#define STM32_TIM12_IS_32BITS               FALSE
#define STM32_TIM12_CHANNELS                2

#define STM32_HAS_TIM13                     TRUE
#define STM32_TIM13_IS_32BITS               FALSE
#define STM32_TIM13_CHANNELS                1

#define STM32_HAS_TIM14                     TRUE
#define STM32_TIM14_IS_32BITS               FALSE
#define STM32_TIM14_CHANNELS                1

#define STM32_HAS_TIM15                     TRUE
#define STM32_TIM15_IS_32BITS               FALSE
#define STM32_TIM15_CHANNELS                2

#define STM32_HAS_TIM16                     TRUE
#define STM32_TIM16_IS_32BITS               FALSE
#define STM32_TIM16_CHANNELS                1

#define STM32_HAS_TIM17                     TRUE
#define STM32_TIM17_IS_32BITS               FALSE
#define STM32_TIM17_CHANNELS                1

/* TIM18 is a basic timer like TIM6 and TIM7 (RM0486 chapter 55).
   TODO(N6): no TIMv1 driver has a TIM18 instance, it cannot be used yet.*/
#define STM32_HAS_TIM18                     TRUE
#define STM32_TIM18_IS_32BITS               FALSE
#define STM32_TIM18_CHANNELS                0

#define STM32_HAS_TIM19                     FALSE
#define STM32_HAS_TIM20                     FALSE
#define STM32_HAS_TIM21                     FALSE
#define STM32_HAS_TIM22                     FALSE

/* USART attributes.*/
#define STM32_HAS_USART1                    TRUE
#define STM32_HAS_USART2                    TRUE
#define STM32_HAS_USART3                    TRUE
#define STM32_HAS_UART4                     TRUE
#define STM32_HAS_UART5                     TRUE
#define STM32_HAS_USART6                    TRUE
#define STM32_HAS_UART7                     TRUE
#define STM32_HAS_UART8                     TRUE
#define STM32_HAS_UART9                     TRUE
#define STM32_HAS_USART10                   TRUE
#define STM32_HAS_USART11                   FALSE
#define STM32_HAS_UART12                    FALSE
#define STM32_HAS_LPUART1                   TRUE

/* XSPI attributes (RM0486 table 194), behind the XSPIM I/O manager.*/
#define STM32_HAS_XSPI1                     TRUE
#define STM32_HAS_XSPI2                     TRUE
#define STM32_HAS_XSPI3                     TRUE

/* FDCAN attributes, served by application drivers (no ChibiOS driver).*/
#define STM32_HAS_FDCAN1                    TRUE
#define STM32_HAS_FDCAN2                    TRUE
#define STM32_HAS_FDCAN3                    TRUE

/* USB attributes, OTG1 with its embedded HS PHY (RM0486 table 736): 9
   endpoints with EP0 and 4KB of FIFO RAM. OTG2 is not supported.*/
#define STM32_OTG_STEPPING                  2
#define STM32_HAS_OTG1                      TRUE
#define STM32_OTG1_ENDPOINTS                8
#define STM32_OTG1_FIFO_MEM_SIZE            1024
#define STM32_HAS_OTG2                      FALSE
#define STM32_HAS_USB                       FALSE

#endif /* defined(STM32N645xx) || defined(STM32N647xx) ||
          defined(STM32N655xx) || defined(STM32N657xx) */

/** @} */

#endif /* STM32_REGISTRY_H */

/** @} */
