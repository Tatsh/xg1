#include "gu.h"

void guMtxIdentF(f32 matrix[4][4]) {
    s32 row;
    s32 column;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if (row == column) {
                matrix[row][column] = 1.0f;
            } else {
                matrix[row][column] = 0.0f;
            }
        }
    }
}

void guMtxIdent(u32 matrix[16]) {
    f32 identity[4][4];

    guMtxIdentF(identity);
    guMtxF2L(identity, matrix);
}
