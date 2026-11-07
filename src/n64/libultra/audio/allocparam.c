#include "audio.h"

ALVoiceUpdate *__allocParam(void) {
    ALSynth *synthesizer;
    ALVoiceUpdate *update = 0;

    synthesizer = g_pAudioDriver;
    if (synthesizer->freeUpdates) {
        update = synthesizer->freeUpdates;
        synthesizer->freeUpdates = update->next;
        update->next = 0;
    }
    return update;
}
