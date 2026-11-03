#include "os.h"

void osCreateMesgQueue(OSMesgQueue *queue, OSMesg *messages, s32 count) {
    queue->mtQueue = &g_adOsThreadTail;
    queue->fullQueue = &g_adOsThreadTail;
    queue->validCount = 0;
    queue->first = 0;
    queue->msgCount = count;
    queue->msg = messages;
}
