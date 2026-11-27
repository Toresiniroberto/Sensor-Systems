# Sensor Systems: STM32 firmware lab projects

Bare-metal firmware for an **STM32 NUCLEO-F401RE** mounted on a course expansion board (microphone, speaker, 16x2 LCD, potentiometer, LDR, temperature sensor, accelerometer, 5x7 LED matrix).
The projects were developed in a group for the *Sensor Systems* course of the M.Sc. in Electronics Engineering at Politecnico di Milano (autumn 2026). Each project comes with a short technical report (PDF) explaining the hardware analysis, the CubeMX configuration, the implementation and the experimental verification.

| # | Project | Peripherals | Report |
|---|---------|-------------|--------|
| 02 | [Finger-snap detection](projects/02-snap-led) | GPIO external interrupt | [PDF](projects/02-snap-led/report.pdf) |
| 03 | [Song played on a finger snap](projects/03-snap-song) | EXTI, TIM1 PWM, TIM2 | [PDF](projects/03-snap-song/report.pdf) |
| 04 | [UART communication with the PC](projects/04-uart-dma) | USART2, DMA, TIM2 | [PDF](projects/04-uart-dma/report.pdf) |
| 05 | [16x2 character LCD](projects/05-lcd) | GPIO, TIM2, USART2 + DMA | [PDF](projects/05-lcd/report.pdf) |
| 06 | [ADC acquisition](projects/06-adc) | ADC1, TIM2 trigger, USART2 DMA, LCD | [PDF](projects/06-adc/report.pdf) |
| 07 | [ADC scan with DMA and LDR](projects/07-adc-dma-ldr) | ADC1 + DMA, TIM2 TRGO | [PDF](projects/07-adc-dma-ldr/report.pdf) |
| 08 | [I2C temperature sensor](projects/08-i2c-temperature) | I2C, TIM2, USART2 | [PDF](projects/08-i2c-temperature/report.pdf) |
| 09 | [I2C accelerometer](projects/09-i2c-accelerometer) | I2C interrupt + DMA, USART2 | [PDF](projects/09-i2c-accelerometer/report.pdf) |
| 10 | [5x7 LED matrix](projects/10-spi-led-matrix) | SPI + DMA, timer refresh | [PDF](projects/10-spi-led-matrix/report.pdf) |

Numbering follows the course assignments. Projects 04 to 07 have two parts (`part-a-*`, `part-b-*`).

## Common design choices
- Interrupt- and DMA-driven firmware: no `HAL_Delay`, the main loop is kept free.
- TIM2 as 1 Hz time base (84 MHz / (8400 x 10000)) in most projects.
- Debug output on the ST-LINK virtual COM port (USART2, 115200 baud, 8N1).

## Repository layout
```
projects/NN-name/
  README.md        goal, hardware, implementation notes, results
  report.pdf       technical report
  firmware/        STM32CubeMX project: Core/ (user code), .ioc
  part-a-*/, part-b-*/  same content, one per part, for two-part projects
```
The ST HAL and CMSIS drivers (`Drivers/`) are not versioned.

## Build
1. Open the `.ioc` file in STM32CubeMX.
2. Generate the code with the **CMake** toolchain: this recreates `Drivers/` and the build files. Existing user code in `Core/` is preserved.
3. Projects 05 and 06b also need `PMDB16_LCD.c/.h` (already in `Core/`) listed in the CMake target sources and include directories.
4. Build and flash with CMake + `arm-none-eabi-gcc` (e.g. from VS Code) or STM32CubeIDE.

Projects 02 to 04 already include their CMake files.

## Notes
- `PMDB16_LCD.c/.h` is the LCD library provided by the course; it is not original work.
- Strings that identified people (names, year of birth) in the original assignments were replaced by placeholders.
- STM32 HAL/CMSIS code belongs to STMicroelectronics and Arm under their respective licenses.
