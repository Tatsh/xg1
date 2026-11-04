#include "os.h"

void __osSetGlobalIntMask(u32 mask) {
    register u32 interruptMask;

    interruptMask = __osDisableInt();
    g_dwOsGlobalInterruptMask |= mask;
    __osRestoreInt(interruptMask);
}
