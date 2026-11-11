#include "common/bezierbuild.h"

const f64 g_dBezierSamplingBlendUnit = 1.0;

void BuildAndSampleCubicBezierSegment(f64 previous[3],
                                      f64 start[3],
                                      f64 end[3],
                                      f64 next[3],
                                      s32 unusedArgument,
                                      f64 startScale,
                                      f64 startBlend,
                                      f64 endScale,
                                      f64 endBlend,
                                      f64 samples[][3],
                                      s32 count) {
    f64 controlPoints[4][3];
    f64 denominator;
    f64 *sample;
    s32 index;

    controlPoints[0][0] = start[0];
    controlPoints[0][1] = start[1];
    controlPoints[0][2] = start[2];
    controlPoints[3][0] = end[0];
    controlPoints[3][1] = end[1];
    controlPoints[3][2] = end[2];
    CalculateBezierControlPointFromBlendedTangents(
        controlPoints[1], previous, start, end, startScale, startBlend);
    CalculateBezierControlPointFromBlendedTangents(
        controlPoints[2], next, end, start, endScale, g_dBezierSamplingBlendUnit - endBlend);
    index = 0;
    sample = &samples[0][0];
    if (count > 0) {
        denominator = (f64)(count - 1);
        do {
            EvaluateCubicBezierPosition(controlPoints, (f64)index / denominator, sample);
            sample += 3;
            index++;
        } while (index < count);
    }
}
