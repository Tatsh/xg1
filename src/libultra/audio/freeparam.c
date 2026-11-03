#include "audio.h"

void FreeSynthParameterUpdate(ALVoiceUpdate *update) {
    ALSynth *synthesizer;

    synthesizer = g_pAudioDriver;
    update->next = synthesizer->freeUpdates;
    synthesizer->freeUpdates = update;
}
