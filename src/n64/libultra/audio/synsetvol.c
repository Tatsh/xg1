#include "audio.h"

void alSynSetVol(ALSynth *synthesizer, ALVoice *voice, s16 volume, s32 rampMicroseconds) {
    ALVoiceUpdate *update;

    if (voice->physicalVoice) {
        update = __allocParam();
        if (update) {
            update->sampleTime =
                (s32)((u32)synthesizer->parameterSamples + (u32)voice->physicalVoice->sampleOffset);
            update->type = AL_FILTER_SET_VOLUME;
            update->payload.volumeRamp.volume = volume;
            update->payload.volumeRamp.rampSamples = _timeToSamples(synthesizer, rampMicroseconds);
            update->next = 0;
            voice->physicalVoice->channelFilter->parameterHandler(
                voice->physicalVoice->channelFilter, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
