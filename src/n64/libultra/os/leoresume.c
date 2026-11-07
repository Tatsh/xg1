#include "os.h"

void __osLeoResume(void) {
    __OSEventState *event = &g_adOsEventStates[OS_EVENT_PI];
    OSMesgQueue *queue;
    s32 index;
    register OSThread *thread;

    queue = event->messageQueue;
    if (queue) {
        if (queue->validCount >= queue->msgCount) {
            return;
        }
        index = (queue->first + queue->validCount) % queue->msgCount;
        queue->msg[index] = event->message;
        queue->validCount++;
        if (queue->mtQueue->next) {
            thread = __osPopThread(&queue->mtQueue);
            __osEnqueueThread(&g_pOsRunQueue, thread);
        }
    }
}
