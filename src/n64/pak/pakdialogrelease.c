#include "n64/pak/controllerpak.h"
#include "n64/resource/resource.h"

void ReleaseControllerPakDialogScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPakDialogButtonDescriptors, context);
    FreeMovableResourceHandle(g_wPakDialogBackgroundResourceHandle);
}
