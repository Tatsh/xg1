#include "audio.h"

void alAuxBusNew(ALBusFilter *bus, ALFilter **sources, s32 capacity) {
    alFilterNew(&bus->filter,
                (ALFilterPullHandler *)alAuxBusPull,
                (ALFilterParameterHandler *)alAuxBusParam,
                AL_FILTER_AUX_BUS);
    bus->sourceCount = 0;
    bus->sourceCapacity = capacity;
    bus->sources = sources;
}
