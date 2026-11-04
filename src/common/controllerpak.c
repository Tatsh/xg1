#include "controllerpak.h"

#include "resource.h"

void ReleaseControllerPakDialogScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPakDialogButtonDescriptors, context);
    FreeMovableResourceHandle(g_wPakDialogBackgroundResourceHandle);
}

void ReleaseControllerPakFileManagerScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPakFileManagerFileRowDescriptors, context);
}

u32 CalculateControllerPakFileSize(u32 size) {
    return (size + 0x103U) & ~0xFFU;
}
