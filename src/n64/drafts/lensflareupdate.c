#include "n64/drafts/lensflareload.h"
#include "n64/spatialsound.h"

enum { LENS_FLARE_VISIBILITY_STEP = 16, LENS_FLARE_VISIBILITY_MAXIMUM = 255 };

void UpdateSceneLensFlareSource(SceneObject *object, SceneObject *previous) {
    LensFlareSource *source = (LensFlareSource *)object;
    s32 index;
    s32 current;
    s32 visibility;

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
