#include "n64/libultra/include/os.h"

void osStartThread(OSThread *thread) {
    register u32 interruptMask;

    interruptMask = __osDisableInt_8007EFB0();
    switch (thread->state) {
    case OS_STATE_WAITING:
        thread->state = OS_STATE_RUNNABLE;
        __osEnqueueThread(&g_pOsRunQueue, thread);
        break;
    case OS_STATE_STOPPED:
        if (thread->queue == 0 || thread->queue == &g_pOsRunQueue) {
            thread->state = OS_STATE_RUNNABLE;
            __osEnqueueThread(&g_pOsRunQueue, thread);
        } else {
            thread->state = OS_STATE_WAITING;
            __osEnqueueThread(thread->queue, thread);
            __osEnqueueThread(&g_pOsRunQueue, __osPopThread(thread->queue));
        }
        break;
    }
    if (g_pOsRunningThread == 0) {
        __osDispatchThread();
    } else if (g_pOsRunningThread->priority < g_pOsRunQueue->priority) {
        g_pOsRunningThread->state = OS_STATE_RUNNABLE;
        __osEnqueueAndYield(&g_pOsRunQueue);
    }
    __osRestoreInt_8007EFD0(interruptMask);
}
