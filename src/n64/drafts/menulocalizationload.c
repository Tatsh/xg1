#include "n64/drafts/menufade.h"
#include "n64/localization.h"
#include "n64/resource.h"

enum { MENU_LOCALIZATION_STRING_TABLE_RESOURCE = 7 };

s32 LoadMenuLocalization(u32 identifier) {
    u16 handle;

    handle = g_wInterfaceStringTableResourceHandle;
    g_dwMenuLocalizationIdentifier = 0;
    if (handle != 0) {
        FreeMovableResourceHandle(handle);
    }
    handle = LoadResourceWithMovableHandle(MENU_LOCALIZATION_STRING_TABLE_RESOURCE);
    g_wInterfaceStringTableResourceHandle = handle;
    if (handle != 0) {
        g_dwMenuLocalizationIdentifier = identifier;
        return 1;
    }
    return 0;
}
