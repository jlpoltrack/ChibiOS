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

/*
 * Hand written file, not generated. Only the pins with a board function
 * are initialized, all the others keep their reset state (SWD included).
 */

#include "hal.h"
#include "stm32_gpio.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @name    GPIOx_MODER field values
 * @{
 */
#define PAD_MODE_INPUT              0U
#define PAD_MODE_OUTPUT             1U
#define PAD_MODE_ALTERNATE          2U
/** @} */

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of a pad setup.
 */
typedef struct {
  stm32_gpio_t          *port;
  uint8_t               pad;
  uint8_t               mode;
  uint8_t               af;
  uint8_t               level;
} pad_setup_t;

/**
 * @brief   Pads static initialization data.
 * @note    Push-pull, low speed, no pull resistors (reset values).
 */
static const pad_setup_t pads_default_config[] = {
  {GPIOC, GPIOC_BUTTON,    PAD_MODE_INPUT,     0U, 0U},
  {GPIOE, GPIOE_VCP_TX,    PAD_MODE_ALTERNATE, 7U, 0U},
  {GPIOE, GPIOE_VCP_RX,    PAD_MODE_ALTERNATE, 7U, 0U},
  {GPIOG, GPIOG_LED_GREEN, PAD_MODE_OUTPUT,    0U, 1U},
  {GPIOG, GPIOG_LED_BLUE,  PAD_MODE_OUTPUT,    0U, 1U},
  {GPIOG, GPIOG_LED_RED,   PAD_MODE_OUTPUT,    0U, 1U}
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static void pad_init(const pad_setup_t *psp) {
  stm32_gpio_t *gpiop = psp->port;
  uint32_t pad = (uint32_t)psp->pad;

  /* Output level and alternate function before the mode.*/
  if (psp->level != 0U) {
    gpiop->BSRR.W = 1U << pad;
  }
  else {
    gpiop->BSRR.W = 1U << (pad + 16U);
  }
  if (pad < 8U) {
    gpiop->AFRL = (gpiop->AFRL & ~(15U << (pad * 4U))) |
                  ((uint32_t)psp->af << (pad * 4U));
  }
  else {
    gpiop->AFRH = (gpiop->AFRH & ~(15U << ((pad - 8U) * 4U))) |
                  ((uint32_t)psp->af << ((pad - 8U) * 4U));
  }
  gpiop->MODER = (gpiop->MODER & ~(3U << (pad * 2U))) |
                 ((uint32_t)psp->mode << (pad * 2U));
}

static void stm32_gpio_init(void) {
  unsigned i;

  /* Enabling GPIO-related clocks, the mask comes from the
     registry header file.*/
  rccEnableAHB4(STM32_GPIO_EN_MASK, true);

  for (i = 0U; i < sizeof pads_default_config / sizeof pads_default_config[0];
       i++) {
    pad_init(&pads_default_config[i]);
  }
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Early initialization code.
 * @details GPIO ports and system clocks are initialized before everything
 *          else.
 */
void __early_init(void) {

  stm32_gpio_init();
  stm32_clock_init();
}

#if HAL_USE_SDC || defined(__DOXYGEN__)
/**
 * @brief   SDC card detection.
 * @note    No card socket on this board, a card is assumed present.
 */
bool sdc_lld_is_card_inserted(SDCDriver *sdcp) {

  (void)sdcp;
  return true;
}

/**
 * @brief   SDC card write protection detection.
 */
bool sdc_lld_is_write_protected(SDCDriver *sdcp) {

  (void)sdcp;
  return false;
}
#endif /* HAL_USE_SDC */

#if HAL_USE_MMC_SPI || defined(__DOXYGEN__)
/**
 * @brief   MMC_SPI card detection.
 * @note    No card socket on this board, a card is assumed present.
 */
bool mmc_lld_is_card_inserted(MMCDriver *mmcp) {

  (void)mmcp;
  return true;
}

/**
 * @brief   MMC_SPI card write protection detection.
 */
bool mmc_lld_is_write_protected(MMCDriver *mmcp) {

  (void)mmcp;
  return false;
}
#endif /* HAL_USE_MMC_SPI */

/**
 * @brief   Board-specific initialization code.
 * @note    You can add your board-specific code here.
 */
void boardInit(void) {

}
