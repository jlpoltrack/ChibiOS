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
 * @file    XSPIv1/hal_wspi_lld.c
 * @brief   STM32 XSPI subsystem low level driver source.
 * @note    Register descriptions are in RM0486 chapter 28 (XSPI) and
 *          chapter 29 (XSPIM).
 *
 * @addtogroup WSPI
 * @{
 */

#include "hal.h"

#if (HAL_USE_WSPI == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   FIFO size in bytes (RM0486 28.4.10).
 */
#define XSPI_FIFO_SIZE                      64U

/**
 * @brief   FIFO threshold in bytes, half the FIFO in both directions.
 */
#define XSPI_FIFO_THRESHOLD                 32U

/**
 * @brief   Maximum wait for an abort to complete, in microseconds.
 */
#define XSPI_ABORT_TIME                     1000U

/**
 * @brief   Register reads per wait in the polled exchange, about 10 ms or
 *          more at the AHB5 clock.
 */
#define XSPI_POLL_LIMIT                     1000000U

/**
 * @brief   Register reads the polled exchange waits for BUSY to clear by
 *          itself before it aborts the operation in progress.
 */
#define XSPI_SYNC_LIMIT                     10000U

/**
 * @brief   CR bits taken from the configuration structure.
 */
#define XSPI_CR_CFG_MASK                    (XSPI_CR_MSEL | XSPI_CR_NOPREF_AXI | \
                                             XSPI_CR_NOPREF | XSPI_CR_CSSEL)

/**
 * @brief   All the clearable flags.
 */
#define XSPI_FCR_ALL                        (XSPI_FCR_CTEF | XSPI_FCR_CTCF |  \
                                             XSPI_FCR_CSMF | XSPI_FCR_CTOF)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/** @brief XSPI1 driver identifier.*/
#if STM32_WSPI_USE_XSPI1 || defined(__DOXYGEN__)
WSPIDriver WSPID1;
#endif

/** @brief XSPI2 driver identifier.*/
#if STM32_WSPI_USE_XSPI2 || defined(__DOXYGEN__)
WSPIDriver WSPID2;
#endif

/** @brief XSPI3 driver identifier.*/
#if STM32_WSPI_USE_XSPI3 || defined(__DOXYGEN__)
WSPIDriver WSPID3;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Waits for completion of previous operation.
 *
 * @param[in] xspi      pointer to the XSPI registers block
 */
static inline void wspi_lld_sync(XSPI_TypeDef *xspi) {

  while ((xspi->SR & XSPI_SR_BUSY) != 0U) {
  }
}

/**
 * @brief   Aborts the ongoing operation and waits for the abort to end.
 * @note    A synchronization barrier comes first (RM0486 28.4.20).
 *
 * @param[in] xspi      pointer to the XSPI registers block
 * @return              The operation status.
 * @retval false        if the abort completed.
 * @retval true         if the abort did not complete in time.
 */
static bool wspi_lld_abort(XSPI_TypeDef *xspi) {

  __DSB();
  xspi->CR |= XSPI_CR_ABORT;
  return halRegWaitAllClear32X(&xspi->CR, XSPI_CR_ABORT, XSPI_ABORT_TIME,
                               NULL);
}

/**
 * @brief   Puts back to reset state an XSPI left enabled by the boot ROM.
 * @note    The registers are accessed only if the clock is enabled, an
 *          operation in progress is aborted before EN is cleared (ES0620
 *          ES_62, ES_64).
 *
 * @param[in] xspi      pointer to the XSPI registers block
 * @param[in] enmask    clock enable bit in RCC_AHB5ENR
 * @param[in] rstmask   reset bit in RCC_AHB5RSTR
 */
static void wspi_lld_handover(XSPI_TypeDef *xspi, uint32_t enmask,
                              uint32_t rstmask) {

  if ((RCC->AHB5ENR & enmask) != 0U) {
    if ((xspi->SR & XSPI_SR_BUSY) != 0U) {
      (void)wspi_lld_abort(xspi);
    }
    xspi->CR = 0U;
    rccResetAHB5(rstmask);
  }
}

/**
 * @brief   CR value in indirect mode, without FMODE and FTIE.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 * @return              The CR value.
 */
static inline uint32_t wspi_lld_cr(WSPIDriver *wspip) {

  return (wspip->config->cr & XSPI_CR_CFG_MASK) |
         ((XSPI_FIFO_THRESHOLD - 1U) << XSPI_CR_FTHRES_Pos) |
         XSPI_CR_TEIE | XSPI_CR_TCIE | XSPI_CR_EN;
}

/**
 * @brief   Programs an indirect mode operation.
 * @note    In read mode or without data the operation starts here, in write
 *          mode it starts with the first write to DR (RM0486 28.4.10).
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 * @param[in] cmdp      pointer to the command descriptor
 * @param[in] cr        FMODE and FTIE bits
 * @param[in] n         number of data bytes, zero if none
 */
static void wspi_lld_setup(WSPIDriver *wspip, const wspi_command_t *cmdp,
                           uint32_t cr, size_t n) {
  XSPI_TypeDef *xspi = wspip->xspi;

  /* FMODE and the frame registers can only change with BUSY = 0, the
     previous operation may still be releasing NCS.*/
  wspi_lld_sync(xspi);
  xspi->FCR = XSPI_FCR_ALL;
  xspi->CR  = wspi_lld_cr(wspip) | cr;
  xspi->DLR = (n > 0U) ? (uint32_t)(n - 1U) : 0U;
  xspi->TCR = cmdp->dummy | wspip->extra_tcr;

  /* There is no SIOO bit in CCR (RM0486 28.7.14).*/
  xspi->CCR = cmdp->cfg & ~WSPI_CFG_SIOO;
  xspi->ABR = cmdp->alt;
  xspi->IR  = cmdp->cmd;
  if ((cmdp->cfg & WSPI_CFG_ADDR_MODE_MASK) != WSPI_CFG_ADDR_MODE_NONE) {
    xspi->AR = cmdp->addr;
  }
}

/**
 * @brief   Moves the received bytes from the FIFO to the buffer.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 */
static void wspi_lld_fifo_read(WSPIDriver *wspip) {
  volatile uint8_t *dr = (volatile uint8_t *)&wspip->xspi->DR;
  size_t n;

  n = (size_t)((wspip->xspi->SR & XSPI_SR_FLEVEL) >> XSPI_SR_FLEVEL_Pos);
  if (n > wspip->count) {
    n = wspip->count;
  }
  wspip->count -= n;
  while (n > 0U) {
    *wspip->rxbuf++ = *dr;
    n--;
  }
}

/**
 * @brief   Moves bytes from the buffer to the free part of the FIFO.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 */
static void wspi_lld_fifo_write(WSPIDriver *wspip) {
  volatile uint8_t *dr = (volatile uint8_t *)&wspip->xspi->DR;
  size_t level, n;

  level = (size_t)((wspip->xspi->SR & XSPI_SR_FLEVEL) >> XSPI_SR_FLEVEL_Pos);
  n = (level < XSPI_FIFO_SIZE) ? XSPI_FIFO_SIZE - level : 0U;
  if (n > wspip->count) {
    n = wspip->count;
  }
  wspip->count -= n;
  while (n > 0U) {
    *dr = *wspip->txbuf++;
    n--;
  }
}

/**
 * @brief   Shared service routine.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 */
static void wspi_lld_serve_interrupt(WSPIDriver *wspip) {
  XSPI_TypeDef *xspi = wspip->xspi;

  /* Address or length outside DEVSIZE (RM0486 28.4.18), abort.*/
  if ((xspi->SR & XSPI_SR_TEF) != 0U) {
    xspi->CR &= ~XSPI_CR_FTIE;
    (void)wspi_lld_abort(xspi);
    xspi->FCR = XSPI_FCR_ALL;
    wspip->count = 0U;
    _wspi_error_code(wspip);
    return;
  }

  /* Data phase, FTF is set on the threshold and for the last bytes.*/
  if (wspip->count > 0U) {
    if (wspip->rxbuf != NULL) {
      wspi_lld_fifo_read(wspip);
    }
    else {
      wspi_lld_fifo_write(wspip);
    }
    if (wspip->count == 0U) {
      xspi->CR &= ~XSPI_CR_FTIE;
    }
  }

  /* TCF is left set until the FIFO is emptied, the IRQ comes back.*/
  if (((xspi->SR & XSPI_SR_TCF) != 0U) && (wspip->count == 0U)) {
    xspi->FCR = XSPI_FCR_CTCF;

    /* Portable WSPI ISR code defined in the high level driver, note, it is
       a macro.*/
    _wspi_isr_code(wspip);
  }
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if STM32_WSPI_USE_XSPI1 || defined(__DOXYGEN__)
#if !defined(STM32_XSPI1_SUPPRESS_ISR)
#if !defined(STM32_XSPI1_HANDLER)
#error "STM32_XSPI1_HANDLER not defined"
#endif
/**
 * @brief   STM32_XSPI1_HANDLER interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_XSPI1_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  wspi_lld_serve_interrupt(&WSPID1);

  OSAL_IRQ_EPILOGUE();
}
#endif /* !defined(STM32_XSPI1_SUPPRESS_ISR) */
#endif /* STM32_WSPI_USE_XSPI1 */

#if STM32_WSPI_USE_XSPI2 || defined(__DOXYGEN__)
#if !defined(STM32_XSPI2_SUPPRESS_ISR)
#if !defined(STM32_XSPI2_HANDLER)
#error "STM32_XSPI2_HANDLER not defined"
#endif
/**
 * @brief   STM32_XSPI2_HANDLER interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_XSPI2_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  wspi_lld_serve_interrupt(&WSPID2);

  OSAL_IRQ_EPILOGUE();
}
#endif /* !defined(STM32_XSPI2_SUPPRESS_ISR) */
#endif /* STM32_WSPI_USE_XSPI2 */

#if STM32_WSPI_USE_XSPI3 || defined(__DOXYGEN__)
#if !defined(STM32_XSPI3_SUPPRESS_ISR)
#if !defined(STM32_XSPI3_HANDLER)
#error "STM32_XSPI3_HANDLER not defined"
#endif
/**
 * @brief   STM32_XSPI3_HANDLER interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(STM32_XSPI3_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  wspi_lld_serve_interrupt(&WSPID3);

  OSAL_IRQ_EPILOGUE();
}
#endif /* !defined(STM32_XSPI3_SUPPRESS_ISR) */
#endif /* STM32_WSPI_USE_XSPI3 */

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level WSPI driver initialization.
 * @note    The XSPIM mapping can only change with all the XSPIs disabled
 *          (RM0486 29.4.3). If it differs from the setting, as after the
 *          boot ROM (XSPI1 swapped on port 2), the XSPIs and XSPIM are reset.
 *
 * @notapi
 */
void wspi_lld_init(void) {

  rccEnableXSPIM(true);
  if (XSPIM->CR != (uint32_t)STM32_WSPI_XSPIM_CR) {
#if STM32_HAS_XSPI1
    wspi_lld_handover(XSPI1, RCC_AHB5ENR_XSPI1EN, RCC_AHB5RSTR_XSPI1RST);
#endif
#if STM32_HAS_XSPI2
    wspi_lld_handover(XSPI2, RCC_AHB5ENR_XSPI2EN, RCC_AHB5RSTR_XSPI2RST);
#endif
#if STM32_HAS_XSPI3
    wspi_lld_handover(XSPI3, RCC_AHB5ENR_XSPI3EN, RCC_AHB5RSTR_XSPI3RST);
#endif
    rccResetXSPIM();
    XSPIM->CR = (uint32_t)STM32_WSPI_XSPIM_CR;
  }

#if STM32_WSPI_USE_XSPI1
  wspiObjectInit(&WSPID1);
  WSPID1.xspi       = XSPI1;
  WSPID1.extra_tcr  = 0U
#if STM32_WSPI_XSPI1_SSHIFT
                    | XSPI_TCR_SSHIFT
#endif
#if STM32_WSPI_XSPI1_DHQC
                    | XSPI_TCR_DHQC
#endif
                    ;
  WSPID1.prescaler  = STM32_DCR2_PRESCALER(STM32_WSPI_XSPI1_PRESCALER_VALUE - 1U);
  nvicEnableVector(STM32_XSPI1_NUMBER, STM32_WSPI_XSPI1_IRQ_PRIORITY);
#endif

#if STM32_WSPI_USE_XSPI2
  wspiObjectInit(&WSPID2);
  WSPID2.xspi       = XSPI2;
  WSPID2.extra_tcr  = 0U
#if STM32_WSPI_XSPI2_SSHIFT
                    | XSPI_TCR_SSHIFT
#endif
#if STM32_WSPI_XSPI2_DHQC
                    | XSPI_TCR_DHQC
#endif
                    ;
  WSPID2.prescaler  = STM32_DCR2_PRESCALER(STM32_WSPI_XSPI2_PRESCALER_VALUE - 1U);
  nvicEnableVector(STM32_XSPI2_NUMBER, STM32_WSPI_XSPI2_IRQ_PRIORITY);
#endif

#if STM32_WSPI_USE_XSPI3
  wspiObjectInit(&WSPID3);
  WSPID3.xspi       = XSPI3;
  WSPID3.extra_tcr  = 0U
#if STM32_WSPI_XSPI3_SSHIFT
                    | XSPI_TCR_SSHIFT
#endif
#if STM32_WSPI_XSPI3_DHQC
                    | XSPI_TCR_DHQC
#endif
                    ;
  WSPID3.prescaler  = STM32_DCR2_PRESCALER(STM32_WSPI_XSPI3_PRESCALER_VALUE - 1U);
  nvicEnableVector(STM32_XSPI3_NUMBER, STM32_WSPI_XSPI3_IRQ_PRIORITY);
#endif
}

/**
 * @brief   Configures and activates the WSPI peripheral.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 *
 * @notapi
 */
void wspi_lld_start(WSPIDriver *wspip) {
  XSPI_TypeDef *xspi = wspip->xspi;

  /* If in stopped state then full initialization.*/
  if (wspip->state == WSPI_STOP) {
#if STM32_WSPI_USE_XSPI1
    if (&WSPID1 == wspip) {
      wspi_lld_handover(xspi, RCC_AHB5ENR_XSPI1EN, RCC_AHB5RSTR_XSPI1RST);
      rccEnableXSPI1(true);
      rccResetXSPI1();
    }
#endif

#if STM32_WSPI_USE_XSPI2
    if (&WSPID2 == wspip) {
      wspi_lld_handover(xspi, RCC_AHB5ENR_XSPI2EN, RCC_AHB5RSTR_XSPI2RST);
      rccEnableXSPI2(true);
      rccResetXSPI2();
    }
#endif

#if STM32_WSPI_USE_XSPI3
    if (&WSPID3 == wspip) {
      wspi_lld_handover(xspi, RCC_AHB5ENR_XSPI3EN, RCC_AHB5RSTR_XSPI3RST);
      rccEnableXSPI3(true);
      rccResetXSPI3();
    }
#endif
  }
  else {
    /* Reconfiguration, the DCRx registers need BUSY = 0.*/
    wspi_lld_sync(xspi);
  }

  /* WSPI setup and enable, DCR2 also starts a new calibration.*/
  wspip->rxbuf = NULL;
  wspip->txbuf = NULL;
  wspip->count = 0U;
  xspi->DCR1 = wspip->config->dcr1;
  xspi->DCR2 = wspip->config->dcr2 | wspip->prescaler;
  xspi->DCR3 = wspip->config->dcr3;
  xspi->DCR4 = wspip->config->dcr4;
  xspi->FCR  = XSPI_FCR_ALL;
  xspi->CR   = wspi_lld_cr(wspip);
}

/**
 * @brief   Deactivates the WSPI peripheral.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 *
 * @notapi
 */
void wspi_lld_stop(WSPIDriver *wspip) {

  /* If in ready state then disables the XSPI clock.*/
  if (wspip->state == WSPI_READY) {

    /* EN is cleared only with BUSY = 0 (ES0620 ES_62, ES_64), the last
       operation completed but may still be releasing NCS.*/
    __DSB();
    wspi_lld_sync(wspip->xspi);
    wspip->xspi->CR = 0U;

    /* Stopping involved clocks.*/
#if STM32_WSPI_USE_XSPI1
    if (&WSPID1 == wspip) {
      rccDisableXSPI1();
    }
#endif

#if STM32_WSPI_USE_XSPI2
    if (&WSPID2 == wspip) {
      rccDisableXSPI2();
    }
#endif

#if STM32_WSPI_USE_XSPI3
    if (&WSPID3 == wspip) {
      rccDisableXSPI3();
    }
#endif
  }
}

/**
 * @brief   Sends a command without data phase.
 * @post    At the end of the operation the configured callback is invoked.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 * @param[in] cmdp      pointer to the command descriptor
 *
 * @notapi
 */
void wspi_lld_command(WSPIDriver *wspip, const wspi_command_t *cmdp) {

  wspip->rxbuf = NULL;
  wspip->txbuf = NULL;
  wspip->count = 0U;
  wspi_lld_setup(wspip, cmdp, 0U, 0U);
}

/**
 * @brief   Sends a command with data over the WSPI bus.
 * @post    At the end of the operation the configured callback is invoked.
 * @note    If using DTR in 8 lines mode then the following restrictions
 *          apply:
 *          - Command size must be 0, 2 or 4 bytes.
 *          - Address must be even.
 *          - Alternate bytes size must be 0, 2 or 4 bytes.
 *          - Data size must be a multiple of two.
 *          .
 *          There is no check on the above conditions in order to keep the
 *          code efficient.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 * @param[in] cmdp      pointer to the command descriptor
 * @param[in] n         number of bytes to send
 * @param[in] txbuf     the pointer to the transmit buffer
 *
 * @notapi
 */
void wspi_lld_send(WSPIDriver *wspip, const wspi_command_t *cmdp,
                   size_t n, const uint8_t *txbuf) {

  wspip->rxbuf = NULL;
  wspip->txbuf = txbuf;
  wspip->count = n;
  wspi_lld_setup(wspip, cmdp, 0U, n);

  /* The first FIFO write starts the operation, the rest goes by IRQ.*/
  wspi_lld_fifo_write(wspip);
  if (wspip->count > 0U) {
    wspip->xspi->CR |= XSPI_CR_FTIE;
  }
}

/**
 * @brief   Sends a command then receives data over the WSPI bus.
 * @post    At the end of the operation the configured callback is invoked.
 * @note    If using DTR in 8 lines mode then the following restrictions
 *          apply:
 *          - Command size must be 0, 2 or 4 bytes.
 *          - Address must be even.
 *          - Alternate bytes size must be 0, 2 or 4 bytes.
 *          - Data size must be a multiple of two.
 *          .
 *          There is no check on the above conditions in order to keep the
 *          code efficient.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 * @param[in] cmdp      pointer to the command descriptor
 * @param[in] n         number of bytes to send
 * @param[out] rxbuf    the pointer to the receive buffer
 *
 * @notapi
 */
void wspi_lld_receive(WSPIDriver *wspip, const wspi_command_t *cmdp,
                      size_t n, uint8_t *rxbuf) {

  wspip->rxbuf = rxbuf;
  wspip->txbuf = NULL;
  wspip->count = n;
  wspi_lld_setup(wspip, cmdp, XSPI_CR_FMODE_0 | XSPI_CR_FTIE, n);
}

/**
 * @brief   Waits with a bounded loop, without OS services.
 *
 * @return              true if the flags did not reach the value in time.
 */
static bool wspi_lld_poll(volatile uint32_t *reg, uint32_t mask,
                          uint32_t value, uint32_t limit) {
  uint32_t i;

  for (i = 0U; i < limit; i++) {
    if ((*reg & mask) == value) {
      return false;
    }
  }
  return true;
}

/**
 * @brief   Polled command with an optional data phase, for fault handlers.
 * @details Uses no interrupts and no OS services. An operation in progress
 *          is aborted; the driver's idle CR is restored at the end.
 * @pre     The driver has been started.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 * @param[in] cmdp      pointer to the command descriptor
 * @param[in] n         number of data bytes, zero if none
 * @param[in] txbuf     bytes to send, or @p NULL
 * @param[out] rxbuf    buffer for the received bytes, or @p NULL
 * @return              The operation status.
 * @retval false        if the operation succeeded.
 * @retval true         on a timeout or a transfer error.
 *
 * @notapi
 */
bool wspi_lld_polled_exchange(WSPIDriver *wspip, const wspi_command_t *cmdp,
                              size_t n, const uint8_t *txbuf,
                              uint8_t *rxbuf) {
  XSPI_TypeDef *xspi = wspip->xspi;
  volatile uint8_t *dr = (volatile uint8_t *)&xspi->DR;
  bool err = false;
  size_t i;

  if ((wspip->config == NULL) || ((n > 0U) && (txbuf == NULL) && (rxbuf == NULL))) {
    return true;
  }
  /* BUSY stays set for a while after a transfer as NCS is released; an
     operation still running after that is aborted (RM0486 28.4.20).*/
  if (wspi_lld_poll(&xspi->SR, XSPI_SR_BUSY, 0U, XSPI_SYNC_LIMIT)) {
    __DSB();
    xspi->CR |= XSPI_CR_ABORT;
    if (wspi_lld_poll(&xspi->CR, XSPI_CR_ABORT, 0U, XSPI_POLL_LIMIT) ||
        wspi_lld_poll(&xspi->SR, XSPI_SR_BUSY, 0U, XSPI_POLL_LIMIT)) {
      return true;
    }
  }
  xspi->FCR = XSPI_FCR_ALL;
  xspi->CR  = (wspi_lld_cr(wspip) & ~(XSPI_CR_TEIE | XSPI_CR_TCIE)) |
              ((rxbuf != NULL) ? XSPI_CR_FMODE_0 : 0U);
  xspi->DLR = (n > 0U) ? (uint32_t)(n - 1U) : 0U;
  xspi->TCR = cmdp->dummy | wspip->extra_tcr;
  xspi->CCR = cmdp->cfg & ~WSPI_CFG_SIOO;
  xspi->ABR = cmdp->alt;
  xspi->IR  = cmdp->cmd;
  if ((cmdp->cfg & WSPI_CFG_ADDR_MODE_MASK) != WSPI_CFG_ADDR_MODE_NONE) {
    xspi->AR = cmdp->addr;
  }

  /* Byte by byte through the FIFO, its level tells when there is room or
     data (RM0486 28.4.10).*/
  for (i = 0U; (i < n) && !err; i++) {
    uint32_t j, level = 0U;
    for (j = 0U; j < XSPI_POLL_LIMIT; j++) {
      level = (xspi->SR & XSPI_SR_FLEVEL) >> XSPI_SR_FLEVEL_Pos;
      if ((rxbuf != NULL) ? (level > 0U) : (level < XSPI_FIFO_SIZE)) {
        break;
      }
    }
    err = (j == XSPI_POLL_LIMIT) || ((xspi->SR & XSPI_SR_TEF) != 0U);
    if (err) {
      break;
    }
    if (rxbuf != NULL) {
      rxbuf[i] = *dr;
    }
    else {
      *dr = txbuf[i];
    }
  }
  if (!err) {
    err = wspi_lld_poll(&xspi->SR, XSPI_SR_TCF, XSPI_SR_TCF, XSPI_POLL_LIMIT) ||
          ((xspi->SR & XSPI_SR_TEF) != 0U);
  }
  if (err) {
    __DSB();
    xspi->CR |= XSPI_CR_ABORT;
    (void)wspi_lld_poll(&xspi->CR, XSPI_CR_ABORT, 0U, XSPI_POLL_LIMIT);
  }
  /* FMODE can only change with BUSY = 0.*/
  (void)wspi_lld_poll(&xspi->SR, XSPI_SR_BUSY, 0U, XSPI_POLL_LIMIT);
  xspi->FCR = XSPI_FCR_ALL;
  xspi->CR  = wspi_lld_cr(wspip);
  return err;
}

#if (WSPI_SUPPORTS_MEMMAP == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Maps in memory space a WSPI flash device.
 * @pre     The memory flash device must be initialized appropriately
 *          before mapping it in memory space.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 * @param[in] cmdp      pointer to the command descriptor
 * @param[out] addrp    pointer to the memory start address of the mapped
 *                      flash or @p NULL
 *
 * @notapi
 */
void wspi_lld_map_flash(WSPIDriver *wspip,
                        const wspi_command_t *cmdp,
                        uint8_t **addrp) {
  XSPI_TypeDef *xspi = wspip->xspi;

  /* Starting memory mapped mode using the passed parameters, no IRQs.*/
  wspi_lld_sync(xspi);
  xspi->CR   = (wspip->config->cr & XSPI_CR_CFG_MASK) |
               XSPI_CR_FMODE_1 | XSPI_CR_FMODE_0 | XSPI_CR_EN;
  xspi->TCR  = cmdp->dummy | wspip->extra_tcr;
  xspi->CCR  = cmdp->cfg & ~WSPI_CFG_SIOO;
  xspi->IR   = cmdp->cmd;
  xspi->ABR  = cmdp->alt;
  xspi->WTCR = 0U;
  xspi->WCCR = 0U;
  xspi->WIR  = 0U;
  xspi->WABR = 0U;

  /* Barrier before the first mapped access (RM0486 28.4.12).*/
  __DSB();

  /* Mapped flash absolute base address.*/
#if STM32_WSPI_USE_XSPI1
  if (&WSPID1 == wspip) {
    if (addrp != NULL) {
      *addrp = (uint8_t *)XSPI1_BASE;
    }
  }
#endif
#if STM32_WSPI_USE_XSPI2
  if (&WSPID2 == wspip) {
    if (addrp != NULL) {
      *addrp = (uint8_t *)XSPI2_BASE;
    }
  }
#endif
#if STM32_WSPI_USE_XSPI3
  if (&WSPID3 == wspip) {
    if (addrp != NULL) {
      *addrp = (uint8_t *)XSPI3_BASE;
    }
  }
#endif
}

/**
 * @brief   Unmaps from memory space a WSPI flash device.
 * @post    The memory flash device must be re-initialized for normal
 *          commands exchange.
 *
 * @param[in] wspip     pointer to the @p WSPIDriver object
 *
 * @notapi
 */
void wspi_lld_unmap_flash(WSPIDriver *wspip) {
  XSPI_TypeDef *xspi = wspip->xspi;

  /* Barrier then abort (RM0486 28.4.21). The abort sets TCF, cleared
     before the IRQs are enabled again.*/
  (void)wspi_lld_abort(xspi);
  xspi->FCR = XSPI_FCR_ALL;
  xspi->CR  = wspi_lld_cr(wspip);
}
#endif /* WSPI_SUPPORTS_MEMMAP == TRUE */

#endif /* HAL_USE_WSPI */

/** @} */
