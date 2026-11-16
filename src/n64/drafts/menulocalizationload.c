#include "n64/drafts/menufade.h"
#include "n64/localization.h"
#include "n64/resource.h"

enum { MENU_LOCALIZATION_STRING_TABLE_RESOURCE = 7 };

s32 LoadMenuLocalization(u32 identifier) {
    g_dwMenuLocalizationIdentifier = 0;
    if (g_wInterfaceStringTableResourceHandle) {
        FreeMovableResourceHandle(g_wInterfaceStringTableResourceHandle);
    }
    g_wInterfaceStringTableResourceHandle =
        LoadResourceWithMovableHandle(MENU_LOCALIZATION_STRING_TABLE_RESOURCE);
    if (g_wInterfaceStringTableResourceHandle) {
        g_dwMenuLocalizationIdentifier = identifier;
        return 1;
    }
    return 0;
}
