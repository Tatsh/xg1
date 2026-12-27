#include "common/libultra/include/gu.h"
#include "math.h"

#define GU_ALIGN_RADIANS_PER_DEGREE 0.017453292f

extern f32 g_fGuAlignRadiansPerDegree;

/* IDO schedules the address load before the argument saves when the store shares the opening line.
 */
/* clang-format off */
void guAlignF(f32 matrix[4][4], f32 angle, f32 x, f32 y, f32 z)
{   g_fGuAlignRadiansPerDegree = GU_ALIGN_RADIANS_PER_DEGREE;
    /* clang-format on */
    guNormalize(&x, &y, &z);
    {
        f32 sine;
        f32 cosine;
        f32 horizontalLength;
        f32 inverseHorizontalLength;

        angle *= g_fGuAlignRadiansPerDegree;
        sine = sinf(angle);
        cosine = cosf(angle);
        horizontalLength = sqrtf(x * x + z * z);
        guMtxIdentF(matrix);
        if (horizontalLength == 0.0f) {
            return;
        }

        inverseHorizontalLength = 1.0f / horizontalLength;
        matrix[0][0] = ((-z * cosine) - (sine * y * x)) * inverseHorizontalLength;
        matrix[1][0] = ((z * sine) - (cosine * y * x)) * inverseHorizontalLength;
        matrix[2][0] = -x;
        matrix[3][0] = 0.0f;
        matrix[0][1] = sine * horizontalLength;
        matrix[1][1] = cosine * horizontalLength;
        matrix[2][1] = -y;
        matrix[3][1] = 0.0f;
        matrix[0][2] = ((cosine * x) - (sine * y * z)) * inverseHorizontalLength;
        matrix[1][2] = ((-sine * x) - (cosine * y * z)) * inverseHorizontalLength;
        matrix[2][2] = -z;
        matrix[3][2] = 0.0f;
        matrix[0][3] = 0.0f;
        matrix[1][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = 1.0f;
    }
}
