#include "controllerpak.h"
#include "resource.h"

void ReleaseControllerPakDialogScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPakDialogButtonDescriptors, context);
    FreeMovableResourceHandle(g_wPakDialogBackgroundResourceHandle);
}
