#include "io.h"

s32 osContStartReadData(OSMesgQueue *queue) {
    s32 result = 0;
    s32 index;

    __osSiGetAccess();
    if (g_bOsControllerLastCommand != CONT_CMD_READ_BUTTON) {
        __osPackReadData();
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

void osContGetReadData(OSContPad *pads) {
    u8 *pointer;
    __OSContReadFormat format;
    s32 index;

    pointer = (u8 *)&g_adOsControllerPifRam;
    for (index = 0; index < g_bControllerChannelCount;
         index++, pointer += sizeof(__OSContReadFormat), pads++) {
        format = *(__OSContReadFormat *)pointer;
        pads->error = CHNL_ERR(format);
        if (pads->error == 0) {
            pads->button = format.button;
            pads->stickX = format.stickX;
            pads->stickY = format.stickY;
        }
    }
}

void __osPackReadData(void) {
    u8 *buffer = (u8 *)&g_adOsControllerPifRam;
    __OSContReadFormat request;
    s32 channel;

    for (channel = 0; channel < (s32)(sizeof(g_adOsControllerPifRam) / sizeof(u32)); channel++) {
        g_adOsControllerPifRam.words[channel] = 0;
    }
    g_adOsControllerPifRam.packet.pifstatus = CONT_CMD_EXE;
    request.nop = CONT_CMD_NOP;
    request.txsize = CONT_CMD_READ_BUTTON_TX;
    request.rxsize = CONT_CMD_READ_BUTTON_RX;
    request.cmd = CONT_CMD_READ_BUTTON;
    request.button = CONT_BUTTON_RESPONSE_FILL;
    request.stickX = CONT_STICK_RESPONSE_FILL;
    request.stickY = CONT_STICK_RESPONSE_FILL;
    for (channel = 0; channel < g_bControllerChannelCount; channel++) {
        *(__OSContReadFormat *)buffer = request;
        buffer += sizeof(request);
    }
    *buffer = CONT_CMD_END;
}
