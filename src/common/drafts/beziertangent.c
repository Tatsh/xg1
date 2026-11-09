#include "common/bezierbuild.h"

void CalculateBezierControlPointFromBlendedTangents(
    f64 result[3], f64 previous[3], f64 current[3], f64 next[3], f64 tangentScale, f64 blend) {
    f64 incoming[3];
    f64 outgoing[3];
    f64 tangent[3];
    f64 length;
    f64 unit;
    f64 x, y, z;

    if (!previous) {
        result[0] = current[0];
        result[1] = current[1];
        result[2] = current[2];
        return;
    }
    x = current[0] - previous[0];
    y = current[1] - previous[1];
    z = current[2] - previous[2];
    length = __builtin_sqrtf(x * x + y * y + z * z);
    incoming[0] = x;
    incoming[1] = y;
    incoming[2] = z;
    if (length > g_dBezierIncomingMinimumLength) {
        length = g_dBezierIncomingUnitLength / length;
        incoming[0] *= length;
        incoming[1] *= length;
        incoming[2] *= length;
    } else {
        incoming[0] = 0.0;
        incoming[1] = 0.0;
        incoming[2] = g_dBezierIncomingFallbackZ;
    }
    x = next[0] - current[0];
    y = next[1] - current[1];
    z = next[2] - current[2];
    length = __builtin_sqrtf(x * x + y * y + z * z);
    outgoing[0] = x;
    outgoing[1] = y;
    outgoing[2] = z;
    if (length > g_dBezierOutgoingMinimumLength) {
        length = g_dBezierOutgoingUnitLength / length;
        outgoing[0] *= length;
        outgoing[1] *= length;
        outgoing[2] *= length;
    } else {
        outgoing[0] = 0.0;
        outgoing[1] = 0.0;
        outgoing[2] = g_dBezierOutgoingFallbackZ;
    }
    unit = g_dBezierTangentBlendUnit;
    x = incoming[0] * blend + outgoing[0] * (unit - blend);
    y = incoming[1] * blend + outgoing[1] * (unit - blend);
    z = incoming[2] * blend + outgoing[2] * (unit - blend);
    length = __builtin_sqrtf(x * x + y * y + z * z);
    tangent[0] = x;
    tangent[1] = y;
    tangent[2] = z;
    if (length > g_dBezierBlendedMinimumLength) {
        length = unit / length;
        tangent[0] *= length;
        tangent[1] *= length;
        tangent[2] *= length;
    } else {
        tangent[0] = 0.0;
        tangent[1] = 0.0;
        tangent[2] = unit;
    }
    length = __builtin_sqrtf((current[0] - next[0]) * (current[0] - next[0]) +
                             (current[1] - next[1]) * (current[1] - next[1]) +
                             (current[2] - next[2]) * (current[2] - next[2]));
    length *= tangentScale;
    tangent[0] *= length;
    tangent[1] *= length;
    tangent[2] *= length;
    result[0] = current[0] + tangent[0];
    result[1] = current[1] + tangent[1];
    result[2] = current[2] + tangent[2];
}
