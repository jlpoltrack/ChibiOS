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
 * @file    DMA3v1/stm32_dma3.c
 * @brief   DMA3 helper driver code.
 *
 * @addtogroup STM32_DMA3
 * @details DMA3 sharing helper driver. In the STM32 the DMA3 channels are a
 *          shared resource, this driver allows to allocate and free DMA3
 *          channels at runtime in order to allow all the other device
 *          drivers to coordinate the access to the resource.
 * @note    The DMA3 ISR handlers are all declared into this module because
 *          sharing, the various device drivers can associate a callback to
 *          ISRs when allocating channels.
 * @{
 */

#include "hal.h"

/* The following macro is only defined if some driver requiring DMA3 services
   has been enabled.*/
#if defined(STM32_DMA3_REQUIRED) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#if defined(GPDMA1_Channel0)
/* DMA3 is named GPDMA in this device.*/
#define STM32_DMA31                     GPDMA1
#define STM32_DMA31_CH0                 GPDMA1_Channel0
#define STM32_DMA31_CH1                 GPDMA1_Channel1
#define STM32_DMA31_CH2                 GPDMA1_Channel2
#define STM32_DMA31_CH3                 GPDMA1_Channel3
#define STM32_DMA31_CH4                 GPDMA1_Channel4
#define STM32_DMA31_CH5                 GPDMA1_Channel5
#define STM32_DMA31_CH6                 GPDMA1_Channel6
#define STM32_DMA31_CH7                 GPDMA1_Channel7
#define STM32_DMA31_CH8                 GPDMA1_Channel8
#define STM32_DMA31_CH9                 GPDMA1_Channel9
#define STM32_DMA31_CH10                GPDMA1_Channel10
#define STM32_DMA31_CH11                GPDMA1_Channel11
#define STM32_DMA31_CH12                GPDMA1_Channel12
#define STM32_DMA31_CH13                GPDMA1_Channel13
#define STM32_DMA31_CH14                GPDMA1_Channel14
#define STM32_DMA31_CH15                GPDMA1_Channel15

#if defined(HPDMA1_Channel0) && !defined(GPDMA2_Channel0)
/* The second unit is HPDMA1 in this device, its channels have a CID.*/
#define STM32_DMA32_HAS_CID
#define STM32_DMA32                     HPDMA1
#define STM32_DMA32_CH0                 HPDMA1_Channel0
#define STM32_DMA32_CH1                 HPDMA1_Channel1
#define STM32_DMA32_CH2                 HPDMA1_Channel2
#define STM32_DMA32_CH3                 HPDMA1_Channel3
#define STM32_DMA32_CH4                 HPDMA1_Channel4
#define STM32_DMA32_CH5                 HPDMA1_Channel5
#define STM32_DMA32_CH6                 HPDMA1_Channel6
#define STM32_DMA32_CH7                 HPDMA1_Channel7
#define STM32_DMA32_CH8                 HPDMA1_Channel8
#define STM32_DMA32_CH9                 HPDMA1_Channel9
#define STM32_DMA32_CH10                HPDMA1_Channel10
#define STM32_DMA32_CH11                HPDMA1_Channel11
#define STM32_DMA32_CH12                HPDMA1_Channel12
#define STM32_DMA32_CH13                HPDMA1_Channel13
#define STM32_DMA32_CH14                HPDMA1_Channel14
#define STM32_DMA32_CH15                HPDMA1_Channel15

#else
#define STM32_DMA32                     GPDMA2
#define STM32_DMA32_CH0                 GPDMA2_Channel0
#define STM32_DMA32_CH1                 GPDMA2_Channel1
#define STM32_DMA32_CH2                 GPDMA2_Channel2
#define STM32_DMA32_CH3                 GPDMA2_Channel3
#define STM32_DMA32_CH4                 GPDMA2_Channel4
#define STM32_DMA32_CH5                 GPDMA2_Channel5
#define STM32_DMA32_CH6                 GPDMA2_Channel6
#define STM32_DMA32_CH7                 GPDMA2_Channel7
#define STM32_DMA32_CH8                 GPDMA2_Channel8
#define STM32_DMA32_CH9                 GPDMA2_Channel9
#define STM32_DMA32_CH10                GPDMA2_Channel10
#define STM32_DMA32_CH11                GPDMA2_Channel11
#define STM32_DMA32_CH12                GPDMA2_Channel12
#define STM32_DMA32_CH13                GPDMA2_Channel13
#define STM32_DMA32_CH14                GPDMA2_Channel14
#define STM32_DMA32_CH15                GPDMA2_Channel15
#endif

#else
#error "DMA3 definitions not found or not recognized"
#endif

/**
 * @brief   CID driven by secure channels, it is the CPU one.
 */
#define STM32_DMA3_SECURE_CID           1U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   DMA3 channels descriptors.
 * @details This table keeps the association between an unique channel
 *          identifier and the involved physical registers.
 * @note    Don't use this array directly, use the appropriate wrapper macros
 *          instead: @p STM32_DMA31_CHANNEL1, @p STM32_DMA31_CHANNEL2 etc.
 */
const stm32_dma3_channel_t __stm32_dma3_channels[STM32_DMA3_NUM_CHANNELS] = {
#if STM32_DMA31_NUM_CHANNELS > 0
  {STM32_DMA31_CH0, STM32_DMA31_CH0_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 1
  {STM32_DMA31_CH1, STM32_DMA31_CH1_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 2
  {STM32_DMA31_CH2, STM32_DMA31_CH2_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 3
  {STM32_DMA31_CH3, STM32_DMA31_CH3_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 4
  {STM32_DMA31_CH4, STM32_DMA31_CH4_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 5
  {STM32_DMA31_CH5, STM32_DMA31_CH5_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 6
  {STM32_DMA31_CH6, STM32_DMA31_CH6_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 7
  {STM32_DMA31_CH7, STM32_DMA31_CH7_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 8
  {STM32_DMA31_CH8, STM32_DMA31_CH8_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 9
  {STM32_DMA31_CH9, STM32_DMA31_CH9_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 10
  {STM32_DMA31_CH10, STM32_DMA31_CH10_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 11
  {STM32_DMA31_CH11, STM32_DMA31_CH11_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 12
  {STM32_DMA31_CH12, STM32_DMA31_CH12_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 13
  {STM32_DMA31_CH13, STM32_DMA31_CH13_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 14
  {STM32_DMA31_CH14, STM32_DMA31_CH14_NUMBER},
#endif
#if STM32_DMA31_NUM_CHANNELS > 15
  {STM32_DMA31_CH15, STM32_DMA31_CH15_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 0
  {STM32_DMA32_CH0, STM32_DMA32_CH0_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 1
  {STM32_DMA32_CH1, STM32_DMA32_CH1_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 2
  {STM32_DMA32_CH2, STM32_DMA32_CH2_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 3
  {STM32_DMA32_CH3, STM32_DMA32_CH3_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 4
  {STM32_DMA32_CH4, STM32_DMA32_CH4_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 5
  {STM32_DMA32_CH5, STM32_DMA32_CH5_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 6
  {STM32_DMA32_CH6, STM32_DMA32_CH6_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 7
  {STM32_DMA32_CH7, STM32_DMA32_CH7_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 8
  {STM32_DMA32_CH8, STM32_DMA32_CH8_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 9
  {STM32_DMA32_CH9, STM32_DMA32_CH9_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 10
  {STM32_DMA32_CH10, STM32_DMA32_CH10_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 11
  {STM32_DMA32_CH11, STM32_DMA32_CH11_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 12
  {STM32_DMA32_CH12, STM32_DMA32_CH12_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 13
  {STM32_DMA32_CH13, STM32_DMA32_CH13_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 14
  {STM32_DMA32_CH14, STM32_DMA32_CH14_NUMBER},
#endif
#if STM32_DMA32_NUM_CHANNELS > 15
  {STM32_DMA32_CH15, STM32_DMA32_CH15_NUMBER},
#endif
};

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Global DMA3-related data structures.
 */
static struct {
  /**
   * @brief   Mask of the allocated channels.
   */
  uint32_t              allocated_mask;
  /**
   * @brief   DMA3 IRQ redirectors.
   */
  struct {
    /**
     * @brief   DMA3 callback function.
     */
    stm32_dma3isr_t     func;
    /**
     * @brief   DMA3 callback parameter.
     */
    void                *param;
  } channels[STM32_DMA3_NUM_CHANNELS];
} dma3;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if (STM32_DMA3_SECURE_MODE == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Makes a channel a secure and privileged resource.
 * @note    The channel must be disabled.
 *
 * @param[in] i         the channel numeric identifier
 */
static void dma3_secure_channel(unsigned i) {
  DMA_TypeDef *dmap = STM32_DMA31;
  uint32_t chmask = (uint32_t)(1U << i);

#if STM32_DMA32_NUM_CHANNELS > 0
  if (i >= STM32_DMA31_NUM_CHANNELS) {
    dmap   = STM32_DMA32;
    chmask = (uint32_t)(1U << (i - STM32_DMA31_NUM_CHANNELS));
  }
#endif

  /* SECx and PRIVx are set at bit level with CxCR.EN = 0, see RM0486
     19.8.1, 19.8.2 (GPDMA) and 18.8.1, 18.8.2 (HPDMA).*/
  dmap->SECCFGR  |= chmask;
  dmap->PRIVCFGR |= chmask;

#if (STM32_DMA32_NUM_CHANNELS > 0) && defined(STM32_DMA32_HAS_CID)
  if (i >= STM32_DMA31_NUM_CHANNELS) {
    /* HPDMA bus accesses carry the static CID, see RM0486 3.5.4, 18.8.7.
       TODO(N6): CFEN is assumed to be required, the RM does not say.*/
    STM32_DMA3_CHANNEL(i)->channel->CCIDCFGR =
      STM32_DMA3_CCIDCFGR_SCID(STM32_DMA3_SECURE_CID) |
      STM32_DMA3_CCIDCFGR_CFEN;
  }
#endif
}
#endif /* STM32_DMA3_SECURE_MODE == TRUE */

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if defined(STM32_DMA31_CH0_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 0 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH0_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL0);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA31_CH1_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 1 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH1_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL1);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA31_CH2_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 2 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH2_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL2);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA31_CH3_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 3 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH3_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL3);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA31_CH4_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 4 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH4_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL4);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA31_CH5_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 5 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH5_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL5);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA31_CH6_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 6 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH6_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL6);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA31_CH7_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA31 channel 7 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH7_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL7);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 8) && defined(STM32_DMA31_CH8_HANDLER)
/**
 * @brief   DMA31 channel 8 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH8_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL8);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 9) && defined(STM32_DMA31_CH9_HANDLER)
/**
 * @brief   DMA31 channel 9 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH9_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL9);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 10) && defined(STM32_DMA31_CH10_HANDLER)
/**
 * @brief   DMA31 channel 10 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH10_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL10);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 11) && defined(STM32_DMA31_CH11_HANDLER)
/**
 * @brief   DMA31 channel 11 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH11_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL11);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 12) && defined(STM32_DMA31_CH12_HANDLER)
/**
 * @brief   DMA31 channel 12 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH12_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL12);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 13) && defined(STM32_DMA31_CH13_HANDLER)
/**
 * @brief   DMA31 channel 13 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH13_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL13);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 14) && defined(STM32_DMA31_CH14_HANDLER)
/**
 * @brief   DMA31 channel 14 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH14_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL14);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA31_NUM_CHANNELS > 15) && defined(STM32_DMA31_CH15_HANDLER)
/**
 * @brief   DMA31 channel 15 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA31_CH15_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA31_CHANNEL15);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH0_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 0 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH0_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL0);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH1_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 2 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH1_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL1);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH2_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 2 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH2_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL2);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH3_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 3 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH3_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL3);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH4_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 4 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH4_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL4);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH5_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 5 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH5_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL5);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH6_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 6 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH6_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL6);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if defined(STM32_DMA32_CH7_HANDLER) || defined(__DOXYGEN__)
/**
 * @brief   DMA32 channel 7 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH7_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL7);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 8) && defined(STM32_DMA32_CH8_HANDLER)
/**
 * @brief   DMA32 channel 8 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH8_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL8);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 9) && defined(STM32_DMA32_CH9_HANDLER)
/**
 * @brief   DMA32 channel 9 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH9_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL9);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 10) && defined(STM32_DMA32_CH10_HANDLER)
/**
 * @brief   DMA32 channel 10 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH10_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL10);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 11) && defined(STM32_DMA32_CH11_HANDLER)
/**
 * @brief   DMA32 channel 11 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH11_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL11);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 12) && defined(STM32_DMA32_CH12_HANDLER)
/**
 * @brief   DMA32 channel 12 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH12_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL12);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 13) && defined(STM32_DMA32_CH13_HANDLER)
/**
 * @brief   DMA32 channel 13 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH13_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL13);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 14) && defined(STM32_DMA32_CH14_HANDLER)
/**
 * @brief   DMA32 channel 14 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH14_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL14);

  OSAL_IRQ_EPILOGUE();
}
#endif

#if (STM32_DMA32_NUM_CHANNELS > 15) && defined(STM32_DMA32_CH15_HANDLER)
/**
 * @brief   DMA32 channel 15 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_DMA32_CH15_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  dma3ServeInterrupt(STM32_DMA32_CHANNEL15);

  OSAL_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   STM32 DMA3 helper initialization.
 *
 * @init
 */
void dma3Init(void) {
  unsigned i;

  dma3.allocated_mask = 0U;
  for (i = 0; i < STM32_DMA3_NUM_CHANNELS; i++) {
    __stm32_dma3_channels[i].channel->CCR = 0U;
    dma3.channels[i].func = NULL;
  }
#if STM32_DMA32_NUM_CHANNELS > 0
#endif
}

#if ((STM32_DMA3_SECURE_MODE == TRUE) && defined(STM32_DMA31_RIF_INDEX)) || \
    defined(__DOXYGEN__)
/**
 * @brief   RIF setup for the DMA3 units.
 * @details DMA3 units are RIF-aware: there are no RIMC attributes for them,
 *          bus master attributes are set per channel when allocating. This
 *          function aligns their RCC controls to the channels by making
 *          them secure and privileged.
 * @note    The RIFSC clock must be enabled before calling this function.
 *
 * @init
 */
void dma3RIFInit(void) {

  /* RCC controls of RIF-aware peripherals, see RM0486 6.3.3, 6.4.2, 6.4.3.
     TODO(N6): not required when all-secure, effect to be checked.*/
  RIFSC->RISC_SECCFGRx[STM32_DMA31_RIF_INDEX / 32U]  |=
    1U << (STM32_DMA31_RIF_INDEX % 32U);
  RIFSC->RISC_PRIVCFGRx[STM32_DMA31_RIF_INDEX / 32U] |=
    1U << (STM32_DMA31_RIF_INDEX % 32U);
#if STM32_DMA32_NUM_CHANNELS > 0
  RIFSC->RISC_SECCFGRx[STM32_DMA32_RIF_INDEX / 32U]  |=
    1U << (STM32_DMA32_RIF_INDEX % 32U);
  RIFSC->RISC_PRIVCFGRx[STM32_DMA32_RIF_INDEX / 32U] |=
    1U << (STM32_DMA32_RIF_INDEX % 32U);
#endif
}
#endif

/**
 * @brief   Allocates a DMA3 channel.
 * @details The channel is allocated and, if required, the DMA3 clock enabled.
 *          The function also enables the IRQ vector associated to the channel
 *          and initializes its priority.
 *
 * @param[in] cmask     channels mask where to search for an available channel
 * @param[in] irqprio   IRQ priority for the DMA3 channel
 * @param[in] func      handling function pointer, can be @p NULL
 * @param[in] param     a parameter to be passed to the handling function
 * @return              Pointer to the allocated @p stm32_dma_channel_t
 *                      structure.
 * @retval NULL         if a/the channel is not available.
 *
 * @iclass
 */
const stm32_dma3_channel_t *dma3ChannelAllocI(uint32_t cmask,
                                              uint32_t irqprio,
                                              stm32_dma3isr_t func,
                                              void *param) {
  unsigned i;
  uint32_t available;

  osalDbgCheckClassI();

  /* Mask of the available channels within the specified channels.*/
  available = ~dma3.allocated_mask & cmask;

  /* Searching for a free channel.*/
  for (i = 0U; i < STM32_DMA3_NUM_CHANNELS; i++) {
    uint32_t mask = (uint32_t)(1U << i);
    if ((available & mask) != 0U) {
      /* Channel found.*/
      const stm32_dma3_channel_t *dmachp = STM32_DMA3_CHANNEL(i);
      DMA_Channel_TypeDef *chp = dmachp->channel;

      /* Installs the DMA3 handler.*/
      dma3.channels[i].func  = func;
      dma3.channels[i].param = param;
      dma3.allocated_mask  |= mask;

      /* Enabling DMA3 clocks required by the current channels set.*/
      if ((STM32_DMA31_MASK_ANY & mask) != 0U) {
        rccEnableDMA31(true);
      }
#if STM32_DMA32_NUM_CHANNELS > 0
      if ((STM32_DMA32_MASK_ANY & mask) != 0U) {
        rccEnableDMA32(true);
      }
#endif

#if STM32_DMA3_SECURE_MODE == TRUE
      /* The channel is disabled here, attributes can be changed.*/
      dma3_secure_channel(i);
#endif

      /* Enables the associated IRQ vector if not already enabled and if a
         callback is defined.*/
      if (func != NULL) {
        /* Could be already enabled but no problem.*/
        nvicEnableVector(dmachp->vector, irqprio);
      }

      /* Putting the channel in a known state.*/
      chp->CLBAR = (uint32_t)&__dma3_base__;
      chp->CFCR  = STM32_DMA3_CFCR_ALL_FLAGS;
      chp->CCR   = 0U;
      chp->CTR1  = 0U;
      chp->CTR2  = 0U;
      chp->CBR1  = 0U;
      chp->CSAR  = 0U;
      chp->CDAR  = 0U;
      chp->CTR3  = 0U;
      chp->CBR2  = 0U;
      chp->CLLR  = 0U;

      return dmachp;
    }
  }

  return NULL;
}

/**
 * @brief   Allocates a DMA3 channel.
 * @details The channel is allocated and, if required, the DMA3 clock enabled.
 *          The function also enables the IRQ vector associated to the channel
 *          and initializes its priority.
 *
 * @param[in] cmask     channels mask where to search for an available channel
 * @param[in] irqprio   IRQ priority for the DMA3 channel
 * @param[in] func      handling function pointer, can be @p NULL
 * @param[in] param     a parameter to be passed to the handling function
 * @return              Pointer to the allocated @p stm32_dma_channel_t
 *                      structure.
 * @retval NULL         if a/the channel is not available.
 *
 * @api
 */
const stm32_dma3_channel_t *dma3ChannelAlloc(uint32_t cmask,
                                             uint32_t irqprio,
                                             stm32_dma3isr_t func,
                                             void *param) {
  const stm32_dma3_channel_t *dmachp;

  osalSysLock();
  dmachp = dma3ChannelAllocI(cmask, irqprio, func, param);
  osalSysUnlock();

  return dmachp;
}

/**
 * @brief   Releases a DMA3 channel.
 * @details The channel is freed and, if required, the DMA3 clock disabled.
 *          Trying to release a unallocated channel is an illegal operation
 *          and is trapped if assertions are enabled.
 *
 * @param[in] dmachp    pointer to a @p stm32_dma_channel_t structure
 *
 * @iclass
 */
void dma3ChannelFreeI(const stm32_dma3_channel_t *dmachp) {
  uint32_t selfindex = (uint32_t)(dmachp - __stm32_dma3_channels);

  osalDbgCheck(dmachp != NULL);

  /* Check if the channels is not taken.*/
  osalDbgAssert((dma3.allocated_mask & (1U << selfindex)) != 0U,
                "not allocated");

  /* Putting the channel in a known state.*/
  dma3ChannelDisable(dmachp);

  /* Marks the channel as not allocated.*/
  dma3.allocated_mask &= ~(1U << selfindex);

  /* Disables the associated IRQ vector if it is no more in use.*/
  nvicDisableVector(dmachp->vector);

  /* Removes the DMA3 handler.*/
  dma3.channels[selfindex].func  = NULL;
  dma3.channels[selfindex].param = NULL;

  /* Shutting down clocks that are no more required, if any.*/
  if ((dma3.allocated_mask & STM32_DMA31_MASK_ANY) == 0U) {
    rccDisableDMA31();
  }
#if STM32_DMA32_NUM_CHANNELS > 0
  if ((dma3.allocated_mask & STM32_DMA32_MASK_ANY) == 0U) {
    rccDisableDMA32();
  }
#endif
}

/**
 * @brief   Releases a DMA3 channel.
 * @details The channel is freed and, if required, the DMA3 clock disabled.
 *          Trying to release a unallocated channel is an illegal operation
 *          and is trapped if assertions are enabled.
 *
 * @param[in] dmachp    pointer to a @p stm32_dma_channel_t structure
 *
 * @api
 */
void dma3ChannelFree(const stm32_dma3_channel_t *dmachp) {

  osalSysLock();
  dma3ChannelFreeI(dmachp);
  osalSysUnlock();
}

/**
 * @brief   DMA3 channel disable.
 * @details The function disables the specified channel and then clears any
 *          pending interrupt.
 * @note    This function can be invoked in both ISR or thread context.
 *
 * @param[in] dmachp    pointer to a @p stm32_dma3_channel_t structure
 * @return              Remaining data do be transferred.
 *
 * @special
 */
size_t dma3ChannelDisable(const stm32_dma3_channel_t *dmachp) {
  size_t n;

  /* Suspending the channel, it needs to be in idle.*/
  dma3ChannelSuspend(dmachp);
  dma3ChannelWaitIdle(dmachp);

  /* Getting remaining transfer size.*/
  n = dma3ChannelGetTransactionSize(dmachp);

  /* Now resetting the channel.*/
  dma3ChannelReset(dmachp);

  /* Resetting all sources and clearing interrupts.*/
  dmachp->channel->CCR  = 0U;
  dmachp->channel->CFCR = STM32_DMA3_CFCR_ALL_FLAGS;

  return n;
}

/**
 * @brief   Serves a DMA3 IRQ.
 *
 * @param[in] dmachp    pointer to a @p stm32_dma3_channel_t structure
 *
 * @special
 */
void dma3ServeInterrupt(const stm32_dma3_channel_t *dmachp) {
  uint32_t csr;
  uint32_t selfindex = (uint32_t)(dmachp - __stm32_dma3_channels);

  csr = dmachp->channel->CSR ;
  dmachp->channel->CFCR = csr;
  if ((csr & dmachp->channel->CCR & STM32_DMA3_CSR_ALL_FLAGS) != 0U) {
    if (dma3.channels[selfindex].func) {
      dma3.channels[selfindex].func(dma3.channels[selfindex].param, csr);
    }
  }
}

#endif /* defined(STM32_DMA3_REQUIRED) */

/** @} */
