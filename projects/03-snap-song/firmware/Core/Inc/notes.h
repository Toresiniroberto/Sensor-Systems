#ifndef INC_NOTES_H_
#define INC_NOTES_H_

#include <stdint.h>
#include <stddef.h>

// Struttura con i parametri PWM di una specifica nota
typedef struct {
    uint16_t frequency; // Frequenza in Hz (0 = pausa)
    uint32_t period;    // Valore registro ARR (Period)
    uint32_t pulse;     // Valore registro CCR (Pulse / Duty Cycle 50%)
} NotePwm;

// Struttura della nota all'interno di una melodia
typedef struct {
    NotePwm note;       // Parametri PWM della nota
    uint16_t duration;  // Durata in ms
} MelodyNote;

// --- Tabella delle note (Clock = 84 MHz, Prescaler = 100-1) ---
#define NOTE_PAUSE ((NotePwm){  0,    0,    0})
#define NOTE_C4    ((NotePwm){262, 3206, 1603}) // DO4
#define NOTE_CS4   ((NotePwm){277, 3032, 1516}) // DO#4
#define NOTE_D4    ((NotePwm){294, 2857, 1429}) // RE4
#define NOTE_DS4   ((NotePwm){311, 2701, 1350}) // RE#4
#define NOTE_E4    ((NotePwm){330, 2545, 1273}) // MI4
#define NOTE_F4    ((NotePwm){349, 2407, 1203}) // FA4
#define NOTE_FS4   ((NotePwm){370, 2270, 1135}) // FA#4
#define NOTE_G4    ((NotePwm){392, 2143, 1071}) // SOL4
#define NOTE_GS4   ((NotePwm){415, 2024, 1012}) // SOL#4
#define NOTE_A4    ((NotePwm){440, 1909,  955}) // LA4
#define NOTE_AS4   ((NotePwm){466, 1803,  901}) // LA#4
#define NOTE_B4    ((NotePwm){494, 1700,  850}) // SI4

#endif /* INC_NOTES_H_ */