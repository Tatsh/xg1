#include "n64/scene/sceneemitterload.h"

#include "common/vector.h"
#include "n64/results/presentation.h"
#include "n64/scene/sceneallocation.h"

s32 LoadSceneParticleEmitter(SceneParticleEmitterRecord *record) {
    EightParticleSceneEmitter *object;
    SceneEmitterParticle *particle;
    s32 i;
    s32 j;
    s32 stagger;

    object = AllocateSceneObject(sizeof(*object));
    if (!object) {
        return SCENE_EMITTER_RECORD_BYTES;
    }
    object->scene.update = (SceneObjectUpdate *)UpdateEightParticleSceneEmitter;
    object->scene.render = (SceneObjectRender *)RenderEightParticleSceneEmitter;
    object->renderFlags |= SCENE_EMITTER_INITIAL_FLAGS;
    object->position[0] = record->position[0];
    object->position[1] = record->position[1];
    object->position[2] = record->position[2];
    object->velocity[0] = record->direction[0];
    object->velocity[1] = record->direction[1];
    object->velocity[2] = record->direction[2];
    NormalizeVectorComponentsUnchecked(
        &object->velocity[0], &object->velocity[1], &object->velocity[2]);
    object->velocity[0] *= 2.0;
    object->velocity[1] *= 2.0;
    object->velocity[2] *= 2.0;
    object->scale[0] = record->size / SCENE_EMITTER_SIZE_DIVISOR;
    if (object->scale[0] == 0.0) {
        object->scale[0] = g_flSceneEmitterDefaultScale;
    }
    object->scale[1] = __builtin_sqrtf(record->direction[0] * record->direction[0] +
                                       record->direction[1] * record->direction[1] +
                                       record->direction[2] * record->direction[2]) *
                       g_dSceneEmitterAxialScalePerDirectionUnit;
    object->scale[2] = object->scale[0];
    stagger = 0;
    for (i = 0; i < SCENE_EMITTER_PARTICLE_COUNT; i++) {
        particle = &object->particles[i];
        particle->position[0] = record->position[0];
        particle->position[1] = record->position[1];
        particle->position[2] = record->position[2];
        for (j = 0; j < 4; j++) {
            particle->vertices[0][j] = g_adSceneEmitterInitialVertices[j];
            particle->vertices[1][j] = g_adSceneEmitterInitialVertices[j];
        }
        particle->angle = 0;
        particle->angularVelocity = SCENE_EMITTER_INITIAL_ANGULAR_SPEED;
        particle->radius = SCENE_EMITTER_INITIAL_RADIUS;
        particle->phaseTicks = SCENE_EMITTER_FIRST_DELAY - stagger;
        stagger += SCENE_EMITTER_DELAY_STEP;
        particle->phase = SCENE_PARTICLE_WAITING;
        particle->alpha = 0;
    }
    object->textureS = 0;
    object->textureT = 0;
    object->targetColor[0] = record->color[0];
    object->targetColor[1] = record->color[1];
    object->targetColor[2] = record->color[2];
    if (record->drift < SCENE_EMITTER_DRIFT_THRESHOLD) {
        object->fieldInfluence = 0;
    } else {
        object->fieldInfluence =
            (record->drift - SCENE_EMITTER_DRIFT_THRESHOLD) * g_dSceneEmitterDriftParameterScale;
    }
    object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter - 1;
    return SCENE_EMITTER_RECORD_BYTES;
}
