#include "common/libultra/include/gu.h"
#include "n64/effect/triangleparticles.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/visiblescene.h"

enum {
    RACER_TRIANGLE_RING_RADIUS = 25,
    RACER_TRIANGLE_RING_FIXED_UNIT = 32768,
    RACER_TRIANGLE_RING_ANGLE_STEP = 0x888
};

RacerTriangleParticleEmitter *CreateRacerTriangleParticlePool(RacerPhysicsStateCandidate *racer) {
    RacerTriangleParticleEmitter *emitter;
    s32 i;
    RacerTriangleRingPoint *ring;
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
        emitter->particles[i].remainingTicks = 0;
        emitter->particles[i].phase = RACER_TRIANGLE_INACTIVE;
        emitter->particles[i].color[0] = 0;
        emitter->particles[i].color[1] = 0;
        emitter->particles[i].color[2] = 0;
        emitter->particles[i].color[3] = 0;
        emitter->particles[i].acceleration[0] = 0;
        emitter->particles[i].acceleration[1] =
            g_flRacerTriangleParticleInitialVerticalAcceleration;
        emitter->particles[i].acceleration[2] = 0;
        emitter->particles[i].velocity[0] = 0;
        emitter->particles[i].velocity[1] = 0;
        emitter->particles[i].velocity[2] = 0;
        emitter->particles[i].position[0] = 0;
        emitter->particles[i].position[1] = 0;
        emitter->particles[i].position[2] = 0;
    }
    for (i = 0, ring = g_awRacerTriangleParticleRing, angle = 0; i < RACER_TRIANGLE_RING_POINTS;
         ring++, i++, angle += RACER_TRIANGLE_RING_ANGLE_STEP) {
        (*ring)[0] =
            (s16)((sins((u16)angle) * RACER_TRIANGLE_RING_RADIUS) / RACER_TRIANGLE_RING_FIXED_UNIT);
        (*ring)[1] =
            (s16)((coss((u16)angle) * RACER_TRIANGLE_RING_RADIUS) / RACER_TRIANGLE_RING_FIXED_UNIT);
    }
    return emitter;
}
