# STM32N6xx tools

- `gen_rcc.py`: writes `os/hal/ports/STM32/STM32N6xx/stm32_rcc.h`. Run it
  from the repository root (`python3 tools/n6/gen_rcc.py`) after adding a
  bus or a peripheral to the tables at its top; do not edit the header by
  hand. Bit names must exist in `os/common/ext/ST/STM32N6xx/stm32n657xx.h`
  (`RCC_<bus>ENR<n>_<name>EN` and `RCC_<bus>RSTR<n>_<name>RST`).
