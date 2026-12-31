#include "n64/frontend/menubackground.h"
#include "n64/resource/resource.h"

void ReleaseProceduralMenuBackground(void) {
    ProceduralMenuBackground *background;

    if (g_wProceduralMenuBackgroundHandle) {
        background = GetResourceHandlePointer(g_wProceduralMenuBackgroundHandle);
        if (background->paletteHandle) {
            FreeMovableResourceHandle(background->paletteHandle);
        }
        if (background->overlayTextureHandle) {
            FreeMovableResourceHandle(background->overlayTextureHandle);
        }
        FreeMovableResourceHandle(g_wProceduralMenuBackgroundHandle);
        g_wProceduralMenuBackgroundHandle = 0;
    }
}
