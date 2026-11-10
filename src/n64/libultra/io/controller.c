#include "n64/libultra/io/controller.h"

s32 osContInit(OSMesgQueue *queue, u8 *presentMask, OSContStatus *status) {
    OSMesg message;
    s32 result = 0;
    OSTime time;
    OSTimer timer;
    OSMesgQueue timerQueue;

    if (g_nControllerInterfaceInitialized) {
        return 0;
    }
    g_nControllerInterfaceInitialized = 1;
    time = osGetTime();
    if (time < (u64)CONT_POWER_UP_USEC * g_qwSystemClockRate / CONT_USEC_PER_SECOND) {
        osCreateMesgQueue(&timerQueue, &message, 1);
        osSetTimer(&timer,
                   (u64)CONT_POWER_UP_USEC * g_qwSystemClockRate / CONT_USEC_PER_SECOND - time,
                   0,
                   &timerQueue,
                   &message);
        osRecvMesg(&timerQueue, &message, OS_MESG_BLOCK);
    }
    g_bControllerChannelCount = MAXCONTROLLERS;
    __osPackRequestData(CONT_CMD_REQUEST_STATUS);
    result = __osSiRawStartDma(OS_WRITE, &g_adOsControllerPifRam);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, &g_adOsControllerPifRam);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    __osContGetInitData(presentMask, status);
    g_bOsControllerLastCommand = CONT_CMD_REQUEST_STATUS;
    __osSiCreateAccessQueue();
    osCreateMesgQueue(&g_adOsEepromTimerQueue, &g_pOsEepromTimerMessage, 1);
    return result;
}
