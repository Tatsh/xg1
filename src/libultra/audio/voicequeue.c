#include "audio.h"

void _freePVoice(ALSynth *synthesizer, ALPhysicalVoice *voice) {
    alUnlink(&voice->link);
    alLink(&voice->link, &synthesizer->pendingVoices);
}

void _collectPVoices(ALSynth *synthesizer) {
    ALLink *voice = synthesizer->pendingVoices.next;

    while (voice) {
        alUnlink(voice);
        alLink(voice, &synthesizer->freeVoices);
        voice = synthesizer->pendingVoices.next;
    }
}
