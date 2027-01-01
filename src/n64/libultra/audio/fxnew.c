#include "n64/libultra/audio/fxnew.h"

#define AL_FX_MODULATION_RATE_DIVISOR 1000.0f
#define AL_FX_MODULATION_PHASE_RANGE 2.0
#define AL_FX_CENTS_TO_DELAY_DIVISOR 173123.404906676

void alFxNew(ALFx *effect, ALSynConfig *configuration, ALHeap *heap) {
    u16 section, parameter, sample;
    s32 *parameters;
    ALFilter *filter = (ALFilter *)effect;
    ALDelay *delay;

    alFilterNew(filter, 0, alFxParam, AL_FX);
    filter->pullHandler = alFxPull;
    effect->sectionParameterHandler = alFxParamHdl;
    switch (configuration->fxType) {
    case AL_FX_SMALLROOM:
        parameters = g_anAlFxSmallRoomParameters;
        break;
    case AL_FX_BIGROOM:
        parameters = g_anAlFxBigRoomParameters;
        break;
    case AL_FX_ECHO:
        parameters = g_anAlFxEchoParameters;
        break;
    case AL_FX_CHORUS:
        parameters = g_anAlFxChorusParameters;
        break;
    case AL_FX_FLANGE:
        parameters = g_anAlFxFlangeParameters;
        break;
    case AL_FX_CUSTOM:
        parameters = configuration->params;
        break;
    default:
        parameters = g_anAlFxNullParameters;
        break;
    }
    parameter = 0;
    effect->sectionCount = parameters[parameter++];
    effect->length = parameters[parameter++];
    effect->delay = alHeapDBAlloc(0, 0, heap, effect->sectionCount, sizeof(ALDelay));
    effect->base = alHeapDBAlloc(0, 0, heap, effect->length, sizeof(s16));
    effect->input = effect->base;
    for (sample = 0; (u32)sample < effect->length; sample++) {
        effect->base[sample] = 0;
    }
    for (section = 0; section < effect->sectionCount; section++) {
        delay = &effect->delay[section];
        delay->input = parameters[parameter++];
        delay->output = parameters[parameter++];
        delay->fbcoef = parameters[parameter++];
        delay->ffcoef = parameters[parameter++];
        delay->gain = parameters[parameter++];
        if (parameters[parameter]) {
            delay->rsinc = (((f32)parameters[parameter++] / AL_FX_MODULATION_RATE_DIVISOR) *
                            AL_FX_MODULATION_PHASE_RANGE) /
                           configuration->outputRate;
            delay->rsgain = ((f32)parameters[parameter++] / AL_FX_CENTS_TO_DELAY_DIVISOR) *
                            (delay->output - delay->input);
            delay->rsval = 1.0;
            delay->rsdelta = 0.0;
            delay->rs = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALResampler));
            delay->rs->state = alHeapDBAlloc(0, 0, heap, 1, sizeof(RESAMPLE_STATE));
            delay->rs->delta = 0.0;
            delay->rs->first = A_INIT;
        } else {
            delay->rs = 0;
            parameter++;
            parameter++;
        }
        if (parameters[parameter]) {
            delay->lp = alHeapDBAlloc(0, 0, heap, 1, sizeof(ALLowPass));
            delay->lp->fstate = alHeapDBAlloc(0, 0, heap, 1, sizeof(POLEF_STATE));
            delay->lp->fc = parameters[parameter++];
            init_lpfilter(delay->lp);
        } else {
            delay->lp = 0;
            parameter++;
        }
    }
}
