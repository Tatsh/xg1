#include "n64/audio/spatialsound.h"
#include "n64/scene/lensflareload.h"

enum { LENS_FLARE_VISIBILITY_STEP = 16, LENS_FLARE_VISIBILITY_MAXIMUM = 255 };

void UpdateSceneLensFlareSource(SceneObject *object, SceneObject *previous) {
    LensFlareSource *source = (LensFlareSource *)object;
    s32 index;

#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register s32 current __asm__("$6");
    register s32 visibility __asm__("$5");
#else
    s32 current;
    s32 visibility;
#endif

    for (index = 0; index < g_nActiveRaceViewportCount; index++) {
        if (source->views[index].projectedVisible && !source->views[index].occluded &&
            !source->disabled) {
            current = source->views[index].visibility;
            if (LENS_FLARE_VISIBILITY_MAXIMUM - current < LENS_FLARE_VISIBILITY_STEP) {
                visibility = LENS_FLARE_VISIBILITY_MAXIMUM;
            } else {
                visibility = current + LENS_FLARE_VISIBILITY_STEP;
            }
        } else {
            current = source->views[index].visibility;
            visibility = 0;
            if (current >= LENS_FLARE_VISIBILITY_STEP) {
                visibility = current - LENS_FLARE_VISIBILITY_STEP;
            }
        }
        source->views[index].visibility = visibility;
    }
}
