#include "io.h"

void __osPfsRequestData(u8 command) {
    u8 *buffer;
    __OSContRequesFormat request;
    s32 channel;

    g_bOsControllerLastCommand = command;
    for (channel = 0; channel < (s32)(sizeof(g_adOsPfsPifRam) / sizeof(u32)); channel++) {
        g_adOsPfsPifRam.words[channel] = 0;
    }
    g_adOsPfsPifRam.packet.pifstatus = CONT_CMD_EXE;
    buffer = (u8 *)&g_adOsPfsPifRam;
    request.nop = CONT_CMD_NOP;
    request.txsize = CONT_CMD_REQUEST_STATUS_TX;
    request.rxsize = CONT_CMD_REQUEST_STATUS_RX;
    request.cmd = command;
    request.typeLow = CONT_CMD_NOP;
    request.typeHigh = CONT_CMD_NOP;
    request.status = CONT_CMD_NOP;
    request.trailingNop = CONT_CMD_NOP;
    for (channel = 0; channel < g_bControllerChannelCount; channel++) {
        *(__OSContRequesFormat *)buffer = request;
        buffer += sizeof(request);
    }
    *buffer = CONT_CMD_END;
}
