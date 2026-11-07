#include "audio.h"

void alSynSetPriority(ALSynth *synthesizer, ALVoice *voice, s16 priority) {
    voice->priority = priority;
}
