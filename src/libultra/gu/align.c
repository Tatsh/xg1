#include "gu.h"

void guAlign(u32 matrix[16], f32 angle, f32 x, f32 y, f32 z) {
    f32 alignment[4][4];

    guAlignF(alignment, angle, x, y, z);
    guMtxF2L(alignment, matrix);
}
