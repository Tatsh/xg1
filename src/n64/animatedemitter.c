#include "n64/drafts/orderedanimation.h"
#include "n64/drafts/sceneemitter.h"

enum { ANIMATED_EMITTER_MAX_CATCHUP_LAG = 5 };

#define ANIMATED_EMITTER_TRANSVERSE_SCALE (1.0 / 128.0)

void RenderAnimatedEightParticleEmitter(SceneAnimationSlot *slot) {
    EightParticleSceneEmitter *object = slot->boundObject;

    ((EightParticleSceneEmitter *)slot->boundObject)->position[0] = -slot->position[0];
    ((EightParticleSceneEmitter *)slot->boundObject)->position[1] = -slot->position[2];
    ((EightParticleSceneEmitter *)slot->boundObject)->position[2] = -slot->position[1];
    object->targetColor[0] = slot->color[0];
    object->targetColor[1] = slot->color[1];
    object->targetColor[2] = slot->color[2];
    object->scale[0] =
        slot->scale * slot->kindParameter.transverseScale * ANIMATED_EMITTER_TRANSVERSE_SCALE;
    object->scale[1] = slot->scale;
    object->scale[2] =
        slot->scale * slot->kindParameter.transverseScale * ANIMATED_EMITTER_TRANSVERSE_SCALE;
    object->direction[0] = slot->forward[0] + slot->forward[0];
    object->direction[1] = slot->forward[2] + slot->forward[2];
    object->direction[2] = slot->forward[1] + slot->forward[1];

    while (slot->lastUpdateTick < g_nSimulationTick) {
        ((SceneObject *)slot->boundObject)->update(slot->boundObject, 0);
        slot->lastUpdateTick = (s32)((u32)slot->lastUpdateTick + 1);
        if (slot->lastUpdateTick <
            (s32)((u32)g_nSimulationTick - ANIMATED_EMITTER_MAX_CATCHUP_LAG)) {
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
                   ((EightParticleSceneEmitter *)slot->boundObject)->displayListStart);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              g_pSceneAnimationViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
}
