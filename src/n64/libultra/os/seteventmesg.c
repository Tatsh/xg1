#include "os.h"

void osSetEventMesg(OSEvent event, OSMesgQueue *queue, OSMesg message) {
    register u32 interruptMask;
    __OSEventState *eventState;

    interruptMask = __osDisableInt();
    eventState = &g_adOsEventStates[event];
    eventState->messageQueue = queue;
    eventState->message = message;
    __osRestoreInt(interruptMask);
}
