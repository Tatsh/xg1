#include "n64/libultra/include/io.h"
#include "n64/libultra/include/motor.h"

enum { PFS_STATUS_CRC_ERROR = 4, PFS_STATUS_RETRY_COUNT = 3 };

s32 osPfsIsPlug(OSMesgQueue *queue, u8 *plugged) {
    s32 result = 0;
    OSMesg message;
    u8 presentMask;
    OSContStatus status[MAXCONTROLLERS];
    s32 channel;
    u8 pakMask = 0;
    s32 retries = PFS_STATUS_RETRY_COUNT;

    __osSiGetAccess();
    do {
        __osPfsRequestData(CONT_CMD_REQUEST_STATUS);
        result = __osSiRawStartDma(OS_WRITE, &g_adOsPfsPifRam);
        osRecvMesg(queue, &message, OS_MESG_BLOCK);
        result = __osSiRawStartDma(OS_READ, &g_adOsPfsPifRam);
        osRecvMesg(queue, &message, OS_MESG_BLOCK);
        __osPfsGetInitData(&presentMask, status);

        for (channel = 0; channel < g_bControllerChannelCount; channel++) {
            if (!(status[channel].status & PFS_STATUS_CRC_ERROR)) {
                retries--;
                break;
            }
        }
        if (channel == g_bControllerChannelCount) {
            retries = 0;
        }
    } while (retries > 0);

    for (channel = 0; channel < g_bControllerChannelCount; channel++) {
        if (status[channel].error == 0 && (status[channel].status & CONT_CARD_ON)) {
            pakMask |= 1 << channel;
        }
    }
    __osSiRelAccess();
    *plugged = pakMask;
    return result;
}
