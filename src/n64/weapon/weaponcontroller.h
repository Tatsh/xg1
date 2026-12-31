#ifndef XG1_WEAPONCONTROLLER_H
#define XG1_WEAPONCONTROLLER_H

#include "n64/race/racer.h"
#include "n64/scene/scene.h"
#include "n64/weapon/weaponmount.h"

enum { WEAPON_CONTROLLER_DEPLOYING = 1, WEAPON_CONTROLLER_DETACHED = 5 };

/* shortcut: this prefix excludes later controller state, extend before allocation or array use. */
typedef struct {
    SceneObject scene;
    f32 position[3];
    Gfx *displayListStart;
    u32 flags;
    Lights7 lightSets[2];
    s32 ambientPlaneIndex;
    s32 frameParity; /* +0x11c */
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

/** Uniform scale applied before chassis orientation.
 * @ghidraAddress USA: 0x8009dbf8
 */
extern const f32 g_flCompoundMountFirstScale;
/** Uniform scale applied after chassis orientation.
 * @ghidraAddress USA: 0x8009dbfc
 */
extern const f32 g_flCompoundMountSecondScale;
/** Local point transformed to the first racer weapon mount.
 * @ghidraAddress USA: 0x8009dc00
 */
extern const f32 g_adCompoundMountLocalPoint[3];

/** Compose two scales with the racer's chassis direction and controller up vector.
 * Add attachment displacement to the racer's second chassis endpoint, then transform
 * the local point. The first weapon mount receives the resulting world position.
 * @param controller Writable controller with a valid racer and attachment displacement state.
 * @pre Matrix helpers are available; vectors and matrix arithmetic are finite.
 * @ghidraAddress USA: 0x800d193c
 */
void UpdateCompoundScaleWeaponMount(struct RacerWeaponControllerCandidate *controller);

#endif
