#include "common/trianglenormal.h"

s32 ComputeShortTriangleUnitNormal(const s16 first[3],
                                   const s16 second[3],
                                   const s16 third[3],
                                   f32 normal[3]) {
    f32 firstX, firstY, firstZ;
    f32 secondX, secondY, secondZ;
    f32 length;

    firstX = (f32)(second[0] - first[0]);
    firstY = (f32)(second[1] - first[1]);
    firstZ = (f32)(second[2] - first[2]);
    secondX = (f32)(third[0] - first[0]);
    secondY = (f32)(third[1] - first[1]);
    secondZ = (f32)(third[2] - first[2]);
    if (firstX == 0.0f && firstY == 0.0f && firstZ == 0.0f) {
        return 0;
    }
    if (secondX == 0.0f && secondY == 0.0f && secondZ == 0.0f) {
        return 0;
    }
    if (firstX == secondX && firstY == secondY && firstZ == secondZ) {
        return 0;
    }
    normal[0] = firstY * secondZ - firstZ * secondY;
    normal[1] = firstZ * secondX - firstX * secondZ;
    normal[2] = firstX * secondY - firstY * secondX;
    length = __builtin_sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
    normal[0] /= length;
    normal[1] /= length;
    normal[2] /= length;
    return 1;
}
