#include "common/random.h"
#include "n64/effect/triangleparticles.h"

enum {
    RACER_TRIANGLE_EMIT_MODE_ONE = 1,
    RACER_TRIANGLE_EMIT_MODE_TWO = 2,
    RACER_TRIANGLE_EMIT_MODE_FIRST_LARGE = 3,
    RACER_TRIANGLE_EMIT_MODE_FOUR = 4,
    RACER_TRIANGLE_PALETTE_GROUP_SIZE = 5,
    RACER_TRIANGLE_PALETTE_LARGE_GROUP_SIZE = 4,
    RACER_TRIANGLE_PALETTE_LARGE_GROUP_START = 10,
    RACER_TRIANGLE_INITIAL_ALPHA = 255,
    RACER_TRIANGLE_INITIAL_LIFETIME = 30,
    RACER_TRIANGLE_EMISSION_COOLDOWN = 2
};

void EmitRacerTriangleParticle(RacerTriangleParticleEmitter *emitter,
                               f32 *position,
                               f32 *velocity,
                               f32 *acceleration,
                               s32 mode) {
    s32 index;
    s32 colorIndex = 0;
    f32 scale = g_flRacerTriangleParticleDefaultScale;

    if (emitter->emissionCooldown != 0) {
        return;
    }
    if (mode == 0) {
        return;
    }
    if (emitter->activeCount == RACER_TRIANGLE_SLOT_COUNT) {
        return;
    }
    for (index = 0; index < RACER_TRIANGLE_SLOT_COUNT; index++) {
        if (emitter->particles[index].phase != RACER_TRIANGLE_INACTIVE) {
            continue;
        }
        emitter->particles[index].position[0] = position[0];
        emitter->particles[index].position[1] = position[1];
        emitter->particles[index].position[2] = position[2];
        emitter->particles[index].velocity[0] = velocity[0];
        emitter->particles[index].velocity[1] = velocity[1];
        emitter->particles[index].velocity[2] = velocity[2];
        emitter->particles[index].acceleration[0] = acceleration[0];
        emitter->particles[index].acceleration[1] = acceleration[1];
        emitter->particles[index].acceleration[2] = acceleration[2];

        switch (mode) {
        case RACER_TRIANGLE_EMIT_MODE_ONE:
            colorIndex = GenerateBoundedGameRandom(RACER_TRIANGLE_PALETTE_GROUP_SIZE);
            scale = g_flRacerTriangleParticleModeOneScale;
            break;
        case RACER_TRIANGLE_EMIT_MODE_TWO:
            colorIndex = GenerateBoundedGameRandom(RACER_TRIANGLE_PALETTE_GROUP_SIZE) +
                         RACER_TRIANGLE_PALETTE_GROUP_SIZE;
            scale = g_flRacerTriangleParticleModeTwoScale;
            break;
        case RACER_TRIANGLE_EMIT_MODE_FIRST_LARGE:
        case RACER_TRIANGLE_EMIT_MODE_FOUR:
            colorIndex = GenerateBoundedGameRandom(RACER_TRIANGLE_PALETTE_LARGE_GROUP_SIZE) +
                         RACER_TRIANGLE_PALETTE_LARGE_GROUP_START;
            scale = g_flRacerTriangleParticleModeThreeFourScale;
            break;
        default:
            break;
        }
        emitter->particles[index].color[0] = g_aRacerTriangleParticleColors[colorIndex][0];
        emitter->particles[index].color[1] = g_aRacerTriangleParticleColors[colorIndex][1];
        emitter->particles[index].color[2] = g_aRacerTriangleParticleColors[colorIndex][2];
        emitter->particles[index].color[3] = RACER_TRIANGLE_INITIAL_ALPHA;
        emitter->particles[index].phase = RACER_TRIANGLE_STEADY;
        emitter->particles[index].remainingTicks = RACER_TRIANGLE_INITIAL_LIFETIME;
        emitter->particles[index].scale = scale;
        emitter->emissionCooldown = RACER_TRIANGLE_EMISSION_COOLDOWN;
        emitter->activeCount++;
        return;
    }
}
