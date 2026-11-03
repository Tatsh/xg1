#include "gu.h"

void guMtxIdent(u32 matrix[16]) {
    f32 identity[4][4];

    guMtxIdentF(identity);
    guMtxF2L(identity, matrix);
}
