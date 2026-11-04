#include "os.h"

void __osSetTimerIntr(OSTime delay) {
    OSTime newCount;
    u32 interruptMask;

    interruptMask = __osDisableInt();
    g_dwOsTimerCounter = osGetCount();
    newCount = g_dwOsTimerCounter + delay;
    __osSetCompare((u32)newCount);
    __osRestoreInt(interruptMask);
}
