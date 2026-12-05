# List of the ChibiOS generic STM32N6xx startup and CMSIS files.
STARTUPSRC = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/crt1.c

STARTUPASM = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/crt0_v8m-ml.S \
             $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/vectors.S

# Cortex-M55 needs the CMSIS 5.9 core headers (core_cm55.h).
STARTUPINC = $(CHIBIOS)/os/common/portability/GCC \
             $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC \
             $(CHIBIOS)/os/common/startup/ARMCMx/devices/STM32N6xx \
             $(CHIBIOS)/os/common/ext/ARM/CMSIS-5.9/Core/Include \
             $(CHIBIOS)/os/common/ext/ST/STM32N6xx

STARTUPLD  = $(CHIBIOS)/os/common/startup/ARMCMx/compilers/GCC/ld

# Armv8.1-M: FPSCR/FPDSCR must start with LTPSIZE=4 (crt0 default is 0).
DADEFS += -DCRT0_FPDSCR_INIT=0x00040000

# TCM enable at reset is not documented for the N6: enable it before any stack use.
DADEFS += -DCRT0_TCM_ENABLE=1

# Shared variables
ALLXASMSRC += $(STARTUPASM)
ALLCSRC    += $(STARTUPSRC)
ALLINC     += $(STARTUPINC)
