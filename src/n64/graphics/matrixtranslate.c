#include "n64/graphics/matrix.h"

void BuildTranslationMatrixF(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    f32 identity = g_flTranslationMatrixIdentity;

    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][3] = 0.0f;
    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
    matrix[0][0] = identity;
    matrix[1][1] = identity;
    matrix[2][2] = identity;
    matrix[3][3] = identity;
}

void CopyMatrixWithAddedTranslation(f32 source[4][4], f32 destination[4][4], f32 x, f32 y, f32 z) {
    if (source != destination) {
        destination[0][0] = source[0][0];
        destination[0][1] = source[0][1];
        destination[0][2] = source[0][2];
        destination[0][3] = source[0][3];
        destination[1][0] = source[1][0];
        destination[1][1] = source[1][1];
        destination[1][2] = source[1][2];
        destination[1][3] = source[1][3];
        destination[2][0] = source[2][0];
        destination[2][1] = source[2][1];
        destination[2][2] = source[2][2];
        destination[2][3] = source[2][3];
    }
    destination[3][0] = source[3][0] + x;
    destination[3][1] = source[3][1] + y;
    destination[3][2] = source[3][2] + z;
    destination[3][3] = source[3][3];
}

void BuildScaleMatrix4x4(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    f32 identity = g_flScaleMatrixIdentity;

    matrix[0][0] = x;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = y;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][2] = z;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = identity;
}
