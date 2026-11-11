#include "audio.h"
#include "os.h"

void alEvtqPostEvent(ALEventQueue *queue, ALAudioEvent *event, s32 delayMicroseconds) {
    ALEventListItem *item;
    ALEventListItem *next;
    ALLink *link;
    s32 appendAtEnd = 0;
    ALLink *following;
    u32 interruptMask;

    interruptMask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem *)queue->freeList.next;
    if (!item) {
        osSetIntMask(interruptMask);
        return;
    }
    alUnlink(&item->node);
    alCopy(event, &item->event, sizeof(*event));
    if (delayMicroseconds == AL_EVENT_QUEUE_TAIL_DELAY) {
        appendAtEnd = -1;
    }
    link = &queue->allocList;
    while (link) {
        following = link->next;
        next = (ALEventListItem *)following;
        if (!next) {
            item->delta = appendAtEnd ? 0 : delayMicroseconds;
            alLink(&item->node, link);
            break;
        }
        if (delayMicroseconds < next->delta) {
            item->delta = delayMicroseconds;
            next->delta -= delayMicroseconds;
            alLink(&item->node, link);
            break;
        }
        link = following;
        delayMicroseconds -= next->delta;
    }
    osSetIntMask(interruptMask);
}
