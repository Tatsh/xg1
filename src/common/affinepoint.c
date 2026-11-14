#include "common/matrix.h"

void TransformPointByAffineMatrix(f32 matrix[4][4], f32 point[3], f32 output[3]) {
    output[0] =
        matrix[0][0] * point[0] + matrix[1][0] * point[1] + matrix[2][0] * point[2] + matrix[3][0];
    output[1] =
        matrix[0][1] * point[0] + matrix[1][1] * point[1] + matrix[2][1] * point[2] + matrix[3][1];
    output[2] =
        matrix[0][2] * point[0] + matrix[1][2] * point[1] + matrix[2][2] * point[2] + matrix[3][2];
}
