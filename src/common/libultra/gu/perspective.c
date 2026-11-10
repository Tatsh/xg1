#include "common/libultra/include/gu.h"
#include "math.h"

#define DEGREES_TO_RADIANS (3.1415926 / 180.0)
#define PERSPECTIVE_NORMALIZATION_UNIT 65536.0
#define PERSPECTIVE_NORMALIZATION_MAX 0xffff

void guPerspectiveF(f32 matrix[4][4],
                    u16 *normalization,
                    f32 fieldOfView,
                    f32 aspect,
                    f32 nearPlane,
                    f32 farPlane,
                    f32 scale) {
    f32 cotangent;
    s32 row, column;

    guMtxIdentF(matrix);
    fieldOfView *= DEGREES_TO_RADIANS;
    cotangent = cosf(fieldOfView / 2) / sinf(fieldOfView / 2);

    matrix[0][0] = cotangent / aspect;
    matrix[1][1] = cotangent;
    matrix[2][2] = (nearPlane + farPlane) / (nearPlane - farPlane);
    matrix[2][3] = -1.0f;
    matrix[3][2] = (2 * nearPlane * farPlane) / (nearPlane - farPlane);
    matrix[3][3] = 0.0f;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            matrix[row][column] *= scale;
        }
    }

    if (normalization != 0) {
        if (nearPlane + farPlane <= 2.0) {
            *normalization = PERSPECTIVE_NORMALIZATION_MAX;
        } else {
            *normalization = (u16)((2.0 * PERSPECTIVE_NORMALIZATION_UNIT) / (nearPlane + farPlane));
            if (*normalization <= 0) {
                *normalization = 1;
            }
        }
    }
}
