#include "n64/libultra/include/fxparamhdl.h"

s32 alFxParamHdl(void *filter, s32 parameter, void *value) {
    ALFx *effect = filter;
    s32 sectionParameter = parameter - AL_FX_SECTION_PARAMETER_BASE;
    s32 data = *(s32 *)value;

    switch (sectionParameter % AL_FX_SECTION_PARAMETER_COUNT) {
    case AL_FX_DELAY_INPUT:
        effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].input =
            data & ~(AL_FX_DELAY_SAMPLE_ALIGNMENT - 1);
        break;
    case AL_FX_DELAY_OUTPUT:
        effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].output =
            data & ~(AL_FX_DELAY_SAMPLE_ALIGNMENT - 1);
        break;
    case AL_FX_DELAY_FEEDFORWARD:
        effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].ffcoef = data;
        break;
    case AL_FX_DELAY_FEEDBACK:
        effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].fbcoef = data;
        break;
    case AL_FX_DELAY_GAIN:
        effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].gain = data;
        break;
    case AL_FX_DELAY_MODULATION_RATE:
        effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].rsinc =
            (((f32)data / AL_FX_PARAMETER_RATE_DIVISOR) * AL_FX_PARAMETER_PHASE_RANGE) /
            g_pAudioDriver->outputRate;
        break;
    case AL_FX_DELAY_MODULATION_DEPTH:
        effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].rsgain =
            ((f32)data / AL_FX_PARAMETER_CENTS_DIVISOR) *
            (effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].output -
             effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].input);
        break;
    case AL_FX_DELAY_LOWPASS_CUTOFF:
        if (effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].lp) {
            effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].lp->fc = data;
            init_lpfilter(effect->delay[sectionParameter / AL_FX_SECTION_PARAMETER_COUNT].lp);
        }
        break;
    }
    return 0;
}
