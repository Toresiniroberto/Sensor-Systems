# 09 · I2C accelerometer

**Goal.** Read the acceleration on three axes every second and send it to the PC, using interrupts and DMA instead of blocking functions. Output format: `X: +0.05 g`.

**Implementation**
- The boards can mount two accelerometers (LIS2DE or LIS2DW): the firmware first detects which one is present and then configures it.
- The project starts from project 08 (TIM2 at 1 Hz, USART2 with DMA, float printing enabled with `-u _printf_float`).

**Result.** With the board flat, X and Y are close to 0 g and Z close to 1 g; tilting the board changes the values and their signs as expected.

**Limitations.** The LIS2DE gives 8 bits per axis, so the second decimal moves in steps of about 0.02 g. Configuration writes are not checked for errors.

**Contents.** `firmware/` (Core, `.ioc`), `report.pdf`.
