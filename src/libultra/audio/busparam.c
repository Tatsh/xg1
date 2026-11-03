#include "audio.h"

s32 AppendAudioBusSource_800869D0(ALBusFilter *bus, s32 parameter, ALFilter *source) {
    register ALFilter **sources;

    sources = bus->sources;
    if (parameter == 2) {
        sources[bus->sourceCount] = source;
        bus->sourceCount++;
    }
    return 0;
}

s32 AppendAudioBusSource_80087760(ALBusFilter *bus, s32 parameter, ALFilter *source) {
    register ALFilter **sources;

    sources = bus->sources;
    if (parameter == 2) {
        sources[bus->sourceCount] = source;
        bus->sourceCount++;
    }
    return 0;
}
