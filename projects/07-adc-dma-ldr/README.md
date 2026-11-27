# 07 · ADC scan with DMA and LDR

## Part A: scan of three channels (`part-a-adc-scan-dma/`)
- TIM2 TRGO starts, once per second, an ADC1 scan of three channels: potentiometer (IN1), internal temperature sensor and VREFINT.
- DMA writes the three samples to `adc_buf[]`, and the values are sent to the terminal.
- VREFINT stays close to its nominal 1.21 V; the temperature is stable around room temperature.

## Part B: light sensing with an LDR (`part-b-ldr-light-sensor/`)
- The LDR on PA0 (ADC1_IN0) is sampled at 1 kHz (TIM2, 84-1 / 1000-1) and the samples are averaged over one second.
- The average voltage is converted into the LDR resistance and then into an illuminance in lux (approximate law of a generic LDR: LUX = 10 · (100 kΩ / R)^1.25).
- Covering the LDR increases the resistance and lowers the lux value, as expected.

**Limitations.** Conversions assume VDDA = 3.3 V exactly (VREFINT could correct this); the temperature uses typical V25 and slope, so it is accurate to a few degrees; the lux value is only an estimate.

**Contents.** `part-a-adc-scan-dma/`, `part-b-ldr-light-sensor/` (Core, `.ioc`), `report.pdf`.
