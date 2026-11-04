#include "audio.h"

void alMainBusNew(ALBusFilter *bus, ALFilter **sources, s32 capacity) {
    alFilterNew(&bus->filter,
                (ALFilterPullHandler *)alMainBusPull,
                (ALFilterParameterHandler *)alMainBusParam,
                AL_FILTER_MAIN_BUS);
    bus->sourceCount = 0;
    bus->sourceCapacity = capacity;
    bus->sources = sources;
}
