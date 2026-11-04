#include "audio.h"

void alSynStartVoiceParams(ALSynth *synthesizer,
                           ALVoice *voice,
                           ALWaveTable *waveTable,
                           f32 pitch,
                           s16 volume,
                           u8 pan,
                           u8 effectMix,
                           s32 microseconds) {
    ALVoiceUpdate *update;

    if (voice->physicalVoice) {
        update = __allocParam();
        if (update) {
            if (effectMix < 0) {
                effectMix = -effectMix;
            }
            update->sampleTime =
                (s32)((u32)synthesizer->parameterSamples + (u32)voice->physicalVoice->sampleOffset);
            update->next = 0;
            update->type = AL_FILTER_START_VOICE_ALT;
            update->unityPitch = voice->unityPitch;
            update->payload.start.pan = pan;
            update->payload.start.volume = volume;
            update->payload.start.effectMix = effectMix;
            update->payload.start.pitch = pitch;
            update->payload.start.rampSamples = _timeToSamples(synthesizer, microseconds);
            update->payload.start.waveTable = waveTable;
            voice->physicalVoice->channelFilter->parameterHandler(
                voice->physicalVoice->channelFilter, AL_FILTER_ADD_UPDATE, update);
        }
    }
}
