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

/* MVE (Helium) state across context switches, built with MVE=yes. A low
   priority thread holds Q0-Q7 and P0 and runs a VPT block in a loop while two
   higher priority threads, each with its own Q0-Q7 and P0, preempt it every
   tick and switch voluntarily (chThdSleep). Checks: the preempted thread's
   Q0-Q7 and VPR (P0 and the VPT block mask), Q4-Q7 across voluntary
   switches, and no VPT block open at the start of a thread created on a
   stack full of 0x55 (ALT port VPR fix).*/

#include <string.h>

#include "ch.h"
#include "hal.h"
#include "mve_test.h"

struct mve_pattern {
  uint32_t q[8][4];
  uint32_t q7_expected[4];
  uint32_t p0;
  uint32_t iterations;
  uint32_t failed;
} __attribute__((aligned(16)));

uint32_t mve_spin_check(struct mve_pattern *p, volatile uint32_t *stop);
uint32_t mve_sleep_check(struct mve_pattern *p, volatile uint32_t *stop);
uint32_t mve_probe_vpt(void);
extern const char mve_vpt_start[], mve_vpt_end[];

static struct mve_pattern pat_low, pat_mid, pat_high;
static volatile uint32_t mve_stop;
static volatile uint32_t mve_ticks, mve_ticks_in_vpt, mve_ticks_in_loop;
static volatile thread_t *mve_low_tp;

/* Called by the SysTick handler: counts ticks that interrupt the low priority
   thread inside its VPT block (stacked PC between the VPST and the end).*/
void mve_test_tick(void) {
  const uint32_t *frame = (const uint32_t *)__get_PSP();

  if ((mve_low_tp != NULL) && (chThdGetSelfX() == mve_low_tp)) {
    mve_ticks++;
    if ((frame[6] >= (uint32_t)mve_spin_check) &&
        (frame[6] < (uint32_t)mve_sleep_check)) {
      mve_ticks_in_loop++;
    }
    if ((frame[6] >= (uint32_t)mve_vpt_start) &&
        (frame[6] < (uint32_t)mve_vpt_end)) {
      mve_ticks_in_vpt++;
    }
  }
}

static void pattern_init(struct mve_pattern *p, uint32_t seed, uint32_t p0) {

  for (unsigned r = 0U; r < 8U; r++) {
    for (unsigned l = 0U; l < 4U; l++) {
      p->q[r][l] = seed ^ (0x01010101U * (r * 4U + l + 1U)) ^ (l << 28);
    }
  }
  /* VPT block: q7 = q6 + 4 * q5 in the lanes P0 enables (32-bit lanes,
     one P0 bit per byte), q7 unchanged in the others.*/
  for (unsigned l = 0U; l < 4U; l++) {
    bool on = ((p0 >> (l * 4U)) & 0xFU) == 0xFU;
    p->q7_expected[l] = on ? p->q[6][l] + 4U * p->q[5][l] : p->q[7][l];
  }
  p->p0 = p0;
  p->iterations = 0U;
  p->failed = 0xFFFFFFFFU;
}

static THD_WORKING_AREA(waLow, 512);
static THD_FUNCTION(LowThread, arg) {

  (void)arg;
  mve_low_tp = chThdGetSelfX();
  (void)mve_spin_check(&pat_low, &mve_stop);
  mve_low_tp = NULL;
}

static THD_WORKING_AREA(waMid, 512);
static THD_WORKING_AREA(waHigh, 512);
static THD_FUNCTION(SleepThread, arg) {

  (void)mve_sleep_check((struct mve_pattern *)arg, &mve_stop);
}

/* A new thread on a stack full of 0x55: the VPR word of its first exception
   frame, and whether a VPT block is open when it runs (a VPR of 0x55555555
   leaves one). QEMU 11.1.4 resets VPR at the thread's first FP or MVE
   instruction, so there only the frame word shows a missing fix.*/
static struct {
  stkalign_t wa[THD_WORKING_AREA_SIZE(256) / sizeof (stkalign_t)];
} vpr_area __attribute__((aligned(32)));
static volatile uint32_t vpt_at_start;
static THD_FUNCTION(VprThread, arg) {

  (void)arg;
  vpt_at_start = mve_probe_vpt();
}

static void put_result(void (*puts_fn)(const char *),
                       void (*putdec_fn)(uint32_t), const char *what,
                       const struct mve_pattern *p) {

  puts_fn(what);
  puts_fn(": ");
  putdec_fn(p->iterations);
  puts_fn(p->failed == 0U ? " loops, OK\r\n" : " loops, FAILED check ");
  if (p->failed != 0U) {
    putdec_fn(p->failed);
    puts_fn("\r\n");
  }
}

bool mve_context_test(void (*puts_fn)(const char *),
                      void (*puthex_fn)(uint32_t),
                      void (*putdec_fn)(uint32_t)) {
  thread_t *tp, *tl, *tm, *th;
  uint32_t frame_vpr;
  bool failed;

  /* VPR of a new thread.*/
  static const thread_descriptor_t vpr_td = {
    .name  = "vpr",
    .wbase = vpr_area.wa,
    .wend  = vpr_area.wa + sizeof (vpr_area.wa) / sizeof (stkalign_t),
    .prio  = NORMALPRIO + 1,
    .funcp = VprThread,
    .arg   = NULL
  };
  memset(&vpr_area, 0x55, sizeof (vpr_area));
  vpt_at_start = 0xFFFFFFFFU;
  tp = chThdCreateSuspended(&vpr_td);
  frame_vpr = tp->ctx.sp->reserved;
  (void)chThdStart(tp);
  chThdWait(tp);
  puts_fn("MVE new thread: VPR word in its first frame = 0x");
  puthex_fn(frame_vpr);
  puts_fn(", bytes left by a predicated VDUP = 0x");
  puthex_fn(vpt_at_start);
  failed = (frame_vpr != 0U) || (vpt_at_start != 0U);
  puts_fn(failed ? " (FAILED)\r\n" : " (OK)\r\n");

  /* Preemption and voluntary switches, 3000 ticks.*/
  pattern_init(&pat_low, 0xA5A50000U, 0x00FFU);
  pattern_init(&pat_mid, 0x3C3C0000U, 0xF0F0U);
  pattern_init(&pat_high, 0x0F0F0000U, 0x0F0FU);
  mve_stop = 0U;
  tl = chThdCreateStatic(waLow, sizeof (waLow), NORMALPRIO - 1, LowThread,
                         NULL);
  tm = chThdCreateStatic(waMid, sizeof (waMid), NORMALPRIO + 1, SleepThread,
                         &pat_mid);
  th = chThdCreateStatic(waHigh, sizeof (waHigh), NORMALPRIO + 2, SleepThread,
                         &pat_high);
  chThdSleepMilliseconds(3000);
  mve_stop = 1U;
  chThdWait(th);
  chThdWait(tm);
  chThdWait(tl);

  put_result(puts_fn, putdec_fn, "MVE preempted thread (Q0-Q7, VPR)",
             &pat_low);
  put_result(puts_fn, putdec_fn, "MVE sleeping thread 1 (Q4-Q7)", &pat_mid);
  put_result(puts_fn, putdec_fn, "MVE sleeping thread 2 (Q4-Q7)", &pat_high);
  puts_fn("MVE ticks in the preempted thread: ");
  putdec_fn(mve_ticks);
  puts_fn(", inside mve_spin_check: ");
  putdec_fn(mve_ticks_in_loop);
  puts_fn(", inside its VPT block: ");
  putdec_fn(mve_ticks_in_vpt);
  puts_fn("\r\n");
  failed |= (pat_low.failed != 0U) || (pat_mid.failed != 0U) ||
            (pat_high.failed != 0U) || (pat_low.iterations == 0U) ||
            (pat_mid.iterations < 1000U) || (pat_high.iterations < 1000U);
  return failed;
}
