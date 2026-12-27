#include "common/bezierbuild.h"

void BuildAndSampleCubicBezierSegment(f64 previous[3],
                                      f64 start[3],
                                      f64 end[3],
                                      f64 next[3],
                                      f64 startScale,
                                      f64 startBlend,
                                      f64 endScale,
                                      f64 endBlend,
                                      f64 samples[][3],
                                      s32 count) {
    f64 controlPoints[4][3];
    f64(*points)[3];
    f64(*sample)[3];
    s32 index;
    f64 *first = controlPoints[0];

    first[0] = start[0];
    first[1] = start[1];
    first[2] = start[2];
    controlPoints[3][0] = end[0];
    controlPoints[3][1] = end[1];
    controlPoints[3][2] = end[2];
    CalculateBezierControlPointFromBlendedTangents(
        controlPoints[1], previous, start, end, startScale, startBlend);
    CalculateBezierControlPointFromBlendedTangents(
        controlPoints[2], next, end, start, endScale, g_dBezierSamplingBlendUnit - endBlend);
    sample = samples;
    points = controlPoints;
    for (index = 0; index < count; index++) {
        EvaluateCubicBezierPosition(points, (f64)index / (count - 1), *sample);
        sample++;
    }
}
