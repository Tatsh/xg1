#include "audio.h"

s32 SelectPhysicalSynthVoiceForPriority(ALSynth *synthesizer,
                                        ALPhysicalVoice **output,
                                        s16 priority) {
    ALPhysicalVoice *voice;
    s32 stolen = 0;

    voice = (ALPhysicalVoice *)synthesizer->pendingVoices.next;
    if (!voice) {
        voice = (ALPhysicalVoice *)synthesizer->freeVoices.next;
    }
    if (voice) {
        *output = voice;
        alUnlink(&voice->link);
        alLink(&voice->link, &synthesizer->allocatedVoices);
    } else {
        voice = (ALPhysicalVoice *)synthesizer->allocatedVoices.next;
        while (voice) {
            if (priority >= voice->virtualVoice->priority && !voice->sampleOffset) {
                *output = voice;
                stolen = 1;
                priority = voice->virtualVoice->priority;
            }
            voice = (ALPhysicalVoice *)voice->link.next;
        }
    }
    return stolen;
}
