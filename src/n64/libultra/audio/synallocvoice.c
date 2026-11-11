#include "n64/libultra/include/audio.h"

enum { AL_SYNTH_STOLEN_VOICE_DELAY = 0x200, AL_SYNTH_STOLEN_VOICE_RAMP_MARGIN = 0x40 };

s32 alSynAllocVoice(ALSynth *synthesizer, ALVoice *voice, ALVoiceConfig *configuration) {
    ALPhysicalVoice *physicalVoice = 0;
    ALFilter *filter;
    ALVoiceUpdate *update;
    s32 stolen;
    s32 parameterSamples;
    s32 stopSampleTime;

    if (!synthesizer->freeUpdates || !synthesizer->freeUpdates->next) {
        return 0;
    }
    stolen =
        SelectPhysicalSynthVoiceForPriority(synthesizer, &physicalVoice, configuration->priority);
    if (physicalVoice) {
        filter = physicalVoice->channelFilter;
        if (stolen) {
            physicalVoice->sampleOffset = AL_SYNTH_STOLEN_VOICE_DELAY;
            physicalVoice->virtualVoice->physicalVoice = 0;
            update = __allocParam();
            parameterSamples = synthesizer->parameterSamples;
            update->type = AL_FILTER_SET_VOLUME;
            update->payload.volumeRamp.volume = 0;
            update->sampleTime = parameterSamples;
            update->payload.volumeRamp.rampSamples =
                physicalVoice->sampleOffset - AL_SYNTH_STOLEN_VOICE_RAMP_MARGIN;
            filter->parameterHandler(filter, AL_FILTER_ADD_UPDATE, update);
            update = __allocParam();
            if (update) {
                stopSampleTime = synthesizer->parameterSamples + physicalVoice->sampleOffset;
                update->type = AL_FILTER_STOP_VOICE;
                update->next = 0;
                update->sampleTime = stopSampleTime;
                filter->parameterHandler(filter, AL_FILTER_ADD_UPDATE, update);
            }
        } else {
            physicalVoice->sampleOffset = 0;
        }
        voice->priority = configuration->priority;
        voice->unityPitch = configuration->unityPitch;
        voice->waveTable = 0;
        voice->effectBus = configuration->effectBus;
        voice->state = 0;
        physicalVoice->virtualVoice = voice;
        voice->physicalVoice = physicalVoice;
    }
    return physicalVoice != 0;
}
