# 10 · 5x7 LED matrix (SPI and DMA)

**Goal.** Show characters on the 5x7 LED matrix of the expansion board: the letter "A" and the digit "6", alternating every 4 seconds.

**Implementation**
- The matrix is driven by shift registers loaded through SPI; DMA moves the data from memory, so the CPU only starts each transfer.
- The LEDs cannot all be lit together: the image is built by multiplexing, one column at a time, with a 50 Hz refresh, so the eye sees the whole character.

**Result.** After reset the matrix shows "A" and every 4 s switches to "6" and back.

**Limitations.** The flag that signals the character change is written in the interrupt and read in the main loop, so it should be `volatile` (the Debug build works, optimized builds might not). Each column is on for a fifth of the time, which reduces brightness; a shorter timer period (e.g. 100 Hz refresh) would reduce flicker. USART2 is initialized by the generated code but not used.

**Contents.** `firmware/` (Core, `.ioc`), `report.pdf`.
