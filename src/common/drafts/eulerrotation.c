#include "common/matrix.h"
#include "math.h"

void BuildClockwiseEulerZYXRotationMatrix(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    f32 rotation[4][4];
    f32 sine, cosine;

    z = (z * g_flEulerRotationReciprocalHalfTurn) * g_dEulerRotationNegativePi;
    sine = sinf(z);
    cosine = cosf(z);
    matrix[1][0] = sine;
    sine = -sine;
    matrix[0][0] = cosine;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][1] = cosine;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[0][1] = sine;
    matrix[2][2] = g_flEulerRotationIdentity;
    matrix[3][3] = g_flEulerRotationIdentity;

    y = (y * g_flEulerRotationReciprocalHalfTurn) * g_dEulerRotationNegativePi;
    sine = sinf(y);
    cosine = cosf(y);
    rotation[0][2] = sine;
    sine = -sine;
    rotation[0][0] = cosine;
    rotation[0][1] = 0.0f;
    rotation[0][3] = 0.0f;
    rotation[1][0] = 0.0f;
    rotation[1][1] = g_flEulerRotationIdentity;
    rotation[1][2] = 0.0f;
    rotation[1][3] = 0.0f;
    rotation[2][1] = 0.0f;
    rotation[2][2] = cosine;
    rotation[2][3] = 0.0f;
    rotation[3][0] = 0.0f;
    rotation[3][1] = 0.0f;
    rotation[3][2] = 0.0f;
    rotation[3][3] = g_flEulerRotationIdentity;
    rotation[2][0] = sine;
    MultiplyMatrices4x4AliasSafe(rotation, matrix, matrix);

    x = (x * g_flEulerRotationReciprocalHalfTurn) * g_dEulerRotationNegativePi;
    sine = sinf(x);
    cosine = cosf(x);
    rotation[2][1] = sine;
    sine = -sine;
    rotation[0][0] = g_flEulerRotationIdentity;
    rotation[0][1] = 0.0f;
    rotation[0][2] = 0.0f;
    rotation[0][3] = 0.0f;
    rotation[1][0] = 0.0f;
    rotation[1][1] = cosine;
    rotation[1][3] = 0.0f;
    rotation[2][0] = 0.0f;
    rotation[2][2] = cosine;
    rotation[2][3] = 0.0f;
    rotation[3][0] = 0.0f;
    rotation[3][1] = 0.0f;
    rotation[3][2] = 0.0f;
    rotation[3][3] = g_flEulerRotationIdentity;
    rotation[1][2] = sine;
    MultiplyMatrices4x4AliasSafe(rotation, matrix, matrix);
}
