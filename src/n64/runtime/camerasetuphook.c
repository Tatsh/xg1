#include "n64/scene/scenehooks.h"

void SkipCameraSetupHook(void) {
    /* The original hook reserves a stack frame without accessing it. */
    u32 unused[4];
}
