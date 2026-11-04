#include "audio.h"

void alEvtqNew(ALEventQueue *queue, ALEventListItem *items, s32 itemCount) {
    s32 index;

    queue->eventCount = 0;
    queue->allocList.next = 0;
    queue->allocList.previous = 0;
    queue->freeList.next = 0;
    queue->freeList.previous = 0;
    for (index = 0; index < itemCount; ++index) {
        alLink(&items[index].node, &queue->freeList);
    }
}
