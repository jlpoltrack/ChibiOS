##############################################################################
# RT and OSLIB test suites on QEMU mps3-an547 (Cortex-M55), secure-only.
# Kernel port selectable with CHPORT. No HAL. See README.md.
#

ifeq ($(USE_OPT),)
  USE_OPT = -O2 -ggdb -fomit-frame-pointer -falign-functions=16
endif
ifeq ($(USE_COPT),)
  USE_COPT =
endif
ifeq ($(USE_CPPOPT),)
  USE_CPPOPT = -fno-rtti
endif
ifeq ($(USE_LINK_GC),)
  USE_LINK_GC = yes
endif
ifeq ($(USE_LDOPT),)
  USE_LDOPT =
endif
ifeq ($(USE_LTO),)
  USE_LTO = no
endif
ifeq ($(USE_VERBOSE_COMPILE),)
  USE_VERBOSE_COMPILE = no
endif
ifeq ($(USE_SMART_BUILD),)
  USE_SMART_BUILD = yes
endif

ifeq ($(USE_PROCESS_STACKSIZE),)
  USE_PROCESS_STACKSIZE = 0x800
endif
ifeq ($(USE_EXCEPTIONS_STACKSIZE),)
  USE_EXCEPTIONS_STACKSIZE = 0x800
endif

# Hard float, no -mfpu: the FPU comes from -mcpu. MVE off unless MVE=yes.
ifeq ($(USE_FPU),)
  USE_FPU = hard
endif
ifeq ($(USE_FPU_OPT),)
  USE_FPU_OPT = -mfloat-abi=$(USE_FPU)
endif

PROJECT = ch
# MVE=yes: build everything with Helium and add the MVE context-switch test.
MVE ?= no
ifeq ($(MVE),yes)
  MCU  = cortex-m55
else
  MCU  = cortex-m55+nomve
endif

CHIBIOS  := ../../..
CONFDIR  := ./cfg
BUILDDIR := ./build
DEPDIR   := ./.dep

include $(CHIBIOS)/os/license/license.mk

# Startup files (no device family in ChibiOS: local device/ folder).
STARTUPSRC = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/crt1.c
STARTUPASM = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/crt0_v8m-ml.S \
             $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/vectors.S
STARTUPINC = $(CHIBIOS)/os/common/portability/GCC \
             $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC \
             ./device \
             $(CHIBIOS)/os/common/ext/ARM/CMSIS-5.9/Core/Include
STARTUPLD  = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/ld
ALLXASMSRC += $(STARTUPASM)
ALLCSRC    += $(STARTUPSRC)
ALLINC     += $(STARTUPINC)

include $(CHIBIOS)/os/rt/rt.mk
# Kernel port under test: ARMv8-M-ML-TZ (in-tree) or ARMv8-M-ML-ALT (backport).
CHPORT ?= ARMv8-M-ML-ALT
include $(CHIBIOS)/os/common/ports/$(CHPORT)/compilers/GCC/mk/port.mk
include $(CHIBIOS)/os/test/test.mk
include $(CHIBIOS)/test/rt/rt_test.mk
include $(CHIBIOS)/test/oslib/oslib_test.mk

LDSCRIPT = ./device/an547.ld

CSRC = $(ALLCSRC) $(TESTSRC) main.c
CPPSRC = $(ALLCPPSRC)
ASMSRC = $(ALLASMSRC)
ASMXSRC = $(ALLXASMSRC)
ifeq ($(MVE),yes)
  CSRC += mve_test.c
  ASMXSRC += mve_test_asm.S
endif

INCDIR = $(CONFDIR) $(ALLINC) $(TESTINC)

CWARN = -Wall -Wextra -Wundef -Wstrict-prototypes
CPPWARN = -Wall -Wextra -Wundef

# Kernel debug options can be added from the command line, e.g.
#   make UDEFS="-DCH_DBG_SYSTEM_STATE_CHECK=TRUE"
UDEFS +=
UADEFS +=
UINCDIR =
ULIBDIR =
ULIBS =

# Cortex-M55: FPSCR/FPDSCR start with LTPSIZE=4 (crt0 default is 0).
DADEFS += -DCRT0_FPDSCR_INIT=0x00040000

RULESPATH = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/mk
include $(RULESPATH)/arm-none-eabi.mk
include $(RULESPATH)/rules.mk

# Run the test image in QEMU; exit status 0 = all tests passed.
QEMU = qemu-system-arm
run: all
	$(QEMU) -M mps3-an547 -nographic -semihosting-config enable=on,target=native -kernel $(BUILDDIR)/$(PROJECT).elf
