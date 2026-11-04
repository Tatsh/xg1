#include "io.h"
#include "os.h"

void __osResetGlobalIntMask(u32 mask) {
    register u32 interruptMask;

    interruptMask = __osDisableInt_8007EFB0();
    g_dwOsGlobalInterruptMask &= ~(mask & ~(SR_IE | SR_IBIT3));
    __osRestoreInt_8007EFD0(interruptMask);
}
