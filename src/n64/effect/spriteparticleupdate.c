#include "n64/effect/spriteparticleupdate.h"

#include "common/random.h"

void UpdateAnimatedSpriteParticles(AnimatedSpriteParticleEmitter *object, void *previous) {
    AnimatedSpriteParticle *particle;
    s32 i;

    for (i = 0; i < ANIMATED_PARTICLE_COUNT; i++) {
        particle = &object->particles[i];
        if (particle->age > 0) {
            particle->position[0] += particle->velocity[0];
            particle->position[1] += particle->velocity[1];
            particle->position[2] += particle->velocity[2];
            particle->velocity[0] = particle->velocity[0] * ANIMATED_PARTICLE_VELOCITY_WEIGHT +
                                    particle->targetVelocity[0] * ANIMATED_PARTICLE_TARGET_WEIGHT;
            particle->velocity[1] = particle->velocity[1] * ANIMATED_PARTICLE_VELOCITY_WEIGHT +
                                    particle->targetVelocity[1] * ANIMATED_PARTICLE_TARGET_WEIGHT;
            particle->velocity[2] = particle->velocity[2] * ANIMATED_PARTICLE_VELOCITY_WEIGHT +
                                    particle->targetVelocity[2] * ANIMATED_PARTICLE_TARGET_WEIGHT;
            if (!object->directional && GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) <
                                            ANIMATED_PARTICLE_RETARGET_THRESHOLD) {
                particle->targetVelocity[0] =
                    object->direction[0] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                    (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                     ANIMATED_PARTICLE_RANDOM_CENTER) *
                        ANIMATED_PARTICLE_JITTER_SCALE;
                particle->targetVelocity[1] =
                    object->direction[1] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                    (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                     ANIMATED_PARTICLE_RANDOM_CENTER) *
                        ANIMATED_PARTICLE_JITTER_SCALE;
                particle->targetVelocity[2] =
                    object->direction[2] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                    (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                     ANIMATED_PARTICLE_RANDOM_CENTER) *
                        ANIMATED_PARTICLE_JITTER_SCALE;
            }
            if (++particle->age > ANIMATED_PARTICLE_LIFETIME) {
                particle->age = 0;
            }
        }
    }
    if (object->lastVisibleTick >= g_nSimulationTick - ANIMATED_PARTICLE_VISIBLE_GRACE) {
        i = GenerateBoundedGameRandom(ANIMATED_PARTICLE_SPAWN_RANGE);
        if (i < ANIMATED_PARTICLE_COUNT) {
            particle = &object->particles[i];
            if (particle->age <= 0) {
                particle->age = 1;
                particle->position[0] = object->position[0];
                particle->position[1] = object->position[1];
                particle->position[2] = object->position[2];
                if (object->directional) {
                    particle->velocity[0] =
                        object->up[0] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->velocity[1] =
                        object->up[1] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->velocity[2] =
                        object->up[2] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->targetVelocity[0] =
                        object->direction[0] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->targetVelocity[1] =
                        object->direction[1] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->targetVelocity[2] =
                        object->direction[2] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                } else {
                    particle->velocity[0] =
                        object->up[0] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->velocity[1] =
                        object->up[1] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->velocity[2] =
                        object->up[2] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->targetVelocity[0] =
                        object->up[0] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->targetVelocity[1] =
                        object->up[1] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                    particle->targetVelocity[2] =
                        object->up[2] * ANIMATED_PARTICLE_LAUNCH_SPEED +
                        (GenerateBoundedGameRandom(ANIMATED_PARTICLE_RANDOM_RANGE) -
                         ANIMATED_PARTICLE_RANDOM_CENTER) *
                            ANIMATED_PARTICLE_JITTER_SCALE;
                }
            }
        }
    }
}
