# 08 · I2C temperature sensor (LM75 / LM75B)

**Goal.** Read the board temperature at full resolution over I2C and send it to the PC every second.

**Hardware.** Sensor SCL/SDA on **PB8** (I2C1_SCL) and **PB9** (I2C1_SDA). The boards come from different batches and mount either the LM75 (9-bit) or the LM75B (11-bit).

**Implementation**
- TIM2 interrupt at 1 Hz triggers the read; both the MSByte and the LSByte of the temperature register are read and converted to °C with three decimals.
- The conversion is written so that the **same firmware works on both sensors**, without selecting the type.

**Result.** With the same firmware the LM75B changes in steps of 0.125 °C and the LM75 in steps of 0.5 °C, as expected. A finger close to the sensor and the airflow of a PC fan produced the expected temperature changes.

**Limitations.** I2C read and UART transmission are blocking calls inside the timer callback (a few ms): acceptable at 1 Hz, but the I2C transfer could be made non-blocking.

**Contents.** `firmware/` (Core, `.ioc`), `report.pdf`.
