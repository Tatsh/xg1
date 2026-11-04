#include "audio.h"

Acmd *alAuxBusPull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    ALBusFilter *bus = state;
    ALFilter **sources = bus->sources;
    s32 index;
    Acmd *next = commands;

    aClearBuffer(next++, AL_AUX_L_OUT, count * sizeof(s16));
    aClearBuffer(next++, AL_AUX_R_OUT, count * sizeof(s16));
    for (index = 0; index < bus->sourceCount; index++) {
        next = sources[index]->pullHandler(sources[index], output, count, sampleOffset, next);
    }
    return next;
}
