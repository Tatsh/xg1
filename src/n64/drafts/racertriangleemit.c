#include "n64/triangleparticles.h"
#include "random.h"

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
    RacerTriangleParticleEmitter *cursor;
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
    cursor = emitter;
    do {
        if (cursor->particles[0].phase != RACER_TRIANGLE_INACTIVE) {
            cursor = (RacerTriangleParticleEmitter *)((u8 *)cursor + sizeof(RacerTriangleParticle));
            continue;
        }
        cursor->particles[0].position[0] = position[0];
        cursor->particles[0].position[1] = position[1];
        cursor->particles[0].position[2] = position[2];
        cursor->particles[0].velocity[0] = velocity[0];
        cursor->particles[0].velocity[1] = velocity[1];
        cursor->particles[0].velocity[2] = velocity[2];
        cursor->particles[0].acceleration[0] = acceleration[0];
        cursor->particles[0].acceleration[1] = acceleration[1];
        cursor->particles[0].acceleration[2] = acceleration[2];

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
        cursor->particles[0].color[0] = g_aRacerTriangleParticleColors[colorIndex][0];
        cursor->particles[0].color[1] = g_aRacerTriangleParticleColors[colorIndex][1];
        cursor->particles[0].color[2] = g_aRacerTriangleParticleColors[colorIndex][2];
        cursor->particles[0].color[3] = RACER_TRIANGLE_INITIAL_ALPHA;
        cursor->particles[0].phase = RACER_TRIANGLE_STEADY;
        cursor->particles[0].remainingTicks = RACER_TRIANGLE_INITIAL_LIFETIME;
        cursor->particles[0].scale = scale;
        emitter->emissionCooldown = RACER_TRIANGLE_EMISSION_COOLDOWN;
        emitter->activeCount++;
        return;
    } while (cursor < (RacerTriangleParticleEmitter *)((u8 *)emitter + sizeof(emitter->particles)));
}
