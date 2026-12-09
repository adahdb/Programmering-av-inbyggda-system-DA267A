#include "notes.h"
#include <math.h>
#include <string.h>

// The 12 notes, starting from A
static const char *names[12] = {"A", "A#", "B", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#"};

void freq2note(float freq, char *stringbuff) {
    if (freq <= 0) {
        strcpy(stringbuff, "-");
        return;
    }
    // number of semitones from A4 (440 Hz), rounded to the nearest note
    int n = (int)round(12 * log2(freq / 440.0));
    // n can be negative, so make the index 0-11
    int index = ((n % 12) + 12) % 12;
    strcpy(stringbuff, names[index]);
}
