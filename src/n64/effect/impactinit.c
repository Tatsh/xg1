#include "n64/effect/impactinit.h"

#include "n64/effect/racerimpactrender.h"
#include "n64/results/presentation.h"
#include "n64/scene/sceneallocation.h"

s32 CreateRacerImpactEffect(RacerPhysicsStateCandidate *racer) {
    RacerImpactEffectCandidate *effect;

    effect = AllocateSceneObject(sizeof(*effect));
    if (effect) {
        effect->renderable.scene.update = (SceneObjectUpdate *)UpdateRacerImpactAndAreaField;
        effect->racer = racer;
        effect->renderable.scene.render = (SceneObjectRender *)RenderRacerImpactAndAreaField;
        effect->renderable.flags |= RACER_IMPACT_SCENE_ENABLED;
        effect->renderable.position[0] = racer->chassisEndpoints[1][0];
        effect->renderable.position[1] = racer->chassisEndpoints[1][1];
        effect->renderable.position[2] = racer->chassisEndpoints[1][2];
        effect->impactDirection.values[0] = 0;
        effect->impactDirection.values[1] = 0;
        effect->impactDirection.values[2] = RACER_IMPACT_INITIAL_DIRECTION_LENGTH;
        effect->facingDirection.values[0] = 0;
        effect->facingDirection.values[1] = 0;
        effect->facingDirection.values[2] = RACER_IMPACT_INITIAL_DIRECTION_LENGTH;
        effect->upVector.values[0] = 0;
        effect->upVector.values[1] = 1.0f;
        effect->upVector.values[2] = 0;
        effect->animatedScale[0] = 1.0f;
        effect->animatedScale[1] = 1.0f;
        effect->animatedScale[2] = 1.0f;
        effect->baseScale[0] =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex].scale[0];
        effect->baseScale[1] =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex].scale[1];
        effect->baseScale[2] =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex].scale[2];
        effect->modelTranslation[0] =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex].translation[0];
        effect->modelTranslation[1] =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex].translation[1];
        effect->modelTranslation[2] =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex].translation[2];
        racer->damageScale =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex].damageScale;
        racer->primaryWeaponEnergyScale =
            g_adRacerImpactVehicleParameters[racer->vehicleParameters->vehicleIndex]
                .weaponEnergyScale;
        effect->environmentOpacity = 0;
        effect->unrecovered13d[0] = RACER_IMPACT_OPAQUE;
        effect->unrecovered13d[1] = RACER_IMPACT_OPAQUE;
        effect->primitiveOpacity = RACER_IMPACT_OPAQUE;
        effect->textureOffsetT = 0;
        effect->textureOffsetS = 0;
        effect->phase = RACER_IMPACT_IDLE;
        effect->remainingFrames = RACER_IMPACT_INITIAL_HOLD_FRAMES;
        effect->weight = 0;
        effect->cycleTick = RACER_IMPACT_CYCLE_LAST;
        effect->unrecovered14c = 0;
        effect->soundEffectHandle = RACER_IMPACT_NO_SOUND;
        effect->lastRenderFrame = g_dwRaceHudRenderFrameCounter - 1;
        return RACER_IMPACT_CREATE_RESULT;
    }
    return RACER_IMPACT_CREATE_RESULT;
}
