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
 * @file    STM32N6xx/stm32_isr.h
 * @brief   STM32N6xx ISR handler header.
 * @note    Vector numbers are the IRQn values of stm32n657xx.h, handler
 *          names are the vector table offsets, (16 + number) * 4.
 *
 * @addtogroup STM32N6xx_ISR
 * @{
 */

#ifndef STM32_ISR_H
#define STM32_ISR_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    ISRs suppressed in standard drivers
 * @{
 */
#define STM32_TIM1_SUPPRESS_ISR
#define STM32_TIM2_SUPPRESS_ISR
#define STM32_TIM3_SUPPRESS_ISR
#define STM32_TIM4_SUPPRESS_ISR
#define STM32_TIM5_SUPPRESS_ISR
#define STM32_TIM6_SUPPRESS_ISR
#define STM32_TIM7_SUPPRESS_ISR
#define STM32_TIM8_SUPPRESS_ISR
#define STM32_TIM9_SUPPRESS_ISR
#define STM32_TIM10_SUPPRESS_ISR
#define STM32_TIM11_SUPPRESS_ISR
#define STM32_TIM12_SUPPRESS_ISR
#define STM32_TIM13_SUPPRESS_ISR
#define STM32_TIM14_SUPPRESS_ISR
#define STM32_TIM15_SUPPRESS_ISR
#define STM32_TIM16_SUPPRESS_ISR
#define STM32_TIM17_SUPPRESS_ISR

#define STM32_SPI1_SUPPRESS_ISR
#define STM32_SPI2_SUPPRESS_ISR
#define STM32_SPI3_SUPPRESS_ISR
#define STM32_SPI4_SUPPRESS_ISR
#define STM32_SPI5_SUPPRESS_ISR
#define STM32_SPI6_SUPPRESS_ISR

#define STM32_USART1_SUPPRESS_ISR
#define STM32_USART2_SUPPRESS_ISR
#define STM32_USART3_SUPPRESS_ISR
#define STM32_UART4_SUPPRESS_ISR
#define STM32_UART5_SUPPRESS_ISR
#define STM32_USART6_SUPPRESS_ISR
#define STM32_UART7_SUPPRESS_ISR
#define STM32_UART8_SUPPRESS_ISR
#define STM32_UART9_SUPPRESS_ISR
#define STM32_USART10_SUPPRESS_ISR
#define STM32_LPUART1_SUPPRESS_ISR
/** @} */

/**
 * @name    ISR names and numbers
 * @{
 */
/*
 * ADC unit, one vector for ADC1 and ADC2.
 */
#define STM32_ADC12_HANDLER                 VectorF8

#define STM32_ADC12_NUMBER                  46

/*
 * EXTI unit.
 */
#define STM32_EXTI0_HANDLER                 Vector90
#define STM32_EXTI1_HANDLER                 Vector94
#define STM32_EXTI2_HANDLER                 Vector98
#define STM32_EXTI3_HANDLER                 Vector9C
#define STM32_EXTI4_HANDLER                 VectorA0
#define STM32_EXTI5_HANDLER                 VectorA4
#define STM32_EXTI6_HANDLER                 VectorA8
#define STM32_EXTI7_HANDLER                 VectorAC
#define STM32_EXTI8_HANDLER                 VectorB0
#define STM32_EXTI9_HANDLER                 VectorB4
#define STM32_EXTI10_HANDLER                VectorB8
#define STM32_EXTI11_HANDLER                VectorBC
#define STM32_EXTI12_HANDLER                VectorC0
#define STM32_EXTI13_HANDLER                VectorC4
#define STM32_EXTI14_HANDLER                VectorC8
#define STM32_EXTI15_HANDLER                VectorCC

#define STM32_EXTI0_NUMBER                  20
#define STM32_EXTI1_NUMBER                  21
#define STM32_EXTI2_NUMBER                  22
#define STM32_EXTI3_NUMBER                  23
#define STM32_EXTI4_NUMBER                  24
#define STM32_EXTI5_NUMBER                  25
#define STM32_EXTI6_NUMBER                  26
#define STM32_EXTI7_NUMBER                  27
#define STM32_EXTI8_NUMBER                  28
#define STM32_EXTI9_NUMBER                  29
#define STM32_EXTI10_NUMBER                 30
#define STM32_EXTI11_NUMBER                 31
#define STM32_EXTI12_NUMBER                 32
#define STM32_EXTI13_NUMBER                 33
#define STM32_EXTI14_NUMBER                 34
#define STM32_EXTI15_NUMBER                 35

/*
 * FDCAN units.
 */
#define STM32_FDCAN1_IT0_HANDLER            Vector310
#define STM32_FDCAN1_IT1_HANDLER            Vector314
#define STM32_FDCAN2_IT0_HANDLER            Vector318
#define STM32_FDCAN2_IT1_HANDLER            Vector31C
#define STM32_FDCAN3_IT0_HANDLER            Vector320
#define STM32_FDCAN3_IT1_HANDLER            Vector324

#define STM32_FDCAN1_IT0_NUMBER             180
#define STM32_FDCAN1_IT1_NUMBER             181
#define STM32_FDCAN2_IT0_NUMBER             182
#define STM32_FDCAN2_IT1_NUMBER             183
#define STM32_FDCAN3_IT0_NUMBER             184
#define STM32_FDCAN3_IT1_NUMBER             185

/*
 * I2C units.
 */
#define STM32_I2C1_EV_HANDLER               Vector1D0
#define STM32_I2C1_ER_HANDLER               Vector1D4
#define STM32_I2C2_EV_HANDLER               Vector1D8
#define STM32_I2C2_ER_HANDLER               Vector1DC
#define STM32_I2C3_EV_HANDLER               Vector1E0
#define STM32_I2C3_ER_HANDLER               Vector1E4
#define STM32_I2C4_EV_HANDLER               Vector1E8
#define STM32_I2C4_ER_HANDLER               Vector1EC

#define STM32_I2C1_EV_NUMBER                100
#define STM32_I2C1_ER_NUMBER                101
#define STM32_I2C2_EV_NUMBER                102
#define STM32_I2C2_ER_NUMBER                103
#define STM32_I2C3_EV_NUMBER                104
#define STM32_I2C3_ER_NUMBER                105
#define STM32_I2C4_EV_NUMBER                106
#define STM32_I2C4_ER_NUMBER                107

/*
 * TIM units.
 */
#define STM32_TIM1_BRK_HANDLER              Vector200
#define STM32_TIM1_UP_HANDLER               Vector204
#define STM32_TIM1_TRGCO_HANDLER            Vector208
#define STM32_TIM1_CC_HANDLER               Vector20C
#define STM32_TIM2_HANDLER                  Vector210
#define STM32_TIM3_HANDLER                  Vector214
#define STM32_TIM4_HANDLER                  Vector218
#define STM32_TIM5_HANDLER                  Vector21C
#define STM32_TIM6_HANDLER                  Vector220
#define STM32_TIM7_HANDLER                  Vector224
#define STM32_TIM8_BRK_HANDLER              Vector228
#define STM32_TIM8_UP_HANDLER               Vector22C
#define STM32_TIM8_TRGCO_HANDLER            Vector230
#define STM32_TIM8_CC_HANDLER               Vector234
#define STM32_TIM9_HANDLER                  Vector238
#define STM32_TIM10_HANDLER                 Vector23C
#define STM32_TIM11_HANDLER                 Vector240
#define STM32_TIM12_HANDLER                 Vector244
#define STM32_TIM13_HANDLER                 Vector248
#define STM32_TIM14_HANDLER                 Vector24C
#define STM32_TIM15_HANDLER                 Vector250
#define STM32_TIM16_HANDLER                 Vector254
#define STM32_TIM17_HANDLER                 Vector258
#define STM32_TIM18_HANDLER                 Vector25C

#define STM32_TIM1_BRK_NUMBER               112
#define STM32_TIM1_UP_NUMBER                113
#define STM32_TIM1_TRGCO_NUMBER             114
#define STM32_TIM1_CC_NUMBER                115
#define STM32_TIM2_NUMBER                   116
#define STM32_TIM3_NUMBER                   117
#define STM32_TIM4_NUMBER                   118
#define STM32_TIM5_NUMBER                   119
#define STM32_TIM6_NUMBER                   120
#define STM32_TIM7_NUMBER                   121
#define STM32_TIM8_BRK_NUMBER               122
#define STM32_TIM8_UP_NUMBER                123
#define STM32_TIM8_TRGCO_NUMBER             124
#define STM32_TIM8_CC_NUMBER                125
#define STM32_TIM9_NUMBER                   126
#define STM32_TIM10_NUMBER                  127
#define STM32_TIM11_NUMBER                  128
#define STM32_TIM12_NUMBER                  129
#define STM32_TIM13_NUMBER                  130
#define STM32_TIM14_NUMBER                  131
#define STM32_TIM15_NUMBER                  132
#define STM32_TIM16_NUMBER                  133
#define STM32_TIM17_NUMBER                  134
#define STM32_TIM18_NUMBER                  135

/*
 * SDMMC units.
 */
#define STM32_SDMMC1_HANDLER                Vector2F8
#define STM32_SDMMC2_HANDLER                Vector2FC

#define STM32_SDMMC1_NUMBER                 174
#define STM32_SDMMC2_NUMBER                 175

/*
 * SPI units.
 */
#define STM32_SPI1_HANDLER                  Vector2A4
#define STM32_SPI2_HANDLER                  Vector2A8
#define STM32_SPI3_HANDLER                  Vector2AC
#define STM32_SPI4_HANDLER                  Vector2B0
#define STM32_SPI5_HANDLER                  Vector2B4
#define STM32_SPI6_HANDLER                  Vector2B8

#define STM32_SPI1_NUMBER                   153
#define STM32_SPI2_NUMBER                   154
#define STM32_SPI3_NUMBER                   155
#define STM32_SPI4_NUMBER                   156
#define STM32_SPI5_NUMBER                   157
#define STM32_SPI6_NUMBER                   158

/*
 * USART/UART units.
 */
#define STM32_USART1_HANDLER                Vector2BC
#define STM32_USART2_HANDLER                Vector2C0
#define STM32_USART3_HANDLER                Vector2C4
#define STM32_UART4_HANDLER                 Vector2C8
#define STM32_UART5_HANDLER                 Vector2CC
#define STM32_USART6_HANDLER                Vector2D0
#define STM32_UART7_HANDLER                 Vector2D4
#define STM32_UART8_HANDLER                 Vector2D8
#define STM32_UART9_HANDLER                 Vector2DC
#define STM32_USART10_HANDLER               Vector2E0
#define STM32_LPUART1_HANDLER               Vector2E4

#define STM32_USART1_NUMBER                 159
#define STM32_USART2_NUMBER                 160
#define STM32_USART3_NUMBER                 161
#define STM32_UART4_NUMBER                  162
#define STM32_UART5_NUMBER                  163
#define STM32_USART6_NUMBER                 164
#define STM32_UART7_NUMBER                  165
#define STM32_UART8_NUMBER                  166
#define STM32_UART9_NUMBER                  167
#define STM32_USART10_NUMBER                168
#define STM32_LPUART1_NUMBER                169

/*
 * USB units.
 */
#define STM32_OTG1_HANDLER                  Vector304

#define STM32_OTG1_NUMBER                   177

/*
 * XSPI units.
 */
#define STM32_XSPI1_HANDLER                 Vector2E8
#define STM32_XSPI2_HANDLER                 Vector2EC
#define STM32_XSPI3_HANDLER                 Vector2F0

#define STM32_XSPI1_NUMBER                  170
#define STM32_XSPI2_NUMBER                  171
#define STM32_XSPI3_NUMBER                  172
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void irqInit(void);
  void irqDeinit(void);
#ifdef __cplusplus
}
#endif

#endif /* STM32_ISR_H */

/** @} */
