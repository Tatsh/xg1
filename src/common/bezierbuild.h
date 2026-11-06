#ifndef XG1_BEZIERBUILD_H
#define XG1_BEZIERBUILD_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x800f75ac */
void EvaluateCubicBezierPosition(f64 controlPoints[4][3], f64 parameter, f64 result[3]);

/** @ghidraAddress USA: 0x800f7784 */
void CalculateBezierControlPointFromBlendedTangents(
    f64 result[3], f64 previous[3], f64 current[3], f64 next[3], f64 tangentScale, f64 blend);

/** @ghidraAddress USA: 0x800f7a88 */
void BuildCubicBezierControlPointsFromNeighbors(f64 previous[3],
                                                f64 start[3],
                                                f64 end[3],
                                                f64 next[3],
                                                f64 startScale,
                                                f64 startBlend,
                                                f64 endScale,
                                                f64 endBlend,
                                                f64 result[4][3]);

/** @ghidraAddress USA: 0x8009ec88 */
extern const f64 g_dBezierBlendUnit;

#endif
