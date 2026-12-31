#include "n64/effect/randomdrift.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/sceneemitterupdate.h"

enum {
    RANDOM_DRIFT_SCENE_BYTES = 56,
    RANDOM_DRIFT_SCENE_FLAGS = 4,
    RANDOM_DRIFT_INITIAL_TARGET_TICKS = 500
};

void InitializeRandomHorizontalDrift(void) {
    RandomDriftSceneObject *object = AllocateSceneObject(RANDOM_DRIFT_SCENE_BYTES);

    if (object != 0) {
        object->renderable.flags = RANDOM_DRIFT_SCENE_FLAGS;
        object->renderable.scene.update = (SceneObjectUpdate *)UpdateRandomHorizontalDrift;
        object->renderable.scene.render = 0;
        object->renderable.position[0] = 0.0f;
        object->renderable.position[1] = g_flRandomDriftInitialPositionY;
        object->renderable.position[2] = g_flRandomDriftInitialPositionZ;
        g_adSceneParticleDrift[0] = 0.0f;
        g_adSceneParticleDrift[1] = 0.0f;
        g_adSceneParticleDrift[2] = 0.0f;
        object->target[0] = g_flRandomDriftInitialTargetX;
        object->target[1] = 0.0f;
        object->target[2] = 0.0f;
        object->targetTicks = RANDOM_DRIFT_INITIAL_TARGET_TICKS;
    }
}
