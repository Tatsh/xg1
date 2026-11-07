#ifndef XG1_SCENEHOOKS_H
#define XG1_SCENEHOOKS_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x800b1988 */
void SkipTrackCollisionHook(void *object, void *previous);

/** @ghidraAddress USA: 0x800c4dc4 */
void SkipWeaponFormationControllerRendering(void *view, void *effect, s32 viewIndex);

/** @ghidraAddress USA: 0x800f8a48 */
void SkipSceneAnimationSlotReuseCleanup(s32 kind, void *slot, s32 release);

/** @ghidraAddress USA: 0x80100818 */
void UpdateReusableLensFlarePoolNoOp(void *object, void *previous);

/** @ghidraAddress USA: 0x801019f4 */
void SkipCameraFacingBillboardUpdate(void *object, void *previous);

#endif
