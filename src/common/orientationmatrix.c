#include "common/orientationmatrix.h"

void BuildDirectionUpOrientationMatrixF(
    f32 matrix[4][4], f32 directionX, f32 directionY, f32 directionZ, f32 upX, f32 upY, f32 upZ) {
    /* The original frame reserves an unused matrix before the basis vectors. */
    f32 unused[4][4];
    f32 right[3];
    f32 up[3];
    f32 direction[3];
    f32 rightLength, upLength, directionLength;
    f32 rightX, rightY, rightZ;
    f32 correctedUpX, correctedUpY, correctedUpZ;
    f32 forwardX, forwardY, forwardZ;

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
    rightX = right[0] / rightLength;
    rightY = right[1] / rightLength;
    rightZ = right[2] / rightLength;
    correctedUpX = up[0] / upLength;
    correctedUpY = up[1] / upLength;
    correctedUpZ = up[2] / upLength;
    forwardX = direction[0] / directionLength;
    forwardY = direction[1] / directionLength;
    forwardZ = direction[2] / directionLength;
    matrix[0][3] = 0;
    matrix[1][3] = 0;
    matrix[2][3] = 0;
    matrix[3][0] = 0;
    matrix[3][1] = 0;
    matrix[3][2] = 0;
    right[0] = rightX;
    right[1] = rightY;
    right[2] = rightZ;
    up[0] = correctedUpX;
    up[1] = correctedUpY;
    up[2] = correctedUpZ;
    direction[0] = forwardX;
    direction[1] = forwardY;
    direction[2] = forwardZ;
    matrix[0][0] = rightX;
    matrix[0][1] = rightY;
    matrix[0][2] = rightZ;
    matrix[1][0] = correctedUpX;
    matrix[1][1] = correctedUpY;
    matrix[1][2] = correctedUpZ;
    matrix[2][0] = forwardX;
    matrix[2][1] = forwardY;
    matrix[2][2] = forwardZ;
    matrix[3][3] = g_flOrientationMatrixHomogeneousUnit;
}
