#include "audio.h"

void alClose(ALSynth *synthesizer) {
    if (g_pAudioDriver) {
        ClearAudioSynthPlayers(synthesizer);
        g_pAudioDriver = 0;
    }
}
