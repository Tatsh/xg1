#include "audio.h"

void alSynSetFXMix(ALSynth *synthesizer, ALVoice *voice, u8 effectMix) {
    ALVoiceUpdate *update;
    s32 mix;

    if (voice->physicalVoice) {
        update = __allocParam();
        if (update) {
            update->sampleTime =
                (s32)((u32)synthesizer->parameterSamples + (u32)voice->physicalVoice->sampleOffset);
            update->type = AL_FILTER_SET_FXAMT;
            mix = effectMix;
            update->payload.effectMix = mix < 0 ? -mix : mix;
            update->next = 0;
            voice->physicalVoice->channelFilter->parameterHandler(
                voice->physicalVoice->channelFilter, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
