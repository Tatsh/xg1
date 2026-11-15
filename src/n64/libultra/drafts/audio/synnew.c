#include "n64/audioinit.h"

void alSynNew(ALSynth *synthesizer, ALSynConfig *configuration) {
    ALHeap *heap = configuration->heap;
    ALSaveFilter *save;
    ALFilter **sources;
    ALPhysicalVoice *voices;
    ALPhysicalVoice *voice;
    ALVoiceUpdate *updates;
    s32 i;

    synthesizer->head = 0;
    synthesizer->currentSamples = 0;
    synthesizer->parameterSamples = 0;
    synthesizer->maxPhysicalVoices = configuration->maxPVoices;
    synthesizer->outputRate = configuration->outputRate;
    synthesizer->maxOutputSamples = AL_SYNTH_MAX_OUTPUT_SAMPLES;
    synthesizer->dmaFactory = configuration->dmaproc;
    save = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALSaveFilter));
    alSaveNew(save);
    synthesizer->outputFilter = save;
    synthesizer->auxiliaryBus = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALAuxBus));
    synthesizer->auxiliaryBusCount = AL_SYNTH_AUX_BUS_COUNT;
    sources = alHeapDBAlloc(0, 0, heap, configuration->maxPVoices, sizeof(ALFilter *));
    alAuxBusNew(&synthesizer->auxiliaryBus->bus, sources, configuration->maxPVoices);
    synthesizer->mainBus = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALBusFilter));
    sources = alHeapDBAlloc(0, 0, heap, configuration->maxPVoices, sizeof(ALFilter *));
    alMainBusNew(synthesizer->mainBus, sources, configuration->maxPVoices);
    if (configuration->fxType) {
        alSynAllocFX(synthesizer, 0, configuration, heap);
    } else {
        alMainBusParam(
            synthesizer->mainBus, AL_FILTER_ADD_SOURCE, (ALFilter *)synthesizer->auxiliaryBus);
    }
    synthesizer->freeVoices.next = 0;
    synthesizer->freeVoices.previous = 0;
    synthesizer->pendingVoices.next = 0;
    synthesizer->pendingVoices.previous = 0;
    synthesizer->allocatedVoices.next = 0;
    synthesizer->allocatedVoices.previous = 0;
    voices = alHeapDBAlloc(0, 0, heap, configuration->maxPVoices, sizeof(ALPhysicalVoice));
    for (i = 0; i < configuration->maxPVoices; i++) {
        voice = &voices[i];
        alLink(&voice->link, &synthesizer->freeVoices);
        voice->virtualVoice = 0;
        alLoadNew(&voice->decoder, synthesizer->dmaFactory, heap);
        alLoadParam(&voice->decoder, AL_FILTER_SET_SOURCE, 0);
        alResampleNew(&voice->resampler, heap);
        alResampleParam(&voice->resampler, AL_FILTER_SET_SOURCE, &voice->decoder);
        alEnvmixerNew(&voice->envelopeMixer, heap);
        alEnvmixerParam(&voice->envelopeMixer, AL_FILTER_SET_SOURCE, &voice->resampler);
        alAuxBusParam(&synthesizer->auxiliaryBus->bus,
                      AL_FILTER_ADD_SOURCE,
                      (ALFilter *)&voice->envelopeMixer);
        voice->channelFilter = (ALFilter *)&voice->envelopeMixer;
    }
    alSaveParam(save, AL_FILTER_SET_SOURCE, synthesizer->mainBus);
    updates = alHeapDBAlloc(0, 0, heap, configuration->maxUpdates, sizeof(ALVoiceUpdate));
    synthesizer->freeUpdates = 0;
    for (i = 0; i < configuration->maxUpdates; i++) {
        updates->next = synthesizer->freeUpdates;
        synthesizer->freeUpdates = updates;
        updates++;
    }
    synthesizer->heap = heap;
}
