#include "n64/effect/triangleparticles.h"

void UpdateRacerTriangleParticles(RacerTriangleParticleEmitter *emitter, SceneObject *previous) {
    RacerPhysicsStateCandidate *racer = emitter->racer;
    s32 i;

    (void)previous;
    if (emitter->emissionCooldown != 0) {
        emitter->emissionCooldown--;
    }
    if (emitter->activeCount == 0) {
        return;
    }
    for (i = 0; i < RACER_TRIANGLE_SLOT_COUNT; i++) {
        switch (emitter->particles[i].phase) {
        case RACER_TRIANGLE_INACTIVE:
            continue;
        case RACER_TRIANGLE_STEADY:
            emitter->particles[i].remainingTicks--;
            if (emitter->particles[i].remainingTicks < RACER_TRIANGLE_FADE_TICKS + 1) {
                emitter->particles[i].remainingTicks = RACER_TRIANGLE_FADE_TICKS;
                emitter->particles[i].phase = RACER_TRIANGLE_FADING;
            }
            break;
        case RACER_TRIANGLE_FADING:
            emitter->particles[i].color[3] -= RACER_TRIANGLE_FADE_ALPHA_STEP;
            emitter->particles[i].remainingTicks--;
            if (emitter->particles[i].remainingTicks == 0) {
                emitter->particles[i].phase = RACER_TRIANGLE_INACTIVE;
                emitter->particles[i].color[3] = 0;
                emitter->activeCount--;
            }
            break;
        }
        emitter->particles[i].position[0] += emitter->particles[i].velocity[0];
        emitter->particles[i].position[1] += emitter->particles[i].velocity[1];
        emitter->particles[i].position[2] += emitter->particles[i].velocity[2];
        emitter->particles[i].velocity[0] += emitter->particles[i].acceleration[0];
        emitter->particles[i].velocity[1] += emitter->particles[i].acceleration[1];
        emitter->particles[i].velocity[2] += emitter->particles[i].acceleration[2];
    }
    __builtin_memcpy(emitter->position, racer->chassisEndpoints[1], sizeof(emitter->position));
}
