#include "gu.h"

enum { MATRIX_ORDER = 4 };

void guMtxCatF(f32 first[4][4], f32 second[4][4], f32 destination[4][4]) {
    s32 row, column, inner;
    f32 product[MATRIX_ORDER][MATRIX_ORDER];

    for (row = 0; row < MATRIX_ORDER; row++) {
        for (column = 0; column < MATRIX_ORDER; column++) {
            product[row][column] = 0.0f;
            for (inner = 0; inner < MATRIX_ORDER; inner++) {
                product[row][column] += first[row][inner] * second[inner][column];
            }
        }
    }
    for (row = 0; row < MATRIX_ORDER; row++) {
        for (column = 0; column < MATRIX_ORDER; column++) {
            destination[row][column] = product[row][column];
        }
    }
}
