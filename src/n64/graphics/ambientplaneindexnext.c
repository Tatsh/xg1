#include "n64/graphics/lighting.h"
#include "n64/resource/levelresources.h"

s32 GetNextTrackAmbientColorPlaneIndex(s32 unused0, s32 unused1, s32 unused2, s32 currentIndex) {
    s32 lastIndex = g_pLevelRuntime->dataRoot->ambientColorLastIndex;
    s32 index = currentIndex + 1;

    (void)unused0;
    (void)unused1;
    (void)unused2;
    if (index == lastIndex + 1) {
        index = TRACK_LIGHTING_PLANE_FIRST_INDEX;
    }
    return index;
}
