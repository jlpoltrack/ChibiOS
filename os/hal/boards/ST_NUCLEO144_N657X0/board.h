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
 * Hand written file, not generated: only the pins with a board function
 * are described, see board.c.
 */

#ifndef BOARD_H
#define BOARD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*
 * Setup for STMicroelectronics STM32 Nucleo144-N657X0-Q board (MB1940).
 */

/*
 * Board identifier.
 */
#define BOARD_ST_NUCLEO144_N657X0
#define BOARD_NAME                  "STMicroelectronics STM32 Nucleo144-N657X0-Q"

/*
 * Board oscillators-related settings, 48MHz crystal X3 on PH0/PH1.
 */
#if !defined(STM32_LSECLK)
#define STM32_LSECLK                32768U
#endif

#if !defined(STM32_HSECLK)
#define STM32_HSECLK                48000000U
#endif

/*
 * MCU type as defined in the ST header.
 */
#if !defined(STM32N657xx)
#define STM32N657xx
#endif

/*
 * IO pins assignments.
 */
#define GPIOC_BUTTON                13U
#define GPIOE_VCP_TX                5U
#define GPIOE_VCP_RX                6U
#define GPIOG_LED_GREEN             0U
#define GPIOG_LED_BLUE              8U
#define GPIOG_LED_RED               10U

/*
 * IO lines assignments.
 * LEDs are active low, the button is active high. ST examples name PG8
 * LED1 and PG0 LED3.
 */
#define LINE_BUTTON                 PAL_LINE(GPIOC, 13U)
#define LINE_VCP_TX                 PAL_LINE(GPIOE, 5U)
#define LINE_VCP_RX                 PAL_LINE(GPIOE, 6U)
#define LINE_LED_GREEN              PAL_LINE(GPIOG, 0U)
#define LINE_LED_BLUE               PAL_LINE(GPIOG, 8U)
#define LINE_LED_RED                PAL_LINE(GPIOG, 10U)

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

#if !defined(_FROM_ASM_)
#ifdef __cplusplus
extern "C" {
#endif
  void boardInit(void);
#ifdef __cplusplus
}
#endif
#endif /* _FROM_ASM_ */

#endif /* BOARD_H */
