#include "n64/libultra/include/os.h"

void osYieldThread(void) {
    register u32 interruptMask = __osDisableInt();

    g_pOsRunningThread->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&g_pOsRunQueue);
    __osRestoreInt(interruptMask);
}
