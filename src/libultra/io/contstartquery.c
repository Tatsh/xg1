#include "io.h"

s32 osContStartQuery(OSMesgQueue *queue) {
    s32 result = 0;

    __osSiGetAccess();
    if (g_bOsControllerLastCommand != CONT_CMD_REQUEST_STATUS) {
        __osPackRequestData(CONT_CMD_REQUEST_STATUS);
        result = __osSiRawStartDma(OS_WRITE, &g_adOsControllerPifRam);
        osRecvMesg(queue, 0, OS_MESG_BLOCK);
    }
    result = __osSiRawStartDma(OS_READ, &g_adOsControllerPifRam);
    g_bOsControllerLastCommand = CONT_CMD_REQUEST_STATUS;
    __osSiRelAccess();
    return result;
}
