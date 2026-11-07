#include "audio.h"
#include "os.h"

s32 alEvtqNextEvent(ALEventQueue *queue, ALAudioEvent *event) {
    ALEventListItem *item;
    s32 delta;
    u32 interruptMask;

    interruptMask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem *)queue->allocList.next;
    if (item) {
        alUnlink(&item->node);
        alCopy(&item->event, event, sizeof(ALAudioEvent));
        alLink(&item->node, &queue->freeList);
        delta = item->delta;
    } else {
        event->type = AL_EVENT_QUEUE_EMPTY;
        delta = 0;
    }
    osSetIntMask(interruptMask);
    return delta;
}
