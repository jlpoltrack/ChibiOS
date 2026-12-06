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
 * @file    XSPIv1/hal_wspi_lld.h
 * @brief   STM32 XSPI subsystem low level driver header.
 * @note    Derived from OCTOSPIv1. Data is moved by the CPU on the FIFO
 *          threshold interrupt, there is no DMA support.
 *
 * @addtogroup WSPI
 * @{
 */

#ifndef HAL_WSPI_LLD_H
#define HAL_WSPI_LLD_H

#if (HAL_USE_WSPI == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    WSPI implementation capabilities
 * @{
 */
#define WSPI_SUPPORTS_MEMMAP                TRUE
#define WSPI_DEFAULT_CFG_MASKS              TRUE
/** @} */

/**
 * @name    CR register options for the @p cr configuration field
 * @{
 */
#define STM32_CR_MSEL_MASK                  (3U << 30U)
#define STM32_CR_MSEL(n)                    ((n) << 30U)
#define STM32_CR_NOPREF_AXI                 (1U << 26U)
#define STM32_CR_NOPREF                     (1U << 25U)
#define STM32_CR_CSSEL_NCS2                 (1U << 24U)
/** @} */

/**
 * @name    DCR1 register options
 * @note    There is no clock mode 3 (RM0486 28.4.22).
 * @{
 */
#define STM32_DCR1_CSHT_MASK                (63U << 8U)
#define STM32_DCR1_CSHT(n)                  ((n) << 8U)
#define STM32_DCR1_DEVSIZE_MASK             (31U << 16U)
#define STM32_DCR1_DEVSIZE(n)               ((n) << 16U)
#define STM32_DCR1_MTYP_MASK                (7U << 24U)
#define STM32_DCR1_MTYP(n)                  ((n) << 24U)
#define STM32_DCR1_MTYP_MICRON              STM32_DCR1_MTYP(0U)
#define STM32_DCR1_MTYP_MACRONIX            STM32_DCR1_MTYP(1U)
#define STM32_DCR1_MTYP_STANDARD            STM32_DCR1_MTYP(2U)
/** @} */

/**
 * @name    DCR2 register options
 * @{
 */
#define STM32_DCR2_PRESCALER_MASK           (255U << 0U)
#define STM32_DCR2_PRESCALER(n)             ((n) << 0U)
#define STM32_DCR2_WRAPSIZE_MASK            (7U << 16U)
#define STM32_DCR2_WRAPSIZE(n)              ((n) << 16U)
/** @} */

/**
 * @name    DCR3 register options
 * @{
 */
#define STM32_DCR3_MAXTRAN_MASK             (255U << 0U)
#define STM32_DCR3_MAXTRAN(n)               ((n) << 0U)
#define STM32_DCR3_CSBOUND_MASK             (31U << 16U)
#define STM32_DCR3_CSBOUND(n)               ((n) << 16U)
/** @} */

/**
 * @name    DCR4 register options
 * @{
 */
#define STM32_DCR4_REFRESH_MASK             (0xFFFFFFFFU << 0U)
#define STM32_DCR4_REFRESH(n)               ((n) << 0U)
/** @} */

/**
 * @name    XSPIM_CR register options
 * @{
 */
#define STM32_XSPIM_CR_DIRECT               0U
#define STM32_XSPIM_CR_SWAPPED              XSPIM_CR_MODE
#define STM32_XSPIM_CR_MUX_PORT1            XSPIM_CR_MUXEN
#define STM32_XSPIM_CR_MUX_PORT2            (XSPIM_CR_MUXEN | XSPIM_CR_MODE)
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   WSPID1 driver enable switch.
 * @details If set to @p TRUE the support for XSPI1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(STM32_WSPI_USE_XSPI1) || defined(__DOXYGEN__)
#define STM32_WSPI_USE_XSPI1                FALSE
#endif

/**
 * @brief   WSPID2 driver enable switch.
 * @details If set to @p TRUE the support for XSPI2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(STM32_WSPI_USE_XSPI2) || defined(__DOXYGEN__)
#define STM32_WSPI_USE_XSPI2                FALSE
#endif

/**
 * @brief   WSPID3 driver enable switch.
 * @details If set to @p TRUE the support for XSPI3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(STM32_WSPI_USE_XSPI3) || defined(__DOXYGEN__)
#define STM32_WSPI_USE_XSPI3                FALSE
#endif

/**
 * @brief   XSPIM_CR setting, XSPIs to I/O ports mapping.
 * @note    Direct mode is the reset value: XSPI1 on port 1, XSPI2 on port 2
 *          and XSPI3 unconnected (RM0486 29.4.3).
 */
#if !defined(STM32_WSPI_XSPIM_CR) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPIM_CR                 STM32_XSPIM_CR_DIRECT
#endif

/**
 * @brief   XSPI1 prescaler setting.
 * @note    This is the prescaler divider value 1..256. The maximum frequency
 *          varies depending on the STM32 model and operating conditions,
 *          find the details in the data sheet.
 */
#if !defined(STM32_WSPI_XSPI1_PRESCALER_VALUE) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI1_PRESCALER_VALUE    1
#endif

/**
 * @brief   XSPI2 prescaler setting.
 * @note    This is the prescaler divider value 1..256. The maximum frequency
 *          varies depending on the STM32 model and operating conditions,
 *          find the details in the data sheet.
 */
#if !defined(STM32_WSPI_XSPI2_PRESCALER_VALUE) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI2_PRESCALER_VALUE    1
#endif

/**
 * @brief   XSPI3 prescaler setting.
 * @note    This is the prescaler divider value 1..256. The maximum frequency
 *          varies depending on the STM32 model and operating conditions,
 *          find the details in the data sheet.
 */
#if !defined(STM32_WSPI_XSPI3_PRESCALER_VALUE) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI3_PRESCALER_VALUE    1
#endif

/**
 * @brief   XSPI1 TCR_SSHIFT enforcing.
 */
#if !defined(STM32_WSPI_XSPI1_SSHIFT) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI1_SSHIFT             FALSE
#endif

/**
 * @brief   XSPI2 TCR_SSHIFT enforcing.
 */
#if !defined(STM32_WSPI_XSPI2_SSHIFT) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI2_SSHIFT             FALSE
#endif

/**
 * @brief   XSPI3 TCR_SSHIFT enforcing.
 */
#if !defined(STM32_WSPI_XSPI3_SSHIFT) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI3_SSHIFT             FALSE
#endif

/**
 * @brief   XSPI1 TCR_DHQC enforcing.
 */
#if !defined(STM32_WSPI_XSPI1_DHQC) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI1_DHQC               FALSE
#endif

/**
 * @brief   XSPI2 TCR_DHQC enforcing.
 */
#if !defined(STM32_WSPI_XSPI2_DHQC) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI2_DHQC               FALSE
#endif

/**
 * @brief   XSPI3 TCR_DHQC enforcing.
 */
#if !defined(STM32_WSPI_XSPI3_DHQC) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI3_DHQC               FALSE
#endif

/**
 * @brief   XSPI1 interrupt priority level setting.
 */
#if !defined(STM32_WSPI_XSPI1_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI1_IRQ_PRIORITY       10
#endif

/**
 * @brief   XSPI2 interrupt priority level setting.
 */
#if !defined(STM32_WSPI_XSPI2_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI2_IRQ_PRIORITY       10
#endif

/**
 * @brief   XSPI3 interrupt priority level setting.
 */
#if !defined(STM32_WSPI_XSPI3_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define STM32_WSPI_XSPI3_IRQ_PRIORITY       10
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(STM32_HAS_XSPI1)
#define STM32_HAS_XSPI1                     FALSE
#endif

#if !defined(STM32_HAS_XSPI2)
#define STM32_HAS_XSPI2                     FALSE
#endif

#if !defined(STM32_HAS_XSPI3)
#define STM32_HAS_XSPI3                     FALSE
#endif

#if STM32_WSPI_USE_XSPI1 && !STM32_HAS_XSPI1
#error "XSPI1 not present in the selected device"
#endif

#if STM32_WSPI_USE_XSPI2 && !STM32_HAS_XSPI2
#error "XSPI2 not present in the selected device"
#endif

#if STM32_WSPI_USE_XSPI3 && !STM32_HAS_XSPI3
#error "XSPI3 not present in the selected device"
#endif

#if !STM32_WSPI_USE_XSPI1 && !STM32_WSPI_USE_XSPI2 && !STM32_WSPI_USE_XSPI3
#error "WSPI driver activated but no XSPI peripheral assigned"
#endif

#if (STM32_WSPI_XSPIM_CR & ~(XSPIM_CR_MUXEN | XSPIM_CR_MODE |               \
                             XSPIM_CR_REQ2ACK_TIME)) != 0U
#error "STM32_WSPI_XSPIM_CR: only MUXEN, MODE and REQ2ACK_TIME are handled"
#endif

/* XSPI3 has a port only in multiplexed mode (RM0486 table 204).*/
#if STM32_WSPI_USE_XSPI3 && ((STM32_WSPI_XSPIM_CR & XSPIM_CR_MUXEN) == 0U)
#error "XSPI3 requires XSPIM multiplexed mode (STM32_WSPI_XSPIM_CR)"
#endif

/* Kernel clocks come from the platform layer.*/
#if STM32_WSPI_USE_XSPI1 && !defined(STM32_XSPI1CLK)
#error "STM32_XSPI1CLK not defined by the platform"
#endif

#if STM32_WSPI_USE_XSPI2 && !defined(STM32_XSPI2CLK)
#error "STM32_XSPI2CLK not defined by the platform"
#endif

#if STM32_WSPI_USE_XSPI3 && !defined(STM32_XSPI3CLK)
#error "STM32_XSPI3CLK not defined by the platform"
#endif

/* Check on XSPI prescaler setting.*/
#if (STM32_WSPI_XSPI1_PRESCALER_VALUE < 1) ||                               \
    (STM32_WSPI_XSPI1_PRESCALER_VALUE > 256)
#error "STM32_WSPI_XSPI1_PRESCALER_VALUE not within 1..256"
#endif

#if (STM32_WSPI_XSPI2_PRESCALER_VALUE < 1) ||                               \
    (STM32_WSPI_XSPI2_PRESCALER_VALUE > 256)
#error "STM32_WSPI_XSPI2_PRESCALER_VALUE not within 1..256"
#endif

#if (STM32_WSPI_XSPI3_PRESCALER_VALUE < 1) ||                               \
    (STM32_WSPI_XSPI3_PRESCALER_VALUE > 256)
#error "STM32_WSPI_XSPI3_PRESCALER_VALUE not within 1..256"
#endif

/* Check on IRQ priorities.*/
#if STM32_WSPI_USE_XSPI1 &&                                                 \
    !OSAL_IRQ_IS_VALID_PRIORITY(STM32_WSPI_XSPI1_IRQ_PRIORITY)
#error "Invalid IRQ priority assigned to XSPI1"
#endif

#if STM32_WSPI_USE_XSPI2 &&                                                 \
    !OSAL_IRQ_IS_VALID_PRIORITY(STM32_WSPI_XSPI2_IRQ_PRIORITY)
#error "Invalid IRQ priority assigned to XSPI2"
#endif

#if STM32_WSPI_USE_XSPI3 &&                                                 \
    !OSAL_IRQ_IS_VALID_PRIORITY(STM32_WSPI_XSPI3_IRQ_PRIORITY)
#error "Invalid IRQ priority assigned to XSPI3"
#endif

/**
 * @name    I/O port (1 or 2, 0 if none) of each XSPI (RM0486 table 204)
 * @{
 */
#if (STM32_WSPI_XSPIM_CR & XSPIM_CR_MODE) != 0U
#define STM32_WSPI_XSPI1_PORT               2
#else
#define STM32_WSPI_XSPI1_PORT               1
#endif

#if ((STM32_WSPI_XSPIM_CR & XSPIM_CR_MUXEN) != 0U) ==                       \
    ((STM32_WSPI_XSPIM_CR & XSPIM_CR_MODE) != 0U)
#define STM32_WSPI_XSPI2_PORT               2
#else
#define STM32_WSPI_XSPI2_PORT               1
#endif

#if (STM32_WSPI_XSPIM_CR & XSPIM_CR_MUXEN) == 0U
#define STM32_WSPI_XSPI3_PORT               0
#elif (STM32_WSPI_XSPIM_CR & XSPIM_CR_MODE) != 0U
#define STM32_WSPI_XSPI3_PORT               1
#else
#define STM32_WSPI_XSPI3_PORT               2
#endif
/** @} */

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the WSPI configuration structure.
 */
#define wspi_lld_config_fields                                              \
  /* CR register initialization data, only the STM32_CR_xxx bits.*/        \
  uint32_t                  cr;                                             \
  /* DCR1 register initialization data.*/                                   \
  uint32_t                  dcr1;                                           \
  /* DCR2 register initialization data. The prescaler field is internally   \
     ORed to this field, leave it to zero.*/                                \
  uint32_t                  dcr2;                                           \
  /* DCR3 register initialization data.*/                                   \
  uint32_t                  dcr3;                                           \
  /* DCR4 register initialization data.*/                                   \
  uint32_t                  dcr4;

/**
 * @brief   Low level fields of the WSPI driver structure.
 */
#define wspi_lld_driver_fields                                              \
  /* Pointer to the XSPIx registers block.*/                                \
  XSPI_TypeDef              *xspi;                                          \
  /* Extra bits for the TCR register.*/                                     \
  uint32_t                  extra_tcr;                                      \
  /* DCR2 prescaler bits of this instance.*/                                \
  uint32_t                  prescaler;                                      \
  /* Transmit buffer of the ongoing operation.*/                            \
  const uint8_t             *txbuf;                                         \
  /* Receive buffer of the ongoing operation.*/                             \
  uint8_t                   *rxbuf;                                         \
  /* Bytes left to move through the FIFO.*/                                 \
  size_t                    count;

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if (STM32_WSPI_USE_XSPI1 == TRUE) && !defined(__DOXYGEN__)
extern WSPIDriver WSPID1;
#endif

#if (STM32_WSPI_USE_XSPI2 == TRUE) && !defined(__DOXYGEN__)
extern WSPIDriver WSPID2;
#endif

#if (STM32_WSPI_USE_XSPI3 == TRUE) && !defined(__DOXYGEN__)
extern WSPIDriver WSPID3;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void wspi_lld_init(void);
  void wspi_lld_start(WSPIDriver *wspip);
  void wspi_lld_stop(WSPIDriver *wspip);
  void wspi_lld_command(WSPIDriver *wspip, const wspi_command_t *cmdp);
  void wspi_lld_send(WSPIDriver *wspip, const wspi_command_t *cmdp,
                     size_t n, const uint8_t *txbuf);
  void wspi_lld_receive(WSPIDriver *wspip, const wspi_command_t *cmdp,
                        size_t n, uint8_t *rxbuf);
  bool wspi_lld_polled_exchange(WSPIDriver *wspip, const wspi_command_t *cmdp,
                                size_t n, const uint8_t *txbuf,
                                uint8_t *rxbuf);
#if WSPI_SUPPORTS_MEMMAP == TRUE
  void wspi_lld_map_flash(WSPIDriver *wspip,
                          const wspi_command_t *cmdp,
                          uint8_t **addrp);
  void wspi_lld_unmap_flash(WSPIDriver *wspip);
#endif
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_WSPI */

#endif /* HAL_WSPI_LLD_H */

/** @} */
