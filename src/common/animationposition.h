#ifndef XG1_COMMON_ANIMATIONPOSITION_H
#define XG1_COMMON_ANIMATIONPOSITION_H

/**
 * @file
 * Per-frame position interpolation of a scene animation slot.
 */

#include "common/animationorientation.h"

/**
 * Update an animation position from two sampled cubic curves and retain usable displacement.
 * Always copy the current position into previousPosition first. With frame keys, select each
 * frame's motion segment and position parameter, convert its twelve signed fixed coordinates
 * to double, evaluate both curves, then blend their results. The float blend fraction is
 * promoted to double without clamping. Without frame keys, preserve current position and do
 * not access motion keys or frame indices. Replace forward with current minus previous position
 * only when its squared length is strictly greater than ANIMATION_DIRECTION_MINIMUM_SQUARED.
 * The displacement is not normalised; small or unordered squared lengths preserve forward.
 * @param slot Writable complete animation slot with naturally aligned double storage.
 * @param firstFrame First frame-key index, used only when frameKeys is nonnull.
 * @param secondFrame Second frame-key index, used only when frameKeys is nonnull.
 * @param fraction Float blend weight; normally zero through one, but extrapolation is permitted.
 * @pre Selected frame records, their motion segments, and slot storage remain valid. Frame
 * indices and motion references are in bounds. Curve input and intermediate arithmetic are
 * finite when curves are evaluated. Slot storage does not overlap its resource arrays.
 * @ghidraAddress USA: 0x800f6370
 */
void InterpolateSceneAnimationSlotPosition(SceneAnimationSlot *slot,
                                           s32 firstFrame,
                                           s32 secondFrame,
                                           f32 fraction);

#endif
