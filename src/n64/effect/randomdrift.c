#include "n64/effect/randomdrift.h"

#include "common/random.h"
#include "n64/scene/sceneemitterupdate.h"

enum {
    DRIFT_RANDOM_RANGE = 400,
    DRIFT_RANDOM_CENTER = 200,
    DRIFT_TARGET_DIVISOR = 40,
    DRIFT_MINIMUM_TARGET_TICKS = 100
};

static __inline__ f32 ApproachDriftComponent(f32 current, f32 target, f32 step) {
    s32 difference = current - target;

    if (difference == 0) {
        return current;
    }
    if (difference < 0) {
        if (-difference < step) {
            return target;
        }
        return current + step;
    }
    if (difference < step) {
        return target;
    }
    return current - step;
}

void UpdateRandomHorizontalDrift(RandomDriftSceneObject *object, SceneObject *previous) {
    if (object->targetTicks != 0) {
        object->targetTicks--;
    } else {
        object->target[0] = (GenerateBoundedGameRandom(DRIFT_RANDOM_RANGE) - DRIFT_RANDOM_CENTER) /
                            DRIFT_TARGET_DIVISOR;
        object->target[2] = (GenerateBoundedGameRandom(DRIFT_RANDOM_RANGE) - DRIFT_RANDOM_CENTER) /
                            DRIFT_TARGET_DIVISOR;
        object->targetTicks =
            GenerateBoundedGameRandom(DRIFT_RANDOM_RANGE) + DRIFT_MINIMUM_TARGET_TICKS;
    }

    g_adSceneParticleDrift[0] = ApproachDriftComponent(
        g_adSceneParticleDrift[0], object->target[0], SCENE_PARTICLE_DRIFT_STEP_X);
    g_adSceneParticleDrift[1] = ApproachDriftComponent(
        g_adSceneParticleDrift[1], object->target[1], SCENE_PARTICLE_DRIFT_STEP_Y);
    g_adSceneParticleDrift[2] = ApproachDriftComponent(
        g_adSceneParticleDrift[2], object->target[2], SCENE_PARTICLE_DRIFT_STEP_Z);
}
