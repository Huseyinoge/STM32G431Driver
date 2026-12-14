# STM32G431Driver

Register-level (bare-metal) drivers for the STM32G431RB (NUCLEO-G431RB), written without HAL.

## Drivers

| File | Content |
|---|---|
| `Inc/stm32g431xx.h` | Memory map, register structures, peripheral definitions, interrupt numbers |
| `Inc/RCC.h` | Clock enable / disable macros (GPIO, SYSCFG, SPI) |
| `Inc/GPIO.h`, `Src/GPIO.c` | GPIO init, write, read, toggle, lock |
| `Inc/EXTI.h`, `Src/EXTI.c` | External interrupt line configuration |
| `Inc/NVIC.h`, `Src/NVIC.c` | Interrupt enable / disable / priority |
| `Inc/SPI.h`, `Src/SPI.c` | SPI configuration (init) |

`Src/main.c` contains the test code: the blue button (PC13) toggles LD2 (PA5) through EXTI13, and SPI2 is set up as master on PB13/PB14/PB15.

## Build

Open the project in STM32CubeIDE and build the `Debug` configuration.

## Reference

RM0440 – STM32G4 series reference manual (not included in this repository):
https://www.st.com/resource/en/reference_manual/rm0440-stm32g4-series-advanced-armbased-32bit-mcus-stmicroelectronics.pdf
