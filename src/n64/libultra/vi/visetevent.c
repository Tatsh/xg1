#include "vi.h"

void osViSetEvent(OSMesgQueue *queue, OSMesg message, u32 retraceCount) {
    register u32 interruptMask;

    interruptMask = __osDisableInt();
    g_pViNextContext->eventQueue = queue;
    g_pViNextContext->eventMessage = message;
    g_pViNextContext->retraceCount = retraceCount;
    __osRestoreInt(interruptMask);
}
