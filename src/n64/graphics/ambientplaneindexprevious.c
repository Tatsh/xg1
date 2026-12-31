#include "n64/graphics/lighting.h"
#include "n64/resource/levelresources.h"

s32 GetPreviousTrackAmbientColorPlaneIndex(s32 unused0,
                                           s32 unused1,
                                           s32 unused2,
                                           s32 currentIndex) {
    s32 index = currentIndex - 1;

    (void)unused0;
    (void)unused1;
    (void)unused2;
    if (index == TRACK_LIGHTING_PLANE_SENTINEL_INDEX) {
        index = g_pLevelRuntime->dataRoot->ambientColorLastIndex;
    }
    return index;
}
