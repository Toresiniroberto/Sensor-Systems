# 02 · Finger-snap detection

**Goal.** Toggle the green LED (LD2) every time the user snaps their fingers.

**Hardware.** Microphone output `SND_IN` is wired to **PA8** (EXTI line 8). The LED is on **PA5** through solder bridge SB42.

**Implementation**
- Interrupt-driven: the CPU stays idle until a rising edge arrives on PA8 (EXTI9_5).
- The microphone chain has only a ~16 Hz high-pass filter, no hardware debouncer, so a single snap produces a burst of edges.
- A 10 ms software guard based on `HAL_GetTick()` keeps exactly one toggle per snap.

**Result.** Without the guard the LED switched several times per snap; with it, each snap gives one toggle and continuous noise has no effect.

**Limitations.** Any sharp, loud sound (a clap, a knock) toggles the LED: it detects impulses, not snaps specifically.

**Contents.** `firmware/` (CubeMX project with CMake files), `report.pdf`.
