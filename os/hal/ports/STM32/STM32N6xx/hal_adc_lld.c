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
 * @file    STM32N6xx/hal_adc_lld.c
 * @brief   STM32N6xx ADC subsystem low level driver source.
 *
 * @addtogroup ADC
 * @{
 */

#include "hal.h"

#if HAL_USE_ADC || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#if STM32_ADC_COMPACT_SAMPLES
#define ADC_DMA3_CTR1_SIZE   (STM32_DMA3_CTR1_DDW_BYTE | STM32_DMA3_CTR1_SDW_BYTE)
#else
#define ADC_DMA3_CTR1_SIZE   (STM32_DMA3_CTR1_DDW_HALF | STM32_DMA3_CTR1_SDW_HALF)
#endif

/**
 * @brief   Conversions averaged by the calibration (RM0486 32.4.8).
 */
#define ADC_CAL_CONVERSIONS  8U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/** @brief ADC1 driver identifier.*/
#if STM32_ADC_USE_ADC1 || defined(__DOXYGEN__)
ADCDriver ADCD1;
#endif

/** @brief ADC2 driver identifier.*/
#if STM32_ADC_USE_ADC2 || defined(__DOXYGEN__)
ADCDriver ADCD2;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

static const ADCConfig default_config = {
  .dmactr1     = 0U,
  .dmactr2     = 0U
};

static uint32_t clkmask;

#if STM32_ADC_USE_ADC1 || defined(__DOXYGEN__)
static adc_dmabuf_t __dma3_adc1;
#endif

#if STM32_ADC_USE_ADC2 || defined(__DOXYGEN__)
static adc_dmabuf_t __dma3_adc2;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Lets a register write reach the ADC kernel clock domain.
 * @note    Four kernel clock cycles are required when the bus clock is
 *          faster (RM0486 32.4.3), one microsecond covers 4MHz and up.
 */
static void adc_lld_ker_sync(void) {

  osalSysPolledDelayX(OSAL_US2RTC(STM32_CORE_CK, 1U));
}

/**
 * @brief   Leaves the Deep-power-down mode.
 * @note    The N6 ADC has no voltage regulator enable (RM0486 32.4.6).
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
static void adc_lld_power_on(ADCDriver *adcp) {

  adcp->adcm->CR = 0U;
  adc_lld_ker_sync();
}

/**
 * @brief   Enters the Deep-power-down mode.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
static void adc_lld_power_off(ADCDriver *adcp) {

  adcp->adcm->CR = 0U;
  adcp->adcm->CR = ADC_CR_DEEPPWD;
}

/**
 * @brief   Enables the ADC analog circuit, if not already enabled.
 * @note    ADEN must not be written while set (RM0486 32.4.10). It is set
 *          again if it reads back as zero, as ST's HAL does.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
static void adc_lld_analog_on(ADCDriver *adcp) {

  if ((adcp->adcm->CR & ADC_CR_ADEN) != 0U) {
    return;
  }
  adcp->adcm->ISR = ADC_ISR_ADRDY;
  adcp->adcm->CR = ADC_CR_ADEN;
  while ((adcp->adcm->ISR & ADC_ISR_ADRDY) == 0U) {
    if ((adcp->adcm->CR & ADC_CR_ADEN) == 0U) {
      adcp->adcm->CR = ADC_CR_ADEN;
    }
  }
}

/**
 * @brief   Disables the ADC analog circuit.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
static void adc_lld_analog_off(ADCDriver *adcp) {

  adcp->adcm->CR = ADC_CR_ADDIS;
  while ((adcp->adcm->CR & ADC_CR_ADDIS) != 0U) {
  }
}

/**
 * @brief   Averages @p ADC_CAL_CONVERSIONS conversions in calibration mode.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @return              The averaged result.
 */
static uint32_t adc_lld_calibration_average(ADCDriver *adcp) {
  uint32_t i, sum = 0U;

  for (i = 0U; i < ADC_CAL_CONVERSIONS; i++) {
    adcp->adcm->CR = ADC_CR_ADCAL | ADC_CR_ADSTART;
    while ((adcp->adcm->CR & ADC_CR_ADSTART) != 0U) {
    }
    sum += adcp->adcm->DR;
  }

  return sum / ADC_CAL_CONVERSIONS;
}

/**
 * @brief   Single-ended offset calibration (RM0486 32.4.8, steps 1-10, 18).
 * @note    The ADC must be enabled, the calibration is a software average
 *          of conversions taken with ADCAL set.
 * @note    If the average is still zero with CALADDOS set the factor is
 *          left at zero without the additional offset.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
static void adc_lld_calibrate(ADCDriver *adcp) {
  uint32_t avg, calfact;

  osalDbgAssert(adcp->adcm->CR == ADC_CR_ADEN, "invalid register state");

  /* Single conversion, 12 bits, no DMA, no trigger.*/
  adcp->adcm->CFGR1 = 0U;
  adcp->adcm->CFGR2 = 0U;
  adcp->adcm->SQR1  = 0U;

  /* Calibration mode, single-ended (ADCALDIF = 0), CALADDOS = 0. CALFACT
     is writable only with ADEN = 1 and ADCAL = 1 (RM0486 32.6.3).*/
  adcp->adcm->CR = ADC_CR_ADCAL;
  adc_lld_ker_sync();
  adcp->adcm->CALFACT = 0U;
  adc_lld_ker_sync();

  avg = adc_lld_calibration_average(adcp);
  if (avg == 0U) {
    adcp->adcm->CALFACT = ADC_CALFACT_CALADDOS;
    adc_lld_ker_sync();
    avg = adc_lld_calibration_average(adcp);
    calfact = (avg == 0U) ? 0U : (ADC_CALFACT_CALADDOS | avg);
  }
  else {
    calfact = avg;
  }
  adcp->adcm->CALFACT = calfact & (ADC_CALFACT_CALADDOS |
                                   ADC_CALFACT_CALFACT_S_Msk);
  adc_lld_ker_sync();

  /* Leaving the calibration mode.*/
  adcp->adcm->CR = 0U;
  adc_lld_ker_sync();
}

/**
 * @brief   Stops an ongoing conversion, if any.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
static void adc_lld_stop_adc(ADCDriver *adcp) {

  if ((adcp->adcm->CR & ADC_CR_ADSTART) != 0U) {
    adcp->adcm->CR = ADC_CR_ADSTP;
    while ((adcp->adcm->CR & ADC_CR_ADSTP) != 0U) {
    }
    adcp->adcm->IER = 0U;
  }
  adcp->adcm->PCSEL = 0U;
}

/**
 * @brief   ADC DMA service routine.
 *
 * @param[in] p         parameter for the registered function
 * @param[in] csr       content of the CxSR register
 */
static void adc_lld_serve_dma_interrupt(void *p, uint32_t csr) {
  ADCDriver *adcp = (ADCDriver *)p;

  if ((csr & STM32_DMA3_CSR_ERRORS) != 0U) {
    _adc_isr_error_code(adcp, ADC_ERR_DMAFAILURE);
  }
  else if (adcp->grpp != NULL) {
    if ((csr & STM32_DMA3_CSR_TCF) != 0U) {
      _adc_isr_full_code(adcp);
    }
    else if ((csr & STM32_DMA3_CSR_HTF) != 0U) {
      _adc_isr_half_code(adcp);
    }
  }
}

/**
 * @brief   ADC ISR common service routine.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @param[in] isr       content of the ISR register
 */
static void adc_lld_serve_interrupt(ADCDriver *adcp, uint32_t isr) {

  if (adcp->grpp == NULL) {
    return;
  }

  adcerror_t emask = 0U;

  if ((isr & ADC_ISR_OVR) != 0U && adcp->state == ADC_ACTIVE) {
    emask |= ADC_ERR_OVERFLOW;
  }
  if ((isr & ADC_ISR_AWD1) != 0U) {
    emask |= ADC_ERR_AWD1;
  }
  if ((isr & ADC_ISR_AWD2) != 0U) {
    emask |= ADC_ERR_AWD2;
  }
  if ((isr & ADC_ISR_AWD3) != 0U) {
    emask |= ADC_ERR_AWD3;
  }
  if (emask != 0U) {
    _adc_isr_error_code(adcp, emask);
  }
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/**
 * @brief   ADC1 and ADC2 shared interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_ADC12_HANDLER) {
  uint32_t isr;

  OSAL_IRQ_PROLOGUE();

#if STM32_ADC_USE_ADC1
  isr  = ADC1->ISR;
  ADC1->ISR = isr;
#if defined(STM32_ADC_ADC1_IRQ_HOOK)
  STM32_ADC_ADC1_IRQ_HOOK
#endif
  adc_lld_serve_interrupt(&ADCD1, isr);
#endif

#if STM32_ADC_USE_ADC2
  isr  = ADC2->ISR;
  ADC2->ISR = isr;
#if defined(STM32_ADC_ADC2_IRQ_HOOK)
  STM32_ADC_ADC2_IRQ_HOOK
#endif
  adc_lld_serve_interrupt(&ADCD2, isr);
#endif

  OSAL_IRQ_EPILOGUE();
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level ADC driver initialization.
 *
 * @notapi
 */
void adc_lld_init(void) {

  clkmask = 0U;

#if STM32_ADC_USE_ADC1
  adcObjectInit(&ADCD1);
  ADCD1.adcm   = ADC1;
  ADCD1.adcc   = ADC12_COMMON;
  ADCD1.dmachp = NULL;
  ADCD1.dprio  = STM32_ADC_ADC1_DMA_PRIORITY;
  ADCD1.dreq   = STM32_DMA3_REQ_ADC1;
  ADCD1.dbuf   = &__dma3_adc1;
#endif

#if STM32_ADC_USE_ADC2
  adcObjectInit(&ADCD2);
  ADCD2.adcm   = ADC2;
  ADCD2.adcc   = ADC12_COMMON;
  ADCD2.dmachp = NULL;
  ADCD2.dprio  = STM32_ADC_ADC2_DMA_PRIORITY;
  ADCD2.dreq   = STM32_DMA3_REQ_ADC2;
  ADCD2.dbuf   = &__dma3_adc2;
#endif

  nvicEnableVector(STM32_ADC12_NUMBER, STM32_ADC_ADC12_IRQ_PRIORITY);

  rccResetADC12();
}

/**
 * @brief   Configures and activates the ADC peripheral.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
msg_t adc_lld_start(ADCDriver *adcp) {

  if (adcp->config == NULL) {
    adcp->config = &default_config;
  }

  if (adcp->state == ADC_STOP) {
#if STM32_ADC_USE_ADC1
    if (&ADCD1 == adcp) {

      adcp->dmachp = dma3ChannelAllocI(STM32_ADC_ADC1_DMA3_CHANNEL,
                                       STM32_ADC_ADC1_DMA_IRQ_PRIORITY,
                                       adc_lld_serve_dma_interrupt,
                                       (void *)adcp);
      if (adcp->dmachp == NULL) {
        return HAL_RET_NO_RESOURCE;
      }

      clkmask |= 1U;
      rccEnableADC12(true);
    }
#endif

#if STM32_ADC_USE_ADC2
    if (&ADCD2 == adcp) {

      adcp->dmachp = dma3ChannelAllocI(STM32_ADC_ADC2_DMA3_CHANNEL,
                                       STM32_ADC_ADC2_DMA_IRQ_PRIORITY,
                                       adc_lld_serve_dma_interrupt,
                                       (void *)adcp);
      if (adcp->dmachp == NULL) {
        return HAL_RET_NO_RESOURCE;
      }

      clkmask |= 2U;
      rccEnableADC12(true);
    }
#endif

    /* RM0486 32.4.8: the calibration runs with the ADC enabled.*/
    adc_lld_power_on(adcp);
    adc_lld_analog_on(adcp);
    adc_lld_calibrate(adcp);
    adc_lld_analog_on(adcp);
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the ADC peripheral.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_stop(ADCDriver *adcp) {

  if (adcp->state == ADC_READY) {

    dma3ChannelDisable(adcp->dmachp);
    dma3ChannelFreeI(adcp->dmachp);
    adcp->dmachp = NULL;

    adc_lld_stop_adc(adcp);
    adc_lld_analog_off(adcp);
    adc_lld_power_off(adcp);

#if STM32_ADC_USE_ADC1
    if (&ADCD1 == adcp) {
      clkmask &= ~1U;
    }
#endif
#if STM32_ADC_USE_ADC2
    if (&ADCD2 == adcp) {
      clkmask &= ~2U;
    }
#endif

    if ((clkmask & 0x3U) == 0U) {
      rccDisableADC12();
    }
  }
}

/**
 * @brief   Starts an ADC conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_start_conversion(ADCDriver *adcp) {
  uint32_t cfgr1;
  uint32_t dmaccr;
  uint32_t dmallr;
  uint32_t ccr;
  const ADCConversionGroup *grpp = adcp->grpp;

  dmaccr = STM32_DMA3_CCR_PRIO((uint32_t)adcp->dprio) |
           STM32_DMA3_CCR_LAP_MEM                     |
           STM32_DMA3_CCR_TOIE                        |
           STM32_DMA3_CCR_USEIE                       |
           STM32_DMA3_CCR_ULEIE                       |
           STM32_DMA3_CCR_DTEIE                       |
           STM32_DMA3_CCR_TCIE;

  cfgr1 = grpp->cfgr & ~ADC_CFGR1_DMNGT_MASK;
  if (grpp->circular) {
    cfgr1 |= ADC_CFGR1_DMNGT_CIRCULAR;
    dmallr = STM32_DMA3_CLLR_UDA |
             (((uint32_t)&adcp->dbuf->cdar) & 0xFFFFU);
    adcp->dbuf->cdar = (uint32_t)adcp->samples;
    if (adcp->depth > 1U) {
      dmaccr |= STM32_DMA3_CCR_HTIE;
    }
  }
  else {
    cfgr1 |= ADC_CFGR1_DMNGT_ONESHOT;
    dmallr = 0U;
  }

  dma3ChannelSetDestination(adcp->dmachp, adcp->samples);
  dma3ChannelSetSource(adcp->dmachp, &adcp->adcm->DR);
  dma3ChannelSetTransactionSize(adcp->dmachp,
                                ((uint32_t)grpp->num_channels *
                                 (uint32_t)adcp->depth) * ADC_SAMPLE_MULTIPLIER);
  dma3ChannelSetMode(adcp->dmachp,
                     dmaccr,
                     (adcp->config->dmactr1             |
                      STM32_DMA3_CTR1_DAP_MEM          |
                      STM32_DMA3_CTR1_DINC             |
                      STM32_DMA3_CTR1_SAP_PER          |
                      ADC_DMA3_CTR1_SIZE),
                     (adcp->config->dmactr2 |
                      STM32_DMA3_CTR2_REQSEL(adcp->dreq)),
                     dmallr);
  dma3ChannelEnable(adcp->dmachp);

  adcp->adcm->ISR = adcp->adcm->ISR;
  adcp->adcm->AWD1LTR = grpp->ltr1;
  adcp->adcm->AWD1HTR = grpp->htr1;
  adcp->adcm->AWD2LTR = grpp->ltr2;
  adcp->adcm->AWD2HTR = grpp->htr2;
  adcp->adcm->AWD3LTR = grpp->ltr3;
  adcp->adcm->AWD3HTR = grpp->htr3;
  adcp->adcm->AWD2CR  = grpp->awd2cr;
  adcp->adcm->AWD3CR  = grpp->awd3cr;

  if (grpp->error_cb != NULL) {
    adcp->adcm->IER = ADC_IER_OVRIE | ADC_IER_AWD1IE |
                      ADC_IER_AWD2IE | ADC_IER_AWD3IE;
  }
  else {
    adcp->adcm->IER = 0U;
  }

  /* The group can only add VREFEN and VBATEN, the adcSTM32Enable*() settings
     are kept.*/
  ccr = adcp->adcc->CCR;
  ccr |= grpp->ccr & (ADC_CCR_VREFEN | ADC_CCR_VBATEN);
  adcp->adcc->CCR = ccr;
  adcp->adcm->PCSEL = grpp->pcsel;
  adcp->adcm->SMPR1 = grpp->smpr[0];
  adcp->adcm->SMPR2 = grpp->smpr[1];
  adcp->adcm->SQR1  = grpp->sqr[0] |
                      ADC_SQR1_NUM_CH(grpp->num_channels);
  adcp->adcm->SQR2  = grpp->sqr[1];
  adcp->adcm->SQR3  = grpp->sqr[2];
  adcp->adcm->SQR4  = grpp->sqr[3];

  adcp->adcm->CFGR1 = cfgr1;
  adcp->adcm->CFGR2 = grpp->cfgr2;
  adc_lld_ker_sync();
  adcp->adcm->CR    = ADC_CR_ADSTART;
}

/**
 * @brief   Stops an ongoing conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_stop_conversion(ADCDriver *adcp) {

  dma3ChannelDisable(adcp->dmachp);
  adc_lld_stop_adc(adcp);
}

/**
 * @brief   Enables the VREFEN bit.
 * @details The VREFEN bit is required in order to sample the VREFINT
 *          channel (ADC1 input 17).
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
void adcSTM32EnableVREF(ADCDriver *adcp) {

  adcp->adcc->CCR |= ADC_CCR_VREFEN;
}

/**
 * @brief   Disables the VREFEN bit.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
void adcSTM32DisableVREF(ADCDriver *adcp) {

  adcp->adcc->CCR &= ~ADC_CCR_VREFEN;
}

/**
 * @brief   Enables the VBATEN bit.
 * @details The VBATEN bit is required in order to sample the VBAT/4
 *          channel (ADC2 input 16).
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
void adcSTM32EnableVBAT(ADCDriver *adcp) {

  adcp->adcc->CCR |= ADC_CCR_VBATEN;
}

/**
 * @brief   Disables the VBATEN bit.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 */
void adcSTM32DisableVBAT(ADCDriver *adcp) {

  adcp->adcc->CCR &= ~ADC_CCR_VBATEN;
}

#endif /* HAL_USE_ADC */

/** @} */
