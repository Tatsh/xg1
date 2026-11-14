#include "common/vector.h"

void CrossProductWithXAxisFallback(f32 left[3], f32 right[3], f32 result[3]) {
    f32 z;

    result[0] = left[1] * right[2] - left[2] * right[1];
    result[1] = left[2] * right[0] - left[0] * right[2];
    z = left[0] * right[1] - left[1] * right[0];
    result[2] = z;
    if (result[0] == 0.0f) {
        if (result[1] == 0.0f) {
            if (z == 0.0f) {
                result[0] = g_flDegenerateCrossProductX;
            }
        }
    }
}
