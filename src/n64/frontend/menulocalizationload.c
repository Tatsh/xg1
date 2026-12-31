#include "n64/frontend/menu.h"
#include "n64/resource/localization.h"
#include "n64/resource/resource.h"

enum { MENU_LOCALIZATION_STRING_TABLE_RESOURCE = 7 };

s32 LoadMenuLocalization(u32 identifier) {
    s32 loaded;
    u32 resource;

    /* The USA release uses the same table for the startup locale and all other identifiers. */
    switch (identifier) {
    case MENU_LOCALIZATION_ENGLISH:
        resource = MENU_LOCALIZATION_STRING_TABLE_RESOURCE;
        break;
    default:
        resource = MENU_LOCALIZATION_STRING_TABLE_RESOURCE;
        break;
    }

    g_dwMenuLocalizationIdentifier = 0;
    if (g_wInterfaceStringTableResourceHandle) {
        FreeMovableResourceHandle(g_wInterfaceStringTableResourceHandle);
    }
    g_wInterfaceStringTableResourceHandle = LoadResourceWithMovableHandle(resource);
    if (g_wInterfaceStringTableResourceHandle) {
        g_dwMenuLocalizationIdentifier = identifier;
        loaded = 1;
    } else {
        loaded = 0;
    }
    return loaded;
}
