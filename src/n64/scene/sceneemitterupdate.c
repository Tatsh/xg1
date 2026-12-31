#include "n64/scene/sceneemitterupdate.h"

#include "common/random.h"

enum {
    SCENE_PARTICLE_WEIGHT_ONE = 4096,
    SCENE_PARTICLE_FADE_IN_STEP = 128,
    SCENE_PARTICLE_STEADY_TICKS = 32,
    SCENE_PARTICLE_FADE_OUT_THRESHOLD = 3072,
    SCENE_PARTICLE_FADE_OUT_SCALE = 4,
    SCENE_PARTICLE_FADE_OUT_STEP = 20,
    SCENE_PARTICLE_INITIAL_RADIUS = 100,
    SCENE_PARTICLE_ANGULAR_SPEED_BASE = 100,
    SCENE_PARTICLE_ANGULAR_SPEED_RANGE = 100,
    SCENE_PARTICLE_RANDOM_SIGN_RANGE = 2,
    SCENE_EMITTER_TEXTURE_COORDINATE_MASK = 0x3fff
};

void UpdateEightParticleSceneEmitter(EightParticleSceneEmitter *object, SceneObject *previous) {
    SceneEmitterParticle *particle;
    s32 i;

    for (i = 0; i < SCENE_EMITTER_PARTICLE_COUNT; i++) {
        particle = &object->particles[i];
        switch (particle->phase) {
        case SCENE_PARTICLE_WAITING:
            if (--particle->phaseTicks == 0) {
                particle->colorWeight = 0;
                particle->alpha = 0;
                particle->phaseTicks = 0;
                particle->angle = 0;
                particle->phase = SCENE_PARTICLE_FADING_IN;
                particle->angularVelocity =
                    GenerateBoundedGameRandom(SCENE_PARTICLE_ANGULAR_SPEED_RANGE) +
                    SCENE_PARTICLE_ANGULAR_SPEED_BASE;
                if (GenerateBoundedGameRandom(SCENE_PARTICLE_RANDOM_SIGN_RANGE)) {
                    particle->angularVelocity = -particle->angularVelocity;
                }
            }
            break;
        case SCENE_PARTICLE_FADING_IN:
            particle->position[0] += object->velocity[0];
            particle->position[1] += object->velocity[1];
            particle->position[2] += object->velocity[2];
            particle->alpha =
                InterpolateIntegersFixed12(0, SCENE_EMITTER_COLOR_MAX, particle->phaseTicks);
            particle->phaseTicks += SCENE_PARTICLE_FADE_IN_STEP;
            if (particle->phaseTicks == SCENE_PARTICLE_WEIGHT_ONE) {
                particle->alpha = SCENE_EMITTER_COLOR_MAX;
                particle->phase = SCENE_PARTICLE_STEADY;
                particle->phaseTicks = SCENE_PARTICLE_STEADY_TICKS;
            }
            break;
        case SCENE_PARTICLE_STEADY:
            particle->position[0] += object->velocity[0];
            particle->position[1] += object->velocity[1];
            particle->position[2] += object->velocity[2];
            particle->radius++;
            if (--particle->phaseTicks == 0) {
                particle->phaseTicks = 0;
                particle->phase = SCENE_PARTICLE_FADING_OUT;
            }
            if (object->fieldInfluence > 0.0) {
                particle->position[0] += g_adSceneParticleDrift[0] * object->fieldInfluence;
                particle->position[1] += g_adSceneParticleDrift[1] * object->fieldInfluence;
                particle->position[2] += g_adSceneParticleDrift[2] * object->fieldInfluence;
            }
            break;
        case SCENE_PARTICLE_FADING_OUT:
            particle->position[0] += object->velocity[0];
            particle->position[1] += object->velocity[1];
            particle->position[2] += object->velocity[2];
            particle->radius++;
            if (object->fieldInfluence > 0.0) {
                particle->position[0] += g_adSceneParticleDrift[0] * object->fieldInfluence;
                particle->position[1] += g_adSceneParticleDrift[1] * object->fieldInfluence;
                particle->position[2] += g_adSceneParticleDrift[2] * object->fieldInfluence;
            }
            if (particle->phaseTicks > SCENE_PARTICLE_FADE_OUT_THRESHOLD) {
                particle->alpha =
                    InterpolateIntegersFixed12(0,
                                               SCENE_EMITTER_COLOR_MAX,
                                               (SCENE_PARTICLE_WEIGHT_ONE - particle->phaseTicks) *
                                                   SCENE_PARTICLE_FADE_OUT_SCALE);
            }
            particle->colorWeight += SCENE_PARTICLE_FADE_OUT_STEP;
            particle->phaseTicks += SCENE_PARTICLE_FADE_OUT_STEP;
            if (particle->phaseTicks >= SCENE_PARTICLE_WEIGHT_ONE) {
                particle->phaseTicks = 1;
                particle->phase = SCENE_PARTICLE_WAITING;
                particle->position[0] = 0;
                particle->position[1] = 0;
                particle->position[2] = 0;
                particle->radius = SCENE_PARTICLE_INITIAL_RADIUS;
            }
            break;
        }
        particle->angle -= particle->angularVelocity;
    }
    object->textureS = (object->textureS + 1) & SCENE_EMITTER_TEXTURE_COORDINATE_MASK;
    object->textureT = (object->textureT + 2) & SCENE_EMITTER_TEXTURE_COORDINATE_MASK;
}
