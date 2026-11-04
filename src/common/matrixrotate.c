#include "math.h"
#include "matrix.h"

void BuildXRotationMatrixDegrees(f32 matrix[4][4], f32 angle) {
    f32 sine, cosine;

    angle = (angle * g_flXRotationReciprocalHalfTurn) * g_dXRotationNegativePi;
    sine = sinf(angle);
    cosine = cosf(angle);
    matrix[0][0] = g_flXRotationIdentity;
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
    matrix[3][3] = g_flXRotationIdentity;
}

void BuildYRotationMatrixDegrees(f32 matrix[4][4], f32 angle) {
    f32 sine, cosine;

    angle = (angle * g_flYRotationReciprocalHalfTurn) * g_dYRotationNegativePi;
    sine = sinf(angle);
    cosine = cosf(angle);
    matrix[0][0] = cosine;
    matrix[0][1] = 0.0f;
    matrix[0][2] = sine;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = g_flYRotationIdentity;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = -sine;
    matrix[2][1] = 0.0f;
    matrix[2][2] = cosine;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = g_flYRotationIdentity;
}

void BuildZRotationMatrixDegrees(f32 matrix[4][4], f32 angle) {
    f32 sine, cosine;

    angle = (angle * g_flZRotationReciprocalHalfTurn) * g_dZRotationNegativePi;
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
    matrix[2][2] = g_flZRotationIdentity;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = g_flZRotationIdentity;
}
