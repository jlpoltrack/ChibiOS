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

#ifndef MCUCONF_H
#define MCUCONF_H

/*
 * STM32N6xx drivers configuration.
 * The following settings override the default settings present in
 * the various device driver implementation headers.
 * Note that the settings for each driver only have effect if the whole
 * driver is enabled in halconf.h.
 *
 * IRQ priorities:
 * 15...0       Lowest...Highest.
 */

#define STM32N6xx_MCUCONF
#define STM32N657_MCUCONF

/*
 * HAL driver general settings.
 */
#define STM32_NO_INIT                       FALSE

/*
 * PWR settings, external core supply and VOS low as ST's Nucleo projects.
 */
#define STM32_PWR_SUPPLY                    STM32_PWR_SUPPLY_EXTERNAL
#define STM32_VOS                           STM32_VOS_LOW
#define STM32_IOCOMP_WORKAROUND             TRUE

/*
 * Clock settings.
 * HSE 48MHz / 4 * 100 = PLL1 1200MHz, CPU 600MHz (IC1), buses 400MHz (IC2),
 * HCLK and PCLKx 200MHz, timers 400MHz.
 */
#define STM32_HSE_ENABLED                   TRUE
#define STM32_HSE_STABILIZATION_TIME        2000U
#define STM32_PLL1_ENABLED                  TRUE
#define STM32_PLL1SEL                       STM32_PLL1SEL_HSE
#define STM32_PLL1_DIVM                     4
#define STM32_PLL1_DIVN                     100
#define STM32_PLL1_PDIV1                    1
#define STM32_PLL1_PDIV2                    1
#define STM32_IC1_DIV                       2
#define STM32_IC2_DIV                       3
#define STM32_IC6_DIV                       4
#define STM32_IC11_DIV                      3
#define STM32_IC19_DIV                      15
#define STM32_IC3_DIV                       24
#define STM32_CPUSW                        STM32_CPUSW_IC1
#define STM32_SYSSW                         STM32_SYSSW_IC2_IC6_IC11
#define STM32_HPRE                          STM32_HPRE_DIV2
#define STM32_TIMPRE                        STM32_TIMPRE_DIV1

/*
 * Peripherals clock sources.
 */
#define STM32_USART1SEL                     STM32_UARTSEL_HSI
#define STM32_USART2SEL                     STM32_UARTSEL_HSI
#define STM32_USART3SEL                     STM32_UARTSEL_HSI
#define STM32_UART4SEL                      STM32_UARTSEL_HSI
#define STM32_UART5SEL                      STM32_UARTSEL_HSI
#define STM32_USART6SEL                     STM32_UARTSEL_HSI
#define STM32_UART7SEL                      STM32_UARTSEL_HSI
#define STM32_UART8SEL                      STM32_UARTSEL_HSI
#define STM32_UART9SEL                      STM32_UARTSEL_HSI
#define STM32_USART10SEL                    STM32_UARTSEL_HSI
#define STM32_LPUART1SEL                    STM32_UARTSEL_HSI
#define STM32_I2C1SEL                       STM32_I2CSEL_HSI
#define STM32_I2C2SEL                       STM32_I2CSEL_HSI
#define STM32_I2C3SEL                       STM32_I2CSEL_HSI
#define STM32_I2C4SEL                       STM32_I2CSEL_HSI
#define STM32_SPI1SEL                       STM32_SPISEL_HSI
#define STM32_SPI2SEL                       STM32_SPISEL_HSI
#define STM32_SPI3SEL                       STM32_SPISEL_HSI
#define STM32_SPI4SEL                       STM32_SPISEL_HSI
#define STM32_SPI5SEL                       STM32_SPISEL_HSI
#define STM32_SPI6SEL                       STM32_SPISEL_HSI
#define STM32_ADC12SEL                      STM32_ADC12SEL_HSI
#define STM32_ADC12PRE                      2U
#define STM32_FDCANSEL                      STM32_FDCANSEL_IC19
#define STM32_XSPI1SEL                      STM32_XSPISEL_HCLK
#define STM32_XSPI2SEL                      STM32_XSPISEL_IC3
#define STM32_XSPI3SEL                      STM32_XSPISEL_HCLK

/*
 * Memory settings, AXISRAM3..6 are off after reset.
 */
#define STM32_AXISRAM3_ENABLED              TRUE
#define STM32_AXISRAM4_ENABLED              TRUE
#define STM32_AXISRAM5_ENABLED              TRUE
#define STM32_AXISRAM6_ENABLED              TRUE

/*
 * IRQ system settings.
 */
#define STM32_IRQ_EXTI0_PRIORITY            6
#define STM32_IRQ_EXTI1_PRIORITY            6
#define STM32_IRQ_EXTI2_PRIORITY            6
#define STM32_IRQ_EXTI3_PRIORITY            6
#define STM32_IRQ_EXTI4_PRIORITY            6
#define STM32_IRQ_EXTI5_PRIORITY            6
#define STM32_IRQ_EXTI6_PRIORITY            6
#define STM32_IRQ_EXTI7_PRIORITY            6
#define STM32_IRQ_EXTI8_PRIORITY            6
#define STM32_IRQ_EXTI9_PRIORITY            6
#define STM32_IRQ_EXTI10_PRIORITY           6
#define STM32_IRQ_EXTI11_PRIORITY           6
#define STM32_IRQ_EXTI12_PRIORITY           6
#define STM32_IRQ_EXTI13_PRIORITY           6
#define STM32_IRQ_EXTI14_PRIORITY           6
#define STM32_IRQ_EXTI15_PRIORITY           6

#define STM32_IRQ_I2C1_PRIORITY             5
#define STM32_IRQ_I2C2_PRIORITY             5
#define STM32_IRQ_I2C3_PRIORITY             5
#define STM32_IRQ_I2C4_PRIORITY             5

#define STM32_IRQ_SDMMC1_PRIORITY           9
#define STM32_IRQ_SDMMC2_PRIORITY           9

#define STM32_IRQ_SPI1_PRIORITY             10
#define STM32_IRQ_SPI2_PRIORITY             10
#define STM32_IRQ_SPI3_PRIORITY             10
#define STM32_IRQ_SPI4_PRIORITY             10
#define STM32_IRQ_SPI5_PRIORITY             10
#define STM32_IRQ_SPI6_PRIORITY             10

#define STM32_IRQ_TIM1_UP_PRIORITY          7
#define STM32_IRQ_TIM1_CC_PRIORITY          7
#define STM32_IRQ_TIM2_PRIORITY             7
#define STM32_IRQ_TIM3_PRIORITY             7
#define STM32_IRQ_TIM4_PRIORITY             7
#define STM32_IRQ_TIM5_PRIORITY             7
#define STM32_IRQ_TIM6_PRIORITY             7
#define STM32_IRQ_TIM7_PRIORITY             7
#define STM32_IRQ_TIM8_UP_PRIORITY          7
#define STM32_IRQ_TIM8_CC_PRIORITY          7
#define STM32_IRQ_TIM9_PRIORITY             7
#define STM32_IRQ_TIM10_PRIORITY            7
#define STM32_IRQ_TIM11_PRIORITY            7
#define STM32_IRQ_TIM12_PRIORITY            7
#define STM32_IRQ_TIM13_PRIORITY            7
#define STM32_IRQ_TIM14_PRIORITY            7
#define STM32_IRQ_TIM15_PRIORITY            7
#define STM32_IRQ_TIM16_PRIORITY            7
#define STM32_IRQ_TIM17_PRIORITY            7

#define STM32_IRQ_USART1_PRIORITY           12
#define STM32_IRQ_USART2_PRIORITY           12
#define STM32_IRQ_USART3_PRIORITY           12
#define STM32_IRQ_UART4_PRIORITY            12
#define STM32_IRQ_UART5_PRIORITY            12
#define STM32_IRQ_USART6_PRIORITY           12
#define STM32_IRQ_UART7_PRIORITY            12
#define STM32_IRQ_UART8_PRIORITY            12
#define STM32_IRQ_UART9_PRIORITY            12
#define STM32_IRQ_USART10_PRIORITY          12
#define STM32_IRQ_LPUART1_PRIORITY          12

/*
 * DMA driver system settings.
 * The DMA channels are made secure and privileged like the CPU.
 */
#define STM32_DMA3_SECURE_MODE              TRUE

/*
 * ADC driver system settings.
 */
#define STM32_ADC_COMPACT_SAMPLES           FALSE
#define STM32_ADC_USE_ADC1                  FALSE
#define STM32_ADC_USE_ADC2                  FALSE
#define STM32_ADC_ADC1_DMA_PRIORITY         2
#define STM32_ADC_ADC2_DMA_PRIORITY         2
#define STM32_ADC_ADC1_DMA_IRQ_PRIORITY     5
#define STM32_ADC_ADC2_DMA_IRQ_PRIORITY     5
#define STM32_ADC_ADC12_IRQ_PRIORITY        5
#define STM32_ADC_ADC1_DMA3_CHANNEL         STM32_DMA3_MASK_FIFO2
#define STM32_ADC_ADC2_DMA3_CHANNEL         STM32_DMA3_MASK_FIFO2

/*
 * I2C driver system settings.
 */
#define STM32_I2C_USE_I2C1                  FALSE
#define STM32_I2C_USE_I2C2                  FALSE
#define STM32_I2C_USE_I2C3                  FALSE
#define STM32_I2C_USE_I2C4                  FALSE
#define STM32_I2C_BUSY_TIMEOUT              50
#define STM32_I2C_I2C1_DMA_PRIORITY         3
#define STM32_I2C_I2C2_DMA_PRIORITY         3
#define STM32_I2C_I2C3_DMA_PRIORITY         3
#define STM32_I2C_I2C4_DMA_PRIORITY         3
#define STM32_I2C_I2C1_DMA3_CHANNEL         STM32_DMA3_MASK_FIFO2
#define STM32_I2C_I2C2_DMA3_CHANNEL         STM32_DMA3_MASK_FIFO2
#define STM32_I2C_I2C3_DMA3_CHANNEL         STM32_DMA3_MASK_FIFO2
#define STM32_I2C_I2C4_DMA3_CHANNEL         STM32_DMA3_MASK_FIFO2
#define STM32_I2C_DMA_ERROR_HOOK(i2cp)      osalSysHalt("DMA failure")

/*
 * SDC driver system settings.
 */
#define STM32_SDC_USE_SDMMC1                FALSE
#define STM32_SDC_USE_SDMMC2                FALSE
#define STM32_SDC_SDMMC_UNALIGNED_SUPPORT   TRUE
#define STM32_SDC_SDMMC_WRITE_TIMEOUT       10000
#define STM32_SDC_SDMMC_READ_TIMEOUT        10000
#define STM32_SDC_SDMMC_CLOCK_DELAY         10
#define STM32_SDC_SDMMC_PWRSAV              TRUE

/*
 * SERIAL driver system settings.
 */
#define STM32_SERIAL_USE_USART1             TRUE
#define STM32_SERIAL_USE_USART2             FALSE
#define STM32_SERIAL_USE_USART3             FALSE
#define STM32_SERIAL_USE_UART4              FALSE
#define STM32_SERIAL_USE_UART5              FALSE
#define STM32_SERIAL_USE_USART6             FALSE
#define STM32_SERIAL_USE_UART7              FALSE
#define STM32_SERIAL_USE_UART8              FALSE
#define STM32_SERIAL_USE_UART9              FALSE
#define STM32_SERIAL_USE_USART10            FALSE
#define STM32_SERIAL_USE_LPUART1            FALSE

/*
 * SPI driver system settings.
 */
#define STM32_SPI_USE_SPI1                  FALSE
#define STM32_SPI_USE_SPI2                  FALSE
#define STM32_SPI_USE_SPI3                  FALSE
#define STM32_SPI_USE_SPI4                  FALSE
#define STM32_SPI_USE_SPI5                  FALSE
#define STM32_SPI_USE_SPI6                  FALSE
#define STM32_SPI_SPI1_RX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI1_TX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI2_RX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI2_TX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI3_RX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI3_TX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI4_RX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI4_TX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI5_RX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI5_TX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI6_RX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI6_TX_DMA3_CHANNEL      STM32_DMA3_MASK_FIFO2
#define STM32_SPI_SPI1_DMA_PRIORITY         1
#define STM32_SPI_SPI2_DMA_PRIORITY         1
#define STM32_SPI_SPI3_DMA_PRIORITY         1
#define STM32_SPI_SPI4_DMA_PRIORITY         1
#define STM32_SPI_SPI5_DMA_PRIORITY         1
#define STM32_SPI_SPI6_DMA_PRIORITY         1
#define STM32_SPI_DMA_ERROR_HOOK(spip)      osalSysHalt("DMA failure")

/*
 * USB driver system settings, OTG1 only.
 */
#define STM32_USB_USE_OTG1                  FALSE
#define STM32_USB_OTG1_IRQ_PRIORITY         14
#define STM32_USB_OTG1_RX_FIFO_SIZE         512
#define STM32_USB_HOST_WAKEUP_DURATION      2

/*
 * WSPI driver system settings.
 * XSPI2 on port 2 is the Nucleo octal NOR, kernel clock IC3 50MHz.
 */
#define STM32_WSPI_USE_XSPI1                FALSE
#define STM32_WSPI_USE_XSPI2                FALSE
#define STM32_WSPI_USE_XSPI3                FALSE
#define STM32_WSPI_XSPIM_CR                 STM32_XSPIM_CR_DIRECT
#define STM32_WSPI_XSPI1_PRESCALER_VALUE    1
#define STM32_WSPI_XSPI2_PRESCALER_VALUE    1
#define STM32_WSPI_XSPI3_PRESCALER_VALUE    1
#define STM32_WSPI_XSPI1_IRQ_PRIORITY       10
#define STM32_WSPI_XSPI2_IRQ_PRIORITY       10
#define STM32_WSPI_XSPI3_IRQ_PRIORITY       10

/*
 * ST driver system settings.
 */
#define STM32_ST_IRQ_PRIORITY               8
#define STM32_ST_USE_TIMER                  2

#endif /* MCUCONF_H */
