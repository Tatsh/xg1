#include "gu.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponcontroller.h"

Gfx *CalculateWeaponAttachmentDisplacement(SceneObject *object) {
    RacerWeaponControllerPrefix *controller = (RacerWeaponControllerPrefix *)object;
    RacerState *racer = controller->racer;
    Gfx *cursor;
    f64 arc;
    f64 forward;
    f32 progress;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;

    switch (controller->phase) {
    case WEAPON_CONTROLLER_DEPLOYING:
        controller->deploymentOffset[0] =
            racer->upVector[0] * g_flWeaponDeploymentUpOffset -
            racer->weaponAimDirection[0] * g_flWeaponDeploymentForwardOffset;
        controller->deploymentOffset[1] =
            racer->upVector[1] * g_flWeaponDeploymentUpOffset -
            racer->weaponAimDirection[1] * g_flWeaponDeploymentForwardOffset;
        controller->deploymentOffset[2] =
            racer->upVector[2] * g_flWeaponDeploymentUpOffset -
            racer->weaponAimDirection[2] * g_flWeaponDeploymentForwardOffset;
        arc = (f64)coss((u16)controller->transitionWeight) * g_dWeaponDeploymentArcAmplitude;
        offsetX = (f32)((f64)racer->upVector[0] * arc * g_dWeaponDeploymentWeightScale);
        offsetY = (f32)((f64)racer->upVector[1] * arc * g_dWeaponDeploymentWeightScale);
        offsetZ = (f32)((f64)racer->upVector[2] * arc * g_dWeaponDeploymentWeightScale);
        progress = (f32)((f64)controller->transitionWeight * g_dWeaponDeploymentWeightScale);
        forward = (f64)progress * g_dWeaponDeploymentForwardDistance;
        offsetX = (f32)((f64)offsetX + (f64)racer->weaponAimDirection[0] * forward);
        offsetY = (f32)((f64)offsetY + (f64)racer->weaponAimDirection[1] * forward);
        offsetZ = (f32)((f64)offsetZ + (f64)racer->weaponAimDirection[2] * forward);
        controller->position[0] = controller->deploymentOffset[0] + offsetX;
        controller->position[1] = controller->deploymentOffset[1] + offsetY;
        controller->position[2] = controller->deploymentOffset[2] + offsetZ;
        cursor = g_pAlternateDisplayListCursor;
        break;
    case WEAPON_CONTROLLER_DETACHED:
        controller->position[0] = controller->deploymentOffset[0];
        controller->position[1] = controller->deploymentOffset[1];
        controller->position[2] = controller->deploymentOffset[2];
        cursor = g_pAlternateDisplayListCursor;
        break;
    default:
        controller->position[0] = 0;
        controller->position[1] = 0;
        controller->position[2] = 0;
        cursor = g_pGraphicsCommandWriteCursor;
        break;
    }
    controller->position[0] += controller->addedOffset[0];
    controller->position[1] += controller->addedOffset[1];
    controller->position[2] += controller->addedOffset[2];
    return cursor;
}
