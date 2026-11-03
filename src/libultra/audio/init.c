#include "audio.h"

void alInit(ALSynth *synthesizer, ALSynthConfig *configuration) {
    if (!g_pAudioDriver) {
        g_pAudioDriver = synthesizer;
        alSynNew(synthesizer, configuration);
    }
}
