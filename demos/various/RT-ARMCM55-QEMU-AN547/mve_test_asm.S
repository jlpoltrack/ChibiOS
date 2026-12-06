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

/* MVE register loops for mve_test.c. struct mve_pattern layout: q0..q7
   initial values (16 bytes each, offset 0), q7 expected after the VPT block
   (offset 128), P0 value (144), iterations done (148), failed check (152).*/

/* Assembled with -mcpu=cortex-m55 (MVE=yes in the Makefile).*/
        .syntax unified
        .thumb
        .text

        .equ    PAT_Q7_EXPECTED, 128
        .equ    PAT_P0, 144
        .equ    PAT_ITERATIONS, 148
        .equ    PAT_FAILED, 152

/* Compares the four lanes of \qreg (stored to 16 bytes reserved at [sp])
   with the words at [r0, #\off], sets r12 to \code and branches to 90f on a
   mismatch. Uses r2-r5.*/
        .macro  CHECKQ qreg, off, code
        mov     r12, #\code
        vstrw.32 \qreg, [sp]
        ldrd    r2, r3, [sp]
        ldrd    r4, r5, [r0, #\off]
        cmp     r2, r4
        bne     90f
        cmp     r3, r5
        bne     90f
        ldrd    r2, r3, [sp, #8]
        ldrd    r4, r5, [r0, #\off + 8]
        cmp     r2, r4
        bne     90f
        cmp     r3, r5
        bne     90f
        .endm

        .macro  LOADQ
        vldrw.u32 q0, [r0, #0]
        vldrw.u32 q1, [r0, #16]
        vldrw.u32 q2, [r0, #32]
        vldrw.u32 q3, [r0, #48]
        vldrw.u32 q4, [r0, #64]
        vldrw.u32 q5, [r0, #80]
        vldrw.u32 q6, [r0, #96]
        vldrw.u32 q7, [r0, #112]
        .endm

/* uint32_t mve_spin_check(struct mve_pattern *p, volatile uint32_t *stop)
   Holds q0-q7 and P0, runs a four-instruction VPT block each loop and checks
   every register, until *stop is nonzero. Returns 0 or the failed check:
   1-8 for q0-q7, 9 for P0.*/
        .global mve_spin_check
        .global mve_vpt_start
        .global mve_vpt_end
        .type   mve_spin_check, %function
        .thumb_func
mve_spin_check:
        push    {r4-r9, lr}
        vpush   {d8-d15}
        sub     sp, sp, #16
        LOADQ
        ldr     r8, [r0, #PAT_P0]
        movs    r9, #0
1:      vldrw.u32 q7, [r0, #112]
        vmsr    p0, r8
        vpstttt
mve_vpt_start:
        vaddt.i32 q7, q6, q5
        vaddt.i32 q7, q7, q5
        vaddt.i32 q7, q7, q5
        vaddt.i32 q7, q7, q5
mve_vpt_end:
        CHECKQ  q0, 0, 1
        CHECKQ  q1, 16, 2
        CHECKQ  q2, 32, 3
        CHECKQ  q3, 48, 4
        CHECKQ  q4, 64, 5
        CHECKQ  q5, 80, 6
        CHECKQ  q6, 96, 7
        CHECKQ  q7, PAT_Q7_EXPECTED, 8
        mov     r12, #9
        vmrs    r2, p0
        cmp     r2, r8
        bne     90f
        adds    r9, r9, #1
        ldr     r2, [r1]
        cmp     r2, #0
        beq     1b
        movs    r12, #0
90:     str     r9, [r0, #PAT_ITERATIONS]
        str     r12, [r0, #PAT_FAILED]
        mov     r0, r12
        add     sp, sp, #16
        vpop    {d8-d15}
        pop     {r4-r9, pc}
        .size   mve_spin_check, . - mve_spin_check

/* uint32_t mve_sleep_check(struct mve_pattern *p, volatile uint32_t *stop)
   Loads q0-q7 and P0, sleeps one tick (a voluntary switch), checks q4-q7
   (callee-saved, AAPCS), until *stop is nonzero. Returns 0 or 5-8.*/
        .global mve_sleep_check
        .type   mve_sleep_check, %function
        .thumb_func
mve_sleep_check:
        push    {r4-r10, lr}
        vpush   {d8-d15}
        sub     sp, sp, #16
        mov     r10, r0
        mov     r8, r1
        movs    r9, #0
1:      mov     r0, r10
        LOADQ
        ldr     r2, [r0, #PAT_P0]
        vmsr    p0, r2
        movs    r0, #1
        bl      chThdSleep
        mov     r0, r10
        CHECKQ  q4, 64, 5
        CHECKQ  q5, 80, 6
        CHECKQ  q6, 96, 7
        CHECKQ  q7, 112, 8
        adds    r9, r9, #1
        ldr     r2, [r8]
        cmp     r2, #0
        beq     1b
        movs    r12, #0
90:     mov     r0, r10
        str     r9, [r0, #PAT_ITERATIONS]
        str     r12, [r0, #PAT_FAILED]
        mov     r0, r12
        add     sp, sp, #16
        vpop    {d8-d15}
        pop     {r4-r10, pc}
        .size   mve_sleep_check, . - mve_sleep_check

/* uint32_t mve_probe_vpt(void): fills q0 with ones by VFP moves (not
   predicated), then zeroes it with one MVE VDUP, which a VPT block left open
   in VPR would predicate. Returns the OR of q0's lanes: 0 = no VPT block.
   Reading VPR with VMRS does not show it on QEMU 11.1.4 (reads 0).*/
        .global mve_probe_vpt
        .type   mve_probe_vpt, %function
        .thumb_func
mve_probe_vpt:
        movs    r1, #0
        mvn     r2, #0
        vmov    d0, r2, r2
        vmov    d1, r2, r2
        vdup.32 q0, r1
        vmov    r0, r1, d0
        vmov    r2, r3, d1
        orrs    r0, r0, r1
        orrs    r0, r0, r2
        orrs    r0, r0, r3
        bx      lr
        .size   mve_probe_vpt, . - mve_probe_vpt
