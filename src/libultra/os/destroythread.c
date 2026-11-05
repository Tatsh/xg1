#include "os.h"

void osDestroyThread(OSThread *thread) {
    register u32 interruptMask;
    register OSThread *previous;
    register OSThread *current;

    interruptMask = __osDisableInt();
    if (thread == 0) {
        thread = g_pOsRunningThread;
    } else if (thread->state != OS_STATE_STOPPED) {
        __osDequeueThread(thread->queue, thread);
    }
    if (g_pOsActiveThreadList == thread) {
        g_pOsActiveThreadList = g_pOsActiveThreadList->tlnext;
    } else {
        previous = g_pOsActiveThreadList;
        current = previous->tlnext;
        while (current != 0) {
            if (current == thread) {
                previous->tlnext = thread->tlnext;
                break;
            }
            previous = current;
            current = previous->tlnext;
        }
    }
    if (thread == g_pOsRunningThread) {
        __osDispatchThread();
    }
    __osRestoreInt(interruptMask);
}
