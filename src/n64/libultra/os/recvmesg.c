#include "n64/libultra/include/os.h"

s32 osRecvMesg(OSMesgQueue *queue, OSMesg *message, s32 flags) {
    register u32 interruptMask;
    register OSThread *sender;

    interruptMask = __osDisableInt_8007EFB0();
    while (queue->validCount == 0) {
        if (flags == OS_MESG_NOBLOCK) {
            __osRestoreInt_8007EFD0(interruptMask);
            return -1;
        }
        g_pOsRunningThread->state = OS_STATE_WAITING;
        __osEnqueueAndYield(&queue->mtQueue);
    }
    if (message != 0) {
        *message = queue->msg[queue->first];
    }
    queue->first = (queue->first + 1) % queue->msgCount;
    queue->validCount--;
    if (queue->fullQueue->next != 0) {
        sender = __osPopThread(&queue->fullQueue);
        osStartThread(sender);
    }
    __osRestoreInt_8007EFD0(interruptMask);
    return 0;
}
