#include "n64/libultra/include/vi.h"

void viMgrMain(OSDevMgr *manager) {
    OSViContext *context;
    OSDevMgr *activeManager;
    OSIoMesg *message = 0;
    s32 first = 0;
    u32 count;

    context = __osViGetCurrentContext();
    g_wViRetracesUntilNotification = context->retraceCount;
    if (g_wViRetracesUntilNotification == 0) {
        g_wViRetracesUntilNotification = 1;
    }
    activeManager = manager;
    for (;;) {
        osRecvMesg(activeManager->eventQueue, (OSMesg *)&message, OS_MESG_BLOCK);
        switch (message->header.type) {
        case VI_MANAGER_RETRACE_MESSAGE:
            __osViSwapContext();
            g_wViRetracesUntilNotification--;
            if (g_wViRetracesUntilNotification == 0) {
                context = __osViGetCurrentContext();
                if (context->eventQueue != 0) {
                    osSendMesg(context->eventQueue, context->eventMessage, OS_MESG_NOBLOCK);
                }
                g_wViRetracesUntilNotification = context->retraceCount;
            }
            g_dwViRetraceCounter++;
            if (first) {
                count = osGetCount();
                g_qwOsCurrentTime = count;
                first = 0;
            }
            count = g_dwOsBaseCounter;
            g_dwOsBaseCounter = osGetCount();
            count = g_dwOsBaseCounter - count;
            g_qwOsCurrentTime = g_qwOsCurrentTime + count;
            break;
        case VI_MANAGER_TIMER_MESSAGE:
            __osTimerInterrupt();
            break;
        }
    }
}
