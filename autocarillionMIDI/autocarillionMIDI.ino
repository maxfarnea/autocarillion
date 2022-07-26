// Algorhythmic carillion and color organ
// MIDI Version
// by Massimiliano Farnea
// Version 2.0 - 18 November 2017

#include <MIDI.h>
#include "notes.h"

// SETUP CONSTANT VALUES (YOU CAN PLAY WITH THEM)

const boolean enableAlterations = false; // IF TRUE, SOMETIMES A NOTE COULD BE PLAYED A SEMITONE UP OR DOWN
int bass_octave = 2; // the working octave for bass
int voice_octave = 4; // the working octave for melodies
boolean voice_active = false; // if true the melody is active at the beginning of program, otherwise the activation will be a random event
byte midiChannel = 1;

#define FIFTY_FIFTY     50 // CONSTANT FOR 50% PROBABILITY EVENTS
#define ALMOST_VARIABLE 75 // CONSTANT FOR 75% PROBABILITY EVENTS
#define NOT_SO_VARIABLE 10 // CONSTANT FOR 10% PROBABILITY EVENTS


MIDI_CREATE_DEFAULT_INSTANCE();

// HARDWARE SETUP (CHANGE THEM IF YOU USE DIFFERENT CONNECTIONS)

const int irReceiverPin = 2; // randomize button pin

const int redPin = 5; // choose the pin for each of the LEDs
const int greenPin = 3;
const int bluePin = 6;
const int blinkPin = 8;

// set true if RGB LED is common anode type, false if common cathode.
// if you use a common anode type you must also modify the schematic.
const boolean invert = false; 

// PROGRAM VARIABLES AND CONSTANTS (YOU SHOULD NOT CHANGE THEM)

#define SEQ_SIZE 16
#define STOP -1
#define VOLUME 127

int color = 0; // a value from 0 to 255 representing the hue
int R, G, B; // the Red Green and Blue color components

byte note_length = 4;
long note_duration;
int tempNote;
long misure;

int currentBassNote;
int currentVoiceNote;

int scale = 0;
int altScale = 0;
int bpm = 120;

int bassScore[SEQ_SIZE];
int voiceScore[SEQ_SIZE];


// RANDOM FUNCTIONS

int getRandomBassNote() 
{
  return random(1,6);
}

int getRandomNote() 
{
  return random(0,6);
}

boolean getRandomChoice(int trigger) 
{
  int randomValue = random(1,101);
  return (randomValue <= trigger);
}

int getRandomScale() 
{
  return random(0,SCALE_SIZE);
}

int getRandomTempo() 
{
  return random(0,TEMPO_SIZE);
}

// GENERATION FUNCTIONS

void updateBass() 
{
  for (int i=0; i < SEQ_SIZE/2; i++) {
    tempNote = getRandomBassNote();
    bassScore[i] = tempNote;
    bassScore[i+SEQ_SIZE/2] = tempNote;
  }
}

void updateVoice() 
{
  for (int i=0; i < SEQ_SIZE; i++) {
    tempNote = getRandomNote();
    voiceScore[i] = tempNote;
  }
}

void updateSequence()
{
  if (getRandomChoice(FIFTY_FIFTY)) {
    updateBass();
  } 

  if (getRandomChoice(FIFTY_FIFTY)) {
    updateVoice();
  } 

}

// VISUAL FUNCTIONS

void sendToLED(int bassNote, int voiceNote)
{
  int color = (bassNote - 1)*50 + voiceNote*10;
  int brightness = 255; // 255 is maximum brightness
  hueToRGB( color, brightness); // call function to convert hue to RGB
  // write the RGB values to the pins
  analogWrite(redPin, R);
  analogWrite(greenPin, G);
  analogWrite(bluePin, B );
}

void hueToRGB( int hue, int brightness)
{
  unsigned int scaledHue = (hue * 6);
  unsigned int segment = scaledHue / 256; // segment 0 to 5 around the color wheel
  unsigned int segmentOffset = scaledHue - (segment * 256); // position within the segment
  unsigned int complement = 0;
  unsigned int prev = (brightness * ( 255 - segmentOffset)) / 256;
  unsigned int next = (brightness * segmentOffset) / 256;
  if(invert)
  {
    brightness = 255-brightness;
    complement = 255;
    prev = 255-prev;
    next = 255-next;
  }
  switch(segment ) {
  case 0: // red
    R = brightness;
    G = next;
    B = complement;
    break;
  case 1: // yellow
    R = prev;
    G = brightness;
    B = complement;
    break;
  case 2: // green
    R = complement;
    G = brightness;
    B = next;
    break;
  case 3: // cyan
    R = complement;
    G = prev;
    B = brightness;
    break;
  case 4: // blue
    R = next;
    G = complement;
    B = brightness;
    break;
  case 5: // magenta
  default:
    R = brightness;
    G = complement;
    B = prev;
    break;
  }
}

// TONE FUNCTIONS
//currentNote = (p.octave*12)+p.tone+scaleValue;

void playBass(int note) 
{
  if (note == STOP) {
    MIDI.sendNoteOff(currentBassNote,0,midiChannel);
  } 
  else {
    currentBassNote = (bass_octave*12)+scales[scale][note];
    MIDI.sendNoteOn(currentBassNote,VOLUME,midiChannel);
  }
}

void playVoice(int note) 
{
  if (voice_active) {
    if (note == STOP) {
      MIDI.sendNoteOff(currentVoiceNote,0,midiChannel);
    } 
    else {
      if ((enableAlterations) && (getRandomChoice(NOT_SO_VARIABLE))) {
        currentVoiceNote = (voice_octave*12)+scales[altScale][voiceScore[note]];
        MIDI.sendNoteOn(currentVoiceNote,VOLUME,midiChannel);
      } 
      else {
        currentVoiceNote = (voice_octave*12)+scales[scale][voiceScore[note]];
        MIDI.sendNoteOn(currentVoiceNote,VOLUME,midiChannel);
      }
    }
  }
}

// MAIN FUNCTIONS

void changeParameters() {

  scale = getRandomScale();
  if (scale < 12)
    altScale = scale + 1;
  else
    altScale = scale - 1;

  bpm = tempoMap[getRandomTempo()];
  misure = (60 * 1000L / bpm) * 4;
  note_duration = misure / note_length;

}

void setup(void)
{
  MIDI.begin(midiChannel); 
  
  randomSeed(analogRead(0));
  pinMode(blinkPin, OUTPUT);
  pinMode(irReceiverPin, INPUT);
  attachInterrupt(0, changeParameters, FALLING);

  scale = getRandomScale();
  if (scale < 12)
    altScale = scale + 1;
  else
    altScale = scale - 1;

  bpm = tempoMap[getRandomTempo()];
  misure = (60 * 1000L / bpm) * 4;
  note_duration = misure / note_length;

  updateBass();
  updateVoice();
}

void loop(void)
{  
  int voice_note = 0;

  // for every beat of SEQ_SIZE (default 16)
  for (int i=0; i < SEQ_SIZE; i++) {

    // play the bass on every beat (1/4)
    playBass(bassScore[i]);
    digitalWrite(blinkPin, HIGH);

    // play first voice note on beat (1/8)
    playVoice(voice_note);

    sendToLED(bassScore[i],voiceScore[voice_note]);

    delay(note_duration/2); 

    digitalWrite(blinkPin, LOW);

    playVoice(STOP);

    voice_note++;
    if (voice_note >= SEQ_SIZE)
      voice_note = 0;

    // play second voice note on beat (1/8)
    playVoice(voice_note);

    sendToLED(bassScore[i],voiceScore[voice_note]);

    delay(note_duration/2);

    playVoice(STOP);
    playBass(STOP);

    voice_note++;
    if (voice_note >= SEQ_SIZE)
      voice_note = 0;

  }

  // random choice on voice activation.
  if (!voice_active) {
    if (getRandomChoice(ALMOST_VARIABLE))
      voice_active = true;
  }

  updateSequence();

}



