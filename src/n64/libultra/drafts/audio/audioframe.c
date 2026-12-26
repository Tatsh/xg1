#include "n64/libultra/include/audioframe.h"

#define AUDIO_FRAME_MICROSECONDS_PER_SECOND 1000000.0
#define AUDIO_FRAME_SAMPLE_ROUNDING_BIAS 0.5

enum { AUDIO_FRAME_SAMPLE_ALIGNMENT = 16, AUDIO_FRAME_MAX_PLAYER_DISTANCE = 0x7fffffff };

static s32 _timeToSamplesNoRound(ALSynth *synthesizer, s32 microseconds) {
    f32 interval;

    interval = (f32)microseconds * synthesizer->outputRate / AUDIO_FRAME_MICROSECONDS_PER_SECOND +
               AUDIO_FRAME_SAMPLE_ROUNDING_BIAS;
    return (s32)interval;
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
