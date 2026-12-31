#include "n64/monitor/hosttransfer.h"
#include "n64/monitor/mfs.h"

enum { HOST_TRANSFER_FIRST_REQUEST = 0x101 };

u32 SendHostCommand101(void) {
    u32 interruptState;
    u32 result;

    interruptState = __osDisableInt_800750D0();
    result = SubmitCartridgeMonitorHostRequest(HOST_TRANSFER_FIRST_REQUEST, 0, 0, 0);
    __osRestoreInt_80075108(interruptState);
    return result;
}
