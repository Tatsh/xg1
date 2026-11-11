#include "n64/triangleparticles.h"

void UpdateRacerTriangleParticles(RacerTriangleParticleEmitter *emitter, SceneObject *previous) {
    RacerTriangleParticle *particle;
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
        particle = &emitter->particles[i];
        switch (particle->phase) {
        case RACER_TRIANGLE_INACTIVE:
            continue;
        case RACER_TRIANGLE_STEADY:
            particle->remainingTicks--;
            if (particle->remainingTicks < RACER_TRIANGLE_FADE_TICKS + 1) {
                particle->remainingTicks = RACER_TRIANGLE_FADE_TICKS;
                particle->phase = RACER_TRIANGLE_FADING;
            }
            break;
        case RACER_TRIANGLE_FADING:
            particle->color[3] -= RACER_TRIANGLE_FADE_ALPHA_STEP;
            particle->remainingTicks--;
            if (particle->remainingTicks == 0) {
                particle->phase = RACER_TRIANGLE_INACTIVE;
                particle->color[3] = 0;
                emitter->activeCount--;
            }
            break;
        }
        particle->position[0] += particle->velocity[0];
        particle->position[1] += particle->velocity[1];
        particle->position[2] += particle->velocity[2];
        particle->velocity[0] += particle->acceleration[0];
        particle->velocity[1] += particle->acceleration[1];
        particle->velocity[2] += particle->acceleration[2];
    }
    __builtin_memcpy(emitter->position, racer->chassisEndpoints[1], sizeof(emitter->position));
}
