#ifndef XG1_N64_FIXEDORIENTATION_H
#define XG1_N64_FIXEDORIENTATION_H

/**
 * @file
 * Fixed-point orientation matrices built from a direction and an up vector.
 */

#include "n64/graphics/matrix.h"

/** Positive Z substituted for an exactly zero negated direction.
 * @ghidraAddress USA: 0x8004bc7c
 */
extern const f32 g_flFixedOrientationDirectionFallbackZ;
/** Positive Y substituted for an exactly zero negated up vector.
 * @ghidraAddress USA: 0x8004bc80
 */
extern const f32 g_flFixedOrientationUpFallbackY;
/** Positive X substituted for an exactly zero first cross product.
 * @ghidraAddress USA: 0x8004bc84
 */
extern const f32 g_flFixedOrientationCrossFallbackX;
/** Double-precision increment added to negated up Z in the second degeneracy check.
 * @ghidraAddress USA: 0x8004bc88
 */
extern const f64 g_dFixedOrientationUpPerturbation;
/** Positive X substituted if the perturbed cross product is exactly zero.
 * @ghidraAddress USA: 0x8004bc90
 */
extern const f32 g_flFixedOrientationPerturbedCrossFallbackX;
/** Positive X substituted for an exactly zero recomputed up vector.
 * @ghidraAddress USA: 0x8004bc94
 */
extern const f32 g_flFixedOrientationRecomputedUpFallbackX;
/** Scale of 65536 converting normalised basis elements to signed 16.16 units.
 * @ghidraAddress USA: 0x8004bc98
 */
extern const f32 g_flFixedOrientationFixedScale;

#endif
