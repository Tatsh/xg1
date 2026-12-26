#include "n64/libultra/include/audio.h"

enum { AL_MAIN_BUS_UNITY_GAIN = 0x7fff };

Acmd *alMainBusPull(ALBusFilter *bus, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    Acmd *next = commands;
    ALBusFilter *mainBus = bus;
    ALFilter **sources = mainBus->sources;
    s32 index;

    aClearBuffer(next++, AL_MAIN_L_OUT, count * sizeof(s16));
    aClearBuffer(next++, AL_MAIN_R_OUT, count * sizeof(s16));
    for (index = 0; index < mainBus->sourceCount; index++) {
        next = sources[index]->pullHandler(sources[index], output, count, sampleOffset, next);
        aSetBuffer(next++, A_MAIN, 0, 0, count * sizeof(s16));
        aMix(next++, A_MAIN, AL_MAIN_BUS_UNITY_GAIN, AL_AUX_L_OUT, AL_MAIN_L_OUT);
        aMix(next++, A_MAIN, AL_MAIN_BUS_UNITY_GAIN, AL_AUX_R_OUT, AL_MAIN_R_OUT);
    }
    return next;
}
