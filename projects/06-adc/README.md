# 06 · ADC acquisition

Measures the potentiometer voltage (PA1 = ADC1_IN1) with ADC1, clocked at 21 MHz with a 480-cycle sampling time (one conversion in about 23.6 µs).

## Part A: interrupt mode (`part-a-adc-interrupt/`)
- A 1 Hz TIM2 interrupt starts the conversion in software; the end-of-conversion interrupt computes the voltage and sends the raw code and the value over USART2 with DMA.

## Part B: timer-triggered (`part-b-adc-timer-trigger/`)
- TIM2 TRGO (update event, 1 Hz) starts the conversion in hardware, with no software latency on the sampling instant.
- The voltage is shown on the LCD with three decimals (top row) and as a bar graph (bottom row, empty at 0 V, full at 3.3 V), and is also sent to the terminal.

**Result.** The code follows the potentiometer from about 0 to 4095 (3.30 V).

**Limitations.** One conversion per reading: 1 LSB is about 0.81 mV, so the third decimal changes with noise; averaging with continuous conversion and DMA would stabilize it. The LCD is updated inside the callback.

**Contents.** `part-a-adc-interrupt/`, `part-b-adc-timer-trigger/` (Core, `.ioc`), `report.pdf`.
