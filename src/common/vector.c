#include "vector.h"

void CalculateFloatTriangleCrossProduct(f32 first[3], f32 second[3], f32 third[3], f32 result[3]) {
    f32 firstEdge[3];
    f32 secondEdge[3];

    firstEdge[0] = second[0] - first[0];
    firstEdge[1] = second[1] - first[1];
    firstEdge[2] = second[2] - first[2];
    secondEdge[0] = third[0] - first[0];
    secondEdge[1] = third[1] - first[1];
    secondEdge[2] = third[2] - first[2];
    result[0] = firstEdge[1] * secondEdge[2] - firstEdge[2] * secondEdge[1];
    result[1] = firstEdge[2] * secondEdge[0] - firstEdge[0] * secondEdge[2];
    result[2] = firstEdge[0] * secondEdge[1] - firstEdge[1] * secondEdge[0];
}

void NormalizeVectorComponentsUnchecked(f32 *x, f32 *y, f32 *z) {
    f32 length;

    length = __builtin_sqrtf(*x * *x + *y * *y + *z * *z);
    *x /= length;
    *y /= length;
    *z /= length;
}

f32 DotProduct3(const f32 first[3], const f32 second[3]) {
    return first[0] * second[0] + first[1] * second[1] + first[2] * second[2];
}

f32 DotTrackCollisionVectors(const f32 first[3], const f32 second[3]) {
    return first[0] * second[0] + first[1] * second[1] + first[2] * second[2];
}
