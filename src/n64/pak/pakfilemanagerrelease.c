#include "n64/pak/controllerpak.h"

void ReleaseControllerPakFileManagerScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPakFileManagerFileRowDescriptors, context);
}
