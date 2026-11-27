#ifndef INC_SONGS_H_
#define INC_SONGS_H_

#include "notes.h"

// Struttura con la durata espressa in unità di ottavi (1/8)
typedef struct {
    NotePwm note;
    uint8_t duration; // Durata in ottavi (1 = 1/8, 2 = 1/4, 3 = 1/4., 4 = 1/2)
} MelodyNoteEighths;

static const MelodyNoteEighths mySong[] = {
    // Battuta 1-2: "London bridge is"
    
    {NOTE_G4, 3},  // Lon- (semiminima col punto = 3 ottavi)[cite: 1]
    {NOTE_A4, 1},  // don  (croma = 1 ottavo)[cite: 1]
    {NOTE_G4, 2},  // bridge (semiminima = 2 ottavi)[cite: 1]
    {NOTE_F4, 2},  // is   (semiminima = 2 ottavi)[cite: 1]
    
    // Battuta 3-4: "fal-ling down"
    {NOTE_E4, 2},  // fal- (semiminima = 2 ottavi)[cite: 1]
    {NOTE_F4, 2},  // ling (semiminima = 2 ottavi)[cite: 1]
    {NOTE_G4, 4},  // down (minima = 4 ottavi)[cite: 1]
    
    // Battuta 5-6: "fal-ling down"
    {NOTE_D4, 2},  // fal- (semiminima = 2 ottavi)[cite: 1]
    {NOTE_E4, 2},  // ling (semiminima = 2 ottavi)[cite: 1]
    {NOTE_F4, 4},  // down (minima = 4 ottavi)[cite: 1]
    
    // Battuta 7-8: "fal-ling down,"
    {NOTE_E4, 2},  // fal- (semiminima = 2 ottavi)[cite: 1]
    {NOTE_F4, 2},  // ling (semiminima = 2 ottavi)[cite: 1]
    {NOTE_G4, 4},  // down (minima = 4 ottavi)[cite: 1]

    // Battuta 9-10: "London bridge is"
    {NOTE_G4, 3},  // Lon- (semiminima col punto = 3 ottavi)[cite: 1]
    {NOTE_A4, 1},  // don  (croma = 1 ottavo)[cite: 1]
    {NOTE_G4, 2},  // bridge (semiminima = 2 ottavi)[cite: 1]
    {NOTE_F4, 2},  // is   (semiminima = 2 ottavi)[cite: 1]

    // Battuta 11-12: "fal-ling down"
    {NOTE_E4, 2},  // fal- (semiminima = 2 ottavi)[cite: 1]
    {NOTE_F4, 2},  // ling (semiminima = 2 ottavi)[cite: 1]
    {NOTE_G4, 4},  // down (minima = 4 ottavi)[cite: 1]

    // Battuta 13-15: "my fair la-dy"
    {NOTE_D4, 4},  // my   (minima = 4 ottavi)[cite: 1]
    {NOTE_G4, 4},  // fair (minima = 4 ottavi)[cite: 1]
    {NOTE_E4, 2},  // la-  (semiminima = 2 ottavi)[cite: 1]
    {NOTE_C4, 4}   // dy   (minima = 4 ottavi)[cite: 1]
    
};

static const size_t mySongLength = sizeof(mySong) / sizeof(mySong[0]);

#endif /* INC_SONGS_H_ */