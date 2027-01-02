#ifndef XG1_SCENEHOOKS_H
#define XG1_SCENEHOOKS_H

/**
 * @file
 * Empty scene, effect, and animation callbacks installed where a subtype has no work to do.
 */

#include "ultratypes.h"

/** Return without observable state changes.
 * The routine has no verified callers; its current name is provisional.
 * @ghidraAddress USA: 0x800a2e28
 */
void SkipCameraSetupHook(void);

/**
 * Empty update callback of procedural textured quads.
 * @param object Unused scene object.
 * @param previous Unused list predecessor.
 * @ghidraAddress USA: 0x800b1988
 */
void SkipTrackCollisionHook(void *object, void *previous);

/**
 * Empty render callback of guided projectile formation controllers.
 * @param view Unused camera.
 * @param effect Unused combat-effect slot.
 * @param viewIndex Unused graphics bank.
 * @ghidraAddress USA: 0x800c4dc4
 */
void SkipWeaponFormationControllerRendering(void *view, void *effect, s32 viewIndex);

/**
 * Empty cleanup called when an animation slot is reassigned or released.
 * @param kind Unused slot kind.
 * @param slot Unused animation slot.
 * @param release Unused release flag.
 * @ghidraAddress USA: 0x800f8a48
 */
void SkipSceneAnimationSlotReuseCleanup(s32 kind, void *slot, s32 release);

/**
 * Empty update callback of the reusable lens flare pool entries.
 * @param object Unused scene object.
 * @param previous Unused list predecessor.
 * @ghidraAddress USA: 0x80100818
 */
void UpdateReusableLensFlarePoolNoOp(void *object, void *previous);

/**
 * Empty update callback of camera-facing scene billboards.
 * @param object Unused scene object.
 * @param previous Unused list predecessor.
 * @ghidraAddress USA: 0x801019f4
 */
void SkipCameraFacingBillboardUpdate(void *object, void *previous);

#endif
