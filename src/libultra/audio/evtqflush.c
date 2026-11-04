#include "audio.h"
#include "os.h"

void alEvtqFlushType(ALEventQueue *queue, s16 type) {
    ALLink *event;
    ALLink *next;
    ALEventListItem *item;
    ALEventListItem *nextItem;
    u32 interruptMask;

    interruptMask = osSetIntMask(OS_IM_NONE);
    event = queue->allocList.next;
    while (event) {
        next = event->next;
        item = (ALEventListItem *)event;
        if (item->event.type == type) {
            if (next) {
                nextItem = (ALEventListItem *)next;
                nextItem->delta += item->delta;
            }
            alUnlink(event);
            alLink(event, &queue->freeList);
        }
        event = next;
    }
    osSetIntMask(interruptMask);
}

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
