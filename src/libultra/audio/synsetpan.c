#include "audio.h"

void alSynSetPan(ALSynth *synthesizer, ALVoice *voice, u8 pan) {
    ALVoiceUpdate *update;

    if (voice->physicalVoice) {
        update = __allocParam();
        if (update) {
            update->sampleTime =
                (s32)((u32)synthesizer->parameterSamples + (u32)voice->physicalVoice->sampleOffset);
            update->type = AL_FILTER_SET_PAN;
            update->payload.pan = pan;
            update->next = 0;
            voice->physicalVoice->channelFilter->parameterHandler(
                voice->physicalVoice->channelFilter, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
