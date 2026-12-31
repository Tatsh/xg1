#include "n64/effect/contacteffect.h"
#include "n64/race/racerreset.h"
#include "n64/scene/sceneallocation.h"

enum {
    CONTACT_EFFECT_SCENE_ENABLED = 1,
    CONTACT_EFFECT_CONSTRUCTOR_SCALE_WEIGHT = 0x2000,
    CONTACT_EFFECT_UNRENDERED_FRAME_OFFSET = 1,
    CONTACT_EFFECT_CONSTRUCTOR_RESULT = 1
};

#define CONTACT_EFFECT_MODEL_MIDPOINT 0.5

s32 CreateRacerContactEffect(RacerPhysicsStateCandidate *racer) {
    RacerContactEffectCandidate *object;
    f32 unit;

    object = AllocateSceneObject(sizeof(*object));
    if (object) {
        object->renderable.scene.update = (SceneObjectUpdate *)UpdateRacerContactEffect;
        object->renderable.scene.render = (SceneObjectRender *)RenderRacerContactEffect;
        object->renderable.flags |= CONTACT_EFFECT_SCENE_ENABLED;
        unit = 1.0f;
        object->renderable.position[0] = racer->chassisEndpoints[1][0];
        object->renderable.position[1] = racer->chassisEndpoints[1][1];
        object->renderable.position[2] = racer->chassisEndpoints[1][2];
        object->opacity.value = CONTACT_EFFECT_CHANNEL_MAXIMUM;
        object->direction[1] = 0.0f;
        object->direction[2] = 0.0f;
        object->up[0] = 0.0f;
        object->up[2] = 0.0f;
        object->racer = (RacerState *)racer;
        object->scaleWeight = CONTACT_EFFECT_CONSTRUCTOR_SCALE_WEIGHT;
        object->fadeWeight = 0;
        object->phase = CONTACT_EFFECT_IDLE;
        object->direction[0] = unit;
        object->up[1] = unit;
        object->contactOffset =
            (racer->pModelRoot->movementProbeRadius + racer->pModelRoot->rearRenderHeight) *
            CONTACT_EFFECT_MODEL_MIDPOINT;
        object->cachedRenderFrame =
            g_dwRaceHudRenderFrameCounter - CONTACT_EFFECT_UNRENDERED_FRAME_OFFSET;
        return CONTACT_EFFECT_CONSTRUCTOR_RESULT;
    }
    return CONTACT_EFFECT_CONSTRUCTOR_RESULT;
}
