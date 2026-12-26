#include "common/bezierbuild.h"

void CalculateBezierControlPointFromBlendedTangents(
    f64 result[3], f64 previous[3], f64 current[3], f64 next[3], f64 tangentScale, f64 blend) {
    f64 incoming[3];
    f64 outgoing[3];
    f64 tangent[3];
    f64 vectorLength;
    f64 tangentLength;
    f64 unit;
    f64 incomingX, incomingY, incomingZ;
    f64 outgoingX, outgoingY, outgoingZ;
    f64 x, y, z;
    f64 distance;

    if (!previous) {
        result[0] = current[0];
        result[1] = current[1];
        result[2] = current[2];
        return;
    }
    incomingX = current[0] - previous[0];
    incomingY = current[1] - previous[1];
    incomingZ = current[2] - previous[2];
    vectorLength =
        __builtin_sqrtf(incomingX * incomingX + incomingY * incomingY + incomingZ * incomingZ);
    incoming[0] = incomingX;
    incoming[1] = incomingY;
    incoming[2] = incomingZ;
    if (vectorLength > g_dBezierIncomingMinimumLength) {
        vectorLength = g_dBezierIncomingUnitLength / vectorLength;
        incoming[0] *= vectorLength;
        incoming[1] *= vectorLength;
        incoming[2] *= vectorLength;
    } else {
        incoming[0] = 0.0;
        incoming[1] = 0.0;
        incoming[2] = g_dBezierIncomingFallbackZ;
    }

    outgoingX = next[0] - current[0];
    outgoingY = next[1] - current[1];
    outgoingZ = next[2] - current[2];
    vectorLength =
        __builtin_sqrtf(outgoingX * outgoingX + outgoingY * outgoingY + outgoingZ * outgoingZ);
    outgoing[0] = outgoingX;
    outgoing[1] = outgoingY;
    outgoing[2] = outgoingZ;
    if (vectorLength > g_dBezierOutgoingMinimumLength) {
        vectorLength = g_dBezierOutgoingUnitLength / vectorLength;
        outgoing[0] *= vectorLength;
        outgoing[1] *= vectorLength;
        outgoing[2] *= vectorLength;
    } else {
        outgoing[0] = 0.0;
        outgoing[1] = 0.0;
        outgoing[2] = g_dBezierOutgoingFallbackZ;
    }

    unit = g_dBezierTangentBlendUnit;
    x = incoming[0] * blend + outgoing[0] * (unit - blend);
    y = incoming[1] * blend + outgoing[1] * (unit - blend);
    z = incoming[2] * blend + outgoing[2] * (unit - blend);
    tangentLength = __builtin_sqrtf(x * x + y * y + z * z);
    tangent[0] = x;
    tangent[1] = y;
    tangent[2] = z;
    if (tangentLength > g_dBezierBlendedMinimumLength) {
        tangentLength = unit / tangentLength;
        tangent[0] *= tangentLength;
        tangent[1] *= tangentLength;
        tangent[2] *= tangentLength;
    } else {
        tangent[0] = 0.0;
        tangent[1] = 0.0;
        tangent[2] = unit;
    }

    distance = __builtin_sqrtf((current[0] - next[0]) * (current[0] - next[0]) +
                               (current[1] - next[1]) * (current[1] - next[1]) +
                               (current[2] - next[2]) * (current[2] - next[2]));
    distance *= tangentScale;
    tangent[0] *= distance;
    tangent[1] *= distance;
    tangent[2] *= distance;
    result[0] = current[0] + tangent[0];
    result[1] = current[1] + tangent[1];
    result[2] = current[2] + tangent[2];
}
