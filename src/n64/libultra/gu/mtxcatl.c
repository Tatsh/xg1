#include "gu.h"

void guMtxCatL(const u32 first[16], const u32 second[16], u32 destination[16]) {
    f32 firstFloat[4][4];
    f32 secondFloat[4][4];
    f32 product[4][4];

    guMtxL2F(firstFloat, first);
    guMtxL2F(secondFloat, second);
    guMtxCatF(firstFloat, secondFloat, product);
    guMtxF2L(product, destination);
}
