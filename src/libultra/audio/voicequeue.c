#include "audio.h"

void QueuePhysicalVoiceForRecycling(ALSynth *synthesizer, ALPhysicalVoice *voice) {
    alUnlink((ALLink *)voice);
    alLink((ALLink *)voice, &synthesizer->pendingVoices);
}

void RecyclePendingPhysicalVoices(ALSynth *synthesizer) {
    ALLink *voice = synthesizer->pendingVoices.next;

    while (voice) {
        alUnlink(voice);
        alLink(voice, &synthesizer->freeVoices);
        voice = synthesizer->pendingVoices.next;
    }
}
