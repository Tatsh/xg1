#include "audio.h"

void alSynFreeVoice(ALSynth *synthesizer, ALVoice *voice) {
    ALVoiceUpdate *update;

    if (voice->physicalVoice) {
        if (voice->physicalVoice->sampleOffset) {
            update = __allocParam();
            if (!update) {
                return;
            }
            update->sampleTime =
                (s32)((u32)synthesizer->parameterSamples + (u32)voice->physicalVoice->sampleOffset);
            update->type = AL_FILTER_FREE_VOICE;
            update->payload.physicalVoice = voice->physicalVoice;
            voice->physicalVoice->channelFilter->parameterHandler(
                voice->physicalVoice->channelFilter, AL_FILTER_ADD_UPDATE, update);
        } else {
            _freePVoice(synthesizer, voice->physicalVoice);
        }
        voice->physicalVoice = 0;
    }
}
