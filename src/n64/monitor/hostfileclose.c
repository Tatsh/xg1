#include "n64/monitor/hosttransfer.h"
#include "n64/monitor/mfs.h"

enum {
    HOST_CLOSE_REQUEST = 0x404,
    HOST_CLOSE_RESULT_SIGN_BIT = 0x8000U,
    HOST_CLOSE_RESULT_SIGN_EXTENSION = 0xffff0000U
};

s32 CloseHostTransferFile(s32 file) {
    u32 interruptState = __osDisableInt_800750D0();
    u32 result = SubmitCartridgeMonitorHostRequest(HOST_CLOSE_REQUEST, file, 0, 0);

    if (result & HOST_CLOSE_RESULT_SIGN_BIT) {
        result |= HOST_CLOSE_RESULT_SIGN_EXTENSION;
    }
    __osRestoreInt_80075108(interruptState);
    return result;
}
