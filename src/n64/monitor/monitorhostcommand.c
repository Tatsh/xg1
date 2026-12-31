#include "n64/monitor/hosttransfer.h"
#include "n64/monitor/mfs.h"

enum { CARTRIDGE_MONITOR_REQUEST_707 = 0x707 };

u32 SendHostCommand707(s32 argument1, u32 argument2, u32 argument3) {
    u32 interruptState = __osDisableInt_800750D0();
    u32 result = SubmitCartridgeMonitorHostRequest(
        CARTRIDGE_MONITOR_REQUEST_707, argument1, argument2, argument3);

    __osRestoreInt_80075108(interruptState);
    return result;
}
