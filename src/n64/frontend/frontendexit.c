#include "n64/frontend/frontendexit.h"

void BeginRaceInterfacePresentation(void *context, s32 result) {
    if (!g_nFrontendExitVisualState) {
        g_nFrontendExitVisualState = 1;
        g_nFrontendExitVisualProgressFixed16 = 0;
    }
}
