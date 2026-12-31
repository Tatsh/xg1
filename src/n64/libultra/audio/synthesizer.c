#include "n64/audio/audioinit.h"
#include "n64/libultra/include/audioframe.h"

#define AUDIO_FRAME_MICROSECONDS_PER_SECOND 1000000.0
#define AUDIO_FRAME_SAMPLE_ROUNDING_BIAS 0.5

enum { AUDIO_FRAME_SAMPLE_ALIGNMENT = 16, AUDIO_FRAME_MAX_PLAYER_DISTANCE = 0x7fffffff };

static s32 _timeToSamplesNoRound(ALSynth *synthesizer, s32 microseconds);
static s32 __nextSampleTime(ALSynth *synthesizer, ALPlayer **selected);

void alSynNew(ALSynth *synthesizer, ALSynConfig *configuration) {
    ALHeap *heap = configuration->heap;
    ALBusFilter *mainBus;
    ALAuxBus *auxiliaryBus;
    ALFilter **auxiliarySources;
    ALPhysicalVoice *voices;
    ALPhysicalVoice *voice;
    ALSaveFilter *save;
    ALVoiceUpdate *updates;
    s32 i;
    ALFilter **mainSources;

    synthesizer->head = 0;
    synthesizer->maxPhysicalVoices = configuration->maxPVoices;
    synthesizer->currentSamples = 0;
    synthesizer->parameterSamples = 0;
    synthesizer->outputRate = configuration->outputRate;
    synthesizer->maxOutputSamples = AL_SYNTH_MAX_OUTPUT_SAMPLES;
    synthesizer->dmaFactory = configuration->dmaproc;
    save = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALSaveFilter));
    alSaveNew(save);
    synthesizer->outputFilter = save;
    auxiliaryBus = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALAuxBus));
    synthesizer->auxiliaryBus = auxiliaryBus;
    synthesizer->auxiliaryBusCount = AL_SYNTH_AUX_BUS_COUNT;
    auxiliarySources = alHeapDBAlloc(0, 0, heap, configuration->maxPVoices, sizeof(ALFilter *));
    alAuxBusNew(&synthesizer->auxiliaryBus->bus, auxiliarySources, configuration->maxPVoices);
    mainBus = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALBusFilter));
    synthesizer->mainBus = mainBus;
    mainSources = alHeapDBAlloc(0, 0, heap, configuration->maxPVoices, sizeof(ALFilter *));
    alMainBusNew(synthesizer->mainBus, mainSources, configuration->maxPVoices);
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

Acmd *alAudioFrame(Acmd *commands, s32 *commandCount, s16 *output, s32 sampleCount) {
    ALPlayer *player;
    ALFilter *filter;
    ALSynth *synthesizer = g_pAudioDriver;
    s16 outputDmem = 0;
    Acmd *cursor = commands;
    s32 count;
    s16 *destination = output;

    if (!synthesizer->head) {
        *commandCount = 0;
        return commands;
    }
    for (synthesizer->parameterSamples = __nextSampleTime(synthesizer, &player);
         (s32)((u32)synthesizer->parameterSamples - (u32)synthesizer->currentSamples) < sampleCount;
         synthesizer->parameterSamples = __nextSampleTime(synthesizer, &player)) {
        synthesizer->parameterSamples &= ~(AUDIO_FRAME_SAMPLE_ALIGNMENT - 1);
        player->sampleTime += (u32)_timeToSamplesNoRound(synthesizer, player->handler(player));
    }
    synthesizer->parameterSamples &= ~(AUDIO_FRAME_SAMPLE_ALIGNMENT - 1);
    while (sampleCount > 0) {
        Acmd *segment;
        Acmd *blockCommands;
        ALSaveFilter *outputFilter;

        count = synthesizer->maxOutputSamples < sampleCount ? synthesizer->maxOutputSamples :
                                                              sampleCount;
        segment = cursor;
        segment->words.w0 = (u32)A_SEGMENT << 24;
        segment->words.w1 = 0;
        blockCommands = segment + 1;
        outputFilter = synthesizer->outputFilter;
        filter = &outputFilter->filter;
        filter->parameterHandler(filter, AL_FILTER_SET_DRAM, destination);
        cursor = filter->pullHandler(
            filter, &outputDmem, count, synthesizer->currentSamples, blockCommands);
        sampleCount -= count;
        destination += count * 2;
        synthesizer->currentSamples = (s32)((u32)synthesizer->currentSamples + (u32)count);
    }
    *commandCount = cursor - commands;
    _collectPVoices(synthesizer);
    return cursor;
}

ALVoiceUpdate *__allocParam(void) {
    ALSynth *synthesizer;
    ALVoiceUpdate *update = 0;

    synthesizer = g_pAudioDriver;
    if (synthesizer->freeUpdates) {
        update = synthesizer->freeUpdates;
        synthesizer->freeUpdates = update->next;
        update->next = 0;
    }
    return update;
}

void __freeParam(ALVoiceUpdate *update) {
    ALSynth *synthesizer;

    synthesizer = g_pAudioDriver;
    update->next = synthesizer->freeUpdates;
    synthesizer->freeUpdates = update;
}

void _collectPVoices(ALSynth *synthesizer) {
    ALLink *voice = synthesizer->pendingVoices.next;

    while (voice) {
        alUnlink(voice);
        alLink(voice, &synthesizer->freeVoices);
        voice = synthesizer->pendingVoices.next;
    }
}

void _freePVoice(ALSynth *synthesizer, ALPhysicalVoice *voice) {
    alUnlink(&voice->link);
    alLink(&voice->link, &synthesizer->pendingVoices);
}

static s32 _timeToSamplesNoRound(ALSynth *synthesizer, s32 microseconds) {
    f32 interval;

    interval = (f32)microseconds * synthesizer->outputRate / AUDIO_FRAME_MICROSECONDS_PER_SECOND +
               AUDIO_FRAME_SAMPLE_ROUNDING_BIAS;
    return (s32)interval;
}

s32 _timeToSamples(ALSynth *synthesizer, s32 microseconds) {
    return _timeToSamplesNoRound(synthesizer, microseconds) & ~(AUDIO_FRAME_SAMPLE_ALIGNMENT - 1);
}

static s32 __nextSampleTime(ALSynth *synthesizer, ALPlayer **selected) {
    ALPlayer *player;
    s32 next;

    *selected = 0;
    next = AUDIO_FRAME_MAX_PLAYER_DISTANCE;
    for (player = synthesizer->head; player; player = player->next) {
        if ((s32)((u32)player->sampleTime - (u32)synthesizer->currentSamples) < next) {
            *selected = player;
            next = (s32)((u32)player->sampleTime - (u32)synthesizer->currentSamples);
        }
    }
    return (*selected)->sampleTime;
}
