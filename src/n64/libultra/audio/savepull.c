#include "audio.h"

Acmd *alSavePull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    ALSaveFilter *filter = state;

    commands = filter->filter.source->pullHandler(
        filter->filter.source, output, count, sampleOffset, commands);
    aSetBuffer(commands++, A_MAIN, 0, 0, count * sizeof(s16));
    aInterleave(commands++, AL_MAIN_L_OUT, AL_MAIN_R_OUT);
    aSetBuffer(commands++, A_MAIN, 0, 0, count * (2 * sizeof(s16)));
    aSaveBuffer(commands++, filter->outputAddress);
    return commands;
}
