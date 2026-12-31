#include "n64/graphics/matrix.h"

typedef struct {
    f32 cells[4][4];
} FloatMatrix4x4;

void MultiplyMatrices4x4AliasSafe(f32 first[4][4], f32 second[4][4], f32 result[4][4]) {
    FloatMatrix4x4 temporary;

    if ((first == result) | (second == result)) {
        temporary.cells[0][0] = first[0][0] * second[0][0] + first[0][1] * second[1][0] +
                                first[0][2] * second[2][0] + first[0][3] * second[3][0];
        temporary.cells[0][1] = first[0][0] * second[0][1] + first[0][1] * second[1][1] +
                                first[0][2] * second[2][1] + first[0][3] * second[3][1];
        temporary.cells[0][2] = first[0][0] * second[0][2] + first[0][1] * second[1][2] +
                                first[0][2] * second[2][2] + first[0][3] * second[3][2];
        temporary.cells[0][3] = first[0][0] * second[0][3] + first[0][1] * second[1][3] +
                                first[0][2] * second[2][3] + first[0][3] * second[3][3];
        temporary.cells[1][0] = first[1][0] * second[0][0] + first[1][1] * second[1][0] +
                                first[1][2] * second[2][0] + first[1][3] * second[3][0];
        temporary.cells[1][1] = first[1][0] * second[0][1] + first[1][1] * second[1][1] +
                                first[1][2] * second[2][1] + first[1][3] * second[3][1];
        temporary.cells[1][2] = first[1][0] * second[0][2] + first[1][1] * second[1][2] +
                                first[1][2] * second[2][2] + first[1][3] * second[3][2];
        temporary.cells[1][3] = first[1][0] * second[0][3] + first[1][1] * second[1][3] +
                                first[1][2] * second[2][3] + first[1][3] * second[3][3];
        temporary.cells[2][0] = first[2][0] * second[0][0] + first[2][1] * second[1][0] +
                                first[2][2] * second[2][0] + first[2][3] * second[3][0];
        temporary.cells[2][1] = first[2][0] * second[0][1] + first[2][1] * second[1][1] +
                                first[2][2] * second[2][1] + first[2][3] * second[3][1];
        temporary.cells[2][2] = first[2][0] * second[0][2] + first[2][1] * second[1][2] +
                                first[2][2] * second[2][2] + first[2][3] * second[3][2];
        temporary.cells[2][3] = first[2][0] * second[0][3] + first[2][1] * second[1][3] +
                                first[2][2] * second[2][3] + first[2][3] * second[3][3];
        temporary.cells[3][0] = first[3][0] * second[0][0] + first[3][1] * second[1][0] +
                                first[3][2] * second[2][0] + first[3][3] * second[3][0];
        temporary.cells[3][1] = first[3][0] * second[0][1] + first[3][1] * second[1][1] +
                                first[3][2] * second[2][1] + first[3][3] * second[3][1];
        temporary.cells[3][2] = first[3][0] * second[0][2] + first[3][1] * second[1][2] +
                                first[3][2] * second[2][2] + first[3][3] * second[3][2];
        temporary.cells[3][3] = first[3][0] * second[0][3] + first[3][1] * second[1][3] +
                                first[3][2] * second[2][3] + first[3][3] * second[3][3];
        *(FloatMatrix4x4 *)result = temporary;
    } else {
        result[0][0] = first[0][0] * second[0][0] + first[0][1] * second[1][0] +
                       first[0][2] * second[2][0] + first[0][3] * second[3][0];
        result[0][1] = first[0][0] * second[0][1] + first[0][1] * second[1][1] +
                       first[0][2] * second[2][1] + first[0][3] * second[3][1];
        result[0][2] = first[0][0] * second[0][2] + first[0][1] * second[1][2] +
                       first[0][2] * second[2][2] + first[0][3] * second[3][2];
        result[0][3] = first[0][0] * second[0][3] + first[0][1] * second[1][3] +
                       first[0][2] * second[2][3] + first[0][3] * second[3][3];
        result[1][0] = first[1][0] * second[0][0] + first[1][1] * second[1][0] +
                       first[1][2] * second[2][0] + first[1][3] * second[3][0];
        result[1][1] = first[1][0] * second[0][1] + first[1][1] * second[1][1] +
                       first[1][2] * second[2][1] + first[1][3] * second[3][1];
        result[1][2] = first[1][0] * second[0][2] + first[1][1] * second[1][2] +
                       first[1][2] * second[2][2] + first[1][3] * second[3][2];
        result[1][3] = first[1][0] * second[0][3] + first[1][1] * second[1][3] +
                       first[1][2] * second[2][3] + first[1][3] * second[3][3];
        result[2][0] = first[2][0] * second[0][0] + first[2][1] * second[1][0] +
                       first[2][2] * second[2][0] + first[2][3] * second[3][0];
        result[2][1] = first[2][0] * second[0][1] + first[2][1] * second[1][1] +
                       first[2][2] * second[2][1] + first[2][3] * second[3][1];
        result[2][2] = first[2][0] * second[0][2] + first[2][1] * second[1][2] +
                       first[2][2] * second[2][2] + first[2][3] * second[3][2];
        result[2][3] = first[2][0] * second[0][3] + first[2][1] * second[1][3] +
                       first[2][2] * second[2][3] + first[2][3] * second[3][3];
        result[3][0] = first[3][0] * second[0][0] + first[3][1] * second[1][0] +
                       first[3][2] * second[2][0] + first[3][3] * second[3][0];
        result[3][1] = first[3][0] * second[0][1] + first[3][1] * second[1][1] +
                       first[3][2] * second[2][1] + first[3][3] * second[3][1];
        result[3][2] = first[3][0] * second[0][2] + first[3][1] * second[1][2] +
                       first[3][2] * second[2][2] + first[3][3] * second[3][2];
        result[3][3] = first[3][0] * second[0][3] + first[3][1] * second[1][3] +
                       first[3][2] * second[2][3] + first[3][3] * second[3][3];
    }
}
