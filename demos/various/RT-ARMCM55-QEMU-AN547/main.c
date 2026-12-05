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

/* RT and OSLIB test suites on QEMU mps3-an547 (Cortex-M55), output and exit
   status via semihosting. Run: see README.md.*/

#include "ch.h"
#include "hal.h"
#include "ch_test.h"
#include "rt_test_root.h"
#include "oslib_test_root.h"

#if !defined(SYSTEM_CLOCK)
#define SYSTEM_CLOCK 32000000U
#endif

#define SYSTICK_PRIORITY (CORTEX_PRIORITY_PENDSV - 1)
#if !PORT_IRQ_IS_VALID_KERNEL_PRIORITY(SYSTICK_PRIORITY)
#error "SysTick priority outside the kernel range"
#endif

CH_IRQ_HANDLER(SysTick_Handler) {

  CH_IRQ_PROLOGUE();

  chSysLockFromISR();
  chSysTimerHandlerI();
  chSysUnlockFromISR();

  CH_IRQ_EPILOGUE();
}

static int semihost_call(int op, void *arg) {
  register int r0 __asm__("r0") = op;
  register void *r1 __asm__("r1") = arg;

  __asm__ volatile ("bkpt 0xAB" : "+r" (r0) : "r" (r1) : "memory");
  return r0;
}

static int semihost_putchar(int c) {
  char ch = (char)c;

  (void)semihost_call(0x03, &ch);               /* SYS_WRITEC */
  return c;
}

static void semihost_exit(int code) {
  uint32_t args[2] = {0x20026U, (uint32_t)code}; /* ApplicationExit */

  (void)semihost_call(0x20, args);               /* SYS_EXIT_EXTENDED */
  while (true) {
  }
}

static void semihost_puts(const char *s) {
  while (*s != '\0') {
    (void)semihost_putchar(*s++);
  }
}

static void semihost_puthex(uint32_t v) {
  for (int i = 28; i >= 0; i -= 4) {
    (void)semihost_putchar("0123456789ABCDEF"[(v >> i) & 0xFU]);
  }
}

/* FP work in a second thread, checked against main's FP state across
   context switches.*/
static THD_WORKING_AREA(waFpu, 512);
static volatile bool fpu_failed;
static THD_FUNCTION(FpuThread, arg) {
  volatile double acc = 0.0;

  (void)arg;
  for (unsigned i = 1U; i <= 2000U; i++) {
    acc += 1.0 / (double)i;
    if ((i % 50U) == 0U) {
      chThdSleepMilliseconds(1);
    }
  }
  fpu_failed = (acc < 8.17 || acc > 8.18);
}

static bool fpu_context_test(void) {
  thread_t *tp;
  volatile float f = 1.0f;

  tp = chThdCreateStatic(waFpu, sizeof(waFpu), NORMALPRIO + 1, FpuThread, NULL);
  for (unsigned i = 0U; i < 2000U; i++) {
    f = f * 1.0001f;
    if ((i % 37U) == 0U) {
      chThdSleepMilliseconds(1);
    }
  }
  chThdWait(tp);
  return fpu_failed || (f < 1.2213f) || (f > 1.2215f);
}

int main(void) {
  bool failed;
  uint32_t fpdscr;

  SysTick->LOAD = SYSTEM_CLOCK / CH_CFG_ST_FREQUENCY - (systime_t)1;
  SysTick->VAL = (uint32_t)0;
  SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk |
                  SysTick_CTRL_TICKINT_Msk;
  NVIC_SetPriority(SysTick_IRQn, SYSTICK_PRIORITY);

  chSysInit();

  /* LTPSIZE must be 4 (no tail predication) for MVE and low-overhead loops.*/
  fpdscr = FPU->FPDSCR;
  semihost_puts("FPDSCR = 0x");
  semihost_puthex(fpdscr);
  semihost_puts(((fpdscr >> 16) & 7U) == 4U ? " (LTPSIZE 4: OK)\r\n"
                                              : " (LTPSIZE not 4: WRONG)\r\n");

  failed = test_execute_putchar(semihost_putchar, &rt_test_suite);
  failed |= test_execute_putchar(semihost_putchar, &oslib_test_suite);

  if (fpu_context_test()) {
    semihost_puts("FPU context test: FAILED\r\n");
    failed = true;
  }
  else {
    semihost_puts("FPU context test: OK\r\n");
  }

  semihost_puts(failed ? "RESULT: FAIL\r\n" : "RESULT: PASS\r\n");
  semihost_exit(failed ? 1 : 0);
  return 0;
}
