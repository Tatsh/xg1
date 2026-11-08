#include "common/drafts/orientationmatrix.h"

#include "common/libultra/include/memory.h"

void BuildDirectionUpOrientationMatrixF(
    f32 matrix[4][4], f32 directionX, f32 directionY, f32 directionZ, f32 upX, f32 upY, f32 upZ) {
    f32 rotation[4][4];
    f32 right[3];
    f32 up[3];
    f32 direction[3];
    f32 rightLength, upLength, directionLength;

    direction[0] = -directionX;
    direction[1] = -directionY;
    direction[2] = -directionZ;
    up[0] = -upX;
    up[1] = -upY;
    up[2] = -upZ;
    if (direction[0] == 0 && direction[1] == 0 && direction[2] == 0) {
        direction[2] = g_flOrientationMatrixDirectionFallbackZ;
    }
    if (up[0] == 0 && up[1] == 0 && up[2] == 0) {
        up[1] = g_flOrientationMatrixUpFallbackY;
    }
    right[0] = direction[1] * up[2] - direction[2] * up[1];
    right[1] = direction[2] * up[0] - direction[0] * up[2];
    right[2] = direction[0] * up[1] - direction[1] * up[0];
    if (right[0] == 0 && right[1] == 0 && right[2] == 0) {
        right[0] = g_flOrientationMatrixCrossFallbackX;
    }
    if (right[0] == 0 && right[1] == 0 && right[2] == 0) {
        up[2] += g_dOrientationMatrixUpPerturbation;
        right[0] = direction[1] * up[2] - direction[2] * up[1];
        right[1] = direction[2] * up[0] - direction[0] * up[2];
        right[2] = direction[0] * up[1] - direction[1] * up[0];
        if (right[0] == 0 && right[1] == 0 && right[2] == 0) {
            right[0] = g_flOrientationMatrixPerturbedCrossFallbackX;
        }
    }
    up[0] = direction[1] * right[2] - direction[2] * right[1];
    up[1] = direction[2] * right[0] - direction[0] * right[2];
    up[2] = direction[0] * right[1] - direction[1] * right[0];
    if (up[0] == 0 && up[1] == 0 && up[2] == 0) {
        up[0] = g_flOrientationMatrixRecomputedUpFallbackX;
    }
    rightLength = __builtin_sqrtf(right[0] * right[0] + right[1] * right[1] + right[2] * right[2]);
    upLength = __builtin_sqrtf(up[0] * up[0] + up[1] * up[1] + up[2] * up[2]);
    directionLength = __builtin_sqrtf(direction[0] * direction[0] + direction[1] * direction[1] +
                                      direction[2] * direction[2]);
    right[0] /= rightLength;
    right[1] /= rightLength;
    right[2] /= rightLength;
    up[0] /= upLength;
    up[1] /= upLength;
    up[2] /= upLength;
    direction[0] /= directionLength;
    direction[1] /= directionLength;
    direction[2] /= directionLength;
    rotation[0][3] = 0;
    rotation[1][3] = 0;
    rotation[2][3] = 0;
    rotation[3][0] = 0;
    rotation[3][1] = 0;
    rotation[3][2] = 0;
    rotation[0][0] = right[0];
    rotation[0][1] = right[1];
    rotation[0][2] = right[2];
    rotation[1][0] = up[0];
    rotation[1][1] = up[1];
    rotation[1][2] = up[2];
    rotation[2][0] = direction[0];
    rotation[2][1] = direction[1];
    rotation[2][2] = direction[2];
    rotation[3][3] = g_flOrientationMatrixHomogeneousUnit;
    memcpy(matrix, rotation, sizeof(rotation));
}
