#include "n64/libultra/drafts/audio/fxpull.h"

Acmd *alFxPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    ALFx *effect = filter;
    ALFilter *source = effect->filter.source;
    Acmd *next;
    ALDelay *section;
    s16 index;
    s16 inputBuffer;
    s16 outputBuffer;
    s16 temporary;
    s16 *previousOutput = 0;
    s16 *input;
    s16 *delayOutput;
    s32 byteCount;

    next = source->pullHandler(source, output, count, sampleOffset, commands);
    byteCount = count * sizeof(s16);
    aSetBuffer(next++, A_MAIN, 0, 0, byteCount);
    aMix(next++, A_MAIN, FX_PULL_SELF_MIX_GAIN, AL_AUX_L_OUT, AL_AUX_L_OUT);
    aMix(next++, A_MAIN, FX_PULL_OTHER_MIX_GAIN, AL_AUX_R_OUT, AL_AUX_L_OUT);
    inputBuffer = FX_PULL_INPUT_BUFFER;
    outputBuffer = FX_PULL_OUTPUT_BUFFER;
    next = AppendEffectDelaySaveCommands(effect, effect->input, AL_AUX_L_OUT, count, next);
    aClearBuffer(next++, AL_AUX_R_OUT, byteCount);
    for (index = 0; index < effect->sectionCount; index++) {
        section = &effect->delay[index];
        input = effect->input - section->input;
        delayOutput = effect->input - section->output;
        if (input == previousOutput) {
            temporary = outputBuffer;
            outputBuffer = inputBuffer;
            inputBuffer = temporary;
        } else {
            next = AppendEffectDelayLoadCommands(effect, input, inputBuffer, count, next);
        }
        next = AppendModulatedEffectDelayCommands(effect, section, outputBuffer, count, next);
        if (section->ffcoef) {
            aMix(next++, A_MAIN, section->ffcoef, inputBuffer, outputBuffer);
            if (section->rs == 0 && section->lp == 0) {
                next =
                    AppendEffectDelaySaveCommands(effect, delayOutput, outputBuffer, count, next);
            }
        }
        if (section->fbcoef) {
            aMix(next++, A_MAIN, section->fbcoef, outputBuffer, inputBuffer);
            next = AppendEffectDelaySaveCommands(effect, input, inputBuffer, count, next);
        }
        if (section->lp) {
            next = AppendEffectLowPassCommands(section->lp, outputBuffer, count, next);
        }
        if (section->rs == 0) {
            next = AppendEffectDelaySaveCommands(effect, delayOutput, outputBuffer, count, next);
        }
        if (section->gain) {
            aMix(next++, A_MAIN, section->gain, outputBuffer, AL_AUX_R_OUT);
        }
        previousOutput = effect->input + section->output;
    }
    effect->input += count;
    if (effect->input > effect->base + effect->length) {
        effect->input -= effect->length;
    }
    aDMEMMove(next++, AL_AUX_R_OUT, AL_AUX_L_OUT, byteCount);
    return next;
}
