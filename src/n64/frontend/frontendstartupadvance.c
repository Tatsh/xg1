#include "n64/frontend/frontendstartup.h"

void AdvanceStartupMenuStage(void *context, s32 result) {
    g_nFrontendStartupStage++;
}
