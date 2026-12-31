#include "n64/monitor/hosttransfer.h"
#include "n64/monitor/mfs.h"

enum {
    HOST_OPEN_TRANSFER_WINDOW = 0xb1ff0000U,
    HOST_OPEN_REQUEST = 0x202,
    HOST_RESULT_SIGN_BIT = 0x8000U,
    HOST_RESULT_SIGN_EXTENSION = 0xffff0000U
};

s32 OpenHostTransferFile(const char *name, s32 mode) {
    u32 interruptState = __osDisableInt_800750D0();
    u32 nameSize = GetStringSizeIncludingTerminator(name);
    u32 result;

    WriteRamBufferThroughPiWords(
        (volatile u8 *)HOST_OPEN_TRANSFER_WINDOW, (const u8 *)name, nameSize);
    result = SubmitCartridgeMonitorHostRequest(HOST_OPEN_REQUEST, nameSize, mode, 0);
    if (result & HOST_RESULT_SIGN_BIT) {
        result |= HOST_RESULT_SIGN_EXTENSION;
    }
    __osRestoreInt_80075108(interruptState);
    return result;
}
