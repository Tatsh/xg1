#ifndef XG1_WEAPONCONTROLLER_H
#define XG1_WEAPONCONTROLLER_H

#include "racer.h"
#include "scene.h"
#include "weaponmount.h"

enum { WEAPON_CONTROLLER_DEPLOYING = 1, WEAPON_CONTROLLER_DETACHED = 5 };

/* shortcut: this prefix excludes later controller state, extend before allocation or array use. */
typedef struct {
    SceneObject scene;
    f32 position[3];
    Gfx *displayListStart;
    u32 flags;
    Lights7 lightSets[2];
    s32 ambientPlaneIndex;
    u8 unrecoveredLightBookkeeping[4]; /* +0x11c */
    s32 lightCounts[2];
    RacerState *racer;
    f32 deploymentOffset[3];
    f32 upVector[3];
    f32 addedOffset[3];
    f32 detachmentVelocity[3];
    s32 activeMountMask;
    s32 phase;
    s32 weaponType;
    s32 transitionWeight;
    f32 motionOscillation;
} RacerWeaponControllerPrefix;

/** @ghidraAddress USA: 0x800d1258 */
Gfx *CalculateWeaponAttachmentDisplacement(SceneObject *object);

#endif
