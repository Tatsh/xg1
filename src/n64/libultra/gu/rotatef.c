#include "common/libultra/include/math.h"
#include "n64/libultra/include/gu.h"

/* IDO moves the address load ahead of the argument saves if the store shares the opening line. */
/* clang-format off */
void guRotateF(f32 matrix[4][4], f32 angle, f32 x, f32 y, f32 z)
{   g_flGuRotateDegreesToRadians = g_flGuRotateDegreesToRadiansConstant;
    /* clang-format on */
    guNormalize(&x, &y, &z);
    {
        f32 sine, cosine, xy, yz, zx, term;

        angle *= g_flGuRotateDegreesToRadians;
        sine = sinf(angle);
        cosine = cosf(angle);
        term = 1.0f - cosine;
        xy = x * y * term;
        yz = y * z * term;
        zx = z * x * term;
        guMtxIdentF(matrix);

        term = x * x;
        matrix[0][0] = term + cosine * (1.0f - term);
        matrix[2][1] = yz - x * sine;
        matrix[1][2] = yz + x * sine;

        term = y * y;
        matrix[1][1] = term + cosine * (1.0f - term);
        matrix[2][0] = zx + y * sine;
        matrix[0][2] = zx - y * sine;

        term = z * z;
        matrix[2][2] = term + cosine * (1.0f - term);
        matrix[1][0] = xy - z * sine;
        matrix[0][1] = xy + z * sine;
    }
}
