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
 * @file    STM32N6xx/hal_lld.c
 * @brief   STM32N6xx HAL subsystem low level driver source.
 * @note    The clock sequence follows ST's STM32CubeN6 NUCLEO-N657X0-Q
 *          projects (Templates_LL SystemClock_Config, RCC_SwitchClock).
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @name    Wait limits in microseconds
 * @{
 */
#define STM32_PWR_READY_TIME            100000U
#define STM32_OSC_STARTUP_TIME          100000U
#define STM32_PLL_LOCK_TIME             100000U
#define STM32_CLOCK_SWITCH_TIME         50000U
/** @} */

/**
 * @brief   PLL1 configuration, integer mode (RM0486 14.6.5).
 */
#define STM32_RCC_PLL1CFGR1                                                 \
  (STM32_PLL1SEL |                                                          \
   ((uint32_t)STM32_PLL1_DIVM << RCC_PLL1CFGR1_PLL1DIVM_Pos) |              \
   ((uint32_t)STM32_PLL1_DIVN << RCC_PLL1CFGR1_PLL1DIVN_Pos))
#define STM32_RCC_PLL1CFGR3                                                 \
  (RCC_PLL1CFGR3_PLL1PDIVEN |                                               \
   ((uint32_t)STM32_PLL1_PDIV1 << RCC_PLL1CFGR3_PLL1PDIV1_Pos) |            \
   ((uint32_t)STM32_PLL1_PDIV2 << RCC_PLL1CFGR3_PLL1PDIV2_Pos) |            \
   RCC_PLL1CFGR3_PLL1MODSSDIS | RCC_PLL1CFGR3_PLL1MODSSRST)

/**
 * @brief   ICx configuration, source PLL1 (ICxSEL = 0), ICxINT = div - 1.
 * @note    All the ICxCFGR registers have the same layout (RM0486 14.10.27).
 */
#define STM32_RCC_ICCFGR(div)                                               \
  (((uint32_t)(div) - 1U) << RCC_IC1CFGR_IC1INT_Pos)

/**
 * @brief   Dividers feeding the CPU and buses clock switches, IC3 and IC19
 *          if used.
 */
#if (STM32_FDCANSEL == STM32_FDCANSEL_IC19) || defined(__DOXYGEN__)
#define STM32_RCC_DIVEN_IC19            RCC_DIVENR_IC19EN
#else
#define STM32_RCC_DIVEN_IC19            0U
#endif
#if STM32_IC3_REQUIRED || defined(__DOXYGEN__)
#define STM32_RCC_DIVEN_IC3             RCC_DIVENR_IC3EN
#else
#define STM32_RCC_DIVEN_IC3             0U
#endif
#define STM32_RCC_DIVEN_MASK            (RCC_DIVENR_IC1EN |                 \
                                         RCC_DIVENR_IC2EN |                 \
                                         RCC_DIVENR_IC6EN |                 \
                                         RCC_DIVENR_IC11EN |                \
                                         STM32_RCC_DIVEN_IC19 |             \
                                         STM32_RCC_DIVEN_IC3)

/**
 * @brief   UARTs kernel clock selections.
 */
#define STM32_RCC_CCIPR13                                                   \
  (((uint32_t)STM32_USART1SEL << RCC_CCIPR13_USART1SEL_Pos) |               \
   ((uint32_t)STM32_USART2SEL << RCC_CCIPR13_USART2SEL_Pos) |               \
   ((uint32_t)STM32_USART3SEL << RCC_CCIPR13_USART3SEL_Pos) |               \
   ((uint32_t)STM32_UART4SEL  << RCC_CCIPR13_UART4SEL_Pos)  |               \
   ((uint32_t)STM32_UART5SEL  << RCC_CCIPR13_UART5SEL_Pos)  |               \
   ((uint32_t)STM32_USART6SEL << RCC_CCIPR13_USART6SEL_Pos) |               \
   ((uint32_t)STM32_UART7SEL  << RCC_CCIPR13_UART7SEL_Pos)  |               \
   ((uint32_t)STM32_UART8SEL  << RCC_CCIPR13_UART8SEL_Pos))
#define STM32_RCC_CCIPR14_MASK                                              \
  (RCC_CCIPR14_UART9SEL | RCC_CCIPR14_USART10SEL | RCC_CCIPR14_LPUART1SEL)
#define STM32_RCC_CCIPR14                                                   \
  (((uint32_t)STM32_UART9SEL   << RCC_CCIPR14_UART9SEL_Pos)   |             \
   ((uint32_t)STM32_USART10SEL << RCC_CCIPR14_USART10SEL_Pos) |             \
   ((uint32_t)STM32_LPUART1SEL << RCC_CCIPR14_LPUART1SEL_Pos))

/**
 * @brief   I2Cs kernel clock selections.
 */
#define STM32_RCC_CCIPR4_MASK                                               \
  (RCC_CCIPR4_I2C1SEL | RCC_CCIPR4_I2C2SEL | RCC_CCIPR4_I2C3SEL |           \
   RCC_CCIPR4_I2C4SEL)
#define STM32_RCC_CCIPR4                                                    \
  (((uint32_t)STM32_I2C1SEL << RCC_CCIPR4_I2C1SEL_Pos) |                    \
   ((uint32_t)STM32_I2C2SEL << RCC_CCIPR4_I2C2SEL_Pos) |                    \
   ((uint32_t)STM32_I2C3SEL << RCC_CCIPR4_I2C3SEL_Pos) |                    \
   ((uint32_t)STM32_I2C4SEL << RCC_CCIPR4_I2C4SEL_Pos))

/**
 * @brief   SPIs kernel clock selections.
 */
#define STM32_RCC_CCIPR9_MASK                                               \
  (RCC_CCIPR9_SPI1SEL | RCC_CCIPR9_SPI2SEL | RCC_CCIPR9_SPI3SEL |           \
   RCC_CCIPR9_SPI4SEL | RCC_CCIPR9_SPI5SEL | RCC_CCIPR9_SPI6SEL)
#define STM32_RCC_CCIPR9                                                    \
  (((uint32_t)STM32_SPI1SEL << RCC_CCIPR9_SPI1SEL_Pos) |                    \
   ((uint32_t)STM32_SPI2SEL << RCC_CCIPR9_SPI2SEL_Pos) |                    \
   ((uint32_t)STM32_SPI3SEL << RCC_CCIPR9_SPI3SEL_Pos) |                    \
   ((uint32_t)STM32_SPI4SEL << RCC_CCIPR9_SPI4SEL_Pos) |                    \
   ((uint32_t)STM32_SPI5SEL << RCC_CCIPR9_SPI5SEL_Pos) |                    \
   ((uint32_t)STM32_SPI6SEL << RCC_CCIPR9_SPI6SEL_Pos))

/**
 * @brief   ADC12 kernel clock selection and divider.
 */
#define STM32_RCC_CCIPR1_MASK                                               \
  (RCC_CCIPR1_ADC12SEL | RCC_CCIPR1_ADCPRE)
#define STM32_RCC_CCIPR1                                                    \
  (((uint32_t)STM32_ADC12SEL << RCC_CCIPR1_ADC12SEL_Pos) |                  \
   ((uint32_t)(STM32_ADC12PRE - 1U) << RCC_CCIPR1_ADCPRE_Pos))

/**
 * @brief   FDCAN kernel clock selection.
 */
#define STM32_RCC_CCIPR3                                                    \
  ((uint32_t)STM32_FDCANSEL << RCC_CCIPR3_FDCANSEL_Pos)

/**
 * @brief   SDMMC1 and SDMMC2 kernel clocks selection.
 */
#define STM32_RCC_CCIPR8_MASK                                               \
  (RCC_CCIPR8_SDMMC1SEL | RCC_CCIPR8_SDMMC2SEL)
#define STM32_RCC_CCIPR8                                                    \
  (((uint32_t)STM32_SDMMC1SEL << RCC_CCIPR8_SDMMC1SEL_Pos) |                \
   ((uint32_t)STM32_SDMMC2SEL << RCC_CCIPR8_SDMMC2SEL_Pos))

/**
 * @brief   Kernel clock selections of the XSPIs used by the WSPI driver.
 */
#if STM32_XSPI1_USED || defined(__DOXYGEN__)
#define STM32_RCC_CCIPR6_XSPI1_MASK     RCC_CCIPR6_XSPI1SEL
#define STM32_RCC_CCIPR6_XSPI1                                              \
  ((uint32_t)STM32_XSPI1SEL << RCC_CCIPR6_XSPI1SEL_Pos)
#else
#define STM32_RCC_CCIPR6_XSPI1_MASK     0U
#define STM32_RCC_CCIPR6_XSPI1          0U
#endif
#if STM32_XSPI2_USED || defined(__DOXYGEN__)
#define STM32_RCC_CCIPR6_XSPI2_MASK     RCC_CCIPR6_XSPI2SEL
#define STM32_RCC_CCIPR6_XSPI2                                              \
  ((uint32_t)STM32_XSPI2SEL << RCC_CCIPR6_XSPI2SEL_Pos)
#else
#define STM32_RCC_CCIPR6_XSPI2_MASK     0U
#define STM32_RCC_CCIPR6_XSPI2          0U
#endif
#if STM32_XSPI3_USED || defined(__DOXYGEN__)
#define STM32_RCC_CCIPR6_XSPI3_MASK     RCC_CCIPR6_XSPI3SEL
#define STM32_RCC_CCIPR6_XSPI3                                              \
  ((uint32_t)STM32_XSPI3SEL << RCC_CCIPR6_XSPI3SEL_Pos)
#else
#define STM32_RCC_CCIPR6_XSPI3_MASK     0U
#define STM32_RCC_CCIPR6_XSPI3          0U
#endif
#define STM32_RCC_CCIPR6_MASK                                               \
  (STM32_RCC_CCIPR6_XSPI1_MASK | STM32_RCC_CCIPR6_XSPI2_MASK |              \
   STM32_RCC_CCIPR6_XSPI3_MASK)
#define STM32_RCC_CCIPR6                                                    \
  (STM32_RCC_CCIPR6_XSPI1 | STM32_RCC_CCIPR6_XSPI2 | STM32_RCC_CCIPR6_XSPI3)

/**
 * @brief   I/O compensation fixed code: CS=1, RAPSRC=8, RANSRC=7 (ES_26).
 */
#define STM32_SYSCFG_CCCR_FIXED         0x00000287U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   CMSIS system core clock variable.
 * @note    It is declared in system_stm32n6xx.h.
 * @note    Initialized data: the clock setup runs before crt0 clears .bss.
 */
uint32_t SystemCoreClock = STM32_CPUCLK;

/*===========================================================================*/
/* Driver local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if !STM32_NO_INIT || defined(__DOXYGEN__)
#if STM32_HSE_ENABLED || defined(__DOXYGEN__)
/**
 * @brief   Busy wait based on the DWT cycles counter.
 *
 * @param[in] usec      time to wait in microseconds
 */
static void hal_lld_delay(uint32_t usec) {
  halcnt_t start, cycles;

  start  = HAL_LLD_GET_CNT_VALUE();
  cycles = (halcnt_t)((HAL_LLD_GET_CNT_FREQUENCY() / 1000000U) * usec);
  while ((halcnt_t)(HAL_LLD_GET_CNT_VALUE() - start) < cycles) {
  }
}
#endif

/**
 * @brief   Supply and voltage scaling setup.
 */
static void hal_lld_pwr_init(void) {

  /* PWR clock.*/
  RCC->AHB4ENSR = RCC_AHB4ENSR_PWRENS;
  (void)RCC->AHB4ENR;

  /* Supply source, SDEN can be written only once after power on.*/
  PWR->CR1 = (PWR->CR1 & ~PWR_CR1_SDEN) | STM32_PWR_SUPPLY;
  halSftFailOnError(halRegWaitAllSet32X(&PWR->VOSCR, PWR_VOSCR_ACTVOSRDY,
                                        STM32_PWR_READY_TIME, NULL),
                    "ACTVOSRDY");

  /* Voltage scaling, it is raised before the frequency.*/
  PWR->VOSCR = (PWR->VOSCR & ~PWR_VOSCR_VOS) | STM32_VOS;
  halSftFailOnError(halRegWaitAllSet32X(&PWR->VOSCR, PWR_VOSCR_VOSRDY,
                                        STM32_PWR_READY_TIME, NULL),
                    "VOSRDY");
}

#if STM32_IOCOMP_WORKAROUND || defined(__DOXYGEN__)
/**
 * @brief   I/O compensation cells setup.
 * @note    Sequence and values from ES0620 ES_25/ES_26, as in SystemInit()
 *          of ST's system_stm32n6xx_fsbl.c.
 */
static void hal_lld_iocomp_init(void) {

  /* SYSCFG clock.*/
  RCC->APB4ENSR2 = RCC_APB4ENSR2_SYSCFGENS;
  (void)RCC->APB4ENR2;

  /* The VDDIOx compensation registers need the supplies declared valid.*/
  PWR->SVMCR1 |= PWR_SVMCR1_VDDIO4SV;
  PWR->SVMCR2 |= PWR_SVMCR2_VDDIO5SV;
  PWR->SVMCR3 |= PWR_SVMCR3_VDDIO2SV | PWR_SVMCR3_VDDIO3SV;

  SYSCFG->VDDIO2CCCR = STM32_SYSCFG_CCCR_FIXED;
  SYSCFG->VDDIO3CCCR = STM32_SYSCFG_CCCR_FIXED;
  SYSCFG->VDDIO4CCCR = STM32_SYSCFG_CCCR_FIXED;
  SYSCFG->VDDIO5CCCR = STM32_SYSCFG_CCCR_FIXED;
  SYSCFG->VDDCCCR    = STM32_SYSCFG_CCCR_FIXED;
}
#endif

/**
 * @brief   Moves CPU and buses on HSI.
 * @note    The state left by the boot ROM or by a boot loader is unknown,
 *          PLL1 and the IC dividers cannot be touched while in use.
 */
static void hal_lld_clock_to_hsi(void) {

  RCC->CSR = RCC_CSR_HSIONS;
  halSftFailOnError(halRegWaitAllSet32X(&RCC->SR, RCC_SR_HSIRDY,
                                        STM32_OSC_STARTUP_TIME, NULL),
                    "HSIRDY");

  /* HSI divider /1 (RM0486 14.10.11).*/
  RCC->HSICFGR &= ~RCC_HSICFGR_HSIDIV;

  /* Buses first then CPU, as ST does.*/
  RCC->CFGR1 = (RCC->CFGR1 & ~RCC_CFGR1_SYSSW) | STM32_SYSSW_HSI;
  halSftFailOnError(halRegWaitMatch32X(&RCC->CFGR1, RCC_CFGR1_SYSSWS, 0U,
                                       STM32_CLOCK_SWITCH_TIME, NULL),
                    "SYSSWS");
  RCC->CFGR1 = (RCC->CFGR1 & ~RCC_CFGR1_CPUSW) | STM32_CPUSW_HSI;
  halSftFailOnError(halRegWaitMatch32X(&RCC->CFGR1, RCC_CFGR1_CPUSWS, 0U,
                                       STM32_CLOCK_SWITCH_TIME, NULL),
                    "CPUSWS");

  SystemCoreClock = STM32_HSICLK;
}

#if STM32_HSE_ENABLED || defined(__DOXYGEN__)
/**
 * @brief   HSE activation.
 */
static void hal_lld_hse_init(void) {

#if defined(STM32_HSE_BYPASS)
  /* HSE bypass, analog input unless STM32_HSE_DIGITAL is also defined.*/
#if defined(STM32_HSE_DIGITAL)
  RCC->HSECFGR |= RCC_HSECFGR_HSEBYP | RCC_HSECFGR_HSEEXT;
#else
  RCC->HSECFGR |= RCC_HSECFGR_HSEBYP;
#endif
#endif

  RCC->CSR = RCC_CSR_HSEONS;
  halSftFailOnError(halRegWaitAllSet32X(&RCC->SR, RCC_SR_HSERDY,
                                        STM32_OSC_STARTUP_TIME, NULL),
                    "HSERDY");

  /* HSERDY only means that clock edges were seen (ES0620 ES_30).*/
  hal_lld_delay(STM32_HSE_STABILIZATION_TIME);
}
#endif

#if STM32_PLL1_ENABLED || defined(__DOXYGEN__)
/**
 * @brief   PLL1 and IC dividers activation.
 */
static void hal_lld_pll1_init(void) {

  /* Dividers then PLL1 off before changing the settings, nothing is using
     them at this point.*/
  RCC->DIVENCR = STM32_RCC_DIVEN_MASK;
  RCC->CCR = RCC_CCR_PLL1ONC;
  halSftFailOnError(halRegWaitAllClear32X(&RCC->SR, RCC_SR_PLL1RDY,
                                          STM32_PLL_LOCK_TIME, NULL),
                    "PLL1 off");

  /* Integer mode: no bypass, no fractional part, modulation disabled and
     held in reset (RM0486 14.6.5).*/
  RCC->PLL1CFGR1 = STM32_RCC_PLL1CFGR1;
  RCC->PLL1CFGR2 = 0U;
  RCC->PLL1CFGR3 = STM32_RCC_PLL1CFGR3;

  RCC->CSR = RCC_CSR_PLL1ONS;
  halSftFailOnError(halRegWaitAllSet32X(&RCC->SR, RCC_SR_PLL1RDY,
                                        STM32_PLL_LOCK_TIME, NULL),
                    "PLL1RDY");

  /* Dividers are set while disabled then enabled.*/
  RCC->IC1CFGR  = STM32_RCC_ICCFGR(STM32_IC1_DIV);
  RCC->IC2CFGR  = STM32_RCC_ICCFGR(STM32_IC2_DIV);
  RCC->IC6CFGR  = STM32_RCC_ICCFGR(STM32_IC6_DIV);
  RCC->IC11CFGR = STM32_RCC_ICCFGR(STM32_IC11_DIV);
#if STM32_FDCANSEL == STM32_FDCANSEL_IC19
  /* IC19SEL resets to PLL4 (RM0486 14.10.45), PLL1 is written here.*/
  RCC->IC19CFGR = STM32_RCC_ICCFGR(STM32_IC19_DIV);
#endif
#if STM32_IC3_REQUIRED
  /* XSPI kernel clock, IC3SEL = PLL1 (RM0486 14.10.29).*/
  RCC->IC3CFGR  = STM32_RCC_ICCFGR(STM32_IC3_DIV);
#endif
  RCC->DIVENSR  = STM32_RCC_DIVEN_MASK;
  (void)RCC->DIVENR;
}
#endif

/**
 * @brief   Final clock switches and prescalers.
 */
static void hal_lld_clock_switch(void) {

  /* AHB and timers prescalers, the APB ones stay at /1 (ES0620 ES_1).*/
  RCC->CFGR2 = STM32_HPRE | STM32_TIMPRE;

  /* CPU first then buses, as ST does.*/
  RCC->CFGR1 = (RCC->CFGR1 & ~RCC_CFGR1_CPUSW) | STM32_CPUSW;
  halSftFailOnError(halRegWaitMatch32X(&RCC->CFGR1, RCC_CFGR1_CPUSWS,
                                       STM32_CPUSW << (RCC_CFGR1_CPUSWS_Pos -
                                                       RCC_CFGR1_CPUSW_Pos),
                                       STM32_CLOCK_SWITCH_TIME, NULL),
                    "CPUSWS");
  SystemCoreClock = STM32_CPUCLK;

  RCC->CFGR1 = (RCC->CFGR1 & ~RCC_CFGR1_SYSSW) | STM32_SYSSW;
  halSftFailOnError(halRegWaitMatch32X(&RCC->CFGR1, RCC_CFGR1_SYSSWS,
                                       STM32_SYSSW << (RCC_CFGR1_SYSSWS_Pos -
                                                       RCC_CFGR1_SYSSW_Pos),
                                       STM32_CLOCK_SWITCH_TIME, NULL),
                    "SYSSWS");

  /* UARTs kernel clocks.*/
  RCC->CCIPR13 = STM32_RCC_CCIPR13;
  RCC->CCIPR14 = (RCC->CCIPR14 & ~STM32_RCC_CCIPR14_MASK) | STM32_RCC_CCIPR14;

  /* I2Cs and SPIs kernel clocks.*/
  RCC->CCIPR4 = (RCC->CCIPR4 & ~STM32_RCC_CCIPR4_MASK) | STM32_RCC_CCIPR4;
  RCC->CCIPR9 = (RCC->CCIPR9 & ~STM32_RCC_CCIPR9_MASK) | STM32_RCC_CCIPR9;

  /* ADC12 kernel clock.*/
  RCC->CCIPR1 = (RCC->CCIPR1 & ~STM32_RCC_CCIPR1_MASK) | STM32_RCC_CCIPR1;

  /* FDCAN kernel clock, IC19 is already running (ES0620 ES_29).*/
  RCC->CCIPR3 = (RCC->CCIPR3 & ~RCC_CCIPR3_FDCANSEL) | STM32_RCC_CCIPR3;

  /* SDMMCs kernel clocks.*/
  RCC->CCIPR8 = (RCC->CCIPR8 & ~STM32_RCC_CCIPR8_MASK) | STM32_RCC_CCIPR8;

#if STM32_XSPI1_USED || STM32_XSPI2_USED || STM32_XSPI3_USED
  /* XSPIs kernel clocks, IC3 is already running (ES0620 ES_29).*/
  RCC->CCIPR6 = (RCC->CCIPR6 & ~STM32_RCC_CCIPR6_MASK) | STM32_RCC_CCIPR6;
#endif
}

#if STM32_AXISRAM3_ENABLED || STM32_AXISRAM4_ENABLED ||                     \
    STM32_AXISRAM5_ENABLED || STM32_AXISRAM6_ENABLED || defined(__DOXYGEN__)
/**
 * @brief   Takes one of AXISRAM3..AXISRAM6 out of shutdown.
 * @note    Sequence from RM0486 10.4: SRAMSD cleared, read back, then the
 *          clock is enabled.
 *
 * @param[in] ramcfg    pointer to the RAMCFG registers block of the RAM
 * @param[in] enmask    RAM enable bit in RCC_MEMENR
 */
static void hal_lld_axisram_enable(RAMCFG_TypeDef *ramcfg, uint32_t enmask) {

  ramcfg->CR &= ~RAMCFG_CR_SRAMSD;
  (void)ramcfg->CR;
  RCC->MEMENSR = enmask;
  (void)RCC->MEMENR;
}

/**
 * @brief   Enables the optional RAMs.
 */
static void hal_lld_ram_init(void) {

  /* RAMCFG clock.*/
  RCC->AHB2ENSR = RCC_AHB2ENSR_RAMCFGENS;
  (void)RCC->AHB2ENR;

#if STM32_AXISRAM3_ENABLED
  hal_lld_axisram_enable(RAMCFG_SRAM3_AXI, RCC_MEMENSR_AXISRAM3ENS);
#endif
#if STM32_AXISRAM4_ENABLED
  hal_lld_axisram_enable(RAMCFG_SRAM4_AXI, RCC_MEMENSR_AXISRAM4ENS);
#endif
#if STM32_AXISRAM5_ENABLED
  hal_lld_axisram_enable(RAMCFG_SRAM5_AXI, RCC_MEMENSR_AXISRAM5ENS);
#endif
#if STM32_AXISRAM6_ENABLED
  hal_lld_axisram_enable(RAMCFG_SRAM6_AXI, RCC_MEMENSR_AXISRAM6ENS);
#endif
}
#endif
#endif /* !STM32_NO_INIT */

#if (HAL_USE_SDC == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   RIF setup of an SDMMC used by the SDC driver.
 * @details The peripheral is made secure and privileged in RIFSC, else its
 *          IDMA attributes are ignored and the IDMA accesses are nonsecure
 *          (RM0486 6.3.4). The IDMA is made secure, privileged and CID 1,
 *          what the RISAF lets through by default (RM0486 7.4.3).
 *
 * @param[in] risup     RISUP index of the SDMMC
 * @param[in] rimu      RIMU index of the SDMMC
 */
static void hal_lld_sdmmc_rif_init(uint32_t risup, uint32_t rimu) {

  RIFSC->RISC_SECCFGRx[risup / 32U]  |= 1U << (risup % 32U);
  RIFSC->RISC_PRIVCFGRx[risup / 32U] |= 1U << (risup % 32U);
  RIFSC->RIMC_ATTRx[rimu] = RIFSC_RIMC_ATTRx_MPRIV | RIFSC_RIMC_ATTRx_MSEC |
                            (1U << RIFSC_RIMC_ATTRx_MCID_Pos);
}
#endif

#if (HAL_USE_WSPI == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Declares valid the I/O supplies of the XSPI ports in use.
 * @details Port 1 is on VDDIO2 (PO, PP), port 2 on VDDIO3 (PN), RM0486
 *          13.4 and 13.5.7. The voltage range bits VDDIOxVRSEL are not
 *          written: the 1.8V range needs the HSLV_VDDIOx fuse (RM0486
 *          13.9.12), without it the I/Os work in degraded mode.
 * @note    The XSPIs need no RIF setup: they are not bus masters (RM0486
 *          table 22) and their RISUPs (86..89) allow secure accesses at
 *          reset (RM0486 6.3.1, 6.4.2).
 */
static void hal_lld_xspi_io_init(void) {

  RCC->AHB4ENSR = RCC_AHB4ENSR_PWRENS;
  (void)RCC->AHB4ENR;
#if (STM32_WSPI_USE_XSPI1 && (STM32_WSPI_XSPI1_PORT == 1)) ||               \
    (STM32_WSPI_USE_XSPI2 && (STM32_WSPI_XSPI2_PORT == 1)) ||               \
    (STM32_WSPI_USE_XSPI3 && (STM32_WSPI_XSPI3_PORT == 1))
  PWR->SVMCR3 |= PWR_SVMCR3_VDDIO2SV;
#endif
#if (STM32_WSPI_USE_XSPI1 && (STM32_WSPI_XSPI1_PORT == 2)) ||               \
    (STM32_WSPI_USE_XSPI2 && (STM32_WSPI_XSPI2_PORT == 2)) ||               \
    (STM32_WSPI_USE_XSPI3 && (STM32_WSPI_XSPI3_PORT == 2))
  PWR->SVMCR3 |= PWR_SVMCR3_VDDIO3SV;
#endif
}
#endif

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level HAL driver initialization.
 *
 * @notapi
 */
void hal_lld_init(void) {

  /* DMA subsystems initialization.*/
#if defined(STM32_DMA3_REQUIRED)
  dma3Init();
#if defined(STM32_DMA3_SECURE_MODE) && (STM32_DMA3_SECURE_MODE == TRUE)
  /* Channels made secure and privileged, RIFSC registers need its clock.*/
  rccEnableAHB3(RCC_AHB3ENR_RIFSCEN, true);
  dma3RIFInit();
#endif
#endif

#if HAL_USE_SDC == TRUE
  /* SDMMC IDMA masters, RIFSC registers need its clock.*/
#if STM32_SDC_USE_SDMMC1 == TRUE
  rccEnableAHB3(RCC_AHB3ENR_RIFSCEN, true);
  hal_lld_sdmmc_rif_init(STM32_SDMMC1_RISUP_INDEX, STM32_SDMMC1_RIMU_INDEX);
#endif
#if STM32_SDC_USE_SDMMC2 == TRUE
  rccEnableAHB3(RCC_AHB3ENR_RIFSCEN, true);
  hal_lld_sdmmc_rif_init(STM32_SDMMC2_RISUP_INDEX, STM32_SDMMC2_RIMU_INDEX);
#endif
#endif

#if HAL_USE_WSPI == TRUE
  /* XSPI ports I/O supplies.*/
  hal_lld_xspi_io_init();
#endif

  /* NVIC initialization.*/
  nvicInit();

  /* IRQ subsystem initialization.*/
  irqInit();
}

/**
 * @brief   STM32N6xx clocks and PWR initialization.
 * @note    Peripherals are not reset here, the boot ROM state after a
 *          system reset is assumed.
 *
 * @special
 */
void stm32_clock_init(void) {

  /* DWT cycles counter enabled, used for timeouts.*/
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

#if !STM32_NO_INIT
  /* Assuming HSI as initial clock, it is enforced before any wait longer
     than a clock switch.*/
  SystemCoreClock = STM32_HSICLK;
  hal_lld_clock_to_hsi();

  hal_lld_pwr_init();
#if STM32_IOCOMP_WORKAROUND
  hal_lld_iocomp_init();
#endif

#if STM32_HSE_ENABLED
  hal_lld_hse_init();
#endif
#if STM32_PLL1_ENABLED
  hal_lld_pll1_init();
#endif
  hal_lld_clock_switch();

#if STM32_AXISRAM3_ENABLED || STM32_AXISRAM4_ENABLED ||                     \
    STM32_AXISRAM5_ENABLED || STM32_AXISRAM6_ENABLED
  hal_lld_ram_init();
#endif
#else /* STM32_NO_INIT */
  SystemCoreClock = STM32_CPUCLK;
#endif /* STM32_NO_INIT */
}

/** @} */
