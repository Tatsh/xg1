#include "n64/libultra/include/vi.h"

OSDevMgr g_adViDeviceManager = {0};
OSIoMesg g_adViRetraceEventMessage;
OSIoMesg g_adViCounterEventMessage;

void osCreateViManager(OSPri priority) {
    u32 interruptMask;
    OSPri previousPriority;
    OSPri currentPriority;

    if (g_adViDeviceManager.active) {
        return;
    }

    __osTimerServicesInit();
    osCreateMesgQueue(
        &g_adViManagerEventQueue, g_apViManagerEventMessages, VI_MANAGER_EVENT_MESSAGE_CAPACITY);
    g_adViRetraceEventMessage.header.type = VI_MANAGER_RETRACE_MESSAGE;
    g_adViRetraceEventMessage.header.priority = OS_MESG_PRI_NORMAL;
    g_adViRetraceEventMessage.header.returnQueue = 0;
    g_adViCounterEventMessage.header.type = VI_MANAGER_TIMER_MESSAGE;
    g_adViCounterEventMessage.header.priority = OS_MESG_PRI_NORMAL;
    g_adViCounterEventMessage.header.returnQueue = 0;
    osSetEventMesg(OS_EVENT_VI, &g_adViManagerEventQueue, (OSMesg)&g_adViRetraceEventMessage);
    osSetEventMesg(OS_EVENT_COUNTER, &g_adViManagerEventQueue, (OSMesg)&g_adViCounterEventMessage);

    previousPriority = VI_MANAGER_PRIORITY_UNCHANGED;
    currentPriority = osGetThreadPri(0);
    if (currentPriority < priority) {
        previousPriority = currentPriority;
        osSetThreadPri(0, priority);
    }

    interruptMask = __osDisableInt_8007EFB0();
    g_adViDeviceManager.active = 1;
    g_adViDeviceManager.thread = &g_adViManagerThread;
    g_adViDeviceManager.commandQueue = &g_adViManagerEventQueue;
    g_adViDeviceManager.eventQueue = &g_adViManagerEventQueue;
    g_adViDeviceManager.accessQueue = 0;
    g_adViDeviceManager.dma = 0;
    g_adViDeviceManager.extendedDma = 0;
    osCreateThread(&g_adViManagerThread,
                   VI_MANAGER_THREAD_ID,
                   (void (*)(void *))viMgrMain,
                   &g_adViDeviceManager,
                   g_abViManagerThreadStack + sizeof(g_abViManagerThreadStack),
                   priority);
    __osViInit();
    osStartThread(&g_adViManagerThread);
    __osRestoreInt_8007EFD0(interruptMask);
    if (previousPriority != VI_MANAGER_PRIORITY_UNCHANGED) {
        osSetThreadPri(0, previousPriority);
    }
}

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
