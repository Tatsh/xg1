#include "frontendstartup.h"

void InitializeFrontendStartupStages(void *context) {
    g_nFrontendStartupStage = 0;
}

void AdvanceStartupMenuStage(void *context, s32 result) {
    g_nFrontendStartupStage++;
}
