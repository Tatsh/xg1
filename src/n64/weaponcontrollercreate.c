#include "n64/drafts/racerreset.h"
#include "n64/drafts/visiblescene.h"
#include "n64/drafts/weaponrender.h"
#include "n64/drafts/weaponrender_types.h"
#include "n64/drafts/weaponupdate.h"
#include "n64/lighting.h"
#include "n64/sceneallocation.h"

RacerWeaponControllerCandidate *CreateRacerWeaponController(RacerPhysicsStateCandidate *racer) {
    RacerWeaponControllerCandidate *controller;
    s32 mount;

    controller = AllocateSceneObject(sizeof(*controller));
    if (!controller) {
        return 0;
    }
    InitializePairedLightSets(&controller->lighting);
    controller->renderable.scene.update = (SceneObjectUpdate *)UpdateRacerWeaponController;
    controller->renderable.scene.render = (SceneObjectRender *)RenderRacerWeaponController;
    controller->renderable.position[0] = 0.0f;
    controller->renderable.position[1] = 0.0f;
    controller->renderable.position[2] = 0.0f;
    controller->deploymentOffset[0] = 0.0f;
    controller->deploymentOffset[1] = 0.0f;
    controller->deploymentOffset[2] = 0.0f;
    controller->upVector[0] = 0.0f;
    controller->upVector[2] = 0.0f;
    controller->addedOffset[0] = 0.0f;
    controller->addedOffset[1] = 0.0f;
    controller->addedOffset[2] = 0.0f;
    controller->phase = 0;
    controller->transitionWeight = 0;
    controller->racer = racer;
    controller->baseHingeAngle = 0.0f;
    controller->tipHingeAngle = 0.0f;
    controller->updateHingeMatrices = 1;
    controller->attachmentVerticalOffset = 0.0f;
    controller->activeMountMask = 0;
    controller->mountConfiguration = 0;
    controller->renderable.flags |= VISIBLE_SCENE_DEFERRED;
    controller->upVector[1] = 1.0f;
    for (mount = 0; mount < RACER_WEAPON_MOUNT_COUNT; mount++) {
        racer->weaponMountPositions[mount][0] = 0.0f;
        racer->weaponMountPositions[mount][1] = 0.0f;
        racer->weaponMountPositions[mount][2] = 0.0f;
    }
    return controller;
}
