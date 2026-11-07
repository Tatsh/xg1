#include "audio.h"

void alSynSetPitch(ALSynth *synthesizer, ALVoice *voice, f32 pitchMultiplier) {
    ALVoiceUpdate *update;

    if (voice->physicalVoice) {
        update = __allocParam();
        if (update) {
            update->sampleTime =
                (s32)((u32)synthesizer->parameterSamples + (u32)voice->physicalVoice->sampleOffset);
            update->type = AL_FILTER_SET_PITCH;
            update->payload.pitch = pitchMultiplier;
            update->next = 0;
            voice->physicalVoice->channelFilter->parameterHandler(
                voice->physicalVoice->channelFilter, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
