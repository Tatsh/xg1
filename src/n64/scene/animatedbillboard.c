#include "n64/scene/animationcamera.h"
#include "n64/scene/orderedanimation.h"
#include "n64/scene/scenebillboard.h"

enum { ANIMATED_BILLBOARD_MAX_CATCHUP_LAG = 5 };

void RenderAnimatedCameraFacingBillboard(SceneAnimationSlot *slot) {
    CameraFacingSceneBillboard *object = slot->boundObject;

    object->position[0] = -slot->position[0];
    ((CameraFacingSceneBillboard *)slot->boundObject)->position[1] = -slot->position[2];
    ((CameraFacingSceneBillboard *)slot->boundObject)->position[2] = -slot->position[1];
    object->scale[0] = slot->scale;
    object->scale[1] = slot->scale;
    object->color[0] = slot->color[0];
    object->color[1] = slot->color[1];
    object->color[2] = slot->color[2];

    while (slot->lastUpdateTick < g_nSimulationTick) {
        ((SceneObject *)slot->boundObject)->update(slot->boundObject, 0);
        slot->lastUpdateTick = (s32)((u32)slot->lastUpdateTick + 1);
        if (slot->lastUpdateTick <
            (s32)((u32)g_nSimulationTick - ANIMATED_BILLBOARD_MAX_CATCHUP_LAG)) {
            slot->lastUpdateTick = g_nSimulationTick;
        }
    }
    ((SceneObject *)slot->boundObject)
        ->render(g_pSceneAnimationViewContext, slot->boundObject, g_nViewportMatrixBank);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              g_pSceneAnimationOriginProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                   ((CameraFacingSceneBillboard *)slot->boundObject)->displayListStart);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              g_pSceneAnimationViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
}
