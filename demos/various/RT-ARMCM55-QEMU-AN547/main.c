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
#if defined(__ARM_FEATURE_MVE)
#include "mve_test.h"
#endif

#if !defined(SYSTEM_CLOCK)
#define SYSTEM_CLOCK 32000000U
#endif

#define SYSTICK_PRIORITY (CORTEX_PRIORITY_PENDSV - 1)
#if !PORT_IRQ_IS_VALID_KERNEL_PRIORITY(SYSTICK_PRIORITY)
#error "SysTick priority outside the kernel range"
#endif

CH_IRQ_HANDLER(SysTick_Handler) {

  CH_IRQ_PROLOGUE();

#if defined(__ARM_FEATURE_MVE)
  mve_test_tick();
#endif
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

static void semihost_putdec(uint32_t v) {
  char buf[10];
  unsigned n = 0U;

  do {
    buf[n++] = (char)('0' + (v % 10U));
    v /= 10U;
  } while (v != 0U);
  while (n > 0U) {
    (void)semihost_putchar(buf[--n]);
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

/* Non-fatal stack overflow hook (see chconf.h): counts and continues.*/
static volatile unsigned ovf_hits;
static thread_t * volatile ovf_last;
void demo_stack_overflow(thread_t *otp) {
  ovf_hits++;
  ovf_last = otp;
}

#if defined(PORT_ENABLE_THREAD_PSPLIM) && (PORT_ENABLE_THREAD_PSPLIM == FALSE) && \
    (CH_DBG_ENABLE_STACK_CHECK == TRUE)
/* Overflow test: a 256-byte stack using 512 bytes; the pad below the
   working area absorbs the overflow.*/
static struct {
  uint8_t pad[1024];
  stkalign_t wa[THD_WORKING_AREA_SIZE(256) / sizeof (stkalign_t)];
} ovf_area __attribute__((aligned(32)));

static THD_FUNCTION(OvfThread, arg) {
  volatile uint8_t big[512];

  for (unsigned i = 0U; i < sizeof (big); i++) {
    big[i] = (uint8_t)i;
  }
  if (arg == NULL) {
    /* Spin so that main preempts this thread (PendSV path).*/
    systime_t start = chVTGetSystemTimeX();
    while (chTimeDiffX(start, chVTGetSystemTimeX()) < TIME_MS2I(5)) {
    }
  }
  else {
    /* Voluntary switch (port_switch path).*/
    chThdSleepMilliseconds(1);
  }
  (void)big[0];
}

static bool stack_overflow_test(void) {
  thread_t *tp;
  unsigned preempt_hits, sleep_hits;
  bool ok;

  /* No false reports from the test suites run before this.*/
  if (ovf_hits != 0U) {
    semihost_puts("Stack overflow hook: false report\r\n");
    return true;
  }
  tp = chThdCreateStatic(ovf_area.wa, sizeof (ovf_area.wa), NORMALPRIO - 1,
                         OvfThread, NULL);
  chThdSleepMilliseconds(2);
  chThdWait(tp);
  preempt_hits = ovf_hits;
  ok = (preempt_hits > 0U) && (ovf_last == tp);

  tp = chThdCreateStatic(ovf_area.wa, sizeof (ovf_area.wa), NORMALPRIO - 1,
                         OvfThread, (void *)1);
  chThdWait(tp);
  sleep_hits = ovf_hits - preempt_hits;
  ok = ok && (sleep_hits > 0U) && (ovf_last == tp);

  semihost_puts("Stack overflow hook: preempted ");
  semihost_puthex(preempt_hits);
  semihost_puts(", sleeping ");
  semihost_puthex(sleep_hits);
  semihost_puts(ok ? " (OK)\r\n" : " (FAILED)\r\n");
  return !ok;
}
#endif

/* PMSAv8 MPU test: region 12 (non-cacheable RAM) and region 13 (read-only,
   execute-never RAM) are active during the suites, the checks run after.
   Needs the ARM-common mpu_v8m.h helpers (ALT port, not the TZ port).*/
#if defined(MPU_V8M_H)
#define MPU_TEST_NC_REGION     MPU_REGION_12
#define MPU_TEST_RO_REGION      MPU_REGION_13
#define MPU_TEST_ATTR_NC        2U              /* MAIR0 ATTR2: non-cacheable.*/
#define MPU_TEST_MMFSR          (0x02U | 0x80U) /* DACCVIOL | MMARVALID.*/

_Static_assert(MPU_REGION_8 == 8U && MPU_REGION_9 == 9U &&
               MPU_REGION_10 == 10U && MPU_REGION_11 == 11U &&
               MPU_REGION_12 == 12U && MPU_REGION_13 == 13U &&
               MPU_REGION_14 == 14U && MPU_REGION_15 == 15U,
               "MPU_REGION_8..15 values");

static uint8_t mpu_nc_buf[64] __attribute__((aligned(32)));
static uint8_t mpu_ro_buf[32] __attribute__((aligned(32)));
static uint32_t mpu_nc_rbar, mpu_nc_rlar, mpu_ro_rbar, mpu_ro_rlar;
static bool mpu_ready;

static volatile bool mm_expected;
static volatile uint32_t mm_hits, mm_mmfsr, mm_mmfar, mm_len;

/* Records the MemManage fault and skips the faulting instruction; frame is
   the stacked exception frame, frame[6] the PC.*/
void demo_memmanage(uint32_t *frame) {
  uint16_t op = *(const uint16_t *)frame[6];

  mm_mmfsr = SCB->CFSR & 0xFFU;
  mm_mmfar = SCB->MMFAR;
  mm_hits++;
  SCB->CFSR = mm_mmfsr;                         /* MMFSR is write-1-to-clear.*/
  if (!mm_expected) {
    semihost_puts("MPU: unexpected MemManage, PC 0x");
    semihost_puthex(frame[6]);
    semihost_puts("\r\n");
    semihost_exit(1);
  }
  /* Thumb-2 32-bit encodings start with 0b11101, 0b11110 or 0b11111.*/
  mm_len = (op >= 0xE800U) ? 4U : 2U;
  frame[6] += mm_len;
}

__attribute__((naked)) void MemManage_Handler(void) {

  __asm volatile ("tst    lr, #4              \n\t"
                  "ite    eq                  \n\t"
                  "mrseq  r0, msp             \n\t"
                  "mrsne  r0, psp             \n\t"
                  "b      demo_memmanage      \n\t");
}

/* A HardFault means MEMFAULTENA was not set: report instead of hanging.*/
void HardFault_Handler(void) {
  semihost_puts("MPU: HardFault, HFSR 0x");
  semihost_puthex(SCB->HFSR);
  semihost_puts(", CFSR 0x");
  semihost_puthex(SCB->CFSR);
  semihost_puts("\r\n");
  semihost_exit(1);
}

/* Prints one check line, returns true if the check failed.*/
static bool mpu_report(const char *what, bool ok) {
  semihost_puts("MPU ");
  semihost_puts(what);
  semihost_puts(ok ? ": OK\r\n" : ": FAILED\r\n");
  return !ok;
}

static bool mpu_test_setup(void) {
  uint32_t dregion, rnr_before, rbar4;
  bool failed = false;

  dregion = MPU_TYPE_DREGION(MPU->TYPE);
  semihost_puts("MPU TYPE.DREGION = ");
  semihost_putdec(dregion);
  semihost_puts(" regions, SEPARATE = ");
  semihost_putdec(MPU->TYPE & MPU_TYPE_SEPARATED);
  semihost_puts("\r\n");
  if (mpu_report("has regions above 12", dregion > MPU_TEST_RO_REGION)) {
    return true;
  }

  /* As ArduPilot will: own MAIR setup with the port's attribute layout.*/
  mpuDisable();
  MPU->MAIR[0] = PORT_MPU_MAIR0_INIT;
  MPU->MAIR[1] = PORT_MPU_MAIR1_INIT;
  failed |= mpu_report("MAIR0 attribute 2 is non-cacheable",
                       ((MPU->MAIR[0] >> 16) & 0xFFU) ==
                       (MPU_MAIR_MEM_OUTER_NC | MPU_MAIR_MEM_INNER_NC));

  /* Region 12 read back through RNR/RBAR/RLAR, region 4 must not change.*/
  MPU->RNR = 4U;
  rbar4 = MPU->RBAR;
  mpu_nc_rbar = MPU_RBAR_BASE((uint32_t)mpu_nc_buf) | MPU_RBAR_SH_OUTER |
                MPU_RBAR_AP_RW_RW | MPU_RBAR_XN;
  mpu_nc_rlar = MPU_RLAR_LIMIT((uint32_t)mpu_nc_buf + sizeof (mpu_nc_buf) -
                               32U) |
                MPU_RLAR_ATTRINDX(MPU_TEST_ATTR_NC) | MPU_RLAR_ENABLE;
  mpuConfigureRegion(MPU_TEST_NC_REGION, mpu_nc_rbar, mpu_nc_rlar);
  rnr_before = MPU->RNR;
  failed |= mpu_report("region 12 RNR/RBAR/RLAR read back",
                       (rnr_before == MPU_TEST_NC_REGION) &&
                       (MPU->RBAR == mpu_nc_rbar) &&
                       (MPU->RLAR == mpu_nc_rlar));
  MPU->RNR = 4U;
  failed |= mpu_report("region 12 does not alias region 4",
                       MPU->RBAR == rbar4);

  /* Region 13: privileged read-only, execute-never (AP 0b10, XN).*/
  mpu_ro_rbar = MPU_RBAR_BASE((uint32_t)mpu_ro_buf) | MPU_RBAR_SH_NO |
                MPU_RBAR_AP_RO_NA | MPU_RBAR_XN;
  mpu_ro_rlar = MPU_RLAR_LIMIT((uint32_t)mpu_ro_buf + sizeof (mpu_ro_buf) -
                               32U) |
                MPU_RLAR_ATTRINDX(0U) | MPU_RLAR_ENABLE;
  mpuConfigureRegion(MPU_TEST_RO_REGION, mpu_ro_rbar, mpu_ro_rlar);

  for (unsigned i = 0U; i < sizeof (mpu_ro_buf); i++) {
    mpu_ro_buf[i] = 0xA5U;
  }
  mpuEnable(MPU_CTRL_PRIVDEFENA);
  failed |= mpu_report("mpuEnable: CTRL = ENABLE | PRIVDEFENA, MEMFAULTENA set",
                       (MPU->CTRL == (MPU_CTRL_ENABLE | MPU_CTRL_PRIVDEFENA)) &&
                       ((SCB->SHCSR & SCB_SHCSR_MEMFAULTENA_Msk) != 0U));
  mpu_ready = true;
  return failed;
}

/* One store to the read-only buffer, 16-bit or 32-bit encoding, expecting a
   MemManage that is skipped; returns true on failure.*/
static bool mpu_ro_write(bool wide) {
  uint32_t hits = mm_hits, done, hfsr = SCB->HFSR;
  const uint32_t value = 0x11223344U;
  bool ok;

  mm_expected = true;
  if (wide) {
    __asm volatile ("movs   %0, #0              \n\t"
                    "str.w  %1, [%2]            \n\t"
                    "movs   %0, #1              \n\t"
                    : "=&l" (done) : "r" (value), "r" (mpu_ro_buf)
                    : "memory", "cc");
  }
  else {
    __asm volatile ("movs   %0, #0              \n\t"
                    "str    %1, [%2]            \n\t"
                    "movs   %0, #1              \n\t"
                    : "=&l" (done) : "l" (value), "l" (mpu_ro_buf)
                    : "memory", "cc");
  }
  mm_expected = false;

  ok = (mm_hits == hits + 1U) && (done == 1U) && (hfsr == 0U) &&
       (SCB->HFSR == 0U) && (mm_len == (wide ? 4U : 2U)) &&
       (mm_mmfsr == MPU_TEST_MMFSR) && (mm_mmfar == (uint32_t)mpu_ro_buf) &&
       (*(volatile uint32_t *)mpu_ro_buf == 0xA5A5A5A5U);
  semihost_puts("MPU   MMFSR 0x");
  semihost_puthex(mm_mmfsr);
  semihost_puts(", MMFAR 0x");
  semihost_puthex(mm_mmfar);
  semihost_puts(", skipped ");
  semihost_putdec(mm_len);
  semihost_puts(" bytes\r\n");
  return mpu_report(wide ? "RO write (str.w) raises MemManage, is skipped"
                         : "RO write (str) raises MemManage, is skipped", ok);
}

static bool mpu_test_checks(void) {
  volatile uint8_t *nc = mpu_nc_buf;
  volatile uint8_t *ro = mpu_ro_buf;
  bool failed = false, ok = true;

  if (!mpu_ready) {
    return true;
  }

  MPU->RNR = MPU_TEST_NC_REGION;
  ok = (MPU->RBAR == mpu_nc_rbar) && (MPU->RLAR == mpu_nc_rlar);
  MPU->RNR = MPU_TEST_RO_REGION;
  ok = ok && (MPU->RBAR == mpu_ro_rbar) && (MPU->RLAR == mpu_ro_rlar) &&
       (MPU->CTRL == (MPU_CTRL_ENABLE | MPU_CTRL_PRIVDEFENA));
  failed |= mpu_report("regions 12, 13 and CTRL unchanged after the suites",
                       ok && (mm_hits == 0U));

  ok = true;
  for (unsigned i = 0U; i < sizeof (mpu_nc_buf); i++) {
    nc[i] = (uint8_t)(i ^ 0x5AU);
  }
  for (unsigned i = 0U; i < sizeof (mpu_nc_buf); i++) {
    ok = ok && (nc[i] == (uint8_t)(i ^ 0x5AU));
  }
  failed |= mpu_report("non-cacheable buffer read/write", ok);
  failed |= mpu_report("read-only buffer readable", ro[0] == 0xA5U);

  failed |= mpu_ro_write(false);
  failed |= mpu_ro_write(true);

  mpuDisable();
  failed |= mpu_report("mpuDisable: CTRL = 0, MEMFAULTENA clear",
                       (MPU->CTRL == 0U) &&
                       ((SCB->SHCSR & SCB_SHCSR_MEMFAULTENA_Msk) == 0U));
  ro[0] = 0x5AU;
  failed |= mpu_report("write to the buffer works with the MPU disabled",
                       (ro[0] == 0x5AU) && (mm_hits == 2U));
  return failed;
}
#else
static bool mpu_test_setup(void) {
  semihost_puts("MPU test: skipped (port has no mpu_v8m.h)\r\n");
  return false;
}

static bool mpu_test_checks(void) {
  return false;
}
#endif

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

  /* MPU regions stay active during the test suites.*/
  failed = mpu_test_setup();

  failed |= test_execute_putchar(semihost_putchar, &rt_test_suite);
  failed |= test_execute_putchar(semihost_putchar, &oslib_test_suite);

  if (fpu_context_test()) {
    semihost_puts("FPU context test: FAILED\r\n");
    failed = true;
  }
  else {
    semihost_puts("FPU context test: OK\r\n");
  }

#if defined(__ARM_FEATURE_MVE)
  failed |= mve_context_test(semihost_puts, semihost_puthex, semihost_putdec);
#endif

#if defined(PORT_ENABLE_THREAD_PSPLIM) && (PORT_ENABLE_THREAD_PSPLIM == FALSE) && \
    (CH_DBG_ENABLE_STACK_CHECK == TRUE)
  failed |= stack_overflow_test();
#endif

  failed |= mpu_test_checks();

  semihost_puts(failed ? "RESULT: FAIL\r\n" : "RESULT: PASS\r\n");
  semihost_exit(failed ? 1 : 0);
  return 0;
}
