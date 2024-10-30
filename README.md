### AUTO CARILLION

This Arduino based project is a stocastic melody generator I'm realizing for my newborn daughter.

#### SPECIFICATIONS

The carillion has two voices (bass and melody) randomly generated from a pentatonic scale.

The sequence counts four 4/4 beats.

The bass moves on 1/4 notes and consist of 2 measures repeated twice.

The melody plays 1/8 notes and pauses, for the all 4 measures length. Melody plays at least one octave over the bass.

On the first measure tha bass plays alone, melody plays from the second measure based on a random choice.

Every four measures, the software chooses if geneate a new sequence for bass, melody or both of them.

Pressing a button invokes an interrupt that reset the generator with a new tempo and scale.

The pentatonic scales are 24, 12 major and 12 minor.

The bpm can assume a value from: 60, 90, 120, 180.

When starting software, the random generator is initializated with a seed taken from analog input 0. In not connected, the seed would be a random noise values, otherwise you can set seed value using a pot.

A software switch, set when building, adds a further variation level, allowing a momentary semitone alteration of a melody note (the same grade of the previous or following scale will be played).

Randomness is not uniform, but you can tune it giving a weight for some events. So the scale and bpm choice is uniform, but the probaility that the melody plays on second measure is 75%, that the semitone alteration occours (when enabled) is 10%, that a new sequence for bass or melody is generated is 50%. You can set this weight when building.

The generation of sound is made using two PWM outputs connected to a piezo speaker. The software is using the Tone Tone Library by Rogue Robotics Open Source Code:

http://code.google.com/p/rogue-code/wiki/ToneLibraryDocumentation

A digital output can drive a LED, blinking it on tempo frequency.

Three outputs drive an RGB LED, changing color on tempo and note frequency values.

#### EXPERIMENTAL VARIATIONS

* MIDI output instead of internal sound generation.

* Digital output driving solenoids or servos.

* Microtonal approch.


By MaxFarnea
