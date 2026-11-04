#include "io.h"

s32 osContStartReadData(OSMesgQueue *queue) {
    s32 result = 0;
    s32 index;

    __osSiGetAccess();
    if (g_bOsControllerLastCommand != CONT_CMD_READ_BUTTON) {
        PackPifControllerReadCommands();
        result = __osSiRawStartDma(OS_WRITE, &g_adOsControllerPifRam);
        osRecvMesg(queue, 0, OS_MESG_BLOCK);
    }
    for (index = 0; index < (s32)(sizeof(g_adOsControllerPifRam.words) / sizeof(u32)); index++) {
        g_adOsControllerPifRam.words[index] = CONT_CMD_NOP;
    }
    g_adOsControllerPifRam.packet.pifstatus = 0;
    result = __osSiRawStartDma(OS_READ, &g_adOsControllerPifRam);
    g_bOsControllerLastCommand = CONT_CMD_READ_BUTTON;
    __osSiRelAccess();
    return result;
}
