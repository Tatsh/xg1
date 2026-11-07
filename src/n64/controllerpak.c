#include "controllerpak.h"

#include "resource.h"

s32 FindUsableControllerPakPort(void) {
    s32 port;

    for (port = 0; port < CONTROLLER_PORT_COUNT; port++) {
        if (g_anControllerAccessoryTypes[port] == CONTROLLER_PAK_READY ||
            g_anControllerAccessoryTypes[port] == CONTROLLER_PAK_SAVE_CAPACITY_REJECTED) {
            return port;
        }
    }
    return -1;
}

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
