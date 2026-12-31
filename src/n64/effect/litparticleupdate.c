#include "n64/effect/litparticleupdate.h"

#include "common/libultra/include/memory.h"
#include "common/random.h"
#include "n64/race/racerphysics.h"

void UpdateLitTrackParticles(LitTrackParticleEmitter *object, void *previous) {
    LitTrackParticle *particle;
    f32 speed;
    s32 i;

    for (i = 0; i < LIT_PARTICLE_COUNT; i++) {
        particle = &object->particles[i];
        if (particle->age > 0) {
            particle->position[0] += particle->velocity[0];
            particle->position[1] += particle->velocity[1];
            particle->position[2] += particle->velocity[2];
            if (g_nLoadedRaceTrackIndex < LIT_PARTICLE_FIRST_BROAD_TRACK) {
                particle->velocity[0] = (particle->velocity[0] * LIT_PARTICLE_VELOCITY_MEMORY +
                                         object->targetVelocity[0]) *
                                        LIT_PARTICLE_VELOCITY_RECIPROCAL;
                particle->velocity[1] = (particle->velocity[1] * LIT_PARTICLE_VELOCITY_MEMORY +
                                         object->targetVelocity[1]) *
                                        LIT_PARTICLE_VELOCITY_RECIPROCAL;
                particle->velocity[2] = (particle->velocity[2] * LIT_PARTICLE_VELOCITY_MEMORY +
                                         object->targetVelocity[2]) *
                                        LIT_PARTICLE_VELOCITY_RECIPROCAL;
            }
            if (++particle->age > LIT_PARTICLE_LIFETIME && !particle->wasVisible) {
                particle->age = 0;
            }
        } else if (object->emissionFrames >= 0 &&
                   GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) <
                       LIT_PARTICLE_SPAWN_THRESHOLD) {
            memcpy(particle->position, object->renderable.position, sizeof(particle->position));
            memcpy(particle->velocity, object->launchVelocity, sizeof(particle->velocity));
            speed = __builtin_sqrtf(particle->velocity[0] * particle->velocity[0] +
                                    particle->velocity[1] * particle->velocity[1] +
                                    particle->velocity[2] * particle->velocity[2]);
            particle->velocity[0] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                      LIT_PARTICLE_RANDOM_CENTER) *
                                     speed * LIT_PARTICLE_VELOCITY_JITTER;
            particle->velocity[1] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                      LIT_PARTICLE_RANDOM_CENTER) *
                                     speed * LIT_PARTICLE_VELOCITY_JITTER;
            particle->velocity[2] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                      LIT_PARTICLE_RANDOM_CENTER) *
                                     speed * LIT_PARTICLE_VELOCITY_JITTER;
            if (g_nLoadedRaceTrackIndex < LIT_PARTICLE_FIRST_BROAD_TRACK) {
                particle->position[0] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                          LIT_PARTICLE_RANDOM_CENTER) *
                                         speed * LIT_PARTICLE_NARROW_POSITION_JITTER;
                particle->position[1] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                          LIT_PARTICLE_RANDOM_CENTER) *
                                         speed * LIT_PARTICLE_NARROW_POSITION_JITTER;
                particle->position[2] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                          LIT_PARTICLE_RANDOM_CENTER) *
                                         speed * LIT_PARTICLE_NARROW_POSITION_JITTER;
            } else {
                particle->position[0] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                          LIT_PARTICLE_RANDOM_CENTER) *
                                         speed * LIT_PARTICLE_BROAD_POSITION_JITTER;
                particle->position[1] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                          LIT_PARTICLE_RANDOM_CENTER) *
                                         speed * LIT_PARTICLE_BROAD_POSITION_JITTER;
                particle->position[2] += (GenerateBoundedGameRandom(LIT_PARTICLE_RANDOM_RANGE) -
                                          LIT_PARTICLE_RANDOM_CENTER) *
                                         speed * LIT_PARTICLE_BROAD_POSITION_JITTER;
            }
            particle->age = 1;
            particle->wasVisible = 1;
        }
    }
    if (object->emissionFrames > 0) {
        if (--object->emissionFrames <= 0) {
            object->emissionFrames = -1;
        }
    }
}
