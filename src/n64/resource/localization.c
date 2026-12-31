#include "n64/resource/localization.h"

#include "n64/resource/resource.h"

u16 *ResolveLocalizedMenuText(u32 stringIndex) {
    u32 *offsets;

    if (!g_wInterfaceStringTableResourceHandle) {
        return 0;
    }
    offsets = GetResourceHandlePointer(g_wInterfaceStringTableResourceHandle);
    return (u16 *)((u8 *)offsets + offsets[stringIndex]);
}
