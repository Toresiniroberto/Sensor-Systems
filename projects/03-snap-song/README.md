# 03 · Song played on a finger snap

**Goal.** Play a song through the on-board speaker every time the user snaps their fingers, without blocking the CPU.

**Hardware.** Speaker net `PWM_SPKR` reaches **PA9** = TIM1_CH2. The microphone is on PA8 (EXTI), as in project 02.

**Implementation**
- TIM1 channel 2 generates the PWM tone (prescaler 100-1); the note frequency is changed note by note.
- A timer interrupt advances the sequence, so note durations are accurate and no `HAL_Delay` is used.
- Notes and melody are defined in `songs.h` and `notes.h`.
- The snap handler reuses the 10 ms debouncing of project 02. EXTI has a lower priority than the timer, and a snap during playback does not restart the song.

**Result.** One snap starts the song, which plays all notes with correct relative durations and stops by itself; extra snaps during playback are ignored.

**Contents.** `firmware/` (Core, `.ioc`, CMake files), `report.pdf`.
