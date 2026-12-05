# RT on Cortex-M55 under QEMU (mps3-an547)

Runs the ChibiOS RT and OSLIB test suites, plus an FPU context-switch check, on QEMU's `mps3-an547` machine (Cortex-M55). Tests the ARMv8-M kernel ports for the STM32N6 port of ArduPilot before hardware exists. No HAL: SysTick drives the kernel tick, output and exit status go through semihosting.

## Run

```
make                       # ARMv8-M-ML-ALT port (default)
make CHPORT=ARMv8-M-ML-TZ  # in-tree TZ port
make run                   # build and run; QEMU exit status 0 = all passed
```

Kernel debug options as ArduPilot uses them (pass them to C and assembler, and turn smart build off so `chstats.c` is compiled):

```
DBG="-DCH_DBG_STATISTICS=TRUE -DCH_DBG_SYSTEM_STATE_CHECK=TRUE -DCH_DBG_ENABLE_CHECKS=TRUE -DCH_DBG_ENABLE_ASSERTS=TRUE -DCH_DBG_ENABLE_STACK_CHECK=TRUE"
make USE_SMART_BUILD=no BUILDDIR=./build-dbg UDEFS="$DBG" UADEFS="$DBG"
```

ArduPilot's configuration also adds `-DPORT_ENABLE_THREAD_PSPLIM=FALSE -DPORT_USE_FPU_FAST_SWITCHING=1`: no hardware stack limit, a software check at each switch instead. With that and `CH_DBG_ENABLE_STACK_CHECK`, the demo also overflows a thread's stack on purpose and expects the non-fatal `CH_CFG_STACK_OVERFLOW_HOOK` (counted in `main.c`) on both the preemption and the voluntary switch path, and no false report during the suites.

Needs `arm-none-eabi-gcc` with Cortex-M55 support (GCC 10+) and `qemu-system-arm` (Homebrew `qemu`). Debug with `-s` added to the QEMU line and `arm-none-eabi-gdb -ex "target remote :1234"`; a kernel halt reason is in `ch0.dbg.panic_msg`.

## Layout

- `device/`: minimal CMSIS device header, `cmparams.h` (3 priority bits) and linker script. Code in ITCM 0x10000000, data in DTCM 0x30000000 (secure aliases, plain RAM in QEMU). CMSIS core headers from `os/common/ext/ARM/CMSIS-5.9`.
- `cfg/hal.h`: stand-in for the HAL, only what the test framework uses.

## Results (2026-12-04, QEMU 11.1.4, GCC 15.3.1, `-mcpu=cortex-m55+nomve`)

| Port | Options | Result |
|---|---|---|
| ARMv8-M-ML-TZ | default | pass |
| ARMv8-M-ML-TZ | debug options, C only | halts "SV#4" at the first context switch (`__dbg_check_lock` with the kernel locked) |
| ARMv8-M-ML-TZ | `CH_DBG_STATISTICS` in C and assembler | link error: `_stats_stop_measure_crit_thd` typo in `chcoreasm.S` |
| ARMv8-M-ML-ALT | default (FPU fast switching 3) | pass |
| ARMv8-M-ML-ALT | debug options + FILL_THREADS | pass |
| ARMv8-M-ML-ALT | debug options, `PORT_USE_FPU_FAST_SWITCHING=1` | pass |
| ARMv8-M-ML-ALT | ArduPilot configuration (debug options, FPU mode 1, `PORT_ENABLE_THREAD_PSPLIM=FALSE`) | pass, overflow hook fires once per path |

With the ALT port the demo also runs a PMSAv8 MPU test (`main.c`, one OK/FAILED line per check, part of the result). It programs region 12 (non-cacheable normal memory over a 64-byte buffer, MAIR0 attribute 2 as ALT defines it) and region 13 (privileged read-only, execute-never, over a 32-byte buffer) after `chSysInit`, enables the MPU with `PRIVDEFENA`, and keeps both active during the RT/OSLIB suites. After the suites it checks: `TYPE.DREGION` and region 12 read back through RNR/RBAR/RLAR (region 4 unchanged), regions and CTRL unchanged, buffer access, a `str` and a `str.w` store to the read-only buffer (each must raise MemManage, not HardFault: `mpuEnable` sets MEMFAULTENA; the test handler records MMFSR/MMFAR and skips the 2 or 4 byte instruction), and `mpuDisable` (CTRL 0, MEMFAULTENA clear, store then succeeds). The TZ port has no `mpu_v8m.h`: the test is skipped there. `cmparams.h` says 16 MPU regions, as the STM32N6 has.

Results of the MPU test (2026-12-04, QEMU 11.1.4, GCC 15.3.1, no warnings, suites pass, exit status 0): `TYPE.DREGION` = 16, SEPARATE = 0; MemManage MMFSR = 0x82 (DACCVIOL | MMARVALID), MMFAR = the buffer address, HFSR = 0.

| Port | Options | MPU test |
|---|---|---|
| ARMv8-M-ML-ALT | default (`PORT_MPU_INITIALIZE` TRUE, the port sets MAIR and enables the MPU) | pass |
| ARMv8-M-ML-ALT | ArduPilot configuration | pass |
| ARMv8-M-ML-ALT | ArduPilot configuration + `PORT_MPU_INITIALIZE=FALSE` (MPU programmed only by the demo) | pass |
| ARMv8-M-ML-TZ | default | test skipped, suites pass |

A negative run (MEMFAULTENA cleared by hand after `mpuEnable`) ended in the HardFault report with HFSR 0x40000000 (FORCED) and MMFSR 0x82, as expected.

QEMU does not model caches, so the non-cacheable attribute is programmed and read back but its effect is not tested; the execute-never bit is read back but no instruction fetch from the read-only region is attempted; unprivileged access is not tested.

The Makefile sets `CRT0_FPDSCR_INIT=0x00040000` (LTPSIZE=4, required on Armv8.1-M); the ALT port does the same itself for `CORTEX_MODEL 55`.

QEMU limits: it reads FPDSCR.LTPSIZE as 4 even after software writes 0, so a wrong LTPSIZE cannot be seen here; no caches or real timing are modelled.
