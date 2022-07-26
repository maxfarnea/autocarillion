// MAPPING SCALE NOTES TO MIDI

PROGMEM const int NOTE_C0  = 0;
PROGMEM const int NOTE_CS0 = 1;
PROGMEM const int NOTE_D0  = 2;
PROGMEM const int NOTE_DS0 = 3;
PROGMEM const int NOTE_E0  = 4;
PROGMEM const int NOTE_F0  = 5;
PROGMEM const int NOTE_FS0 = 6;
PROGMEM const int NOTE_G0  = 7;
PROGMEM const int NOTE_GS0 = 8;
PROGMEM const int NOTE_A0  = 9;
PROGMEM const int NOTE_AS0 = 10;
PROGMEM const int NOTE_B0  = 11;
PROGMEM const int NOTE_C1  = 12;
PROGMEM const int NOTE_CS1 = 13;
PROGMEM const int NOTE_D1  = 14;
PROGMEM const int NOTE_DS1 = 15;
PROGMEM const int NOTE_E1  = 16;
PROGMEM const int NOTE_F1  = 17;
PROGMEM const int NOTE_FS1 = 18;
PROGMEM const int NOTE_G1  = 19;
PROGMEM const int NOTE_GS1 = 20;
PROGMEM const int NOTE_A1  = 21;
PROGMEM const int NOTE_AS1 = 22;
PROGMEM const int NOTE_B1  = 23;

#define SCALE_SIZE 24 // THE NUMBER OF SCALES THE PROGRAM USES (DEFINED BELOW)
#define TEMPO_SIZE 4  // THE NUMBER OF BPM VALUES THE PROGRAM USES (DEFINED BELOW)

// DEFINE, MODIFY OR REMOVE THE SCALES YOU LIKE, REMEMBER TO ADJUST THE INDEXES TOO
const int scales[SCALE_SIZE][6] = {
  {
    0, NOTE_C0, NOTE_D0, NOTE_E0, NOTE_G0, NOTE_A0    }
  , // C (default)
  {
    0, NOTE_CS0, NOTE_DS0, NOTE_F0, NOTE_GS0, NOTE_AS0    }
  , // C#
  {
    0, NOTE_D0, NOTE_E0, NOTE_FS0, NOTE_A0, NOTE_B0    }
  , // D
  {
    0, NOTE_DS0, NOTE_F0, NOTE_G0, NOTE_AS0, NOTE_C1    }
  , // D#
  {
    0, NOTE_E0, NOTE_FS0, NOTE_GS0, NOTE_B0, NOTE_CS1    }
  ,  // E
  {
    0, NOTE_F0, NOTE_G0, NOTE_A0, NOTE_C1, NOTE_D1    }
  ,  // F
  {
    0, NOTE_FS0, NOTE_GS0, NOTE_AS0, NOTE_CS1, NOTE_DS1    }
  ,  // F#
  {
    0, NOTE_G0, NOTE_A0, NOTE_B0, NOTE_D1, NOTE_E1    }
  ,  // G
  {
    0, NOTE_GS0, NOTE_AS0, NOTE_C1, NOTE_DS1, NOTE_F1    }
  ,  // G#
  {
    0, NOTE_A0, NOTE_B0, NOTE_CS1, NOTE_E1, NOTE_FS1    }
  ,  // A
  {
    0, NOTE_AS0, NOTE_C1, NOTE_D1, NOTE_F1, NOTE_G1    }
  ,  // A#
  {
    0, NOTE_B0, NOTE_CS1, NOTE_DS1, NOTE_FS1, NOTE_GS1    }
  ,  // B
  {
    0, NOTE_C0, NOTE_DS0, NOTE_E0, NOTE_G0, NOTE_AS0    }
  , // Cm
  {
    0, NOTE_CS0, NOTE_E0, NOTE_FS0, NOTE_GS0, NOTE_B0    }
  , // C#m
  {
    0, NOTE_D0, NOTE_F0, NOTE_G0, NOTE_A0, NOTE_C1    }
  , // Dm
  {
    0, NOTE_DS0, NOTE_FS0, NOTE_GS0, NOTE_AS0, NOTE_CS1    }
  , // D#m
  {
    0, NOTE_E0, NOTE_G0, NOTE_A0, NOTE_B0, NOTE_D1    }
  ,  // Em
  {
    0, NOTE_F0, NOTE_GS0, NOTE_AS0, NOTE_C1, NOTE_DS1    }
  ,  // Fm
  {
    0, NOTE_FS0, NOTE_A0, NOTE_B0, NOTE_CS1, NOTE_E1    }
  ,  // F#m
  {
    0, NOTE_G0, NOTE_AS0, NOTE_C1, NOTE_D1, NOTE_F1    }
  ,  // Gm
  {
    0, NOTE_GS0, NOTE_B0, NOTE_CS1, NOTE_DS1, NOTE_FS1    }
  ,  // G#m
  {
    0, NOTE_A0, NOTE_C1, NOTE_D1, NOTE_E1, NOTE_G1    }
  ,  // Am
  {
    0, NOTE_AS0, NOTE_CS1, NOTE_DS1, NOTE_F1, NOTE_GS1    }
  ,  // A#m
  {
    0, NOTE_B0, NOTE_D1, NOTE_E1, NOTE_FS1, NOTE_A1    }
  ,  // Bm
};

// ADD OR REMOVE THE VALUES YOU LIKE, REMEMBER TO CHANGE THE TEMPO_SIZE CONSTANT TOO
const int tempoMap[TEMPO_SIZE] = {
  60, 90, 120, 180};


