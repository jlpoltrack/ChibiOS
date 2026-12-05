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
 * @file    STM32N6xx/hal_lld.h
 * @brief   STM32N6xx HAL subsystem low level driver header.
 * @pre     This module requires the following macros to be defined in the
 *          @p board.h file:
 *          - STM32_HSECLK.
 *          - STM32_HSE_BYPASS (optionally).
 *          .
 *          One of the following macros must also be defined:
 *          - STM32N645xx, STM32N647xx, STM32N655xx, STM32N657xx.
 *          .
 * @note    The platform runs entirely in secure state, the SAU is left
 *          empty and the secure aliases of memories and peripherals are
 *          used (RM0486 3.5.1).
 *
 * @addtogroup HAL
 * @{
 */

#ifndef HAL_LLD_H
#define HAL_LLD_H

#include "stm32_registry.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Platform identification
 * @{
 */
#if defined(STM32N645xx) || defined(STM32N647xx) ||                         \
    defined(STM32N655xx) || defined(STM32N657xx) || defined(__DOXYGEN__)
#define PLATFORM_NAME           "STM32N6 High-performance MCU with Neural-ART"

#else
#error "STM32N6 device not specified"
#endif

/**
 * @brief   Sub-family identifier.
 */
#if !defined(STM32N6XX) || defined(__DOXYGEN__)
#define STM32N6XX
#endif
/** @} */

/**
 * @name    Clock points names
 * @{
 */
#define CLK_HSI                 0U
#define CLK_HSE                 1U
#define CLK_PLL1                2U
#define CLK_IC1                 3U
#define CLK_IC2                 4U
#define CLK_IC6                 5U
#define CLK_IC11                6U
#define CLK_CPU                 7U
#define CLK_SYSB                8U
#define CLK_HCLK                9U
#define CLK_PCLK1               10U
#define CLK_PCLK2               11U
#define CLK_PCLK4               12U
#define CLK_PCLK5               13U
#define CLK_TIM                 14U
#define CLK_ARRAY_SIZE          15U

#define CLK_POINT_NAMES                                                     \
  {"HSI", "HSE", "PLL1", "IC1", "IC2", "IC6", "IC11", "CPU", "SYSB",        \
   "HCLK", "PCLK1", "PCLK2", "PCLK4", "PCLK5", "TIM"}
/** @} */

/**
 * @name    Internal clock sources
 * @{
 */
#define STM32_HSICLK            64000000U   /**< HSI clock, divider /1.     */
/** @} */

/**
 * @name    Absolute maximum ratings (DS14791 table 25, RM0486 table 76)
 * @{
 */
#define STM32_HSECLK_MAX        48000000U
#define STM32_HSECLK_MIN        16000000U   /* ES0620 ES_33.                */
#define STM32_PLLREF_MIN        5000000U    /* RM0486 14.6.5, integer mode. */
#define STM32_PLLPFD_MAX        50000000U
#define STM32_PLLVCO_MIN        800000000U
#define STM32_PLLVCO_MAX        3200000000U
#define STM32_VOS_LOW_CPUCLK_MAX    600000000U
#define STM32_VOS_HIGH_CPUCLK_MAX   800000000U
#define STM32_SYSBCLK_MAX       400000000U
#define STM32_HCLK_MAX          200000000U
#define STM32_UARTCLK_MAX       100000000U
#define STM32_I2CCLK_MAX        100000000U
#define STM32_SPI1236CLK_MAX    200000000U
#define STM32_SPI45CLK_MAX      133000000U
#define STM32_ADCCLK_MAX        70000000U   /* DS14791 table 98.            */
#define STM32_FDCANCLK_MAX      150000000U
#define STM32_SDMMC_MAXCLK      208000000U
#define STM32_XSPICLK_MAX       200000000U  /* DS14791 tables 91..93.       */
/** @} */

/**
 * @name    PWR settings
 * @{
 */
#define STM32_PWR_SUPPLY_EXTERNAL   0U              /**< SDEN = 0.          */
#define STM32_PWR_SUPPLY_SMPS       PWR_CR1_SDEN    /**< SDEN = 1.          */

#define STM32_VOS_LOW           0U                  /**< CPU up to 600MHz.  */
#define STM32_VOS_HIGH          PWR_VOSCR_VOS       /**< CPU up to 800MHz.  */
/** @} */

/**
 * @name    RCC_CFGR1 register bits definitions (RM0486 14.10.4)
 * @{
 */
#define STM32_CPUSW_HSI         (0U << RCC_CFGR1_CPUSW_Pos)
#define STM32_CPUSW_HSE         (2U << RCC_CFGR1_CPUSW_Pos)
#define STM32_CPUSW_IC1         (3U << RCC_CFGR1_CPUSW_Pos)

#define STM32_SYSSW_HSI         (0U << RCC_CFGR1_SYSSW_Pos)
#define STM32_SYSSW_HSE         (2U << RCC_CFGR1_SYSSW_Pos)
#define STM32_SYSSW_IC2_IC6_IC11 (3U << RCC_CFGR1_SYSSW_Pos)
/** @} */

/**
 * @name    RCC_CFGR2 register bits definitions (RM0486 14.10.5)
 * @{
 */
#define STM32_HPRE_DIV1         (0U << RCC_CFGR2_HPRE_Pos)
#define STM32_HPRE_DIV2         (1U << RCC_CFGR2_HPRE_Pos)
#define STM32_HPRE_DIV4         (2U << RCC_CFGR2_HPRE_Pos)
#define STM32_HPRE_DIV8         (3U << RCC_CFGR2_HPRE_Pos)
#define STM32_HPRE_DIV16        (4U << RCC_CFGR2_HPRE_Pos)
#define STM32_HPRE_DIV32        (5U << RCC_CFGR2_HPRE_Pos)
#define STM32_HPRE_DIV64        (6U << RCC_CFGR2_HPRE_Pos)
#define STM32_HPRE_DIV128       (7U << RCC_CFGR2_HPRE_Pos)

#define STM32_TIMPRE_DIV1       (0U << RCC_CFGR2_TIMPRE_Pos)
#define STM32_TIMPRE_DIV2       (1U << RCC_CFGR2_TIMPRE_Pos)
#define STM32_TIMPRE_DIV4       (2U << RCC_CFGR2_TIMPRE_Pos)
#define STM32_TIMPRE_DIV8       (3U << RCC_CFGR2_TIMPRE_Pos)
/** @} */

/**
 * @name    RCC_PLL1CFGR1 register bits definitions (RM0486 14.10.15)
 * @{
 */
#define STM32_PLL1SEL_HSI       (0U << RCC_PLL1CFGR1_PLL1SEL_Pos)
#define STM32_PLL1SEL_HSE       (2U << RCC_PLL1CFGR1_PLL1SEL_Pos)
/** @} */

/**
 * @name    UARTs kernel clock sources (RM0486 14.10.60, 14.10.61)
 * @note    Only PCLK and HSI are handled by this driver.
 * @{
 */
#define STM32_UARTSEL_PCLK      0U
#define STM32_UARTSEL_PER       1U
#define STM32_UARTSEL_IC9       2U
#define STM32_UARTSEL_IC14      3U
#define STM32_UARTSEL_LSE       4U
#define STM32_UARTSEL_MSI       5U
#define STM32_UARTSEL_HSI       6U
/** @} */

/**
 * @name    I2Cs kernel clock sources (RM0486 14.10.53)
 * @note    Only PCLK and HSI are handled by this driver.
 * @{
 */
#define STM32_I2CSEL_PCLK       0U
#define STM32_I2CSEL_PER        1U
#define STM32_I2CSEL_IC10       2U
#define STM32_I2CSEL_IC15       3U
#define STM32_I2CSEL_MSI        4U
#define STM32_I2CSEL_HSI        5U
/** @} */

/**
 * @name    SPIs kernel clock sources (RM0486 14.10.58)
 * @note    Only PCLK and HSI are handled by this driver, the values 2, 3
 *          and 6 select different clocks depending on the SPI.
 * @{
 */
#define STM32_SPISEL_PCLK       0U
#define STM32_SPISEL_PER        1U
#define STM32_SPISEL_MSI        4U
#define STM32_SPISEL_HSI        5U
/** @} */

/**
 * @name    ADC12 kernel clock sources (RM0486 14.10.50)
 * @note    Only HCLK and HSI are handled by this driver.
 * @{
 */
#define STM32_ADC12SEL_HCLK     0U
#define STM32_ADC12SEL_PER      1U
#define STM32_ADC12SEL_IC7      2U
#define STM32_ADC12SEL_IC8      3U
#define STM32_ADC12SEL_MSI      4U
#define STM32_ADC12SEL_HSI      5U
/** @} */

/**
 * @name    FDCAN kernel clock sources (RM0486 14.10.52)
 * @note    Only PCLK1 and IC19 are handled by this driver.
 * @{
 */
#define STM32_FDCANSEL_PCLK     0U
#define STM32_FDCANSEL_PER      1U
#define STM32_FDCANSEL_IC19     2U
#define STM32_FDCANSEL_HSE      3U
/** @} */

/**
 * @name    SDMMCs kernel clock sources (RM0486 14.10.57)
 * @note    Only HCLK is handled by this driver.
 * @{
 */
#define STM32_SDMMCSEL_HCLK     0U
#define STM32_SDMMCSEL_PER      1U
#define STM32_SDMMCSEL_IC4      2U
#define STM32_SDMMCSEL_IC5      3U
/** @} */

/**
 * @name    XSPIs kernel clock sources (RM0486 14.10.55)
 * @note    Only HCLK (hclk5) and IC3 are handled by this driver.
 * @{
 */
#define STM32_XSPISEL_HCLK      0U
#define STM32_XSPISEL_PER       1U
#define STM32_XSPISEL_IC3       2U
#define STM32_XSPISEL_IC4       3U
/** @} */

/**
 * @name    HAL driver selection
 * @{
 */
#define HAL_LLD_SELECT_SPI_V2   TRUE
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   Disables the PWR/RCC initialization in the HAL.
 */
#if !defined(STM32_NO_INIT) || defined(__DOXYGEN__)
#define STM32_NO_INIT               FALSE
#endif

/**
 * @brief   Core supply source.
 * @note    Written once after power on (PWR_CR1 SDEN, RM0486 13.9.1).
 */
#if !defined(STM32_PWR_SUPPLY) || defined(__DOXYGEN__)
#define STM32_PWR_SUPPLY            STM32_PWR_SUPPLY_EXTERNAL
#endif

/**
 * @brief   Core voltage scaling.
 */
#if !defined(STM32_VOS) || defined(__DOXYGEN__)
#define STM32_VOS                   STM32_VOS_LOW
#endif

/**
 * @brief   I/O compensation cells setup (ES0620 ES_25, ES_26).
 * @note    It declares the VDDIO2..VDDIO5 supplies as valid, all four must
 *          be powered on the board.
 */
#if !defined(STM32_IOCOMP_WORKAROUND) || defined(__DOXYGEN__)
#define STM32_IOCOMP_WORKAROUND     TRUE
#endif

/**
 * @brief   Enables or disables the HSE clock source.
 */
#if !defined(STM32_HSE_ENABLED) || defined(__DOXYGEN__)
#define STM32_HSE_ENABLED           TRUE
#endif

/**
 * @brief   Time to wait after HSERDY, in microseconds.
 * @note    HSERDY does not mean a stable clock (ES0620 ES_30), the value
 *          must cover the start-up time of the crystal in use.
 */
#if !defined(STM32_HSE_STABILIZATION_TIME) || defined(__DOXYGEN__)
#define STM32_HSE_STABILIZATION_TIME 2000U
#endif

/**
 * @brief   Enables or disables PLL1.
 */
#if !defined(STM32_PLL1_ENABLED) || defined(__DOXYGEN__)
#define STM32_PLL1_ENABLED          TRUE
#endif

/**
 * @brief   PLL1 reference clock source.
 */
#if !defined(STM32_PLL1SEL) || defined(__DOXYGEN__)
#define STM32_PLL1SEL               STM32_PLL1SEL_HSE
#endif

/**
 * @brief   PLL1 reference divider (1..63).
 */
#if !defined(STM32_PLL1_DIVM) || defined(__DOXYGEN__)
#define STM32_PLL1_DIVM             4
#endif

/**
 * @brief   PLL1 integer multiplier (16..640).
 */
#if !defined(STM32_PLL1_DIVN) || defined(__DOXYGEN__)
#define STM32_PLL1_DIVN             100
#endif

/**
 * @brief   PLL1 post divider 1 (1..7).
 */
#if !defined(STM32_PLL1_PDIV1) || defined(__DOXYGEN__)
#define STM32_PLL1_PDIV1            1
#endif

/**
 * @brief   PLL1 post divider 2 (1..7).
 */
#if !defined(STM32_PLL1_PDIV2) || defined(__DOXYGEN__)
#define STM32_PLL1_PDIV2            1
#endif

/**
 * @brief   IC1 divider (1..256), PLL1 to CPU clock.
 */
#if !defined(STM32_IC1_DIV) || defined(__DOXYGEN__)
#define STM32_IC1_DIV               2
#endif

/**
 * @brief   IC2 divider (1..256), PLL1 to bus clock (sysb).
 */
#if !defined(STM32_IC2_DIV) || defined(__DOXYGEN__)
#define STM32_IC2_DIV               3
#endif

/**
 * @brief   IC6 divider (1..256), PLL1 to sysc clock.
 */
#if !defined(STM32_IC6_DIV) || defined(__DOXYGEN__)
#define STM32_IC6_DIV               4
#endif

/**
 * @brief   IC11 divider (1..256), PLL1 to sysd clock (AXISRAM3..6).
 */
#if !defined(STM32_IC11_DIV) || defined(__DOXYGEN__)
#define STM32_IC11_DIV              3
#endif

/**
 * @brief   CPU clock source.
 */
#if !defined(STM32_CPUSW) || defined(__DOXYGEN__)
#define STM32_CPUSW                 STM32_CPUSW_IC1
#endif

/**
 * @brief   Buses clock source.
 */
#if !defined(STM32_SYSSW) || defined(__DOXYGEN__)
#define STM32_SYSSW                 STM32_SYSSW_IC2_IC6_IC11
#endif

/**
 * @brief   AHB prescaler.
 */
#if !defined(STM32_HPRE) || defined(__DOXYGEN__)
#define STM32_HPRE                  STM32_HPRE_DIV2
#endif

/**
 * @brief   Timers prescaler.
 */
#if !defined(STM32_TIMPRE) || defined(__DOXYGEN__)
#define STM32_TIMPRE                STM32_TIMPRE_DIV1
#endif

/**
 * @brief   UARTs kernel clock sources.
 * @note    PCLK exceeds the 100MHz kernel clock limit at full speed, this
 *          is why the default is HSI and not the reset value.
 */
#if !defined(STM32_USART1SEL) || defined(__DOXYGEN__)
#define STM32_USART1SEL             STM32_UARTSEL_HSI
#endif
#if !defined(STM32_USART2SEL) || defined(__DOXYGEN__)
#define STM32_USART2SEL             STM32_UARTSEL_HSI
#endif
#if !defined(STM32_USART3SEL) || defined(__DOXYGEN__)
#define STM32_USART3SEL             STM32_UARTSEL_HSI
#endif
#if !defined(STM32_UART4SEL) || defined(__DOXYGEN__)
#define STM32_UART4SEL              STM32_UARTSEL_HSI
#endif
#if !defined(STM32_UART5SEL) || defined(__DOXYGEN__)
#define STM32_UART5SEL              STM32_UARTSEL_HSI
#endif
#if !defined(STM32_USART6SEL) || defined(__DOXYGEN__)
#define STM32_USART6SEL             STM32_UARTSEL_HSI
#endif
#if !defined(STM32_UART7SEL) || defined(__DOXYGEN__)
#define STM32_UART7SEL              STM32_UARTSEL_HSI
#endif
#if !defined(STM32_UART8SEL) || defined(__DOXYGEN__)
#define STM32_UART8SEL              STM32_UARTSEL_HSI
#endif
#if !defined(STM32_UART9SEL) || defined(__DOXYGEN__)
#define STM32_UART9SEL              STM32_UARTSEL_HSI
#endif
#if !defined(STM32_USART10SEL) || defined(__DOXYGEN__)
#define STM32_USART10SEL            STM32_UARTSEL_HSI
#endif
#if !defined(STM32_LPUART1SEL) || defined(__DOXYGEN__)
#define STM32_LPUART1SEL            STM32_UARTSEL_HSI
#endif

/**
 * @brief   I2Cs kernel clock sources.
 * @note    HSI (64MHz) is below the 100MHz kernel clock limit and above
 *          the 10MHz needed in Fast-mode (ES0620 I2C ES_7).
 */
#if !defined(STM32_I2C1SEL) || defined(__DOXYGEN__)
#define STM32_I2C1SEL               STM32_I2CSEL_HSI
#endif
#if !defined(STM32_I2C2SEL) || defined(__DOXYGEN__)
#define STM32_I2C2SEL               STM32_I2CSEL_HSI
#endif
#if !defined(STM32_I2C3SEL) || defined(__DOXYGEN__)
#define STM32_I2C3SEL               STM32_I2CSEL_HSI
#endif
#if !defined(STM32_I2C4SEL) || defined(__DOXYGEN__)
#define STM32_I2C4SEL               STM32_I2CSEL_HSI
#endif

/**
 * @brief   SPIs kernel clock sources.
 * @note    PCLK exceeds the 133MHz SPI4/SPI5 kernel clock limit at full
 *          speed, HSI is valid for all and gives exact power of 2 rates.
 */
#if !defined(STM32_SPI1SEL) || defined(__DOXYGEN__)
#define STM32_SPI1SEL               STM32_SPISEL_HSI
#endif
#if !defined(STM32_SPI2SEL) || defined(__DOXYGEN__)
#define STM32_SPI2SEL               STM32_SPISEL_HSI
#endif
#if !defined(STM32_SPI3SEL) || defined(__DOXYGEN__)
#define STM32_SPI3SEL               STM32_SPISEL_HSI
#endif
#if !defined(STM32_SPI4SEL) || defined(__DOXYGEN__)
#define STM32_SPI4SEL               STM32_SPISEL_HSI
#endif
#if !defined(STM32_SPI5SEL) || defined(__DOXYGEN__)
#define STM32_SPI5SEL               STM32_SPISEL_HSI
#endif
#if !defined(STM32_SPI6SEL) || defined(__DOXYGEN__)
#define STM32_SPI6SEL               STM32_SPISEL_HSI
#endif

/**
 * @brief   ADC12 kernel clock source.
 * @note    HSI does not depend on the bus clock settings.
 */
#if !defined(STM32_ADC12SEL) || defined(__DOXYGEN__)
#define STM32_ADC12SEL              STM32_ADC12SEL_HSI
#endif

/**
 * @brief   ADC12 kernel clock divider, 1..256 (RCC_CCIPR1 ADCPRE + 1).
 * @note    HSI / 2 = 32MHz, half the 70MHz limit.
 */
#if !defined(STM32_ADC12PRE) || defined(__DOXYGEN__)
#define STM32_ADC12PRE              2U
#endif

/**
 * @brief   IC19 divider (1..256), PLL1 to ic19_ck.
 * @note    PLL1 / 15 = 80MHz, the FDCAN clock of other STM32 ports.
 */
#if !defined(STM32_IC19_DIV) || defined(__DOXYGEN__)
#define STM32_IC19_DIV              15
#endif

/**
 * @brief   FDCAN kernel clock source.
 * @note    IC19 does not depend on the bus clock settings.
 */
#if !defined(STM32_FDCANSEL) || defined(__DOXYGEN__)
#define STM32_FDCANSEL              STM32_FDCANSEL_IC19
#endif

/**
 * @brief   SDMMC1 kernel clock source.
 * @note    HCLK (reset value) at 200MHz divides exactly to 50MHz, 25MHz and
 *          400kHz.
 */
#if !defined(STM32_SDMMC1SEL) || defined(__DOXYGEN__)
#define STM32_SDMMC1SEL             STM32_SDMMCSEL_HCLK
#endif

/**
 * @brief   SDMMC2 kernel clock source.
 */
#if !defined(STM32_SDMMC2SEL) || defined(__DOXYGEN__)
#define STM32_SDMMC2SEL             STM32_SDMMCSEL_HCLK
#endif

/**
 * @brief   IC3 divider (1..256), PLL1 to ic3_ck.
 * @note    PLL1 / 24 = 50MHz, an XSPI clock usable without the HSLV_VDDIO3
 *          fuse (ST Template_FSBL_LRUN, NO_OTP_FUSE case).
 */
#if !defined(STM32_IC3_DIV) || defined(__DOXYGEN__)
#define STM32_IC3_DIV               24
#endif

/**
 * @brief   XSPI1 kernel clock source.
 * @note    Written only if XSPI1 is used by the WSPI driver, the boot ROM
 *          uses XSPI1 and XSPI1SEL must be at reset value before a system
 *          reset (ES0620 ES_28).
 */
#if !defined(STM32_XSPI1SEL) || defined(__DOXYGEN__)
#define STM32_XSPI1SEL              STM32_XSPISEL_HCLK
#endif

/**
 * @brief   XSPI2 kernel clock source.
 * @note    Written only if XSPI2 is used by the WSPI driver.
 */
#if !defined(STM32_XSPI2SEL) || defined(__DOXYGEN__)
#define STM32_XSPI2SEL              STM32_XSPISEL_IC3
#endif

/**
 * @brief   XSPI3 kernel clock source.
 * @note    Written only if XSPI3 is used by the WSPI driver.
 */
#if !defined(STM32_XSPI3SEL) || defined(__DOXYGEN__)
#define STM32_XSPI3SEL              STM32_XSPISEL_HCLK
#endif

/**
 * @brief   AXISRAM3..AXISRAM6 enable switches.
 * @note    These RAMs are in shutdown after reset (RM0486 10.4).
 */
#if !defined(STM32_AXISRAM3_ENABLED) || defined(__DOXYGEN__)
#define STM32_AXISRAM3_ENABLED      FALSE
#endif
#if !defined(STM32_AXISRAM4_ENABLED) || defined(__DOXYGEN__)
#define STM32_AXISRAM4_ENABLED      FALSE
#endif
#if !defined(STM32_AXISRAM5_ENABLED) || defined(__DOXYGEN__)
#define STM32_AXISRAM5_ENABLED      FALSE
#endif
#if !defined(STM32_AXISRAM6_ENABLED) || defined(__DOXYGEN__)
#define STM32_AXISRAM6_ENABLED      FALSE
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*
 * Configuration-related checks.
 */
#if !defined(STM32N6xx_MCUCONF)
#error "Using a wrong mcuconf.h file, STM32N6xx_MCUCONF not defined"
#endif

#if (STM32_PWR_SUPPLY != STM32_PWR_SUPPLY_EXTERNAL) &&                      \
    (STM32_PWR_SUPPLY != STM32_PWR_SUPPLY_SMPS)
#error "invalid STM32_PWR_SUPPLY value specified"
#endif

#if (STM32_VOS != STM32_VOS_LOW) && (STM32_VOS != STM32_VOS_HIGH)
#error "invalid STM32_VOS value specified"
#endif

/*
 * HSE related checks.
 */
#if STM32_HSE_ENABLED

#if !defined(STM32_HSECLK)
#error "STM32_HSECLK not defined in board.h"
#endif
#if (STM32_HSECLK < STM32_HSECLK_MIN) || (STM32_HSECLK > STM32_HSECLK_MAX)
#error "STM32_HSECLK outside acceptable range (STM32_HSECLK_MIN..STM32_HSECLK_MAX)"
#endif

#else /* !STM32_HSE_ENABLED */

#if (STM32_CPUSW == STM32_CPUSW_HSE) || (STM32_SYSSW == STM32_SYSSW_HSE)
#error "HSE not enabled, required by STM32_CPUSW or STM32_SYSSW"
#endif
#if STM32_PLL1_ENABLED && (STM32_PLL1SEL == STM32_PLL1SEL_HSE)
#error "HSE not enabled, required by STM32_PLL1SEL"
#endif

#endif /* !STM32_HSE_ENABLED */

/*
 * PLL1 related checks.
 */
#if STM32_PLL1SEL == STM32_PLL1SEL_HSI
#define STM32_PLL1REFCLK            STM32_HSICLK
#elif STM32_PLL1SEL == STM32_PLL1SEL_HSE
#define STM32_PLL1REFCLK            STM32_HSECLK
#else
#error "invalid STM32_PLL1SEL value specified"
#endif

#if (STM32_PLL1_DIVM < 1) || (STM32_PLL1_DIVM > 63)
#error "invalid STM32_PLL1_DIVM value specified"
#endif
#if (STM32_PLL1_DIVN < 16) || (STM32_PLL1_DIVN > 640)
#error "invalid STM32_PLL1_DIVN value specified"
#endif
#if (STM32_PLL1_PDIV1 < 1) || (STM32_PLL1_PDIV1 > 7)
#error "invalid STM32_PLL1_PDIV1 value specified"
#endif
#if (STM32_PLL1_PDIV2 < 1) || (STM32_PLL1_PDIV2 > 7)
#error "invalid STM32_PLL1_PDIV2 value specified"
#endif

/**
 * @brief   PLL1 phase detector input frequency.
 */
#define STM32_PLL1PFDCLK            (STM32_PLL1REFCLK / STM32_PLL1_DIVM)

/**
 * @brief   PLL1 VCO frequency.
 */
#define STM32_PLL1VCOCLK            (STM32_PLL1PFDCLK * STM32_PLL1_DIVN)

/**
 * @brief   PLL1 output frequency.
 */
#define STM32_PLL1CLK                                                       \
  (STM32_PLL1VCOCLK / (STM32_PLL1_PDIV1 * STM32_PLL1_PDIV2))

#if STM32_PLL1_ENABLED
#if STM32_PLL1REFCLK < STM32_PLLREF_MIN
#error "STM32_PLL1REFCLK below minimum (STM32_PLLREF_MIN)"
#endif
#if STM32_PLL1PFDCLK > STM32_PLLPFD_MAX
#error "STM32_PLL1PFDCLK above maximum (STM32_PLLPFD_MAX)"
#endif
#if (STM32_PLL1VCOCLK < STM32_PLLVCO_MIN) ||                                \
    (STM32_PLL1VCOCLK > STM32_PLLVCO_MAX)
#error "STM32_PLL1VCOCLK outside acceptable range (STM32_PLLVCO_MIN..STM32_PLLVCO_MAX)"
#endif
#endif /* STM32_PLL1_ENABLED */

/*
 * IC dividers, all fed by PLL1 in this driver.
 */
#if (STM32_IC1_DIV < 1) || (STM32_IC1_DIV > 256)
#error "invalid STM32_IC1_DIV value specified"
#endif
#if (STM32_IC2_DIV < 1) || (STM32_IC2_DIV > 256)
#error "invalid STM32_IC2_DIV value specified"
#endif
#if (STM32_IC6_DIV < 1) || (STM32_IC6_DIV > 256)
#error "invalid STM32_IC6_DIV value specified"
#endif
#if (STM32_IC11_DIV < 1) || (STM32_IC11_DIV > 256)
#error "invalid STM32_IC11_DIV value specified"
#endif
#if (STM32_IC19_DIV < 1) || (STM32_IC19_DIV > 256)
#error "invalid STM32_IC19_DIV value specified"
#endif
#if (STM32_IC3_DIV < 1) || (STM32_IC3_DIV > 256)
#error "invalid STM32_IC3_DIV value specified"
#endif

#define STM32_IC1CLK                (STM32_PLL1CLK / STM32_IC1_DIV)
#define STM32_IC2CLK                (STM32_PLL1CLK / STM32_IC2_DIV)
#define STM32_IC3CLK                (STM32_PLL1CLK / STM32_IC3_DIV)
#define STM32_IC6CLK                (STM32_PLL1CLK / STM32_IC6_DIV)
#define STM32_IC11CLK               (STM32_PLL1CLK / STM32_IC11_DIV)
#define STM32_IC19CLK               (STM32_PLL1CLK / STM32_IC19_DIV)

/**
 * @brief   CPU clock frequency.
 */
#if STM32_CPUSW == STM32_CPUSW_HSI
#define STM32_CPUCLK                STM32_HSICLK
#elif STM32_CPUSW == STM32_CPUSW_HSE
#define STM32_CPUCLK                STM32_HSECLK
#elif STM32_CPUSW == STM32_CPUSW_IC1
#define STM32_CPUCLK                STM32_IC1CLK
#else
#error "invalid STM32_CPUSW value specified"
#endif

/**
 * @name    CPU clock under the names used by other STM32 platforms
 * @note    STM32_CORE_CK is the SysTick clock for the ST driver.
 * @{
 */
#define STM32_SYS_CK                STM32_CPUCLK
#define STM32_CORE_CK               STM32_CPUCLK
/** @} */

/**
 * @brief   Buses clock frequency (sys_bus_ck).
 */
#if STM32_SYSSW == STM32_SYSSW_HSI
#define STM32_SYSBCLK               STM32_HSICLK
#elif STM32_SYSSW == STM32_SYSSW_HSE
#define STM32_SYSBCLK               STM32_HSECLK
#elif STM32_SYSSW == STM32_SYSSW_IC2_IC6_IC11
#define STM32_SYSBCLK               STM32_IC2CLK
#else
#error "invalid STM32_SYSSW value specified"
#endif

#if !STM32_PLL1_ENABLED &&                                                  \
    ((STM32_CPUSW == STM32_CPUSW_IC1) ||                                    \
     (STM32_SYSSW == STM32_SYSSW_IC2_IC6_IC11))
#error "PLL1 not enabled, required by STM32_CPUSW or STM32_SYSSW"
#endif

#if STM32_VOS == STM32_VOS_LOW
#define STM32_CPUCLK_MAX            STM32_VOS_LOW_CPUCLK_MAX
#else
#define STM32_CPUCLK_MAX            STM32_VOS_HIGH_CPUCLK_MAX
#endif

#if STM32_CPUCLK > STM32_CPUCLK_MAX
#error "STM32_CPUCLK above maximum rated frequency (STM32_CPUCLK_MAX)"
#endif
#if STM32_SYSBCLK > STM32_SYSBCLK_MAX
#error "STM32_SYSBCLK above maximum rated frequency (STM32_SYSBCLK_MAX)"
#endif

/**
 * @brief   AHB frequency.
 */
#if STM32_HPRE == STM32_HPRE_DIV1
#define STM32_HCLK                  (STM32_SYSBCLK / 1U)
#elif STM32_HPRE == STM32_HPRE_DIV2
#define STM32_HCLK                  (STM32_SYSBCLK / 2U)
#elif STM32_HPRE == STM32_HPRE_DIV4
#define STM32_HCLK                  (STM32_SYSBCLK / 4U)
#elif STM32_HPRE == STM32_HPRE_DIV8
#define STM32_HCLK                  (STM32_SYSBCLK / 8U)
#elif STM32_HPRE == STM32_HPRE_DIV16
#define STM32_HCLK                  (STM32_SYSBCLK / 16U)
#elif STM32_HPRE == STM32_HPRE_DIV32
#define STM32_HCLK                  (STM32_SYSBCLK / 32U)
#elif STM32_HPRE == STM32_HPRE_DIV64
#define STM32_HCLK                  (STM32_SYSBCLK / 64U)
#elif STM32_HPRE == STM32_HPRE_DIV128
#define STM32_HCLK                  (STM32_SYSBCLK / 128U)
#else
#error "invalid STM32_HPRE value specified"
#endif

#if STM32_HCLK > STM32_HCLK_MAX
#error "STM32_HCLK above maximum rated frequency (STM32_HCLK_MAX)"
#endif

/**
 * @name    APB frequencies
 * @note    The APB prescalers are not functional and stay at /1 (ES0620
 *          ES_1), there are no settings for them.
 * @{
 */
#define STM32_PCLK1                 STM32_HCLK
#define STM32_PCLK2                 STM32_HCLK
#define STM32_PCLK4                 STM32_HCLK
#define STM32_PCLK5                 STM32_HCLK
/** @} */

/**
 * @brief   Timers kernel clock, common to APB1 and APB2 timers.
 */
#if STM32_TIMPRE == STM32_TIMPRE_DIV1
#define STM32_TIMCLK1               (STM32_SYSBCLK / 1U)
#elif STM32_TIMPRE == STM32_TIMPRE_DIV2
#define STM32_TIMCLK1               (STM32_SYSBCLK / 2U)
#elif STM32_TIMPRE == STM32_TIMPRE_DIV4
#define STM32_TIMCLK1               (STM32_SYSBCLK / 4U)
#elif STM32_TIMPRE == STM32_TIMPRE_DIV8
#define STM32_TIMCLK1               (STM32_SYSBCLK / 8U)
#else
#error "invalid STM32_TIMPRE value specified"
#endif
#define STM32_TIMCLK2               STM32_TIMCLK1

/*
 * UARTs kernel clocks.
 */
#if STM32_USART1SEL == STM32_UARTSEL_PCLK
#define STM32_USART1CLK             STM32_PCLK2
#elif STM32_USART1SEL == STM32_UARTSEL_HSI
#define STM32_USART1CLK             STM32_HSICLK
#else
#error "invalid or unsupported STM32_USART1SEL value specified"
#endif

#if STM32_USART2SEL == STM32_UARTSEL_PCLK
#define STM32_USART2CLK             STM32_PCLK1
#elif STM32_USART2SEL == STM32_UARTSEL_HSI
#define STM32_USART2CLK             STM32_HSICLK
#else
#error "invalid or unsupported STM32_USART2SEL value specified"
#endif

#if STM32_USART3SEL == STM32_UARTSEL_PCLK
#define STM32_USART3CLK             STM32_PCLK1
#elif STM32_USART3SEL == STM32_UARTSEL_HSI
#define STM32_USART3CLK             STM32_HSICLK
#else
#error "invalid or unsupported STM32_USART3SEL value specified"
#endif

#if STM32_UART4SEL == STM32_UARTSEL_PCLK
#define STM32_UART4CLK              STM32_PCLK1
#elif STM32_UART4SEL == STM32_UARTSEL_HSI
#define STM32_UART4CLK              STM32_HSICLK
#else
#error "invalid or unsupported STM32_UART4SEL value specified"
#endif

#if STM32_UART5SEL == STM32_UARTSEL_PCLK
#define STM32_UART5CLK              STM32_PCLK1
#elif STM32_UART5SEL == STM32_UARTSEL_HSI
#define STM32_UART5CLK              STM32_HSICLK
#else
#error "invalid or unsupported STM32_UART5SEL value specified"
#endif

#if STM32_USART6SEL == STM32_UARTSEL_PCLK
#define STM32_USART6CLK             STM32_PCLK2
#elif STM32_USART6SEL == STM32_UARTSEL_HSI
#define STM32_USART6CLK             STM32_HSICLK
#else
#error "invalid or unsupported STM32_USART6SEL value specified"
#endif

#if STM32_UART7SEL == STM32_UARTSEL_PCLK
#define STM32_UART7CLK              STM32_PCLK1
#elif STM32_UART7SEL == STM32_UARTSEL_HSI
#define STM32_UART7CLK              STM32_HSICLK
#else
#error "invalid or unsupported STM32_UART7SEL value specified"
#endif

#if STM32_UART8SEL == STM32_UARTSEL_PCLK
#define STM32_UART8CLK              STM32_PCLK1
#elif STM32_UART8SEL == STM32_UARTSEL_HSI
#define STM32_UART8CLK              STM32_HSICLK
#else
#error "invalid or unsupported STM32_UART8SEL value specified"
#endif

#if STM32_UART9SEL == STM32_UARTSEL_PCLK
#define STM32_UART9CLK              STM32_PCLK2
#elif STM32_UART9SEL == STM32_UARTSEL_HSI
#define STM32_UART9CLK              STM32_HSICLK
#else
#error "invalid or unsupported STM32_UART9SEL value specified"
#endif

#if STM32_USART10SEL == STM32_UARTSEL_PCLK
#define STM32_USART10CLK            STM32_PCLK2
#elif STM32_USART10SEL == STM32_UARTSEL_HSI
#define STM32_USART10CLK            STM32_HSICLK
#else
#error "invalid or unsupported STM32_USART10SEL value specified"
#endif

#if STM32_LPUART1SEL == STM32_UARTSEL_PCLK
#define STM32_LPUART1CLK            STM32_PCLK4
#elif STM32_LPUART1SEL == STM32_UARTSEL_HSI
#define STM32_LPUART1CLK            STM32_HSICLK
#else
#error "invalid or unsupported STM32_LPUART1SEL value specified"
#endif

#if (STM32_USART1CLK > STM32_UARTCLK_MAX) ||                                \
    (STM32_USART2CLK > STM32_UARTCLK_MAX) ||                                \
    (STM32_USART3CLK > STM32_UARTCLK_MAX) ||                                \
    (STM32_UART4CLK > STM32_UARTCLK_MAX) ||                                 \
    (STM32_UART5CLK > STM32_UARTCLK_MAX) ||                                 \
    (STM32_USART6CLK > STM32_UARTCLK_MAX) ||                                \
    (STM32_UART7CLK > STM32_UARTCLK_MAX) ||                                 \
    (STM32_UART8CLK > STM32_UARTCLK_MAX) ||                                 \
    (STM32_UART9CLK > STM32_UARTCLK_MAX) ||                                 \
    (STM32_USART10CLK > STM32_UARTCLK_MAX) ||                               \
    (STM32_LPUART1CLK > STM32_UARTCLK_MAX)
#error "UART kernel clock above maximum rated frequency (STM32_UARTCLK_MAX)"
#endif

/*
 * I2Cs kernel clocks, PCLK is pclk1 for all (RM0486 14.10.53).
 */
#if STM32_I2C1SEL == STM32_I2CSEL_PCLK
#define STM32_I2C1CLK               STM32_PCLK1
#elif STM32_I2C1SEL == STM32_I2CSEL_HSI
#define STM32_I2C1CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_I2C1SEL value specified"
#endif

#if STM32_I2C2SEL == STM32_I2CSEL_PCLK
#define STM32_I2C2CLK               STM32_PCLK1
#elif STM32_I2C2SEL == STM32_I2CSEL_HSI
#define STM32_I2C2CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_I2C2SEL value specified"
#endif

#if STM32_I2C3SEL == STM32_I2CSEL_PCLK
#define STM32_I2C3CLK               STM32_PCLK1
#elif STM32_I2C3SEL == STM32_I2CSEL_HSI
#define STM32_I2C3CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_I2C3SEL value specified"
#endif

#if STM32_I2C4SEL == STM32_I2CSEL_PCLK
#define STM32_I2C4CLK               STM32_PCLK1
#elif STM32_I2C4SEL == STM32_I2CSEL_HSI
#define STM32_I2C4CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_I2C4SEL value specified"
#endif

#if (STM32_I2C1CLK > STM32_I2CCLK_MAX) || (STM32_I2C2CLK > STM32_I2CCLK_MAX) || \
    (STM32_I2C3CLK > STM32_I2CCLK_MAX) || (STM32_I2C4CLK > STM32_I2CCLK_MAX)
#error "I2C kernel clock above maximum rated frequency (STM32_I2CCLK_MAX)"
#endif

/*
 * SPIs kernel clocks (RM0486 14.10.58).
 */
#if STM32_SPI1SEL == STM32_SPISEL_PCLK
#define STM32_SPI1CLK               STM32_PCLK2
#elif STM32_SPI1SEL == STM32_SPISEL_HSI
#define STM32_SPI1CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_SPI1SEL value specified"
#endif

#if STM32_SPI2SEL == STM32_SPISEL_PCLK
#define STM32_SPI2CLK               STM32_PCLK1
#elif STM32_SPI2SEL == STM32_SPISEL_HSI
#define STM32_SPI2CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_SPI2SEL value specified"
#endif

#if STM32_SPI3SEL == STM32_SPISEL_PCLK
#define STM32_SPI3CLK               STM32_PCLK1
#elif STM32_SPI3SEL == STM32_SPISEL_HSI
#define STM32_SPI3CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_SPI3SEL value specified"
#endif

#if STM32_SPI4SEL == STM32_SPISEL_PCLK
#define STM32_SPI4CLK               STM32_PCLK2
#elif STM32_SPI4SEL == STM32_SPISEL_HSI
#define STM32_SPI4CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_SPI4SEL value specified"
#endif

#if STM32_SPI5SEL == STM32_SPISEL_PCLK
#define STM32_SPI5CLK               STM32_PCLK2
#elif STM32_SPI5SEL == STM32_SPISEL_HSI
#define STM32_SPI5CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_SPI5SEL value specified"
#endif

#if STM32_SPI6SEL == STM32_SPISEL_PCLK
#define STM32_SPI6CLK               STM32_PCLK4
#elif STM32_SPI6SEL == STM32_SPISEL_HSI
#define STM32_SPI6CLK               STM32_HSICLK
#else
#error "invalid or unsupported STM32_SPI6SEL value specified"
#endif

#if (STM32_SPI1CLK > STM32_SPI1236CLK_MAX) ||                               \
    (STM32_SPI2CLK > STM32_SPI1236CLK_MAX) ||                               \
    (STM32_SPI3CLK > STM32_SPI1236CLK_MAX) ||                               \
    (STM32_SPI6CLK > STM32_SPI1236CLK_MAX)
#error "SPI kernel clock above maximum rated frequency (STM32_SPI1236CLK_MAX)"
#endif

#if (STM32_SPI4CLK > STM32_SPI45CLK_MAX) || (STM32_SPI5CLK > STM32_SPI45CLK_MAX)
#error "SPI kernel clock above maximum rated frequency (STM32_SPI45CLK_MAX)"
#endif

/*
 * ADC12 kernel clock (RM0486 14.10.50), hclk1 is HCLK.
 */
#if (STM32_ADC12PRE < 1U) || (STM32_ADC12PRE > 256U)
#error "invalid STM32_ADC12PRE value specified"
#endif

#if STM32_ADC12SEL == STM32_ADC12SEL_HCLK
#define STM32_ADC12CLK              (STM32_HCLK / STM32_ADC12PRE)
#elif STM32_ADC12SEL == STM32_ADC12SEL_HSI
#define STM32_ADC12CLK              (STM32_HSICLK / STM32_ADC12PRE)
#else
#error "invalid or unsupported STM32_ADC12SEL value specified"
#endif

#if STM32_ADC12CLK > STM32_ADCCLK_MAX
#error "ADC kernel clock above maximum rated frequency (STM32_ADCCLK_MAX)"
#endif

#define STM32_ADC1_CLOCK            STM32_ADC12CLK
#define STM32_ADC2_CLOCK            STM32_ADC12CLK

/*
 * FDCAN kernel clock (RM0486 14.10.52), common to FDCAN1..3.
 */
#if STM32_FDCANSEL == STM32_FDCANSEL_PCLK
#define STM32_FDCANCLK              STM32_PCLK1
#elif STM32_FDCANSEL == STM32_FDCANSEL_IC19
#define STM32_FDCANCLK              STM32_IC19CLK
#if !STM32_PLL1_ENABLED
#error "PLL1 not enabled, required by STM32_FDCANSEL"
#endif
#else
#error "invalid or unsupported STM32_FDCANSEL value specified"
#endif

#if STM32_FDCANCLK > STM32_FDCANCLK_MAX
#error "FDCAN kernel clock above maximum rated frequency (STM32_FDCANCLK_MAX)"
#endif

/**
 * @brief   SDMMC1 and SDMMC2 kernel clocks.
 */
#if STM32_SDMMC1SEL == STM32_SDMMCSEL_HCLK
#define STM32_SDMMC1CLK             STM32_HCLK
#else
#error "invalid or unsupported STM32_SDMMC1SEL value specified"
#endif

#if STM32_SDMMC2SEL == STM32_SDMMCSEL_HCLK
#define STM32_SDMMC2CLK             STM32_HCLK
#else
#error "invalid or unsupported STM32_SDMMC2SEL value specified"
#endif

#if (STM32_SDMMC1CLK > STM32_SDMMC_MAXCLK) ||                               \
    (STM32_SDMMC2CLK > STM32_SDMMC_MAXCLK)
#error "SDMMC kernel clock above maximum rated frequency (STM32_SDMMC_MAXCLK)"
#endif

/**
 * @name    XSPIs used by the WSPI driver
 * @note    Only their kernel clock selection is written, IC3 is enabled
 *          only if one of them selects it.
 * @{
 */
#if (HAL_USE_WSPI == TRUE) && defined(STM32_WSPI_USE_XSPI1) &&              \
    (STM32_WSPI_USE_XSPI1 == TRUE)
#define STM32_XSPI1_USED            TRUE
#else
#define STM32_XSPI1_USED            FALSE
#endif

#if (HAL_USE_WSPI == TRUE) && defined(STM32_WSPI_USE_XSPI2) &&              \
    (STM32_WSPI_USE_XSPI2 == TRUE)
#define STM32_XSPI2_USED            TRUE
#else
#define STM32_XSPI2_USED            FALSE
#endif

#if (HAL_USE_WSPI == TRUE) && defined(STM32_WSPI_USE_XSPI3) &&              \
    (STM32_WSPI_USE_XSPI3 == TRUE)
#define STM32_XSPI3_USED            TRUE
#else
#define STM32_XSPI3_USED            FALSE
#endif

#if (STM32_XSPI1_USED && (STM32_XSPI1SEL == STM32_XSPISEL_IC3)) ||          \
    (STM32_XSPI2_USED && (STM32_XSPI2SEL == STM32_XSPISEL_IC3)) ||          \
    (STM32_XSPI3_USED && (STM32_XSPI3SEL == STM32_XSPISEL_IC3))
#define STM32_IC3_REQUIRED          TRUE
#else
#define STM32_IC3_REQUIRED          FALSE
#endif
/** @} */

#if STM32_IC3_REQUIRED && !STM32_PLL1_ENABLED
#error "PLL1 not enabled, required by STM32_XSPIxSEL"
#endif

/**
 * @brief   XSPI1, XSPI2 and XSPI3 kernel clocks.
 */
#if STM32_XSPI1SEL == STM32_XSPISEL_HCLK
#define STM32_XSPI1CLK              STM32_HCLK
#elif STM32_XSPI1SEL == STM32_XSPISEL_IC3
#define STM32_XSPI1CLK              STM32_IC3CLK
#else
#error "invalid or unsupported STM32_XSPI1SEL value specified"
#endif

#if STM32_XSPI2SEL == STM32_XSPISEL_HCLK
#define STM32_XSPI2CLK              STM32_HCLK
#elif STM32_XSPI2SEL == STM32_XSPISEL_IC3
#define STM32_XSPI2CLK              STM32_IC3CLK
#else
#error "invalid or unsupported STM32_XSPI2SEL value specified"
#endif

#if STM32_XSPI3SEL == STM32_XSPISEL_HCLK
#define STM32_XSPI3CLK              STM32_HCLK
#elif STM32_XSPI3SEL == STM32_XSPISEL_IC3
#define STM32_XSPI3CLK              STM32_IC3CLK
#else
#error "invalid or unsupported STM32_XSPI3SEL value specified"
#endif

#if (STM32_XSPI1_USED && (STM32_XSPI1CLK > STM32_XSPICLK_MAX)) ||           \
    (STM32_XSPI2_USED && (STM32_XSPI2CLK > STM32_XSPICLK_MAX)) ||           \
    (STM32_XSPI3_USED && (STM32_XSPI3CLK > STM32_XSPICLK_MAX))
#error "XSPI kernel clock above maximum rated frequency (STM32_XSPICLK_MAX)"
#endif

/* AXISRAM3..6 are clocked by sysd (IC11), RM0486 10.4.*/
#if (STM32_AXISRAM3_ENABLED || STM32_AXISRAM4_ENABLED ||                    \
     STM32_AXISRAM5_ENABLED || STM32_AXISRAM6_ENABLED) &&                   \
    (STM32_NO_INIT == FALSE) && (STM32_SYSSW != STM32_SYSSW_IC2_IC6_IC11)
#error "AXISRAM3..6 require STM32_SYSSW_IC2_IC6_IC11 in this driver"
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of a timeout counter.
 */
typedef uint32_t halcnt_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Real time counter frequency exported to the safety module.
 * @note    The counter is the DWT cycles counter so it runs at the CPU
 *          frequency.
 */
#define HAL_LLD_GET_CNT_FREQUENCY()         SystemCoreClock

/**
 * @brief   Real time counter value exported to the safety module.
 */
#define HAL_LLD_GET_CNT_VALUE()             (DWT->CYCCNT)

/**
 * @brief   Returns the frequency of a clock point in Hz.
 * @note    Static implementation.
 *
 * @param[in] clkpt     clock point to be returned
 * @return              The clock point frequency in Hz or zero if the
 *                      frequency is unknown.
 *
 * @notapi
 */
#define hal_lld_get_clock_point(clkpt)                                      \
  ((clkpt) == CLK_HSI       ? STM32_HSICLK          :                       \
   (clkpt) == CLK_PLL1      ? STM32_PLL1CLK         :                       \
   (clkpt) == CLK_IC1       ? STM32_IC1CLK          :                       \
   (clkpt) == CLK_IC2       ? STM32_IC2CLK          :                       \
   (clkpt) == CLK_IC6       ? STM32_IC6CLK          :                       \
   (clkpt) == CLK_IC11      ? STM32_IC11CLK         :                       \
   (clkpt) == CLK_CPU       ? STM32_CPUCLK          :                       \
   (clkpt) == CLK_SYSB      ? STM32_SYSBCLK         :                       \
   (clkpt) == CLK_HCLK      ? STM32_HCLK            :                       \
   (clkpt) == CLK_PCLK1     ? STM32_PCLK1           :                       \
   (clkpt) == CLK_PCLK2     ? STM32_PCLK2           :                       \
   (clkpt) == CLK_PCLK4     ? STM32_PCLK4           :                       \
   (clkpt) == CLK_PCLK5     ? STM32_PCLK5           :                       \
   (clkpt) == CLK_TIM       ? STM32_TIMCLK1         :                       \
   0U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/* Various helpers.*/
#include "nvic.h"
#include "cache.h"
#include "stm32_isr.h"
/* Only with the DMA registry (stm32_dma_registry.h), see stm32_registry.h.*/
#if defined(STM32_DMA31_NUM_CHANNELS)
#include "stm32_dma3.h"
#endif
#include "stm32_exti.h"
#include "stm32_rcc.h"
#include "stm32_tim.h"

#ifdef __cplusplus
extern "C" {
#endif
  void hal_lld_init(void);
  void stm32_clock_init(void);
#ifdef __cplusplus
}
#endif

#endif /* HAL_LLD_H */

/** @} */
