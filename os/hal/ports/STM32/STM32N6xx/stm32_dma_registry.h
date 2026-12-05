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
 * @file    STM32N6xx/stm32_dma_registry.h
 * @brief   STM32N6xx DMA capabilities, part of the registry.
 * @note    This file is meant to be included by @p stm32_registry.h.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef STM32_DMA_REGISTRY_H
#define STM32_DMA_REGISTRY_H

/*===========================================================================*/
/* DMA capabilities.                                                         */
/*===========================================================================*/

/* DMA3 units: DMA31 is GPDMA1 (RM0486 19), DMA32 is HPDMA1 (RM0486 18).*/
#define STM32_HAS_GPDMA1                    TRUE
#define STM32_HAS_HPDMA1                    TRUE

/* DMA3 attributes, HPDMA1 port 0 is AXI and port 1 is AHB (RM0486 18.3.2).
   TODO(N6): the RM does not say which HPDMA1 port reaches which target.*/
#define STM32_DMA3_MEMORY_PORT              0U
#define STM32_DMA3_PERIPHERAL_PORT          1U

/* GPDMA1 channels: 0..11 FIFO size 2, 12..15 FIFO size 4 and 2D addressing
   (RM0486 19.3.1, table 96).*/
#define STM32_DMA31_NUM_CHANNELS            16U
#define STM32_DMA31_MASK_FIFO2              0x00000FFFU
#define STM32_DMA31_MASK_FIFO4              0x00000000U
#define STM32_DMA31_MASK_FIFO4_2D           0x0000F000U

/* HPDMA1 channels: 0..11 FIFO size 3, 12..15 FIFO size 5 and 2D addressing
   (RM0486 18.3.1, table 84).*/
#define STM32_DMA32_NUM_CHANNELS            16U
#define STM32_DMA32_MASK_FIFO2              0x00000000U
#define STM32_DMA32_MASK_FIFO4              0x00000000U
#define STM32_DMA32_MASK_FIFO4_2D           0x00000000U
#define STM32_DMA32_MASK_FIFO3              0x0FFF0000U
#define STM32_DMA32_MASK_FIFO5_2D           0xF0000000U

/* RIFSC RISC indexes of the units RCC controls (RM0486 6.3.3, table 21).*/
#define STM32_DMA31_RIF_INDEX               130U
#define STM32_DMA32_RIF_INDEX               131U

/* DMA3 vectors, GPDMA1 IRQs are 84..99, HPDMA1 IRQs are 68..83.*/
#define STM32_DMA31_CH0_HANDLER             Vector190
#define STM32_DMA31_CH1_HANDLER             Vector194
#define STM32_DMA31_CH2_HANDLER             Vector198
#define STM32_DMA31_CH3_HANDLER             Vector19C
#define STM32_DMA31_CH4_HANDLER             Vector1A0
#define STM32_DMA31_CH5_HANDLER             Vector1A4
#define STM32_DMA31_CH6_HANDLER             Vector1A8
#define STM32_DMA31_CH7_HANDLER             Vector1AC
#define STM32_DMA31_CH8_HANDLER             Vector1B0
#define STM32_DMA31_CH9_HANDLER             Vector1B4
#define STM32_DMA31_CH10_HANDLER            Vector1B8
#define STM32_DMA31_CH11_HANDLER            Vector1BC
#define STM32_DMA31_CH12_HANDLER            Vector1C0
#define STM32_DMA31_CH13_HANDLER            Vector1C4
#define STM32_DMA31_CH14_HANDLER            Vector1C8
#define STM32_DMA31_CH15_HANDLER            Vector1CC
#define STM32_DMA32_CH0_HANDLER             Vector150
#define STM32_DMA32_CH1_HANDLER             Vector154
#define STM32_DMA32_CH2_HANDLER             Vector158
#define STM32_DMA32_CH3_HANDLER             Vector15C
#define STM32_DMA32_CH4_HANDLER             Vector160
#define STM32_DMA32_CH5_HANDLER             Vector164
#define STM32_DMA32_CH6_HANDLER             Vector168
#define STM32_DMA32_CH7_HANDLER             Vector16C
#define STM32_DMA32_CH8_HANDLER             Vector170
#define STM32_DMA32_CH9_HANDLER             Vector174
#define STM32_DMA32_CH10_HANDLER            Vector178
#define STM32_DMA32_CH11_HANDLER            Vector17C
#define STM32_DMA32_CH12_HANDLER            Vector180
#define STM32_DMA32_CH13_HANDLER            Vector184
#define STM32_DMA32_CH14_HANDLER            Vector188
#define STM32_DMA32_CH15_HANDLER            Vector18C

#define STM32_DMA31_CH0_NUMBER              84
#define STM32_DMA31_CH1_NUMBER              85
#define STM32_DMA31_CH2_NUMBER              86
#define STM32_DMA31_CH3_NUMBER              87
#define STM32_DMA31_CH4_NUMBER              88
#define STM32_DMA31_CH5_NUMBER              89
#define STM32_DMA31_CH6_NUMBER              90
#define STM32_DMA31_CH7_NUMBER              91
#define STM32_DMA31_CH8_NUMBER              92
#define STM32_DMA31_CH9_NUMBER              93
#define STM32_DMA31_CH10_NUMBER             94
#define STM32_DMA31_CH11_NUMBER             95
#define STM32_DMA31_CH12_NUMBER             96
#define STM32_DMA31_CH13_NUMBER             97
#define STM32_DMA31_CH14_NUMBER             98
#define STM32_DMA31_CH15_NUMBER             99
#define STM32_DMA32_CH0_NUMBER              68
#define STM32_DMA32_CH1_NUMBER              69
#define STM32_DMA32_CH2_NUMBER              70
#define STM32_DMA32_CH3_NUMBER              71
#define STM32_DMA32_CH4_NUMBER              72
#define STM32_DMA32_CH5_NUMBER              73
#define STM32_DMA32_CH6_NUMBER              74
#define STM32_DMA32_CH7_NUMBER              75
#define STM32_DMA32_CH8_NUMBER              76
#define STM32_DMA32_CH9_NUMBER              77
#define STM32_DMA32_CH10_NUMBER             78
#define STM32_DMA32_CH11_NUMBER             79
#define STM32_DMA32_CH12_NUMBER             80
#define STM32_DMA32_CH13_NUMBER             81
#define STM32_DMA32_CH14_NUMBER             82
#define STM32_DMA32_CH15_NUMBER             83

/* DMA3 requests, same numbering on GPDMA1 and HPDMA1 (RM0486 19.3.3 table 98,
   18.3.4 table 86). LPTIMx_UE require BREQ in CTR2 (tables 99 and 87).*/
#define STM32_DMA3_REQ_JPEG_RX              0U
#define STM32_DMA3_REQ_JPEG_TX              1U
#define STM32_DMA3_REQ_XSPI1                2U
#define STM32_DMA3_REQ_XSPI2                3U
#define STM32_DMA3_REQ_XSPI3                4U
#define STM32_DMA3_REQ_FMC_TXRX             5U
#define STM32_DMA3_REQ_FMC_BCH              6U
#define STM32_DMA3_REQ_ADC1                 7U
#define STM32_DMA3_REQ_ADC2                 8U
#define STM32_DMA3_REQ_CRYP_IN              9U
#define STM32_DMA3_REQ_CRYP_OUT             10U
#define STM32_DMA3_REQ_SAES_OUT             11U
#define STM32_DMA3_REQ_SAES_IN              12U
#define STM32_DMA3_REQ_HASH_IN              13U
#define STM32_DMA3_REQ_TIM1_CC1             14U
#define STM32_DMA3_REQ_TIM1_CC2             15U
#define STM32_DMA3_REQ_TIM1_CC3             16U
#define STM32_DMA3_REQ_TIM1_CC4             17U
#define STM32_DMA3_REQ_TIM1_UPD             18U
#define STM32_DMA3_REQ_TIM1_TRG             19U
#define STM32_DMA3_REQ_TIM1_COM             20U
#define STM32_DMA3_REQ_TIM2_CC1             21U
#define STM32_DMA3_REQ_TIM2_CC2             22U
#define STM32_DMA3_REQ_TIM2_CC3             23U
#define STM32_DMA3_REQ_TIM2_CC4             24U
#define STM32_DMA3_REQ_TIM2_UPD             25U
#define STM32_DMA3_REQ_TIM2_TRG             26U
#define STM32_DMA3_REQ_TIM3_CC1             27U
#define STM32_DMA3_REQ_TIM3_CC2             28U
#define STM32_DMA3_REQ_TIM3_CC3             29U
#define STM32_DMA3_REQ_TIM3_CC4             30U
#define STM32_DMA3_REQ_TIM3_UPD             31U
#define STM32_DMA3_REQ_TIM3_TRG             32U
#define STM32_DMA3_REQ_TIM4_CC1             33U
#define STM32_DMA3_REQ_TIM4_CC2             34U
#define STM32_DMA3_REQ_TIM4_CC3             35U
#define STM32_DMA3_REQ_TIM4_CC4             36U
#define STM32_DMA3_REQ_TIM4_UPD             37U
#define STM32_DMA3_REQ_TIM4_TRG             38U
#define STM32_DMA3_REQ_TIM5_CC1             39U
#define STM32_DMA3_REQ_TIM5_CC2             40U
#define STM32_DMA3_REQ_TIM5_CC3             41U
#define STM32_DMA3_REQ_TIM5_CC4             42U
#define STM32_DMA3_REQ_TIM5_UPD             43U
#define STM32_DMA3_REQ_TIM5_TRG             44U
#define STM32_DMA3_REQ_TIM6_UPD             45U
#define STM32_DMA3_REQ_TIM7_UPD             46U
#define STM32_DMA3_REQ_TIM8_CC1             47U
#define STM32_DMA3_REQ_TIM8_CC2             48U
#define STM32_DMA3_REQ_TIM8_CC3             49U
#define STM32_DMA3_REQ_TIM8_CC4             50U
#define STM32_DMA3_REQ_TIM8_UPD             51U
#define STM32_DMA3_REQ_TIM8_TRG             52U
#define STM32_DMA3_REQ_TIM8_COM             53U
#define STM32_DMA3_REQ_RESERVED54           54U
#define STM32_DMA3_REQ_RESERVED55           55U
#define STM32_DMA3_REQ_TIM15_CC1            56U
#define STM32_DMA3_REQ_TIM15_CC2            57U
#define STM32_DMA3_REQ_TIM15_UPD            58U
#define STM32_DMA3_REQ_TIM15_TRG            59U
#define STM32_DMA3_REQ_TIM15_COM            60U
#define STM32_DMA3_REQ_TIM16_CC1            61U
#define STM32_DMA3_REQ_TIM16_UPD            62U
#define STM32_DMA3_REQ_TIM16_COM            63U
#define STM32_DMA3_REQ_TIM17_CC1            64U
#define STM32_DMA3_REQ_TIM17_UPD            65U
#define STM32_DMA3_REQ_TIM17_COM            66U
#define STM32_DMA3_REQ_TIM18_CC1            67U
#define STM32_DMA3_REQ_TIM18_UPD            68U
#define STM32_DMA3_REQ_TIM18_COM            69U
#define STM32_DMA3_REQ_LPTIM1_IC1           70U
#define STM32_DMA3_REQ_LPTIM1_IC2           71U
#define STM32_DMA3_REQ_LPTIM1_UE            72U
#define STM32_DMA3_REQ_LPTIM2_IC1           73U
#define STM32_DMA3_REQ_LPTIM2_IC2           74U
#define STM32_DMA3_REQ_LPTIM2_UE            75U
#define STM32_DMA3_REQ_LPTIM3_IC1           76U
#define STM32_DMA3_REQ_LPTIM3_IC2           77U
#define STM32_DMA3_REQ_LPTIM3_UE            78U
#define STM32_DMA3_REQ_SPI1_RX              79U
#define STM32_DMA3_REQ_SPI1_TX              80U
#define STM32_DMA3_REQ_SPI2_RX              81U
#define STM32_DMA3_REQ_SPI2_TX              82U
#define STM32_DMA3_REQ_SPI3_RX              83U
#define STM32_DMA3_REQ_SPI3_TX              84U
#define STM32_DMA3_REQ_SPI4_RX              85U
#define STM32_DMA3_REQ_SPI4_TX              86U
#define STM32_DMA3_REQ_SPI5_RX              87U
#define STM32_DMA3_REQ_SPI5_TX              88U
#define STM32_DMA3_REQ_SPI6_RX              89U
#define STM32_DMA3_REQ_SPI6_TX              90U
#define STM32_DMA3_REQ_SAI1_A               91U
#define STM32_DMA3_REQ_SAI1_B               92U
#define STM32_DMA3_REQ_SAI2_A               93U
#define STM32_DMA3_REQ_SAI2_B               94U
#define STM32_DMA3_REQ_I2C1_RX              95U
#define STM32_DMA3_REQ_I2C1_TX              96U
#define STM32_DMA3_REQ_I2C2_RX              97U
#define STM32_DMA3_REQ_I2C2_TX              98U
#define STM32_DMA3_REQ_I2C3_RX              99U
#define STM32_DMA3_REQ_I2C3_TX              100U
#define STM32_DMA3_REQ_I2C4_RX              101U
#define STM32_DMA3_REQ_I2C4_TX              102U
#define STM32_DMA3_REQ_I3C1_RX              103U
#define STM32_DMA3_REQ_I3C1_TX              104U
#define STM32_DMA3_REQ_I3C2_RX              105U
#define STM32_DMA3_REQ_I3C2_TX              106U
#define STM32_DMA3_REQ_USART1_RX            107U
#define STM32_DMA3_REQ_USART1_TX            108U
#define STM32_DMA3_REQ_USART2_RX            109U
#define STM32_DMA3_REQ_USART2_TX            110U
#define STM32_DMA3_REQ_USART3_RX            111U
#define STM32_DMA3_REQ_USART3_TX            112U
#define STM32_DMA3_REQ_UART4_RX             113U
#define STM32_DMA3_REQ_UART4_TX             114U
#define STM32_DMA3_REQ_UART5_RX             115U
#define STM32_DMA3_REQ_UART5_TX             116U
#define STM32_DMA3_REQ_USART6_RX            117U
#define STM32_DMA3_REQ_USART6_TX            118U
#define STM32_DMA3_REQ_UART7_RX             119U
#define STM32_DMA3_REQ_UART7_TX             120U
#define STM32_DMA3_REQ_UART8_RX             121U
#define STM32_DMA3_REQ_UART8_TX             122U
#define STM32_DMA3_REQ_UART9_RX             123U
#define STM32_DMA3_REQ_UART9_TX             124U
#define STM32_DMA3_REQ_USART10_RX           125U
#define STM32_DMA3_REQ_USART10_TX           126U
#define STM32_DMA3_REQ_LPUART1_RX           127U
#define STM32_DMA3_REQ_LPUART1_TX           128U
#define STM32_DMA3_REQ_SPDIFRX_CS           129U
#define STM32_DMA3_REQ_SPDIFRX_DT           130U
#define STM32_DMA3_REQ_ADF1_FLT0            131U
#define STM32_DMA3_REQ_MDF1_FLT0            132U
#define STM32_DMA3_REQ_MDF1_FLT1            133U
#define STM32_DMA3_REQ_MDF1_FLT2            134U
#define STM32_DMA3_REQ_MDF1_FLT3            135U
#define STM32_DMA3_REQ_MDF1_FLT4            136U
#define STM32_DMA3_REQ_MDF1_FLT5            137U
#define STM32_DMA3_REQ_UCPD1_TX             138U
#define STM32_DMA3_REQ_UCPD1_RX             139U
#define STM32_DMA3_REQ_DCMI                 140U
#define STM32_DMA3_REQ_PSSI                 140U
#define STM32_DMA3_REQ_I3C1_TC              141U
#define STM32_DMA3_REQ_I3C1_RS              142U
#define STM32_DMA3_REQ_I3C2_TC              143U
#define STM32_DMA3_REQ_I3C2_RS              144U

#endif /* STM32_DMA_REGISTRY_H */

/** @} */
