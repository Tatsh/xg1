#include "audio.h"

void alSynStartVoice(ALSynth *synthesizer, ALVoice *voice, ALWaveTable *waveTable) {
    ALVoiceUpdate *update;

    if (voice->physicalVoice) {
        update = __allocParam();
        if (update) {
            update->sampleTime =
                (s32)((u32)synthesizer->parameterSamples + (u32)voice->physicalVoice->sampleOffset);
            update->type = AL_FILTER_START_VOICE;
            update->payload.waveTable = waveTable;
            update->next = 0;
            update->unityPitch = voice->unityPitch;
            voice->physicalVoice->channelFilter->parameterHandler(
                voice->physicalVoice->channelFilter, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
