#include "n64/libultra/include/devmgr.h"
#include "n64/libultra/include/epirawdma.h"
#include "n64/libultra/include/io.h"

OSDevMgr g_adPiDeviceManager = {0};

void osCreatePiManager(OSPri priority, OSMesgQueue *queue, OSMesg *messages, s32 count) {
    u32 interruptMask;
    OSPri previousPriority;
    OSPri currentPriority;

    if (g_adPiDeviceManager.active) {
        return;
    }
    osCreateMesgQueue(queue, messages, count);
    osCreateMesgQueue(
        &g_adPiManagerEventQueue, &g_pPiManagerEventMessage, PI_MANAGER_EVENT_MESSAGE_CAPACITY);
    if (!g_nPiAccessQueueInitialized) {
        __osPiCreateAccessQueue();
    }
    osSetEventMesg(OS_EVENT_PI, &g_adPiManagerEventQueue, (OSMesg)PI_MANAGER_COMPLETION_MESSAGE);

    previousPriority = PI_MANAGER_PRIORITY_UNCHANGED;
    currentPriority = osGetThreadPri(0);
    if (currentPriority < priority) {
        previousPriority = currentPriority;
        osSetThreadPri(0, priority);
    }

    interruptMask = __osDisableInt_8007EFB0();
    g_adPiDeviceManager.active = 1;
    g_adPiDeviceManager.thread = &g_adPiManagerThread;
    g_adPiDeviceManager.commandQueue = queue;
    g_adPiDeviceManager.eventQueue = &g_adPiManagerEventQueue;
    g_adPiDeviceManager.accessQueue = &g_adPiAccessQueue;
    g_adPiDeviceManager.dma = osPiRawStartDma;
    g_adPiDeviceManager.extendedDma = osEPiRawStartDma;
    osCreateThread(&g_adPiManagerThread,
                   PI_MANAGER_THREAD_ID,
                   __osDevMgrMain,
                   &g_adPiDeviceManager,
                   g_abPiManagerThreadStack + sizeof(g_abPiManagerThreadStack),
                   priority);
    osStartThread(&g_adPiManagerThread);
    __osRestoreInt_8007EFD0(interruptMask);
    if (previousPriority != PI_MANAGER_PRIORITY_UNCHANGED) {
        osSetThreadPri(0, previousPriority);
    }
}
