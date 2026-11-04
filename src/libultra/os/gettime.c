#include "os.h"

OSTime osGetTime(void) {
    u32 count;
    u32 elapsed;
    OSTime currentTime;
    register u32 interruptMask;

    interruptMask = __osDisableInt();
    count = osGetCount();
    elapsed = count - g_dwOsBaseCounter;
    currentTime = g_qwOsCurrentTime;
    __osRestoreInt(interruptMask);
    return currentTime + elapsed;
}
