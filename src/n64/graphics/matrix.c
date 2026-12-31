#include "n64/graphics/matrix.h"

void UnpackRspFixedMatrixToFloat(const u32 source[16], f32 destination[4][4]) {
    guMtxL2F(destination, source);
}
