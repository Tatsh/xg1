#include "bezierbuild.h"

void BuildCubicBezierControlPointsFromNeighbors(f64 previous[3],
                                                f64 start[3],
                                                f64 end[3],
                                                f64 next[3],
                                                f64 startScale,
                                                f64 startBlend,
                                                f64 endScale,
                                                f64 endBlend,
                                                f64 result[4][3]) {
    result[0][0] = start[0];
    result[0][1] = start[1];
    result[0][2] = start[2];
    result[3][0] = end[0];
    result[3][1] = end[1];
    result[3][2] = end[2];
    CalculateBezierControlPointFromBlendedTangents(
        result[1], previous, start, end, startScale, startBlend);
    CalculateBezierControlPointFromBlendedTangents(
        result[2], next, end, start, endScale, g_dBezierBlendUnit - endBlend);
}
