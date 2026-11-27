# 05 · 16x2 character LCD

The LCD is driven in 4-bit mode: RS on PB2, E on PB1, D4 to D7 on PB12 to PB15, backlight on PA4. The `PMDB16_LCD` library provided by the course handles the low-level protocol.

## Part A: scrolling text (`part-a-scrolling-text/`)
- A 1 Hz TIM2 interrupt scrolls a list of five names (placeholders here) through the two rows like a two-stage shift register, restarting after the last one.
- Only pointers are moved, no characters are copied.

## Part B: string from the PC (`part-b-uart-to-lcd/`)
- A string of any length sent over USART2 is received with `ReceiveToIdle` in DMA mode and shown on the first row.

**Limitations.** LCD writes happen inside the timer callback (a few hundred microseconds to about a millisecond): fine at 1 Hz, but a flag handled in the main loop would be better for tighter timing. Strings longer than 16 characters are not shown entirely.

**Contents.** `part-a-scrolling-text/`, `part-b-uart-to-lcd/` (Core, `.ioc`), `report.pdf`.
