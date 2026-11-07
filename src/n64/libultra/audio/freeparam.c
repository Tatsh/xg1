#include "audio.h"

void __freeParam(ALVoiceUpdate *update) {
    ALSynth *synthesizer;

    synthesizer = g_pAudioDriver;
    update->next = synthesizer->freeUpdates;
    synthesizer->freeUpdates = update;
}
