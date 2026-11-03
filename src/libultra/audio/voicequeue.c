#include "audio.h"

void QueuePhysicalVoiceForRecycling(ALSynth *synthesizer, ALPhysicalVoice *voice) {
    alUnlink((ALLink *)voice);
    alLink((ALLink *)voice, &synthesizer->pendingVoices);
}
