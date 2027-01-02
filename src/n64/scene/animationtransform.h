#ifndef XG1_N64_ANIMATIONTRANSFORM_H
#define XG1_N64_ANIMATIONTRANSFORM_H

/**
 * @file
 * Camera offset, model distance limit, and the model transform of scene animation slots.
 */

#include "common/animationorientation.h"

/** Camera-relative translation origin used for world-coordinate animation slots.
 * Components are converted to double before subtraction from slot positions.
 * @ghidraAddress USA: 0x8017ae50
 */
extern f32 g_adSceneAnimationCameraOffset[3];
/** X-component scalar alias of g_adSceneAnimationCameraOffset.
 * @ghidraAddress USA: 0x8017ae50
 */
extern f32 g_flSceneAnimationCameraOffsetX;
/** Y-component scalar alias of g_adSceneAnimationCameraOffset.
 * @ghidraAddress USA: 0x8017ae54
 */
extern f32 g_flSceneAnimationCameraOffsetY;
/** Z-component scalar alias of g_adSceneAnimationCameraOffset.
 * @ghidraAddress USA: 0x8017ae58
 */
extern f32 g_flSceneAnimationCameraOffsetZ;
/** Distance limit for world-coordinate model transforms, squared in float precision.
 * Slots exactly on the limit remain visible. Local-coordinate mode bypasses culling.
 * @ghidraAddress USA: 0x8017ae5c
 */
extern f32 g_flSceneAnimationMaximumModelDistance;

/** Allocate a scene matrix slot and submit an animation model transform when visible.
 * World-coordinate mode translates relative to the camera, swaps Y/Z, and negates the
 * orientation axes. Local mode uses slot coordinates directly. Construct and normalise
 * the side axis, scale all basis rows, invert the matrix Y components, and pack to RSP
 * fixed point. Apply pending animation lighting before the matrix conversion.
 * @param slot Readable complete slot with finite position, scale, and orientation vectors.
 * @return One after a modelview-load command; zero when world-distance culling rejects it.
 * @pre Scene matrix count has a free slot and viewport bank is zero or one. Matrix, command,
 * slot, and lighting allocations satisfy their helpers' bounds and do not overlap.
 * Squared distances, scaled components, and packed fixed-point values remain representable.
 * The matrix count advances even when culled; culling preserves lighting and command state.
 * @ghidraAddress USA: 0x800f8dd0
 */
s32 ApplySceneAnimationModelTransform(SceneAnimationSlot *slot);

#endif
