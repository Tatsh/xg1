#include "n64/libultra/include/os.h"

s32 osJamMesg(OSMesgQueue *queue, OSMesg message, s32 flags) {
    register u32 interruptMask;

    interruptMask = __osDisableInt_8007EFB0();
    while (queue->validCount >= queue->msgCount) {
        if (flags == OS_MESG_BLOCK) {
            g_pOsRunningThread->state = OS_STATE_WAITING;
            __osEnqueueAndYield(&queue->fullQueue);
        } else {
            __osRestoreInt_8007EFD0(interruptMask);
            return -1;
        }
    }
    queue->first = (queue->first + queue->msgCount - 1) % queue->msgCount;
    queue->msg[queue->first] = message;
    queue->validCount++;
    if (queue->mtQueue->next != 0) {
        osStartThread(__osPopThread(&queue->mtQueue));
    }
    __osRestoreInt_8007EFD0(interruptMask);
    return 0;
}
