#include "n64/libultra/include/audio.h"

void ClearAudioSynthPlayers(ALSynth *synthesizer) {
    synthesizer->head = 0;
}
