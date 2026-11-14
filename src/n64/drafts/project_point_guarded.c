#include "n64/drafts/racerlabels.h"

enum { PROJECT_POINT_MATRIX_COLUMNS = 4 };

#define PROJECT_POINT_W_THRESHOLD 0.00001
#define PROJECT_POINT_REJECTED_DEPTH (-100.0f)

void ProjectPointWithGuardedHomogeneousDivide(f32 matrix[4][4], f32 point[3], f32 output[3]) {
    f32 transformed[PROJECT_POINT_MATRIX_COLUMNS];
    f32 w;
    f64 threshold;
    s32 truncatedW;
    s32 column;

    for (column = 0; column < PROJECT_POINT_MATRIX_COLUMNS; column++) {
        transformed[column] = point[0] * matrix[0][column] + point[1] * matrix[1][column] +
                              point[2] * matrix[2][column] + matrix[3][column];
    }

    w = transformed[3];
    threshold = PROJECT_POINT_W_THRESHOLD;
    truncatedW = (s32)w;
    if (truncatedW < 0) {
        truncatedW = -truncatedW;
    }
    if ((f64)truncatedW < threshold) {
        output[0] = output[1] = 0.0f;
        output[2] = PROJECT_POINT_REJECTED_DEPTH;
    } else {
        output[0] = transformed[0] / w;
        output[1] = transformed[1] / transformed[3];
        output[2] = transformed[2] / transformed[3];
    }
}
