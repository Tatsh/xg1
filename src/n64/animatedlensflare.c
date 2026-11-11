#include "n64/drafts/lensflarerender.h"
#include "n64/drafts/orderedanimation.h"

enum { ANIMATED_LENS_FLARE_MAX_CATCHUP_LAG = 5 };

#define ANIMATED_LENS_FLARE_OCCLUSION_SCALE_THRESHOLD 0.95

void RenderAnimatedLensFlareSource(SceneAnimationSlot *slot) {
    LensFlareSource *source = slot->boundObject;

    source->renderable.position[0] = (f32)-slot->position[0];
    ((LensFlareSource *)slot->boundObject)->renderable.position[1] = (f32)-slot->position[2];
    ((LensFlareSource *)slot->boundObject)->renderable.position[2] = (f32)-slot->position[1];
    source->color[0] = slot->color[0];
    source->color[1] = slot->color[1];
    source->color[2] = slot->color[2];
    source->kind = slot->kindParameter.flareKind;

    while (slot->lastUpdateTick < g_nSimulationTick) {
        ((SceneObject *)slot->boundObject)->update(slot->boundObject, 0);
        slot->lastUpdateTick = (s32)((u32)slot->lastUpdateTick + 1);
        if (slot->lastUpdateTick <
            (s32)((u32)g_nSimulationTick - ANIMATED_LENS_FLARE_MAX_CATCHUP_LAG)) {
            slot->lastUpdateTick = g_nSimulationTick;
        }
    }
    if (slot->scale < ANIMATED_LENS_FLARE_OCCLUSION_SCALE_THRESHOLD) {
        source->views[0].occluded = 1;
    } else {
        source->views[0].occluded = 0;
    }
    g_nSceneObjectDetachedAllocation = 1;
    ((SceneObject *)slot->boundObject)
        ->render(g_pSceneAnimationViewContext, slot->boundObject, g_nViewportMatrixBank);
    g_nSceneObjectDetachedAllocation = 0;
}
