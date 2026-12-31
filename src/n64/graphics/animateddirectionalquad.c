#include "n64/graphics/directionalquad.h"
#include "n64/results/presentationload.h"
#include "n64/scene/orderedanimation.h"
#include "n64/scene/scene.h"

enum { ANIMATED_DIRECTIONAL_MAX_CATCHUP_LAG = 5 };

#define ANIMATED_DIRECTIONAL_TRANSVERSE_SCALE (1.0 / 128.0)

void RenderAnimatedDirectionalTexturedQuad(SceneAnimationSlot *slot) {
    DirectionalTexturedSceneQuad *object = slot->boundObject;

    ((RenderableSceneObjectCandidate *)slot->boundObject)->position[0] = -slot->position[0];
    ((RenderableSceneObjectCandidate *)slot->boundObject)->position[1] = -slot->position[2];
    ((RenderableSceneObjectCandidate *)slot->boundObject)->position[2] = -slot->position[1];
    object->color[0] = slot->color[0];
    object->color[1] = slot->color[1];
    object->color[2] = slot->color[2];
    object->scale[0] =
        slot->scale * slot->kindParameter.transverseScale * ANIMATED_DIRECTIONAL_TRANSVERSE_SCALE;
    object->scale[1] = slot->scale;
    object->scale[2] =
        slot->scale * slot->kindParameter.transverseScale * ANIMATED_DIRECTIONAL_TRANSVERSE_SCALE;
    object->direction[0] = slot->forward[0];
    object->direction[1] = slot->forward[2];
    object->direction[2] = slot->forward[1];

    if (g_nSceneAnimationHeatUpdateTick < g_nSimulationTick) {
        do {
            g_pSceneAnimationHeatSimulation->update(g_pSceneAnimationHeatSimulation, 0);
            g_nSceneAnimationHeatUpdateTick = (s32)((u32)g_nSceneAnimationHeatUpdateTick + 1);
            if (g_nSceneAnimationHeatUpdateTick <
                (s32)((u32)g_nSimulationTick - ANIMATED_DIRECTIONAL_MAX_CATCHUP_LAG)) {
                g_nSceneAnimationHeatUpdateTick = g_nSimulationTick;
            }
        } while (g_nSceneAnimationHeatUpdateTick < g_nSimulationTick);
        g_pSceneAnimationHeatSimulation->render(
            g_pSceneAnimationViewContext, g_pSceneAnimationHeatSimulation, g_nViewportMatrixBank);
    }
    while (slot->lastUpdateTick < g_nSimulationTick) {
        ((SceneObject *)slot->boundObject)->update(slot->boundObject, 0);
        slot->lastUpdateTick = (s32)((u32)slot->lastUpdateTick + 1);
        if (slot->lastUpdateTick <
            (s32)((u32)g_nSimulationTick - ANIMATED_DIRECTIONAL_MAX_CATCHUP_LAG)) {
            slot->lastUpdateTick = g_nSimulationTick;
        }
    }
    g_nSceneObjectDetachedAllocation = 1;
    ((SceneObject *)slot->boundObject)
        ->render(g_pSceneAnimationViewContext, slot->boundObject, g_nViewportMatrixBank);
    g_nSceneObjectDetachedAllocation = 0;
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              g_pSceneAnimationOriginProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                   ((RenderableSceneObjectCandidate *)slot->boundObject)->displayListStart);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              g_pSceneAnimationViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
}
