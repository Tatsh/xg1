#ifndef XG1_VECTOR_H
#define XG1_VECTOR_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80054668 */
void NormalizeVectorComponentsUnchecked(f32 *x, f32 *y, f32 *z);

/** @ghidraAddress USA: 0x800559e8 */
f32 DotProduct3(const f32 first[3], const f32 second[3]);

/** @ghidraAddress USA: 0x800ae7f8 */
f32 DotTrackCollisionVectors(const f32 first[3], const f32 second[3]);

/** @ghidraAddress USA: 0x800f754c */
void CalculateCrossProduct3(
    f64 ax, f64 ay, f64 az, f64 bx, f64 by, f64 bz, f64 *outX, f64 *outY, f64 *outZ);

#endif
