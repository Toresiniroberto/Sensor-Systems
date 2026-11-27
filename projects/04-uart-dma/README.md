# 04 · UART communication with the PC

USART2 is connected to the PC through the ST-LINK virtual COM port (PA2 = TX, PA3 = RX), 115200 baud, 8N1.

## Part A: send data with DMA (`part-a-dma-transmit/`)
- TIM2 interrupt every second builds a string with `snprintf()` and sends it with `HAL_UART_Transmit_DMA()`. The string is a placeholder ("Name, 2000") for the name and year of birth required by the assignment.
- The main loop stays empty.

## Part B: receive commands (`part-b-receive-commands/`)
- The PC sends strings of variable length; `ReceiveToIdle` ends the reception on the IDLE line event.
- "LED ON" / "LED OFF" switch the green LED (PA5). Input is converted to upper case, so commands are accepted regardless of case and line ending.

**Limitations.** A 10-byte buffer splits long messages into several events; the prefix comparison also accepts strings that merely start with a command (e.g. "LED ONX"). The DMA version of the reception was tried but not used, because the behaviour differed with and without the debugger.

**Contents.** `part-a-dma-transmit/`, `part-b-receive-commands/` (Core, CMake files), `report.pdf`.
