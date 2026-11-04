#include "audio.h"
#include "os.h"

void alEvtqFlush(ALEventQueue *queue) {
    ALLink *event;
    ALLink *next;
    u32 interruptMask;

    interruptMask = osSetIntMask(OS_IM_NONE);
    event = queue->allocList.next;
    while (event) {
        next = event->next;
        alUnlink(event);
        alLink(event, &queue->freeList);
        event = next;
    }
    osSetIntMask(interruptMask);
}
