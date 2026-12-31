#include "controllerpak.h"

void ReleaseControllerPakFileManagerScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPakFileManagerFileRowDescriptors, context);
}
