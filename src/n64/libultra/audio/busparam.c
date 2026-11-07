#include "audio.h"

s32 alAuxBusParam(ALBusFilter *bus, s32 parameter, ALFilter *source) {
    register ALFilter **sources;

    sources = bus->sources;
    if (parameter == AL_FILTER_ADD_SOURCE) {
        sources[bus->sourceCount] = source;
        bus->sourceCount++;
    }
    return 0;
}

s32 alMainBusParam(ALBusFilter *bus, s32 parameter, ALFilter *source) {
    register ALFilter **sources;

    sources = bus->sources;
    if (parameter == AL_FILTER_ADD_SOURCE) {
        sources[bus->sourceCount] = source;
        bus->sourceCount++;
    }
    return 0;
}
