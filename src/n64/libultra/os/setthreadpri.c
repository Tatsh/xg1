#include "os.h"

void osSetThreadPri(OSThread *thread, OSPri priority) {
    register u32 interruptMask;

    interruptMask = __osDisableInt();
    if (thread == 0) {
        thread = g_pOsRunningThread;
    }
    if (thread->priority != priority) {
        thread->priority = priority;
        if (thread != g_pOsRunningThread && thread->state != OS_STATE_STOPPED) {
            __osDequeueThread(thread->queue, thread);
            __osEnqueueThread(thread->queue, thread);
        }
        if (g_pOsRunningThread->priority < g_pOsRunQueue->priority) {
            g_pOsRunningThread->state = OS_STATE_RUNNABLE;
            __osEnqueueAndYield(&g_pOsRunQueue);
        }
    }
    __osRestoreInt(interruptMask);
}
