#include "controllerpak.h"

void ReleaseControllerPakFileManagerScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPakFileManagerFileRowDescriptors, context);
}

u32 CalculateControllerPakFileSize(u32 size) {
    return (size + 0x103U) & ~0xFFU;
}
