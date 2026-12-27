#include "n64/libultra/audio/fxpull.h"

Acmd *alFxPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    ALFx *effect = filter;
    ALFilter *source = effect->filter.source;
    Acmd *next;
    ALDelay *section;
    s16 index;
    s16 inputBuffer;
    s16 outputBuffer;
    s16 *input;
    s16 *delayOutput;
    s16 temporary;
    s16 *previousOutput = 0;
    u32 byteCount;
    s16 feedforward;
    s16 feedback;
    s16 gain;

    next = source->pullHandler(source, output, count, sampleOffset, commands);
    byteCount = count << 1;
    aSetBuffer(next++, A_MAIN, 0, 0, byteCount);
    aMix(next++, A_MAIN, FX_PULL_SELF_MIX_GAIN, AL_AUX_L_OUT, AL_AUX_L_OUT);
    aMix(next++, A_MAIN, FX_PULL_OTHER_MIX_GAIN, AL_AUX_R_OUT, AL_AUX_L_OUT);
    inputBuffer = FX_PULL_INPUT_BUFFER;
    outputBuffer = FX_PULL_OUTPUT_BUFFER;
    next = _saveBuffer(effect, effect->input, AL_AUX_L_OUT, count, next);
    aClearBuffer(next++, AL_AUX_R_OUT, byteCount);

    for (index = 0; index < effect->sectionCount; index++) {
        section = &effect->delay[index];
        input = &effect->input[-(s32)section->input];
        delayOutput = &effect->input[-(s32)section->output];
        if (input == previousOutput) {
            /* A single expression preserves IDO's scheduling of the two signed offsets. */
            temporary = outputBuffer, outputBuffer = inputBuffer, inputBuffer = temporary;
        } else {
            next = _loadBuffer(effect, input, inputBuffer, count, next);
        }
        next = _loadOutputBuffer(effect, section, outputBuffer, count, next);
        feedforward = section->ffcoef;
        if (feedforward) {
            aMix(next++, A_MAIN, (u16)feedforward, inputBuffer, outputBuffer);
            if (section->rs == 0 && section->lp == 0) {
                next = _saveBuffer(effect, delayOutput, outputBuffer, count, next);
            }
        }
        feedback = section->fbcoef;
        if (feedback) {
            aMix(next++, A_MAIN, (u16)feedback, outputBuffer, inputBuffer);
            next = _saveBuffer(effect, input, inputBuffer, count, next);
        }
        if (section->lp) {
            next = _filterBuffer(section->lp, outputBuffer, count, next);
        }
        if (section->rs == 0) {
            next = _saveBuffer(effect, delayOutput, outputBuffer, count, next);
        }
        gain = section->gain;
        if (gain) {
            aMix(next++, A_MAIN, (u16)gain, outputBuffer, AL_AUX_R_OUT);
        }
        previousOutput = &effect->input[section->output];
    }

    effect->input += count;
    if (effect->input > effect->base + effect->length) {
        effect->input -= effect->length;
    }
    aDMEMMove(next++, AL_AUX_R_OUT, AL_AUX_L_OUT, byteCount);
    return next;
}
