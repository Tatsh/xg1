#include "n64/libultra/include/os.h"

s32 osSendMesg(OSMesgQueue *queue, OSMesg message, s32 flags) {
    register u32 interruptMask;
    register s32 index;
    register OSThread *receiver;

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
    index = (queue->first + queue->validCount) % queue->msgCount;
    queue->msg[index] = message;
    queue->validCount++;
    if (queue->mtQueue->next != 0) {
        receiver = __osPopThread(&queue->mtQueue);
        osStartThread(receiver);
    }
    __osRestoreInt_8007EFD0(interruptMask);
    return 0;
}
