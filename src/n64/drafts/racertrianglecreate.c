#include "common/libultra/include/gu.h"
#include "n64/drafts/visiblescene.h"
#include "n64/sceneallocation.h"
#include "n64/triangleparticles.h"

enum {
    RACER_TRIANGLE_RING_RADIUS = 25,
    RACER_TRIANGLE_RING_FIXED_UNIT = 32768,
    RACER_TRIANGLE_RING_ANGLE_STEP = 0x888
};

RacerTriangleParticleEmitter *CreateRacerTriangleParticlePool(RacerPhysicsStateCandidate *racer) {
    RacerTriangleParticleEmitter *emitter;
    RacerTriangleParticle *particle;
    s32 i;
    u32 angle;

    emitter = AllocateSceneObject(sizeof(*emitter));
    if (emitter == 0) {
        return 0;
    }
    emitter->scene.update = (SceneObjectUpdate *)UpdateRacerTriangleParticles;
    emitter->scene.render = (SceneObjectRender *)RenderRacerTriangleParticles;
    emitter->renderFlags |= VISIBLE_SCENE_DEFERRED;
    emitter->position[0] = racer->position[0];
    emitter->position[1] = racer->position[1];
    emitter->position[2] = racer->position[2];
    emitter->activeCount = 0;
    emitter->emissionCooldown = 0;
    emitter->racer = racer;
    for (i = 0; i < RACER_TRIANGLE_SLOT_COUNT; i++) {
        particle = &emitter->particles[i];
        particle->remainingTicks = 0;
        particle->phase = RACER_TRIANGLE_INACTIVE;
        particle->color[0] = 0;
        particle->color[1] = 0;
        particle->color[2] = 0;
        particle->color[3] = 0;
        particle->acceleration[0] = 0;
        particle->acceleration[1] = g_flRacerTriangleParticleInitialVerticalAcceleration;
        particle->acceleration[2] = 0;
        particle->velocity[1] = 0;
        particle->velocity[2] = 0;
        particle->position[1] = 0;
        particle->position[2] = 0;
        particle->position[0] = 0;
        particle->velocity[0] = 0;
    }
    for (i = 0, angle = 0; i < RACER_TRIANGLE_RING_POINTS;
         i++, angle += RACER_TRIANGLE_RING_ANGLE_STEP) {
        g_awRacerTriangleParticleRing[i][0] =
            (s16)((sins((u16)angle) * RACER_TRIANGLE_RING_RADIUS) / RACER_TRIANGLE_RING_FIXED_UNIT);
        g_awRacerTriangleParticleRing[i][1] =
            (s16)((coss((u16)angle) * RACER_TRIANGLE_RING_RADIUS) / RACER_TRIANGLE_RING_FIXED_UNIT);
    }
    return emitter;
}
