#include "n64/results/presentation.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/sceneobjectload.h"
#include "n64/scene/scrollingtrackeffect.h"

s32 CreateScrollingTrackEffect(const void *source) {
    RaceMarkerSceneRecordCandidate *record = (RaceMarkerSceneRecordCandidate *)source;
    TrackEffectScroll *object;
    /* The USA routine reserves 16 bytes of local storage without accessing them. */
    u8 unusedStack[16];

    (void)unusedStack;
    object = AllocateSceneObject(sizeof(*object));
    if (!object) {
        return SCROLLING_TRACK_RECORD_BYTES;
    }

    object->renderable.scene.update = (SceneObjectUpdate *)AdvanceTrackEffectTextureScroll;
    object->renderable.scene.render = (SceneObjectRender *)RenderScrollingTrackEffect;
    object->renderable.flags |= SCROLLING_TRACK_RENDER_FLAGS;
    object->renderable.position[0] = (f32)record->position.values[0];
    object->renderable.position[1] = (f32)record->position.values[1];
    object->renderable.position[2] = (f32)record->position.values[2];
    object->geometry = g_apScrollingTrackEffectGeometry[record->subtype];
    object->primitiveColor[0] = g_asScrollingTrackEffectColors[record->subtype - 1].primitive[0];
    object->primitiveColor[1] = g_asScrollingTrackEffectColors[record->subtype - 1].primitive[1];
    object->primitiveColor[2] = g_asScrollingTrackEffectColors[record->subtype - 1].primitive[2];
    object->environmentColor[0] =
        g_asScrollingTrackEffectColors[record->subtype - 1].environment[0];
    object->environmentColor[1] =
        g_asScrollingTrackEffectColors[record->subtype - 1].environment[1];
    object->environmentColor[2] =
        g_asScrollingTrackEffectColors[record->subtype - 1].environment[2];
    object->firstPhase = 0;
    object->secondPhase = 0;
    object->renderFrameSeed = g_dwRaceHudRenderFrameCounter - 1;
    return SCROLLING_TRACK_RECORD_BYTES;
}
