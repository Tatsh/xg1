#include "common/matrix.h"
#include "math.h"

#define ROTATION_DEGREES_PER_HALF_TURN 180.0f
#define ROTATION_CLOCKWISE_PI (-3.1415926536)

void BuildXRotationMatrixDegrees(f32 matrix[4][4], f32 angle) {
    f32 sine, cosine;

    angle = (angle * (1.0f / ROTATION_DEGREES_PER_HALF_TURN)) * ROTATION_CLOCKWISE_PI;
    sine = sinf(angle);
    cosine = cosf(angle);
    matrix[0][0] = 1.0f;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = cosine;
    matrix[1][2] = -sine;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = sine;
    matrix[2][2] = cosine;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = 1.0f;
}

void BuildYRotationMatrixDegrees(f32 matrix[4][4], f32 angle) {
    f32 sine, cosine;

    angle = (angle * (1.0f / ROTATION_DEGREES_PER_HALF_TURN)) * ROTATION_CLOCKWISE_PI;
    sine = sinf(angle);
    cosine = cosf(angle);
    matrix[0][0] = cosine;
    matrix[0][1] = 0.0f;
    matrix[0][2] = sine;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = 1.0f;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = -sine;
    matrix[2][1] = 0.0f;
    matrix[2][2] = cosine;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = 1.0f;
}

void BuildZRotationMatrixDegrees(f32 matrix[4][4], f32 angle) {
    f32 sine, cosine;

    angle = (angle * (1.0f / ROTATION_DEGREES_PER_HALF_TURN)) * ROTATION_CLOCKWISE_PI;
    sine = sinf(angle);
    cosine = cosf(angle);
    matrix[0][0] = cosine;
    matrix[0][1] = -sine;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = sine;
    matrix[1][1] = cosine;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][2] = 1.0f;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = 1.0f;
}

void BuildClockwiseEulerZYXRotationMatrix(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    f32 rotation[4][4];

    BuildZRotationMatrixDegrees(matrix, z);
    BuildYRotationMatrixDegrees(rotation, y);
    MultiplyMatrices4x4AliasSafe(rotation, matrix, matrix);
    BuildXRotationMatrixDegrees(rotation, x);
    MultiplyMatrices4x4AliasSafe(rotation, matrix, matrix);
}
